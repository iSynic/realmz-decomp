#include "ToolboxState.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <unordered_map>

extern "C" {
QDGlobals qd;
GrafPtr thePort = nullptr;
BitMap screenBits;
Cursor arrow;
Pattern dkGray, ltGray, gray, black, white;
int32_t randSeed = 1;
RgnHandle GrayRgn = nullptr;
short MBarHeight = 20;
}

namespace {

struct CIconEntry {
    DecodedCIcon decoded;
};

struct PixPatEntry {
    ImageRGBA image;
};

struct CursorEntry {
    DecodedCursor decoded;
    ImageRGBA scaled_img;
    SDL_Surface* surface = nullptr;
    SDL_Cursor* cursor = nullptr;
    int built_scale = 0;
    bool orphaned = false;
    ~CursorEntry() {
        if (cursor) SDL_DestroyCursor(cursor);
        if (surface) SDL_DestroySurface(surface);
    }
};

struct DecodedPictCache {
    ImageRGBA image;
    Rect frame = {0, 0, 0, 0};
};

std::unordered_map<const void*, std::shared_ptr<PortSurface>> g_port_surfaces;
std::unordered_map<const void*, std::shared_ptr<PortSurface>> g_pixmap_surfaces;
std::unordered_map<const void*, std::shared_ptr<CIconEntry>> g_cicon_by_ptr;
std::unordered_map<const void*, std::shared_ptr<CIconEntry>> g_cicon_bw_by_ptr;
std::unordered_map<CIconHandle, std::shared_ptr<CIconEntry>> g_cicon_by_handle;
std::unordered_map<PixPatHandle, std::shared_ptr<PixPatEntry>> g_ppat_map;
std::unordered_map<PicHandle, std::shared_ptr<DecodedPictCache>> g_pict_cache;
std::unordered_map<CCrsrHandle, std::shared_ptr<CursorEntry>> g_cursor_map;
std::unordered_map<int16_t, ImageRGBA> g_menu_cicon_cache;

GrafPort g_default_port{};
GDevice g_main_device{};
GDPtr g_main_device_ptr = &g_main_device;
PixMap g_main_gd_pixmap{};
PixMapPtr g_main_gd_pixmap_ptr = &g_main_gd_pixmap;
CTabHandle g_main_clut = nullptr;
bool g_qd_inited = false;
int g_cursor_hide_depth = 0;
int g_cursor_scale = 1;
CCrsrHandle g_active_cursor = nullptr;

void rebuild_cursor_for_scale(CursorEntry& entry, int scale) {
    scale = std::clamp(scale, 1, 4);
    if (entry.cursor && entry.built_scale == scale) return;

    const ImageRGBA& src = entry.decoded.image;
    if (src.width <= 0 || src.height <= 0) return;
    int sw = src.width * scale;
    int sh = src.height * scale;

    ImageRGBA scaled(sw, sh, 0x00000000u);
    for (int y = 0; y < src.height; y++) {
        for (int x = 0; x < src.width; x++) {
            uint32_t c = src.get(x, y);
            for (int dy = 0; dy < scale; dy++) {
                for (int dx = 0; dx < scale; dx++) {
                    scaled.set(x * scale + dx, y * scale + dy, c);
                }
            }
        }
    }

    SDL_Surface* new_surf = SDL_CreateSurfaceFrom(
        sw, sh, SDL_PIXELFORMAT_RGBA8888, scaled.pixels.data(), sw * 4);
    SDL_Cursor* new_cur = nullptr;
    if (new_surf) {
        int hx = std::clamp(entry.decoded.hot_x * scale, 0, sw - 1);
        int hy = std::clamp(entry.decoded.hot_y * scale, 0, sh - 1);
        new_cur = SDL_CreateColorCursor(new_surf, hx, hy);
    }
    if (new_cur) {
        if (entry.cursor) SDL_DestroyCursor(entry.cursor);
        if (entry.surface) SDL_DestroySurface(entry.surface);
        entry.scaled_img = std::move(scaled);
        entry.surface = new_surf;
        entry.cursor = new_cur;
        entry.built_scale = scale;
    } else if (new_surf) {
        SDL_DestroySurface(new_surf);
    }
}

/* Per-port RGB color & PixPat state (since GrafPort lacks CGrafPort's RGB fields) */
struct ExtraPortState {
    RGBColor fg_rgb = {0, 0, 0};
    RGBColor bg_rgb = {0xFFFF, 0xFFFF, 0xFFFF};
    PixPatHandle bk_ppat = nullptr;
    PixPatHandle pn_ppat = nullptr;
    bool has_fg_rgb = false;
    bool has_bg_rgb = false;
};
std::unordered_map<const void*, ExtraPortState> g_port_extra;

ExtraPortState& extra_for(GrafPtr p) {
    return g_port_extra[p];
}

RGBColor color_const_to_rgb(SInt32 c) {
    switch (c) {
        case whiteColor:   return {0xFFFF, 0xFFFF, 0xFFFF};
        case blackColor:   return {0x0000, 0x0000, 0x0000};
        case yellowColor:  return {0xFFFF, 0xFFFF, 0x0000};
        case redColor:     return {0xFFFF, 0x0000, 0x0000};
        case greenColor:   return {0x0000, 0xFFFF, 0x0000};
        case blueColor:    return {0x0000, 0x0000, 0xFFFF};
        case cyanColor:    return {0x0000, 0xFFFF, 0xFFFF};
        case magentaColor: return {0xFFFF, 0x0000, 0xFFFF};
        default:           return {0x0000, 0x0000, 0x0000};
    }
}

uint32_t current_fg_rgba(GrafPtr p) {
    if (!p) return 0x000000FFu;
    auto& ex = extra_for(p);
    return RGBColorToRGBA(ex.fg_rgb);
}

uint32_t current_bg_rgba(GrafPtr p) {
    if (!p) return 0xFFFFFFFFu;
    auto& ex = extra_for(p);
    return RGBColorToRGBA(ex.bg_rgb);
}

void ensure_pixmap_surface_sized(const PixMap* pm, PortSurface& surf) {
    int w = pm->bounds.right - pm->bounds.left;
    int h = pm->bounds.bottom - pm->bounds.top;
    if (w > 0 && h > 0 && (surf.image.width != w || surf.image.height != h)) {
        surf.image.resize(w, h, 0xFFFFFFFFu);
        surf.bounds = pm->bounds;
    }
}

void init_main_device() {
    int w = 800, h = 600;
    if (Platform_GetForcedViewport() == 640) { w = 640; h = 480; }
    g_main_device.gdRect = {0, 0, static_cast<short>(h), static_cast<short>(w)};
    g_main_gd_pixmap.bounds = g_main_device.gdRect;
    g_main_gd_pixmap.pixelSize = 32;
    g_main_gd_pixmap.cmpCount = 3;
    g_main_gd_pixmap.cmpSize = 8;
    g_main_gd_pixmap.rowBytes = static_cast<short>(w * 4);

    if (!g_main_clut) {
        size_t sz = sizeof(ColorTable) + 255 * sizeof(ColorSpec);
        g_main_clut = reinterpret_cast<CTabHandle>(NewHandleClear(static_cast<Size>(sz)));
        (*g_main_clut)->ctSeed = 1;
        (*g_main_clut)->ctFlags = 0;
        (*g_main_clut)->ctSize = 255;
        for (int i = 0; i < 256; i++) {
            (*g_main_clut)->ctTable[i].value = static_cast<short>(i);
            uint16_t v = static_cast<uint16_t>(i * 257);
            (*g_main_clut)->ctTable[i].rgb = {v, v, v};
        }
    }
    g_main_gd_pixmap.pmTable = g_main_clut;
    g_main_device.gdPMap = &g_main_gd_pixmap_ptr;
}

void mark_dirty_if_window(PortSurface* surf) {
    if (surf && surf->is_window) {
        WM_MarkDirty();
    }
}

} // namespace

void QD_Init() {
    if (g_qd_inited) return;
    g_qd_inited = true;

    std::memset(&qd, 0, sizeof(qd));
    std::memset(&g_default_port, 0, sizeof(g_default_port));
    g_default_port.portRect = {0, 0, 600, 800};
    g_default_port.pnSize = {1, 1};
    g_default_port.txSize = 12;
    g_default_port.fgColor = blackColor;
    g_default_port.bkColor = whiteColor;
    QD_RegisterPort(&g_default_port, g_default_port.portRect, false, nullptr);

    thePort = &g_default_port;
    qd.thePort = &g_default_port;
    screenBits.bounds = {0, 0, 600, 800};
    qd.screenBits = screenBits;

    init_main_device();

    if (!GrayRgn) {
        GrayRgn = reinterpret_cast<RgnHandle>(NewHandleClear(sizeof(Region)));
        (*GrayRgn)->rgnSize = sizeof(Region);
        (*GrayRgn)->rgnBBox = {20, 0, 600, 800};
    }
}

void QD_SetMainDeviceSize(int w, int h) {
    QD_Init();
    g_main_device.gdRect = {0, 0, static_cast<short>(h), static_cast<short>(w)};
    g_main_gd_pixmap.bounds = g_main_device.gdRect;
    g_main_gd_pixmap.rowBytes = static_cast<short>(w * 4);
    screenBits.bounds = g_main_device.gdRect;
    qd.screenBits = screenBits;
    g_default_port.portRect = g_main_device.gdRect;
    if (GrayRgn) {
        (*GrayRgn)->rgnBBox = {20, 0, static_cast<short>(h), static_cast<short>(w)};
    }
}

PortSurface* QD_RegisterPort(GrafPtr port, const Rect& bounds, bool is_window, void* owner_window) {
    auto surf = std::make_shared<PortSurface>();
    surf->bounds = bounds;
    surf->is_window = is_window;
    surf->owner_window = owner_window;
    int w = std::max(1, bounds.right - bounds.left);
    int h = std::max(1, bounds.bottom - bounds.top);
    surf->image.resize(w, h, 0xFFFFFFFFu);

    port->portRect = {0, 0, static_cast<short>(h), static_cast<short>(w)};
    port->portBits.bounds = port->portRect;
    port->pnSize = {1, 1};
    port->pnMode = patCopy;
    port->txSize = 12;
    port->txMode = srcOr; /* Classic Mac OpenPort/OpenCPort default (transparent text) */
    port->fgColor = blackColor;
    port->bkColor = whiteColor;

    g_port_surfaces[port] = surf;
    g_port_surfaces[&port->portBits] = surf;
    /* Also map CGrafPort::portPixMap if allocated later */
    auto& ex = extra_for(port);
    ex.fg_rgb = {0, 0, 0};
    ex.bg_rgb = {0xFFFF, 0xFFFF, 0xFFFF};
    ex.bk_ppat = nullptr;
    ex.pn_ppat = nullptr;
    return surf.get();
}

void QD_UnregisterPort(GrafPtr port) {
    if (!port) return;
    g_port_surfaces.erase(port);
    g_port_surfaces.erase(&port->portBits);
    g_port_extra.erase(port);
    if (thePort == port) {
        thePort = &g_default_port;
        qd.thePort = &g_default_port;
    }
}

void QD_ResizePort(GrafPtr port, int w, int h, uint32_t fill_rgba) {
    auto it = g_port_surfaces.find(port);
    if (it == g_port_surfaces.end()) return;
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    ImageRGBA next(w, h, fill_rgba);
    int cw = std::min(w, it->second->image.width);
    int ch = std::min(h, it->second->image.height);
    for (int y = 0; y < ch; y++) {
        std::memcpy(next.pixels.data() + static_cast<size_t>(y) * w,
                    it->second->image.pixels.data() + static_cast<size_t>(y) * it->second->image.width,
                    static_cast<size_t>(cw) * sizeof(uint32_t));
    }
    it->second->image = std::move(next);
    port->portRect = {0, 0, static_cast<short>(h), static_cast<short>(w)};
    port->portBits.bounds = port->portRect;
}

PortSurface* QD_FindPortSurface(const void* ptr) {
    if (!ptr) return nullptr;
    auto it = g_port_surfaces.find(ptr);
    if (it != g_port_surfaces.end()) return it->second.get();

    auto pit = g_pixmap_surfaces.find(ptr);
    if (pit != g_pixmap_surfaces.end()) {
        ensure_pixmap_surface_sized(static_cast<const PixMap*>(ptr), *pit->second);
        return pit->second.get();
    }
    return nullptr;
}

const ImageRGBA* QD_GetCIconImage(int16_t icon_id) {
    auto it = g_menu_cicon_cache.find(icon_id);
    if (it != g_menu_cicon_cache.end()) return &it->second;
    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x6369636Eu /* 'cicn' */, icon_id, raw)) return nullptr;
    DecodedCIcon dec;
    if (!DecodeCIcon(raw.data(), raw.size(), dec)) return nullptr;
    auto [ins, ok] = g_menu_cicon_cache.emplace(icon_id, std::move(dec.color));
    return &ins->second;
}

const ImageRGBA* QD_GetPixPatImage(PixPatHandle pp) {
    if (!pp) return nullptr;
    auto it = g_ppat_map.find(pp);
    return (it != g_ppat_map.end()) ? &it->second->image : nullptr;
}

const ImageRGBA* QD_GetPortBackPixPat(GrafPtr port) {
    if (!port) return nullptr;
    auto it = g_port_extra.find(port);
    if (it == g_port_extra.end()) return nullptr;
    return QD_GetPixPatImage(it->second.bk_ppat);
}

void QD_UpdateCursorScale(int scale) {
    int clamped = std::clamp(scale, 1, 4);
    if (clamped == g_cursor_scale) return;
    g_cursor_scale = clamped;
    if (g_active_cursor) {
        auto it = g_cursor_map.find(g_active_cursor);
        if (it != g_cursor_map.end()) {
            rebuild_cursor_for_scale(*it->second, g_cursor_scale);
            if (it->second->cursor) {
                SDL_SetCursor(it->second->cursor);
            }
        }
    }
}

void QD_ClearResourceCaches() {
    g_menu_cicon_cache.clear();
}

void QD_OnHandleDisposed(Handle h) {
    if (!h) return;
    g_pict_cache.erase(reinterpret_cast<PicHandle>(h));
    PixPatHandle pph = reinterpret_cast<PixPatHandle>(h);
    if (g_ppat_map.erase(pph) > 0) {
        for (auto& [port, ex] : g_port_extra) {
            if (ex.bk_ppat == pph) ex.bk_ppat = nullptr;
            if (ex.pn_ppat == pph) ex.pn_ppat = nullptr;
        }
    }
    auto cit = g_cicon_by_handle.find(reinterpret_cast<CIconHandle>(h));
    if (cit != g_cicon_by_handle.end()) {
        if (*h) {
            auto* ci = reinterpret_cast<CIcon*>(*h);
            g_cicon_by_ptr.erase(ci);
            g_cicon_bw_by_ptr.erase(&ci->iconBMap);
        }
        g_cicon_by_handle.erase(cit);
    }
    if (*h) {
        g_pixmap_surfaces.erase(*h);
    }
}

void QD_TilePixPat(ImageRGBA& dst, const ImageRGBA& pat, const Rect& r) {
    if (pat.width <= 0 || pat.height <= 0) return;
    int x0 = std::max<int>(0, r.left);
    int y0 = std::max<int>(0, r.top);
    int x1 = std::min<int>(dst.width, r.right);
    int y1 = std::min<int>(dst.height, r.bottom);
    for (int y = y0; y < y1; y++) {
        int py = y % pat.height;
        for (int x = x0; x < x1; x++) {
            dst.set(x, y, pat.get(x % pat.width, py));
        }
    }
}

void QD_BlitRGBA(ImageRGBA& dst, const ImageRGBA& src, const Rect& src_r, const Rect& dst_r,
                 int mode, uint32_t fg_col, uint32_t bg_col) {
    int sw = src_r.right - src_r.left;
    int sh = src_r.bottom - src_r.top;
    int dw = dst_r.right - dst_r.left;
    int dh = dst_r.bottom - dst_r.top;
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return;

    int base_mode = mode & 0x3F;
    for (int y = 0; y < dh; y++) {
        int dy = dst_r.top + y;
        if (dy < 0 || dy >= dst.height) continue;
        int sy = src_r.top + (y * sh) / dh;
        if (sy < 0 || sy >= src.height) continue;
        for (int x = 0; x < dw; x++) {
            int dx = dst_r.left + x;
            if (dx < 0 || dx >= dst.width) continue;
            int sx = src_r.left + (x * sw) / dw;
            if (sx < 0 || sx >= src.width) continue;

            uint32_t sc = src.get(sx, sy);
            if (RGBA_A(sc) == 0) continue; /* Transparent cicn/sprite pixel */

            if (base_mode == transparent /* 36 */) {
                if ((sc & 0xFFFFFF00u) == (bg_col & 0xFFFFFF00u)) continue;
                dst.set(dx, dy, sc | 0x000000FFu);
            } else if (base_mode == srcOr /* 1 */) {
                if ((sc & 0xFFFFFF00u) == 0xFFFFFF00u) continue;
                if ((sc & 0xFFFFFF00u) == 0x00000000u) {
                    dst.set(dx, dy, fg_col);
                } else {
                    uint32_t dc = dst.get(dx, dy);
                    uint8_t sr = RGBA_R(sc), sg = RGBA_G(sc), sb = RGBA_B(sc);
                    dst.set(dx, dy, MakeRGBA(
                        static_cast<uint8_t>((sr * RGBA_R(dc) + (255 - sr) * RGBA_R(fg_col)) / 255),
                        static_cast<uint8_t>((sg * RGBA_G(dc) + (255 - sg) * RGBA_G(fg_col)) / 255),
                        static_cast<uint8_t>((sb * RGBA_B(dc) + (255 - sb) * RGBA_B(fg_col)) / 255), 255));
                }
            } else if (base_mode == srcXor /* 2 */) {
                /* Classic Mac QuickDraw srcXor: white (0xFFFFFF) is 0-ink (unchanged),
                 * black (0x000000) is 1-ink (inverts dst); self-inverse on 2nd blit. */
                uint32_t dc = dst.get(dx, dy);
                dst.set(dx, dy, ((dc ^ (~sc)) & 0xFFFFFF00u) | 0x000000FFu);
            } else if (base_mode == adMin /* 39 */) {
                uint32_t dc = dst.get(dx, dy);
                dst.set(dx, dy, MakeRGBA(
                    std::min(RGBA_R(dc), RGBA_R(sc)),
                    std::min(RGBA_G(dc), RGBA_G(sc)),
                    std::min(RGBA_B(dc), RGBA_B(sc)), 255));
            } else {
                dst.set(dx, dy, sc | 0x000000FFu);
            }
        }
    }
}

extern "C" {

void InitGraf(void*) {
    QD_Init();
}

void SetPort(void* port) {
    if (!port) return;
    thePort = static_cast<GrafPtr>(port);
    qd.thePort = thePort;
}

void GetPort(GrafPtr* port) {
    if (port) *port = thePort;
}

void SetRect(Rect* r, short left, short top, short right, short bottom) {
    if (!r) return;
    r->left = left; r->top = top; r->right = right; r->bottom = bottom;
}

void OffsetRect(Rect* r, short dh, short dv) {
    if (!r) return;
    r->left += dh; r->right += dh; r->top += dv; r->bottom += dv;
}

void InsetRect(Rect* r, short dh, short dv) {
    if (!r) return;
    r->left += dh; r->right -= dh; r->top += dv; r->bottom -= dv;
}

Boolean SectRect(const Rect* a, const Rect* b, Rect* dst) {
    if (!a || !b || !dst) return FALSE;
    Rect res = {
        std::max(a->top, b->top),
        std::max(a->left, b->left),
        std::min(a->bottom, b->bottom),
        std::min(a->right, b->right)
    };
    if (res.top >= res.bottom || res.left >= res.right) {
        *dst = {0, 0, 0, 0};
        return FALSE;
    }
    *dst = res;
    return TRUE;
}

Boolean PtInRect(Point pt, const Rect* r) {
    if (!r) return FALSE;
    return (pt.h >= r->left && pt.h < r->right && pt.v >= r->top && pt.v < r->bottom) ? TRUE : FALSE;
}

void SetPt(Point* pt, short h, short v) {
    if (pt) { pt->h = h; pt->v = v; }
}

SInt32 DeltaPoint(Point a, Point b) {
    int32_t dv = static_cast<int32_t>(a.v) - static_cast<int32_t>(b.v);
    int32_t dh = static_cast<int32_t>(a.h) - static_cast<int32_t>(b.h);
    return static_cast<SInt32>(((dv & 0xFFFF) << 16) | (dh & 0xFFFF));
}

void GlobalToLocal(Point* pt) {
    if (!pt || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (surf && surf->is_window) {
        pt->h -= surf->bounds.left;
        pt->v -= surf->bounds.top;
    }
}

void LocalToGlobal(Point* pt) {
    if (!pt || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (surf && surf->is_window) {
        pt->h += surf->bounds.left;
        pt->v += surf->bounds.top;
    }
}

void ForeColor(SInt32 color) {
    if (!thePort) return;
    thePort->fgColor = static_cast<int32_t>(color);
    extra_for(thePort).fg_rgb = color_const_to_rgb(color);
}

void BackColor(SInt32 color) {
    if (!thePort) return;
    thePort->bkColor = static_cast<int32_t>(color);
    extra_for(thePort).bg_rgb = color_const_to_rgb(color);
}

void RGBForeColor(const RGBColor* color) {
    if (!thePort || !color) return;
    extra_for(thePort).fg_rgb = *color;
}

void RGBBackColor(const RGBColor* color) {
    if (!thePort || !color) return;
    extra_for(thePort).bg_rgb = *color;
}

void GetForeColor(RGBColor* color) {
    if (color && thePort) *color = extra_for(thePort).fg_rgb;
}

void GetBackColor(RGBColor* color) {
    if (color && thePort) *color = extra_for(thePort).bg_rgb;
}

void TextFont(short font) { if (thePort) thePort->txFont = font; }
void TextSize(short size) { if (thePort) thePort->txSize = size; }
void TextFace(StyleParameter face) { if (thePort) thePort->txFace = static_cast<Style>(face); }
void TextMode(short mode) { if (thePort) thePort->txMode = mode; }

void MoveTo(short h, short v) {
    if (thePort) { thePort->pnLoc.h = h; thePort->pnLoc.v = v; }
}

void LineTo(short h, short v) {
    if (!thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    int x0 = thePort->pnLoc.h, y0 = thePort->pnLoc.v;
    int x1 = h, y1 = v;
    thePort->pnLoc = {v, h};
    if (!surf) return;

    uint32_t fg = current_fg_rgba(thePort);
    const ImageRGBA* ppat = (thePort->pnMode == patCopy) ? QD_GetPixPatImage(extra_for(thePort).pn_ppat) : nullptr;
    int pw = std::max<int>(1, thePort->pnSize.h);
    int ph = std::max<int>(1, thePort->pnSize.v);

    int dx = std::abs(x1 - x0), sx = (x0 < x1) ? 1 : -1;
    int dy = -std::abs(y1 - y0), sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;
    while (true) {
        for (int py = 0; py < ph; py++) {
            for (int px = 0; px < pw; px++) {
                int gx = x0 + px, gy = y0 + py;
                if (!surf->image.in_bounds(gx, gy)) continue;
                if (thePort->pnMode == srcXor || thePort->pnMode == patXor) {
                    uint32_t cur = surf->image.get(gx, gy);
                    surf->image.set(gx, gy, ((~cur) & 0xFFFFFF00u) | 0x000000FFu);
                } else if (ppat) {
                    surf->image.set(gx, gy, ppat->get(gx % ppat->width, gy % ppat->height));
                } else {
                    surf->image.set(gx, gy, fg);
                }
            }
        }
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
    mark_dirty_if_window(surf);
}

void DrawString(ConstStr255Param s) {
    if (!thePort || !s) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (!surf) return;
    std::string text = PStrToStd(s);
    if (thePort->txMode == srcCopy && !text.empty()) {
        int tw = FontMgr_MeasureString(thePort->txFont, thePort->txSize, thePort->txFace, text);
        int fsz = (thePort->txSize > 0) ? thePort->txSize : 12;
        int asc = std::max(9, fsz);
        int desc = std::max(3, fsz / 4);
        Rect bg_r = {
            static_cast<short>(thePort->pnLoc.v - asc),
            thePort->pnLoc.h,
            static_cast<short>(thePort->pnLoc.v + desc),
            static_cast<short>(thePort->pnLoc.h + tw)
        };
        EraseRect(&bg_r);
    }
    int adv = 0;
    FontMgr_DrawString(surf->image, thePort->pnLoc.h, thePort->pnLoc.v,
                       thePort->txFont, thePort->txSize, thePort->txFace,
                       current_fg_rgba(thePort), text, &adv);
    thePort->pnLoc.h += static_cast<short>(adv);
    mark_dirty_if_window(surf);
}

short StringWidth(ConstStr255Param s) {
    if (!s) return 0;
    short fid = thePort ? thePort->txFont : 0;
    short fsz = thePort ? thePort->txSize : 12;
    Style fface = thePort ? thePort->txFace : 0;
    return static_cast<short>(FontMgr_MeasureString(fid, fsz, fface, PStrToStd(s)));
}

void PenSize(short w, short h) { if (thePort) { thePort->pnSize.h = w; thePort->pnSize.v = h; } }
void PenMode(short mode) { if (thePort) thePort->pnMode = mode; }

void PenPixPat(PixPatHandle pp) {
    if (!thePort) return;
    extra_for(thePort).pn_ppat = pp;
    thePort->pnMode = patCopy;
}

void BackPixPat(PixPatHandle pp) {
    if (!thePort) return;
    extra_for(thePort).bk_ppat = pp;
}

PixPatHandle GetPixPat(short patID) {
    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x70706174u /* 'ppat' */, patID, raw)) return nullptr;
    auto entry = std::make_shared<PixPatEntry>();
    if (!DecodePixPat(raw.data(), raw.size(), entry->image)) return nullptr;

    PixPatHandle h = reinterpret_cast<PixPatHandle>(NewHandleClear(sizeof(PixPat)));
    g_ppat_map[h] = entry;
    return h;
}

void DisposPixPat(PixPatHandle pp) {
    if (!pp) return;
    g_ppat_map.erase(pp);
    for (auto& [port, ex] : g_port_extra) {
        if (ex.bk_ppat == pp) ex.bk_ppat = nullptr;
        if (ex.pn_ppat == pp) ex.pn_ppat = nullptr;
    }
    DisposeHandle(reinterpret_cast<Handle>(pp));
}

PicHandle GetPicture(short picID) {
    Handle h = GetResource(0x50494354u /* 'PICT' */, picID);
    if (!h) return nullptr;
    PicHandle ph = reinterpret_cast<PicHandle>(h);

    auto it = g_pict_cache.find(ph);
    if (it != g_pict_cache.end()) {
        return ph;
    }

    size_t sz = Mem_GetHandleSize(h);
    auto entry = std::make_shared<DecodedPictCache>();
    if (!DecodePICT(reinterpret_cast<const uint8_t*>(*h), sz, entry->image, &entry->frame)) {
        return ph;
    }

    /* Ensure (**ph).picFrame holds host-endian Rect so src/ reading (**pic).picFrame gets exact dims! */
    Picture hdr{};
    hdr.picSize = 0;
    hdr.picFrame = {0, 0, static_cast<short>(entry->image.height), static_cast<short>(entry->image.width)};
    Mem_ReplaceHandleData(h, &hdr, sizeof(Picture));
    g_pict_cache[ph] = entry;
    return ph;
}

void DrawPicture(PicHandle myPicture, const Rect* dstRect) {
    if (!myPicture || !dstRect || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (!surf) return;

    auto it = g_pict_cache.find(myPicture);
    if (it == g_pict_cache.end()) return;
    const ImageRGBA& img = it->second->image;
    Rect src_r = {0, 0, static_cast<short>(img.height), static_cast<short>(img.width)};
    QD_BlitRGBA(surf->image, img, src_r, *dstRect, srcCopy, 0x000000FFu, 0xFFFFFFFFu);
    mark_dirty_if_window(surf);
}

CIconHandle GetCIcon(short iconID) {
    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x6369636Eu /* 'cicn' */, iconID, raw)) return nullptr;

    auto entry = std::make_shared<CIconEntry>();
    if (!DecodeCIcon(raw.data(), raw.size(), entry->decoded)) return nullptr;

    CIconHandle h = reinterpret_cast<CIconHandle>(NewHandleClear(sizeof(CIcon)));
    if (!h) return nullptr;
    Rect b = {0, 0, static_cast<short>(entry->decoded.color.height), static_cast<short>(entry->decoded.color.width)};
    (*h)->iconPMap.bounds = b;
    (*h)->iconPMap.pixelSize = 32;
    (*h)->iconBMap.bounds = b;
    (*h)->iconMask.bounds = b;

    g_cicon_by_handle[h] = entry;
    g_cicon_by_ptr[*h] = entry;
    g_cicon_bw_by_ptr[&(*h)->iconBMap] = entry;
    return h;
}

void PlotCIcon(const Rect* theRect, CIconHandle theIcon) {
    if (!theRect || !theIcon || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (!surf) return;
    auto it = g_cicon_by_handle.find(theIcon);
    if (it == g_cicon_by_handle.end()) return;

    const ImageRGBA& img = it->second->decoded.color;
    Rect src_r = {0, 0, static_cast<short>(img.height), static_cast<short>(img.width)};
    QD_BlitRGBA(surf->image, img, src_r, *theRect, srcCopy, 0x000000FFu, 0xFFFFFFFFu);
    mark_dirty_if_window(surf);
}

void DisposeCIcon(CIconHandle theIcon) {
    if (!theIcon) return;
    if (*theIcon) {
        g_cicon_by_ptr.erase(*theIcon);
        g_cicon_bw_by_ptr.erase(&(*theIcon)->iconBMap);
    }
    g_cicon_by_handle.erase(theIcon);
    DisposeHandle(reinterpret_cast<Handle>(theIcon));
}

void DisposCIcon(CIconHandle theIcon) { DisposeCIcon(theIcon); }

void EraseRect(const Rect* r) {
    if (!r || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (!surf) return;
    const ImageRGBA* ppat = QD_GetPixPatImage(extra_for(thePort).bk_ppat);
    if (ppat) {
        QD_TilePixPat(surf->image, *ppat, *r);
    } else {
        surf->image.fill_rect(r->left, r->top, r->right - r->left, r->bottom - r->top, current_bg_rgba(thePort));
    }
    mark_dirty_if_window(surf);
}

void PaintRect(const Rect* r) {
    if (!r || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (!surf) return;
    if (thePort->pnMode == patCopy) {
        if (const ImageRGBA* ppat = QD_GetPixPatImage(extra_for(thePort).pn_ppat)) {
            QD_TilePixPat(surf->image, *ppat, *r);
            mark_dirty_if_window(surf);
            return;
        }
    }
    surf->image.fill_rect(r->left, r->top, r->right - r->left, r->bottom - r->top, current_fg_rgba(thePort));
    mark_dirty_if_window(surf);
}

void FrameRect(const Rect* r) {
    if (!r || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (!surf) return;
    int x0 = r->left, y0 = r->top, x1 = r->right, y1 = r->bottom;
    if (x0 >= x1 || y0 >= y1) return;
    uint32_t fg = current_fg_rgba(thePort);
    bool is_xor = (thePort->pnMode == srcXor || thePort->pnMode == patXor);
    const ImageRGBA* ppat = (thePort->pnMode == patCopy) ? QD_GetPixPatImage(extra_for(thePort).pn_ppat) : nullptr;
    int pw = std::max<int>(1, thePort->pnSize.h);
    int ph = std::max<int>(1, thePort->pnSize.v);
    auto plot = [&](int x, int y) {
        if (x < 0 || x >= surf->image.width || y < 0 || y >= surf->image.height) return;
        if (is_xor) {
            uint32_t cur = surf->image.get(x, y);
            surf->image.set(x, y, ((~cur) & 0xFFFFFF00u) | 0x000000FFu);
        } else if (ppat && ppat->width > 0 && ppat->height > 0) {
            surf->image.set(x, y, ppat->get(x % ppat->width, y % ppat->height));
        } else {
            surf->image.set(x, y, fg);
        }
    };
    int top_end = std::min(y1, y0 + ph);
    int bot_start = std::max(top_end, y1 - ph);
    int left_end = std::min(x1, x0 + pw);
    int right_start = std::max(left_end, x1 - pw);
    for (int y = y0; y < top_end; y++)
        for (int x = x0; x < x1; x++) plot(x, y);
    for (int y = bot_start; y < y1; y++)
        for (int x = x0; x < x1; x++) plot(x, y);
    for (int y = top_end; y < bot_start; y++) {
        for (int x = x0; x < left_end; x++) plot(x, y);
        for (int x = right_start; x < x1; x++) plot(x, y);
    }
    mark_dirty_if_window(surf);
}

void FrameOval(const Rect* r) {
    if (!r || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (!surf) return;
    int w = r->right - r->left;
    int h = r->bottom - r->top;
    if (w <= 0 || h <= 0) return;

    double rx = w * 0.5;
    double ry = h * 0.5;
    double cx = r->left + rx;
    double cy = r->top + ry;
    int pw = std::max<int>(1, thePort->pnSize.h);
    int ph = std::max<int>(1, thePort->pnSize.v);
    double irx = rx - pw;
    double iry = ry - ph;
    bool has_inner = (irx > 0.0 && iry > 0.0);

    uint32_t fg = current_fg_rgba(thePort);
    bool is_xor = (thePort->pnMode == srcXor || thePort->pnMode == patXor);

    int y0 = std::max<int>(0, r->top);
    int y1 = std::min<int>(surf->image.height, r->bottom);
    int x0 = std::max<int>(0, r->left);
    int x1 = std::min<int>(surf->image.width, r->right);
    double inv_rx2 = 1.0 / (rx * rx);
    double inv_ry2 = 1.0 / (ry * ry);
    double inv_irx2 = has_inner ? (1.0 / (irx * irx)) : 0.0;
    double inv_iry2 = has_inner ? (1.0 / (iry * iry)) : 0.0;

    for (int y = y0; y < y1; y++) {
        double dy = (y + 0.5) - cy;
        double dy2 = dy * dy;
        double oy = dy2 * inv_ry2;
        double iy = has_inner ? (dy2 * inv_iry2) : 2.0;
        for (int x = x0; x < x1; x++) {
            double dx = (x + 0.5) - cx;
            double dx2 = dx * dx;
            if (dx2 * inv_rx2 + oy <= 1.0) {
                if (!has_inner || (dx2 * inv_irx2 + iy >= 1.0)) {
                    if (is_xor) {
                        uint32_t cur = surf->image.get(x, y);
                        surf->image.set(x, y, ((~cur) & 0xFFFFFF00u) | 0x000000FFu);
                    } else {
                        surf->image.set(x, y, fg);
                    }
                }
            }
        }
    }
    mark_dirty_if_window(surf);
}

void ScrollRect(const Rect* r, short dh, short dv, RgnHandle updateRgn) {
    if (!r || !thePort) return;
    auto* surf = QD_FindPortSurface(thePort);
    if (!surf) return;
    Rect cr = {
        static_cast<short>(std::max<int>(0, r->top)),
        static_cast<short>(std::max<int>(0, r->left)),
        static_cast<short>(std::min<int>(surf->image.height, r->bottom)),
        static_cast<short>(std::min<int>(surf->image.width, r->right))
    };
    int w = cr.right - cr.left;
    int h = cr.bottom - cr.top;
    if (w <= 0 || h <= 0) {
        if (updateRgn) (*updateRgn)->rgnBBox = {0, 0, 0, 0};
        return;
    }

    ImageRGBA copy(w, h, current_bg_rgba(thePort));
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            copy.set(x, y, surf->image.get(cr.left + x, cr.top + y));
        }
    }
    EraseRect(&cr);
    for (int y = 0; y < h; y++) {
        int dy = y + dv;
        if (dy < 0 || dy >= h) continue;
        for (int x = 0; x < w; x++) {
            int dx = x + dh;
            if (dx < 0 || dx >= w) continue;
            surf->image.set(cr.left + dx, cr.top + dy, copy.get(x, y));
        }
    }
    if (updateRgn) {
        (*updateRgn)->rgnBBox = cr;
    }
    mark_dirty_if_window(surf);
}

static bool encode_image_to_1bit_bitmap(const ImageRGBA& src, const Rect& src_r,
                                        BitMap* dst, const Rect& dst_r) {
    if (!dst || !dst->baseAddr || (dst->rowBytes & 0x8000) != 0 || dst->rowBytes <= 0) return false;
    int bw = dst->bounds.right - dst->bounds.left;
    int bh = dst->bounds.bottom - dst->bounds.top;
    if (bw <= 0 || bh <= 0 || bw > 2048 || bh > 2048) return false;
    int sw = src_r.right - src_r.left;
    int sh = src_r.bottom - src_r.top;
    int dw = dst_r.right - dst_r.left;
    int dh = dst_r.bottom - dst_r.top;
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return true;

    auto* bytes = reinterpret_cast<uint8_t*>(dst->baseAddr);
    for (int y = 0; y < dh; y++) {
        int dy = (dst_r.top + y) - dst->bounds.top;
        if (dy < 0 || dy >= bh) continue;
        int sy = src_r.top + (y * sh) / dh;
        if (sy < 0 || sy >= src.height) continue;
        uint8_t* row = bytes + static_cast<size_t>(dy) * dst->rowBytes;
        for (int x = 0; x < dw; x++) {
            int dx = (dst_r.left + x) - dst->bounds.left;
            if (dx < 0 || dx >= bw || (dx >> 3) >= dst->rowBytes) continue;
            int sx = src_r.left + (x * sw) / dw;
            if (sx < 0 || sx >= src.width) continue;
            uint32_t sc = src.get(sx, sy);
            bool is_on = (RGBA_A(sc) != 0 && RGBA_R(sc) < 128 && RGBA_G(sc) < 128 && RGBA_B(sc) < 128);
            uint8_t bit = static_cast<uint8_t>(0x80u >> (dx & 7));
            if (is_on) row[dx >> 3] |= bit;
            else row[dx >> 3] &= static_cast<uint8_t>(~bit);
        }
    }
    return true;
}

static bool decode_1bit_bitmap_to_image(const void* bits_ptr, ImageRGBA& out) {
    const auto* bm = static_cast<const BitMap*>(bits_ptr);
    if (!bm || !bm->baseAddr || (bm->rowBytes & 0x8000) != 0 || bm->rowBytes <= 0) return false;
    int w = bm->bounds.right - bm->bounds.left;
    int h = bm->bounds.bottom - bm->bounds.top;
    if (w <= 0 || h <= 0 || w > 2048 || h > 2048) return false;
    out.resize(w, h, 0xFFFFFFFFu);
    const auto* bytes = reinterpret_cast<const uint8_t*>(bm->baseAddr);
    for (int y = 0; y < h; y++) {
        const uint8_t* row = bytes + static_cast<size_t>(y) * bm->rowBytes;
        for (int x = 0; x < w; x++) {
            bool on = ((row[x >> 3] >> (7 - (x & 7))) & 1) != 0;
            out.set(x, y, on ? 0x000000FFu : 0xFFFFFFFFu);
        }
    }
    return true;
}

void CopyBits(const void* srcBits, const void* dstBits, const Rect* srcRect, const Rect* dstRect,
              short mode, RgnHandle) {
    if (!srcBits || !dstBits || !srcRect || !dstRect) return;

    Rect sr = *srcRect;
    Rect dr = *dstRect;
    uint32_t fg = thePort ? current_fg_rgba(thePort) : 0x000000FFu;
    uint32_t bg = thePort ? current_bg_rgba(thePort) : 0xFFFFFFFFu;

    /* Resolve source image (CIcon, PortSurface, composited &screenBits, or raw 1-bit BitMap) */
    const ImageRGBA* src_img = nullptr;
    ImageRGBA owned_src;
    bool src_is_screen = (srcBits == &screenBits);
    bool dst_is_screen = (dstBits == &screenBits);

    if (src_is_screen) {
        owned_src = WM_GetCompositedScreen();
        src_img = &owned_src;
    } else if (auto cit = g_cicon_by_ptr.find(srcBits); cit != g_cicon_by_ptr.end()) {
        src_img = &cit->second->decoded.color;
    } else if (auto bit = g_cicon_bw_by_ptr.find(srcBits); bit != g_cicon_bw_by_ptr.end()) {
        src_img = &bit->second->decoded.bw;
    } else if (PortSurface* ps = QD_FindPortSurface(srcBits)) {
        if (!dst_is_screen && QD_FindPortSurface(dstBits) == ps) {
            owned_src = ps->image;
            src_img = &owned_src;
        } else {
            src_img = &ps->image;
        }
    } else if (decode_1bit_bitmap_to_image(srcBits, owned_src)) {
        const auto* bm = static_cast<const BitMap*>(srcBits);
        OffsetRect(&sr, static_cast<short>(-bm->bounds.left), static_cast<short>(-bm->bounds.top));
        src_img = &owned_src;
    }
    if (!src_img) return;

    if (dst_is_screen) {
        WM_BlitFromGlobalImage(*src_img, sr, dr, mode, fg, bg);
        return;
    }

    PortSurface* dst = QD_FindPortSurface(dstBits);
    if (!dst) {
        /* Raw 1-bit Classic Mac BitMap destination (e.g. gmaps / bm288 spell AoE mask) */
        encode_image_to_1bit_bitmap(*src_img, sr, static_cast<BitMap*>(const_cast<void*>(dstBits)), dr);
        return;
    }

    QD_BlitRGBA(dst->image, *src_img, sr, dr, mode, fg, bg);
    mark_dirty_if_window(dst);
}

void CopyMask(const void* srcBits, const void* maskBits, const void* dstBits,
              const Rect* srcRect, const Rect* maskRect, const Rect* dstRect) {
    if (!srcBits || !maskBits || !dstBits || !srcRect || !maskRect || !dstRect) return;
    PortSurface* dst = QD_FindPortSurface(dstBits);
    if (!dst) return;

    /* Case 1: Combat sprites (`drawbody.c:89`) pass CIcon's iconPMap + iconMask.
     * DecodeCIcon already baked iconMask into decoded.color's alpha channel! */
    if (auto cit = g_cicon_by_ptr.find(srcBits); cit != g_cicon_by_ptr.end()) {
        uint32_t fg = thePort ? current_fg_rgba(thePort) : 0x000000FFu;
        uint32_t bg = thePort ? current_bg_rgba(thePort) : 0xFFFFFFFFu;
        QD_BlitRGBA(dst->image, cit->second->decoded.color, *srcRect, *dstRect, srcCopy, fg, bg);
        mark_dirty_if_window(dst);
        return;
    }

    PortSurface* src = QD_FindPortSurface(srcBits);
    if (!src) return;

    /* Per Realmz / IM: QuickDraw quirk, use maskRect's origin with srcRect/dstRect's dimensions. */
    int w = std::min(srcRect->right - srcRect->left, dstRect->right - dstRect->left);
    int h = std::min(srcRect->bottom - srcRect->top, dstRect->bottom - dstRect->top);
    if (w <= 0 || h <= 0) return;

    /* Case 2: Mask is a registered PortSurface / GWorld (e.g. PICT 350..356 darkness lantern mask) */
    if (PortSurface* mask = QD_FindPortSurface(maskBits)) {
        for (int y = 0; y < h; y++) {
            int my = maskRect->top + y;
            int sy = srcRect->top + y;
            int dy = dstRect->top + y;
            if (my < 0 || my >= mask->image.height || sy < 0 || sy >= src->image.height ||
                dy < 0 || dy >= dst->image.height) continue;
            for (int x = 0; x < w; x++) {
                int mx = maskRect->left + x;
                int sx = srcRect->left + x;
                int dx = dstRect->left + x;
                if (mx < 0 || mx >= mask->image.width || sx < 0 || sx >= src->image.width ||
                    dx < 0 || dx >= dst->image.width) continue;
                uint32_t mc = mask->image.get(mx, my);
                if (RGBA_A(mc) != 0 && RGBA_R(mc) < 128 && RGBA_G(mc) < 128 && RGBA_B(mc) < 128) {
                    dst->image.set(dx, dy, src->image.get(sx, sy));
                }
            }
        }
        mark_dirty_if_window(dst);
        return;
    }

    /* Case 3: Mask is a raw 1-bit Classic Mac BitMap */
    const auto* mbm = static_cast<const BitMap*>(maskBits);
    if (mbm->baseAddr && (mbm->rowBytes & 0x8000) == 0 && mbm->rowBytes > 0) {
        int mw = mbm->bounds.right - mbm->bounds.left;
        int mh = mbm->bounds.bottom - mbm->bounds.top;
        const auto* bytes = reinterpret_cast<const uint8_t*>(mbm->baseAddr);
        for (int y = 0; y < h; y++) {
            int my = (maskRect->top + y) - mbm->bounds.top;
            int sy = srcRect->top + y;
            int dy = dstRect->top + y;
            if (my < 0 || my >= mh || sy < 0 || sy >= src->image.height ||
                dy < 0 || dy >= dst->image.height) continue;
            const uint8_t* mrow = bytes + static_cast<size_t>(my) * mbm->rowBytes;
            for (int x = 0; x < w; x++) {
                int mx = (maskRect->left + x) - mbm->bounds.left;
                int sx = srcRect->left + x;
                int dx = dstRect->left + x;
                if (mx < 0 || mx >= mw || sx < 0 || sx >= src->image.width ||
                    dx < 0 || dx >= dst->image.width) continue;
                if ((mrow[mx >> 3] >> (7 - (mx & 7))) & 1) {
                    dst->image.set(dx, dy, src->image.get(sx, sy));
                }
            }
        }
        mark_dirty_if_window(dst);
    }
}

OSErr NewGWorld(GWorldPtr* offscreenGWorld, short, const Rect* boundsRect, CTabHandle, GDHandle, GWorldFlags) {
    if (!offscreenGWorld || !boundsRect) return paramErr;
    auto* gw = new CGrafPort();
    std::memset(gw, 0, sizeof(CGrafPort));
    PortSurface* surf = QD_RegisterPort(reinterpret_cast<GrafPtr>(gw), *boundsRect, false, nullptr);

    PixMapHandle pmh = NewPixMap();
    (*pmh)->bounds = *boundsRect;
    (*pmh)->pixelSize = 32;
    gw->portPixMap = pmh;
    gw->portRect = *boundsRect;

    /* Map *pmh directly to the exact same PortSurface as gw! */
    g_pixmap_surfaces[*pmh] = g_port_surfaces[reinterpret_cast<GrafPtr>(gw)];
    (void)surf;
    *offscreenGWorld = gw;
    return noErr;
}

void GetGWorld(CGrafPtr* port, GDHandle* gdh) {
    if (port) *port = reinterpret_cast<CGrafPtr>(thePort);
    if (gdh) *gdh = GetMainDevice();
}

void SetGWorld(CGrafPtr port, GDHandle) {
    if (port) SetPort(port);
}

void DisposeGWorld(GWorldPtr gw) {
    if (!gw) return;
    if (gw->portPixMap) {
        if (*gw->portPixMap) {
            if ((*gw->portPixMap)->pmTable) {
                DisposeHandle(reinterpret_cast<Handle>((*gw->portPixMap)->pmTable));
                (*gw->portPixMap)->pmTable = nullptr;
            }
            g_pixmap_surfaces.erase(*gw->portPixMap);
        }
        DisposeHandle(reinterpret_cast<Handle>(gw->portPixMap));
    }
    QD_UnregisterPort(reinterpret_cast<GrafPtr>(gw));
    delete gw;
}

Boolean LockPixels(PixMapHandle) { return TRUE; }
void UnlockPixels(PixMapHandle) {}

PixMapHandle NewPixMap(void) {
    PixMapHandle h = reinterpret_cast<PixMapHandle>(NewHandleClear(sizeof(PixMap)));
    if (!h) return nullptr;
    (*h)->pixelSize = 8;
    (*h)->pmTable = reinterpret_cast<CTabHandle>(NewHandleClear(sizeof(ColorTable)));
    auto surf = std::make_shared<PortSurface>();
    surf->image.resize(1, 1, 0xFFFFFFFFu);
    g_pixmap_surfaces[*h] = surf;
    return h;
}

RgnHandle NewRgn(void) {
    RgnHandle h = reinterpret_cast<RgnHandle>(NewHandleClear(sizeof(Region)));
    if (h) (*h)->rgnSize = sizeof(Region);
    return h;
}
void DisposeRgn(RgnHandle rgn) { DisposeHandle(reinterpret_cast<Handle>(rgn)); }
void RectRgn(RgnHandle rgn, const Rect* r) { if (rgn && r) (*rgn)->rgnBBox = *r; }
void CopyRgn(RgnHandle a, RgnHandle b) { if (a && b) (*b)->rgnBBox = (*a)->rgnBBox; }
void UnionRgn(RgnHandle a, RgnHandle b, RgnHandle dst) {
    if (!a || !b || !dst) return;
    (*dst)->rgnBBox = {
        std::min((*a)->rgnBBox.top, (*b)->rgnBBox.top),
        std::min((*a)->rgnBBox.left, (*b)->rgnBBox.left),
        std::max((*a)->rgnBBox.bottom, (*b)->rgnBBox.bottom),
        std::max((*a)->rgnBBox.right, (*b)->rgnBBox.right)
    };
}
void SectRgn(RgnHandle a, RgnHandle b, RgnHandle dst) {
    if (a && b && dst) SectRect(&(*a)->rgnBBox, &(*b)->rgnBBox, &(*dst)->rgnBBox);
}

SInt32 DragGrayRgn(RgnHandle, Point startPt, const Rect*, const Rect*, short, void*) {
    while (Button()) {
        Event_PumpSDL(8);
        WM_Present();
    }
    Point endPt = Event_GetGlobalMouse();
    return DeltaPoint(endPt, startPt);
}

void InitCursor(void) {
    g_cursor_hide_depth = 0;
    SDL_ShowCursor();
    SDL_SetCursor(SDL_GetDefaultCursor());
}

void HideCursor(void) {
    if (g_cursor_hide_depth == 0) SDL_HideCursor();
    g_cursor_hide_depth++;
}

void ShowCursor(void) {
    if (g_cursor_hide_depth > 0) {
        g_cursor_hide_depth--;
        if (g_cursor_hide_depth == 0) SDL_ShowCursor();
    }
}

void ObscureCursor(void) {}

CCrsrHandle GetCCursor(short crsrID) {
    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x63727372u /* 'crsr' */, crsrID, raw)) return nullptr;
    auto entry = std::make_shared<CursorEntry>();
    if (!DecodeCursor(raw.data(), raw.size(), entry->decoded)) return nullptr;

    rebuild_cursor_for_scale(*entry, g_cursor_scale);

    CCrsrHandle h = reinterpret_cast<CCrsrHandle>(NewHandleClear(sizeof(CCrsr)));
    g_cursor_map[h] = entry;
    return h;
}

void SetCCursor(CCrsrHandle cCrsr) {
    if (!cCrsr) return;
    auto it = g_cursor_map.find(cCrsr);
    if (it == g_cursor_map.end()) return;
    bool scale_stale = (it->second->built_scale != g_cursor_scale);
    if (cCrsr == g_active_cursor && !scale_stale) return;
    if (g_active_cursor && g_active_cursor != cCrsr) {
        auto oit = g_cursor_map.find(g_active_cursor);
        if (oit != g_cursor_map.end() && oit->second->orphaned) {
            g_cursor_map.erase(oit);
            DisposeHandle(reinterpret_cast<Handle>(g_active_cursor));
        }
    }
    rebuild_cursor_for_scale(*it->second, g_cursor_scale);
    g_active_cursor = cCrsr;
    if (it->second->cursor) {
        SDL_SetCursor(it->second->cursor);
    }
}

void DisposeCCursor(CCrsrHandle cCrsr) {
    if (!cCrsr) return;
    auto it = g_cursor_map.find(cCrsr);
    if (it != g_cursor_map.end()) {
        if (g_active_cursor == cCrsr) {
            it->second->orphaned = true;
            return;
        }
        g_cursor_map.erase(it);
    }
    DisposeHandle(reinterpret_cast<Handle>(cCrsr));
}
void DisposCCursor(CCrsrHandle cCrsr) { DisposeCCursor(cCrsr); }

GDHandle GetMainDevice(void) { QD_Init(); return &g_main_device_ptr; }
GDHandle GetDeviceList(void) { return GetMainDevice(); }
GDHandle GetNextDevice(GDHandle) { return nullptr; }
GDHandle GetGDevice(void) { return GetMainDevice(); }
void SetGDevice(GDHandle) {}
Boolean TestDeviceAttribute(GDHandle, short) { return TRUE; }
OSErr SetDepth(GDHandle, short, short, short) { return noErr; }
void SetEntries(short, short, ColorSpec*) {}
short gama_setup(void) { return 0; }
void gama_set(GDHandle, short) {}
short ansi_gama_setup(void) { return 0; }

} // extern "C"
