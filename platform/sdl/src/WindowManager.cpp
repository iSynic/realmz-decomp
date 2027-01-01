#include "ToolboxState.hpp"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <unordered_map>

namespace {

struct WindowObj;

struct ControlObj {
    ControlHandle handle = nullptr;
    WindowObj* owner = nullptr;
    int16_t proc_id = 0;
    std::string title;
    int16_t pressed_part = 0;
};

struct DialogItemObj {
    Handle item_handle = nullptr; /* ControlHandle for ctrl items, or opaque Handle for text/icon/pict/user */
    DecodedDitlItem::Type type = DecodedDitlItem::USER_ITEM;
    Rect rect = {0, 0, 0, 0};
    bool enabled = true;
    int16_t res_id = 0;
    std::string text;
    size_t sel_start = 0;
    size_t sel_end = 0;
    std::shared_ptr<ControlObj> control;
};

struct TeStyleRun {
    size_t start_char = 0;
    int16_t line_height = 15;
    int16_t ascent = 12;
    int16_t font_id = 1;
    Style face = 0;
    int16_t size = 12;
    uint32_t color = 0x000000FFu;
};

struct TextEditObj {
    TEHandle handle = nullptr;
    GrafPtr port = nullptr;
    Rect dest_rect = {0, 0, 0, 0};
    Rect view_rect = {0, 0, 0, 0};
    short just = teJustLeft;
    int scroll_y = 0;
    std::string text;
    bool has_styles = false;
    std::vector<TeStyleRun> styles;
    ImageRGBA prerendered;
    bool prerender_dirty = true;
};

struct WindowObj {
    DialogRecord rec{}; /* Starts with WindowRecord -> GrafPort at offset 0! */
    PortSurface* surface = nullptr;
    std::string title;
    int16_t proc_id = 0;
    bool visible = false;
    bool is_dialog = false;
    RGBColor bg_color = {0xFFFF, 0xFFFF, 0xFFFF};
    std::vector<std::shared_ptr<DialogItemObj>> items;
    std::vector<std::shared_ptr<ControlObj>> controls;
    int focused_edit_idx = -1;
};

SDL_Window* g_sdl_win = nullptr;
SDL_Renderer* g_sdl_ren = nullptr;
SDL_Texture* g_sdl_tex = nullptr;
SDL_Texture* g_pixelart_tex = nullptr;
SDL_Texture* g_menu_tex = nullptr;
int g_menu_tex_w = 0;
int g_menu_tex_h = 0;
ImageRGBA g_menu_img;
int g_logical_w = 800;
int g_logical_h = 600;
ImageRGBA g_screen(800, 600, 0x000000FFu);
std::vector<uint32_t> g_gamma_buf;
uint8_t g_gamma_lut[256];
int g_gamma_lut_built = -1;
bool g_dirty = true;
bool g_presenting = false;
uint64_t g_last_present_ms = 0;
bool g_caret_on = true;
uint64_t g_caret_toggle_ms = 0;
bool g_fullscreen = false;

/* Port preferences (persisted to port_settings.cfg) */
PortFilterMode g_filter_mode = PortFilterMode::PIXEL_ART;
bool g_aspect_locked = true;
int g_gamma_idx = 0; /* 0=Off, 1=2.0, 2=2.2, 3=2.59 */
int g_win_w = 0;
int g_win_h = 0;
int g_win_x = SDL_WINDOWPOS_CENTERED;
int g_win_y = SDL_WINDOWPOS_CENTERED;
bool g_prefs_loaded = false;

constexpr float kGammaValues[4] = {0.0f, 2.0f, 2.2f, 2.59f};
constexpr float kScalePresets[5] = {1.0f, 1.5f, 2.0f, 2.5f, 3.0f};

std::string get_port_prefs_path() {
    char* pref = SDL_GetPrefPath("Fantasoft", "Realmz");
    if (!pref) return {};
    std::string p = std::string(pref) + "port_settings.cfg";
    SDL_free(pref);
    return p;
}

void load_port_prefs_once() {
    if (g_prefs_loaded) return;
    g_prefs_loaded = true;
    std::string path = get_port_prefs_path();
    if (path.empty()) return;
    std::ifstream in(path);
    if (!in) return;
    std::string line;
    while (std::getline(in, line)) {
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = line.substr(0, eq);
        std::string v = line.substr(eq + 1);
        if (k == "window_w") g_win_w = std::atoi(v.c_str());
        else if (k == "window_h") g_win_h = std::atoi(v.c_str());
        else if (k == "window_x") g_win_x = std::atoi(v.c_str());
        else if (k == "window_y") g_win_y = std::atoi(v.c_str());
        else if (k == "aspect_locked") g_aspect_locked = (v != "0");
        else if (k == "gamma") g_gamma_idx = std::clamp(std::atoi(v.c_str()), 0, 3);
        else if (k == "filter") {
            if (v == "linear") g_filter_mode = PortFilterMode::LINEAR;
            else if (v == "nearest") g_filter_mode = PortFilterMode::NEAREST;
            else g_filter_mode = PortFilterMode::PIXEL_ART;
        }
    }
}

bool rect_visible_on_any_display(int x, int y, int w, int h) {
    if (SDL_WINDOWPOS_ISCENTERED(x) || SDL_WINDOWPOS_ISUNDEFINED(x) ||
        SDL_WINDOWPOS_ISCENTERED(y) || SDL_WINDOWPOS_ISUNDEFINED(y)) return false;
    SDL_Rect wr = {x, y, w, h};
    SDL_DisplayID disp = SDL_GetDisplayForRect(&wr);
    SDL_Rect bounds{};
    if (!disp || !SDL_GetDisplayUsableBounds(disp, &bounds)) return false;
    SDL_Rect inter{};
    return SDL_GetRectIntersection(&wr, &bounds, &inter) && inter.w >= 80 && inter.h >= 80;
}

void pick_default_window_size(int& out_w, int& out_h) {
    /* Pick the largest comfortable preset that fits <=88% of primary display usable area */
    out_w = g_logical_w;
    out_h = g_logical_h;
    SDL_DisplayID primary = SDL_GetPrimaryDisplay();
    SDL_Rect usable{};
    if (primary && SDL_GetDisplayUsableBounds(primary, &usable) && usable.w > 0 && usable.h > 0) {
        int max_w = (usable.w * 88) / 100;
        int max_h = (usable.h * 88) / 100;
        for (int i = 4; i >= 0; i--) {
            int cw = static_cast<int>(std::lround(g_logical_w * kScalePresets[i]));
            int ch = static_cast<int>(std::lround(g_logical_h * kScalePresets[i]));
            if (cw <= max_w && ch <= max_h) {
                out_w = cw;
                out_h = ch;
                break;
            }
        }
    }
}

void apply_aspect_ratio_lock() {
    if (!g_sdl_win) return;
    if (g_aspect_locked && !g_fullscreen) {
        float aspect = static_cast<float>(g_logical_w) / static_cast<float>(g_logical_h);
        SDL_SetWindowAspectRatio(g_sdl_win, aspect, aspect);
    } else {
        SDL_SetWindowAspectRatio(g_sdl_win, 0.0f, 0.0f);
    }
}

void ensure_gamma_lut() {
    if (g_gamma_lut_built == g_gamma_idx) return;
    g_gamma_lut_built = g_gamma_idx;
    float gd = kGammaValues[std::clamp(g_gamma_idx, 0, 3)];
    if (gd <= 0.0f) return;
    float exp_v = 1.8f / gd;
    g_gamma_lut[0] = 0;
    for (int i = 1; i < 255; i++) {
        g_gamma_lut[i] = static_cast<uint8_t>(std::lround(255.0 * std::pow(i / 255.0, exp_v)));
    }
    g_gamma_lut[255] = 255;
}

/* Ordered bottom-to-top (back = frontmost window) */
std::vector<std::shared_ptr<WindowObj>> g_windows;
std::unordered_map<WindowPtr, std::shared_ptr<WindowObj>> g_win_map;
std::unordered_map<ControlHandle, std::shared_ptr<ControlObj>> g_ctl_map;
std::unordered_map<Handle, std::shared_ptr<DialogItemObj>> g_ditem_map;
std::unordered_map<TEHandle, std::shared_ptr<TextEditObj>> g_te_map;

std::shared_ptr<WindowObj> find_win(WindowPtr w) {
    auto it = g_win_map.find(w);
    return (it != g_win_map.end()) ? it->second : nullptr;
}

void recreate_texture() {
    if (!g_sdl_ren) return;
    if (g_sdl_tex) {
        SDL_DestroyTexture(g_sdl_tex);
        g_sdl_tex = nullptr;
    }
    if (g_pixelart_tex) {
        SDL_DestroyTexture(g_pixelart_tex);
        g_pixelart_tex = nullptr;
    }
    g_sdl_tex = SDL_CreateTexture(g_sdl_ren, SDL_PIXELFORMAT_RGBA8888,
                                  SDL_TEXTUREACCESS_STREAMING, g_logical_w, g_logical_h);
    if (g_sdl_tex) {
        SDL_SetTextureScaleMode(g_sdl_tex,
            (g_filter_mode == PortFilterMode::LINEAR) ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
    }
    /* 3x integer GPU prescale target for crisp Pixel Art mode (even pixel widths at any size) */
    g_pixelart_tex = SDL_CreateTexture(g_sdl_ren, SDL_PIXELFORMAT_RGBA8888,
                                       SDL_TEXTUREACCESS_TARGET, g_logical_w * 3, g_logical_h * 3);
    if (g_pixelart_tex) {
        SDL_SetTextureScaleMode(g_pixelart_tex, SDL_SCALEMODE_LINEAR);
    }
    SDL_SetRenderLogicalPresentation(g_sdl_ren, g_logical_w, g_logical_h,
                                     SDL_LOGICAL_PRESENTATION_LETTERBOX);
    apply_aspect_ratio_lock();
    g_screen.resize(g_logical_w, g_logical_h, 0x000000FFu);
    g_dirty = true;
}

/* Classic Mac dBoxProc chrome drawn outside dialog content rect on screen */
void draw_dbox_chrome(ImageRGBA& dst, const Rect& r) {
    constexpr int frame_offset = 6;
    constexpr int edge_offset = frame_offset - 1;
    constexpr int shadow_trim = 2;

    auto frame_at = [&](int off, uint32_t tl, uint32_t br) {
        int x0 = r.left - off, y0 = r.top - off;
        int x1 = r.right + off - 1, y1 = r.bottom + off - 1;
        dst.hline(x0, x1, y0, tl);
        dst.vline(x0, y0, y1, tl);
        dst.hline(x0, x1, y1, br);
        dst.vline(x1, y0, y1, br);
    };

    /* Outer 1px black frame */
    frame_at(frame_offset, 0x000000FFu, 0x000000FFu);
    /* Outer bevel (light top/left, dark bottom/right) */
    dst.hline(r.left - edge_offset, r.right + edge_offset - 1, r.top - edge_offset, 0xBBBBBBFFu);
    dst.vline(r.left - edge_offset, r.top - edge_offset, r.bottom + edge_offset - 1, 0xBBBBBBFFu);
    dst.hline(r.left - frame_offset + shadow_trim, r.right + edge_offset - 1, r.bottom + edge_offset - 1, 0x555555FFu);
    dst.vline(r.right + edge_offset - 1, r.top - frame_offset + shadow_trim, r.bottom + edge_offset - 1, 0x555555FFu);
    /* Inner highlight / shadow + 3px System 7/8 modal band */
    frame_at(4, 0xFFFFFFFFu, 0x999999FFu);
    frame_at(3, 0x777777FFu, 0x777777FFu);
    frame_at(2, 0x777777FFu, 0x777777FFu);
    frame_at(1, 0x777777FFu, 0x777777FFu);
    /* 1px drop shadow on bottom and right */
    dst.hline(r.left - frame_offset + shadow_trim, r.right + frame_offset, r.bottom + frame_offset, 0x000000FFu);
    dst.vline(r.right + frame_offset, r.top - frame_offset + shadow_trim, r.bottom + frame_offset, 0x000000FFu);
}

void draw_button(ImageRGBA& dst, const Rect& r, const std::string& title, bool enabled, bool pressed, bool is_default) {
    int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0) return;
    uint32_t bg = pressed ? 0x222222FFu : 0xEFEFEFFFu;
    uint32_t fg = pressed ? 0xFFFFFFFFu : (enabled ? 0x000000FFu : 0x888888FFu);
    dst.fill_rect(r.left, r.top, w, h, bg);
    dst.hline(r.left, r.right - 1, r.top, 0x000000FFu);
    dst.hline(r.left, r.right - 1, r.bottom - 1, 0x000000FFu);
    dst.vline(r.left, r.top, r.bottom - 1, 0x000000FFu);
    dst.vline(r.right - 1, r.top, r.bottom - 1, 0x000000FFu);
    if (!pressed) {
        dst.hline(r.left + 1, r.right - 2, r.top + 1, 0xFFFFFFFFu);
        dst.vline(r.left + 1, r.top + 1, r.bottom - 2, 0xFFFFFFFFu);
        dst.hline(r.left + 1, r.right - 2, r.bottom - 2, 0xAAAAAAFFu);
        dst.vline(r.right - 2, r.top + 1, r.bottom - 2, 0xAAAAAAFFu);
    }
    if (is_default) {
        for (int i = 2; i <= 3; i++) {
            dst.hline(r.left - i, r.right - 1 + i, r.top - i, 0x000000FFu);
            dst.hline(r.left - i, r.right - 1 + i, r.bottom - 1 + i, 0x000000FFu);
            dst.vline(r.left - i, r.top - i, r.bottom - 1 + i, 0x000000FFu);
            dst.vline(r.right - 1 + i, r.top - i, r.bottom - 1 + i, 0x000000FFu);
        }
    }
    int tw = FontMgr_MeasureString(0, 12, 0, title);
    int tx = r.left + (w - tw) / 2;
    int ty = r.top + (h + 9) / 2;
    FontMgr_DrawString(dst, tx, ty, 0, 12, 0, fg, title);
}

void draw_checkbox(ImageRGBA& dst, const Rect& r, const std::string& title, bool checked, bool enabled) {
    int cy = (r.top + r.bottom) / 2;
    int bx = r.left + 2;
    int by = cy - 6;
    dst.fill_rect(bx, by, 12, 12, 0xFFFFFFFFu);
    uint32_t border = enabled ? 0x000000FFu : 0x888888FFu;
    dst.hline(bx, bx + 11, by, border);
    dst.hline(bx, bx + 11, by + 11, border);
    dst.vline(bx, by, by + 11, border);
    dst.vline(bx + 11, by, by + 11, border);
    if (checked) {
        for (int i = 2; i <= 9; i++) {
            dst.set(bx + i, by + i, border);
            dst.set(bx + 11 - i, by + i, border);
        }
    }
    FontMgr_DrawString(dst, bx + 17, cy + 4, 0, 12, 0, border, title);
}

void draw_radio(ImageRGBA& dst, const Rect& r, const std::string& title, bool checked, bool enabled) {
    int cy = (r.top + r.bottom) / 2;
    int cx = r.left + 8;
    uint32_t border = enabled ? 0x000000FFu : 0x888888FFu;
    for (int dy = -6; dy <= 6; dy++) {
        for (int dx = -6; dx <= 6; dx++) {
            int d2 = dx * dx + dy * dy;
            if (d2 <= 36 && d2 >= 25) dst.set(cx + dx, cy + dy, border);
            else if (d2 < 25) dst.set(cx + dx, cy + dy, (checked && d2 <= 9) ? border : 0xFFFFFFFFu);
        }
    }
    FontMgr_DrawString(dst, cx + 11, cy + 4, 0, 12, 0, border, title);
}

void draw_scrollbar(ImageRGBA& dst, const ControlObj& ctl) {
    if (!ctl.handle || !(*ctl.handle)->contrlVis) return;
    const ControlRecord& cr = **ctl.handle;
    const Rect& r = cr.contrlRect;
    int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0) return;

    bool vertical = (h >= w);
    dst.fill_rect(r.left, r.top, w, h, 0xCCCCCCFFu);
    dst.hline(r.left, r.right - 1, r.top, 0x000000FFu);
    dst.hline(r.left, r.right - 1, r.bottom - 1, 0x000000FFu);
    dst.vline(r.left, r.top, r.bottom - 1, 0x000000FFu);
    dst.vline(r.right - 1, r.top, r.bottom - 1, 0x000000FFu);

    int btn = vertical ? w : h;
    if (vertical && h > btn * 2 + 4) {
        /* Up button */
        dst.fill_rect(r.left + 1, r.top + 1, w - 2, btn - 1,
                      ctl.pressed_part == inUpButton ? 0x555555FFu : 0xEEEEEEFFu);
        dst.hline(r.left, r.right - 1, r.top + btn, 0x000000FFu);
        /* Up triangle */
        int cx = (r.left + r.right) / 2, ty = r.top + 5;
        for (int i = 0; i < 4; i++) dst.hline(cx - i, cx + i, ty + i, 0x000000FFu);

        /* Down button */
        dst.fill_rect(r.left + 1, r.bottom - btn, w - 2, btn - 1,
                      ctl.pressed_part == inDownButton ? 0x555555FFu : 0xEEEEEEFFu);
        dst.hline(r.left, r.right - 1, r.bottom - btn, 0x000000FFu);
        int by = r.bottom - 6;
        for (int i = 0; i < 4; i++) dst.hline(cx - i, cx + i, by - i, 0x000000FFu);

        /* Thumb */
        int track = h - btn * 2 - btn;
        if (cr.contrlMax > cr.contrlMin && track > 0) {
            float frac = static_cast<float>(std::clamp<short>(cr.contrlValue, cr.contrlMin, cr.contrlMax) - cr.contrlMin) /
                         static_cast<float>(cr.contrlMax - cr.contrlMin);
            int thumb_y = r.top + btn + static_cast<int>(frac * track);
            dst.fill_rect(r.left + 1, thumb_y, w - 2, btn, 0xFFFFFFFFu);
            dst.hline(r.left, r.right - 1, thumb_y, 0x000000FFu);
            dst.hline(r.left, r.right - 1, thumb_y + btn - 1, 0x000000FFu);
        }
    } else if (!vertical && w > btn * 2 + 4) {
        dst.fill_rect(r.left + 1, r.top + 1, btn - 1, h - 2,
                      ctl.pressed_part == inUpButton ? 0x555555FFu : 0xEEEEEEFFu);
        dst.vline(r.left + btn, r.top, r.bottom - 1, 0x000000FFu);
        dst.fill_rect(r.right - btn, r.top + 1, btn - 1, h - 2,
                      ctl.pressed_part == inDownButton ? 0x555555FFu : 0xEEEEEEFFu);
        dst.vline(r.right - btn, r.top, r.bottom - 1, 0x000000FFu);
        int track = w - btn * 2 - btn;
        if (cr.contrlMax > cr.contrlMin && track > 0) {
            float frac = static_cast<float>(std::clamp<short>(cr.contrlValue, cr.contrlMin, cr.contrlMax) - cr.contrlMin) /
                         static_cast<float>(cr.contrlMax - cr.contrlMin);
            int thumb_x = r.left + btn + static_cast<int>(frac * track);
            dst.fill_rect(thumb_x, r.top + 1, btn, h - 2, 0xFFFFFFFFu);
            dst.vline(thumb_x, r.top, r.bottom - 1, 0x000000FFu);
            dst.vline(thumb_x + btn - 1, r.top, r.bottom - 1, 0x000000FFu);
        }
    }
}

void draw_control(ImageRGBA& dst, const ControlObj& ctl) {
    if (!ctl.handle || !(*ctl.handle)->contrlVis) return;
    const ControlRecord& cr = **ctl.handle;
    bool enabled = (cr.contrlHilite != 255);
    int base_proc = ctl.proc_id & 0xFFF7;
    if (ctl.proc_id == 16) {
        draw_scrollbar(dst, ctl);
    } else if (base_proc == 0) {
        /* Note: Realmz uses invisible/custom-painted overlay buttons on mainwin/shop!
         * Only draw standard Mac button chrome when the control has a non-empty title! */
        if (!ctl.title.empty()) {
            draw_button(dst, cr.contrlRect, ctl.title, enabled, ctl.pressed_part != 0, false);
        }
    } else if (base_proc == 1) {
        draw_checkbox(dst, cr.contrlRect, ctl.title, cr.contrlValue != 0, enabled);
    } else if (base_proc == 2) {
        draw_radio(dst, cr.contrlRect, ctl.title, cr.contrlValue != 0, enabled);
    }
}

void draw_edit_box(WindowObj& win, ImageRGBA& dst, const Rect& r, const DialogItemObj& it,
                   bool focused, int pat_ox = 0, int pat_oy = 0) {
    int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0) return;

    GrafPtr port = &win.rec.window.port;
    const ImageRGBA* bk_pat = QD_GetPortBackPixPat(port);

    GrafPtr saved = thePort;
    SetPort(port);
    RGBColor fg_rgb{0, 0, 0};
    RGBColor bg_rgb{0xFFFF, 0xFFFF, 0xFFFF};
    GetForeColor(&fg_rgb);
    GetBackColor(&bg_rgb);
    short fid = port->txFont;
    short fsz = port->txSize > 0 ? port->txSize : 12;
    Style fface = port->txFace;
    SetPort(saved);

    uint32_t fg_col = RGBColorToRGBA(fg_rgb);
    uint32_t bg_col = RGBColorToRGBA(bg_rgb);

    if (bk_pat && bk_pat->width > 0 && bk_pat->height > 0) {
        /* Seamless stone/marble BackPixPat fill (e.g. Map Note DITL 1169, Note Keeper) */
        int x0 = std::max<int>(0, r.left);
        int y0 = std::max<int>(0, r.top);
        int x1 = std::min<int>(dst.width, r.right);
        int y1 = std::min<int>(dst.height, r.bottom);
        for (int y = y0; y < y1; y++) {
            int py = ((y - pat_oy) % bk_pat->height + bk_pat->height) % bk_pat->height;
            for (int x = x0; x < x1; x++) {
                int px = ((x - pat_ox) % bk_pat->width + bk_pat->width) % bk_pat->width;
                dst.set(x, y, bk_pat->get(px, py));
            }
        }
        if (h > 28) {
            /* Multi-line stone/marble text box (Map Note / Note Keeper) */
            Rect tr = {static_cast<short>(r.top + 2), static_cast<short>(r.left + 3),
                       static_cast<short>(r.bottom - 2), static_cast<short>(r.right - 3)};
            FontMgr_DrawWrapped(dst, tr, fid, fsz, fface, fg_col, teJustLeft, it.text, false);
            return;
        }
    } else {
        /* Standard white Classic Mac edit field (Order Form, Registration Code, etc.) */
        dst.fill_rect(r.left, r.top, w, h, bg_col);
        dst.hline(r.left, r.right - 1, r.top, 0x000000FFu);
        dst.hline(r.left, r.right - 1, r.bottom - 1, 0x000000FFu);
        dst.vline(r.left, r.top, r.bottom - 1, 0x000000FFu);
        dst.vline(r.right - 1, r.top, r.bottom - 1, 0x000000FFu);
        if (h > 28 && it.text.find('\r') != std::string::npos) {
            Rect tr = {static_cast<short>(r.top + 2), static_cast<short>(r.left + 4),
                       static_cast<short>(r.bottom - 2), static_cast<short>(r.right - 4)};
            FontMgr_DrawWrapped(dst, tr, 0, 12, 0, fg_col, teJustLeft, it.text, false);
            return;
        }
    }

    short use_fid = bk_pat ? fid : 0;
    short use_fsz = bk_pat ? fsz : 12;
    Style use_fface = bk_pat ? fface : 0;
    int tx = r.left + 4;
    int ty = r.top + std::min(h - 3, 14);
    size_t ss = std::min(it.sel_start, it.text.size());
    size_t se = std::min(it.sel_end, it.text.size());
    if (ss > se) std::swap(ss, se);

    if (focused && se > ss) {
        int x0 = tx + FontMgr_MeasureString(use_fid, use_fsz, use_fface, it.text.substr(0, ss));
        int x1 = tx + FontMgr_MeasureString(use_fid, use_fsz, use_fface, it.text.substr(0, se));
        int hx0 = std::clamp(x0, r.left + 2, r.right - 2);
        int hx1 = std::clamp(x1, hx0, r.right - 2);
        dst.fill_rect(hx0, r.top + 2, hx1 - hx0, std::max(1, h - 4), 0x3366CCFFu);
        int adv0 = 0, adv1 = 0;
        FontMgr_DrawString(dst, tx, ty, use_fid, use_fsz, use_fface, fg_col, it.text.substr(0, ss), &adv0);
        FontMgr_DrawString(dst, tx + adv0, ty, use_fid, use_fsz, use_fface, 0xFFFFFFFFu, it.text.substr(ss, se - ss), &adv1);
        FontMgr_DrawString(dst, tx + adv0 + adv1, ty, use_fid, use_fsz, use_fface, fg_col, it.text.substr(se));
    } else {
        FontMgr_DrawString(dst, tx, ty, use_fid, use_fsz, use_fface, fg_col, it.text);
        if (focused && g_caret_on) {
            int cx = tx + FontMgr_MeasureString(use_fid, use_fsz, use_fface, it.text.substr(0, ss));
            if (cx >= r.left + 2 && cx < r.right - 1) {
                dst.vline(cx, r.top + 3, r.bottom - 4, fg_col);
            }
        }
    }
}

void render_dialog_items_into_port(WindowObj& win) {
    if (!win.surface) return;
    ImageRGBA& dst = win.surface->image;

    for (size_t i = 0; i < win.items.size(); i++) {
        const auto& it = win.items[i];
        switch (it->type) {
            case DecodedDitlItem::PICT: {
                PicHandle ph = GetPicture(it->res_id);
                if (ph) {
                    GrafPtr saved = thePort;
                    SetPort(&win.rec.window.port);
                    DrawPicture(ph, &it->rect);
                    SetPort(saved);
                }
                break;
            }
            case DecodedDitlItem::ICON: {
                if (const ImageRGBA* ic = QD_GetCIconImage(it->res_id)) {
                    Rect sr = {0, 0, static_cast<short>(ic->height), static_cast<short>(ic->width)};
                    QD_BlitRGBA(dst, *ic, sr, it->rect, srcCopy, 0x000000FFu, 0xFFFFFFFFu);
                }
                break;
            }
            case DecodedDitlItem::BUTTON:
                draw_button(dst, it->rect, it->text, it->enabled, false, i == 0 && !it->text.empty());
                break;
            case DecodedDitlItem::CHECKBOX:
                draw_checkbox(dst, it->rect, it->text, it->control && (*it->control->handle)->contrlValue != 0, it->enabled);
                break;
            case DecodedDitlItem::RADIO:
                draw_radio(dst, it->rect, it->text, it->control && (*it->control->handle)->contrlValue != 0, it->enabled);
                break;
            case DecodedDitlItem::RES_CTRL:
                if (it->control) draw_control(dst, *it->control);
                break;
            case DecodedDitlItem::STAT_TEXT: {
                /* Render static text using the dialog port's current ForeColor/txFont/txSize/txFace */
                GrafPtr saved = thePort;
                SetPort(&win.rec.window.port);
                RGBColor fg_rgb{0, 0, 0};
                GetForeColor(&fg_rgb);
                uint32_t col = RGBColorToRGBA(fg_rgb);
                short fid = win.rec.window.port.txFont;
                short fsz = win.rec.window.port.txSize > 0 ? win.rec.window.port.txSize : 12;
                Style fface = win.rec.window.port.txFace;
                SetPort(saved);
                FontMgr_DrawWrapped(dst, it->rect, fid, fsz, fface, col, teJustLeft, it->text, true);
                break;
            }
            case DecodedDitlItem::EDIT_TEXT:
                draw_edit_box(win, dst, it->rect, *it, static_cast<int>(i) == win.focused_edit_idx, 0, 0);
                break;
            default:
                break;
        }
    }
}

void render_edit_items_overlay(WindowObj& win, ImageRGBA& screen, int ox, int oy) {
    /* Keep blinking caret & selection live on focused edit text boxes */
    if (!win.is_dialog || win.focused_edit_idx < 0 ||
        win.focused_edit_idx >= static_cast<int>(win.items.size())) return;
    const auto& it = win.items[win.focused_edit_idx];
    if (it->type != DecodedDitlItem::EDIT_TEXT) return;
    Rect r = {
        static_cast<short>(it->rect.top + oy),
        static_cast<short>(it->rect.left + ox),
        static_cast<short>(it->rect.bottom + oy),
        static_cast<short>(it->rect.right + ox)
    };
    draw_edit_box(win, screen, r, *it, true, ox, oy);
}

short hit_test_scrollbar(const ControlObj& ctl, Point pt) {
    const Rect& r = (*ctl.handle)->contrlRect;
    if (!PtInRect(pt, &r)) return 0;
    int w = r.right - r.left, h = r.bottom - r.top;
    bool vertical = (h >= w);
    int btn = vertical ? w : h;
    if (vertical) {
        if (pt.v < r.top + btn) return inUpButton;
        if (pt.v >= r.bottom - btn) return inDownButton;
        int cr_min = (*ctl.handle)->contrlMin, cr_max = (*ctl.handle)->contrlMax;
        int cr_val = (*ctl.handle)->contrlValue;
        int track = std::max(1, h - btn * 3);
        int thumb_y = r.top + btn;
        if (cr_max > cr_min) {
            thumb_y += ((cr_val - cr_min) * track) / (cr_max - cr_min);
        }
        if (pt.v < thumb_y) return inPageUp;
        if (pt.v >= thumb_y + btn) return inPageDown;
        return inThumb;
    } else {
        if (pt.h < r.left + btn) return inUpButton;
        if (pt.h >= r.right - btn) return inDownButton;
        int cr_min = (*ctl.handle)->contrlMin, cr_max = (*ctl.handle)->contrlMax;
        int cr_val = (*ctl.handle)->contrlValue;
        int track = std::max(1, w - btn * 3);
        int thumb_x = r.left + btn;
        if (cr_max > cr_min) {
            thumb_x += ((cr_val - cr_min) * track) / (cr_max - cr_min);
        }
        if (pt.h < thumb_x) return inPageUp;
        if (pt.h >= thumb_x + btn) return inPageDown;
        return inThumb;
    }
}

void update_scrollbar_from_thumb(ControlObj& ctl, Point pt) {
    ControlRecord& cr = **ctl.handle;
    const Rect& r = cr.contrlRect;
    int w = r.right - r.left, h = r.bottom - r.top;
    bool vertical = (h >= w);
    int btn = vertical ? w : h;
    int track = std::max(1, (vertical ? h : w) - btn * 3);
    int pos = (vertical ? (pt.v - (r.top + btn + btn / 2)) : (pt.h - (r.left + btn + btn / 2)));
    float frac = std::clamp(static_cast<float>(pos) / static_cast<float>(track), 0.0f, 1.0f);
    cr.contrlValue = static_cast<short>(cr.contrlMin + std::lround(frac * (cr.contrlMax - cr.contrlMin)));
}

void sync_text_input_state() {
    if (!g_sdl_win) return;
    bool need_text = false;
    for (auto it = g_windows.rbegin(); it != g_windows.rend(); ++it) {
        if ((*it)->visible) {
            need_text = ((*it)->focused_edit_idx >= 0);
            break;
        }
    }
    WM_SetTextInputActive(need_text);
}

WindowPtr create_window_internal(const std::string& title, const Rect& bounds, int16_t proc_id,
                                 bool visible, bool is_dialog, const RGBColor& bg,
                                 std::vector<std::shared_ptr<DialogItemObj>> items) {
    WM_Init();
    auto win = std::make_shared<WindowObj>();
    std::memset(&win->rec, 0, sizeof(win->rec));
    win->title = title;
    win->proc_id = proc_id;
    win->visible = visible;
    win->is_dialog = is_dialog;
    win->bg_color = bg;
    win->rec.window.visible = visible ? TRUE : FALSE;
    win->rec.window.windowKind = is_dialog ? 2 : 8;

    WindowPtr wp = reinterpret_cast<WindowPtr>(&win->rec.window.port);
    win->surface = QD_RegisterPort(wp, bounds, true, win.get());
    win->surface->image.fill_rect(0, 0, win->surface->image.width, win->surface->image.height, RGBColorToRGBA(bg));

    for (size_t i = 0; i < items.size(); i++) {
        auto& it = items[i];
        if (it->control) {
            it->control->owner = win.get();
            (*it->control->handle)->contrlOwner = wp;
            win->controls.push_back(it->control);
        }
        if (it->type == DecodedDitlItem::EDIT_TEXT && win->focused_edit_idx < 0) {
            win->focused_edit_idx = static_cast<int>(i);
        }
        win->items.push_back(it);
    }

    g_windows.push_back(win);
    g_win_map[wp] = win;

    if (is_dialog) {
        render_dialog_items_into_port(*win);
    }
    sync_text_input_state();
    WM_MarkDirty();
    if (visible) WM_Present(true);
    return wp;
}

} // namespace

void WM_Init() {
    if (g_sdl_win) return;
    QD_Init();
    FontMgr_Init();
    Menu_Init();

    if (Platform_GetForcedViewport() == 640) {
        g_logical_w = 640;
        g_logical_h = 480;
    } else {
        g_logical_w = 800;
        g_logical_h = 600;
    }

    load_port_prefs_once();

    int init_w = g_win_w, init_h = g_win_h;
    if (Platform_IsHeadless()) {
        init_w = g_logical_w;
        init_h = g_logical_h;
    } else if (init_w < 640 || init_h < 480 || init_w > 3200 || init_h > 2400) {
        pick_default_window_size(init_w, init_h);
    }
    g_win_w = init_w;
    g_win_h = init_h;

    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (Platform_IsHeadless()) flags |= SDL_WINDOW_HIDDEN;

    g_sdl_win = SDL_CreateWindow("Realmz 8.0.7", init_w, init_h, flags);
    if (!g_sdl_win) {
        std::fprintf(stderr, "[WM] SDL_CreateWindow failed: %s\n", SDL_GetError());
        return;
    }
    if (!Platform_IsHeadless() && rect_visible_on_any_display(g_win_x, g_win_y, init_w, init_h)) {
        SDL_SetWindowPosition(g_sdl_win, g_win_x, g_win_y);
    }
    g_sdl_ren = SDL_CreateRenderer(g_sdl_win, nullptr);
    if (!g_sdl_ren) {
        std::fprintf(stderr, "[WM] SDL_CreateRenderer failed: %s\n", SDL_GetError());
        return;
    }
    SDL_SetRenderVSync(g_sdl_ren, 1);
    recreate_texture();
}

void WM_SavePortPrefs() {
    if (Platform_IsHeadless()) return;
    if (g_sdl_win && !g_fullscreen) {
        int w = 0, h = 0, x = 0, y = 0;
        SDL_GetWindowSize(g_sdl_win, &w, &h);
        SDL_GetWindowPosition(g_sdl_win, &x, &y);
        if (w >= 640 && h >= 480) { g_win_w = w; g_win_h = h; }
        g_win_x = x;
        g_win_y = y;
    }
    std::string path = get_port_prefs_path();
    if (path.empty()) return;
    std::ofstream out(path, std::ios::trunc);
    if (!out) return;
    out << "window_w=" << g_win_w << "\n";
    out << "window_h=" << g_win_h << "\n";
    out << "window_x=" << g_win_x << "\n";
    out << "window_y=" << g_win_y << "\n";
    out << "aspect_locked=" << (g_aspect_locked ? 1 : 0) << "\n";
    out << "gamma=" << g_gamma_idx << "\n";
    const char* fname = (g_filter_mode == PortFilterMode::LINEAR) ? "linear" :
                        (g_filter_mode == PortFilterMode::NEAREST ? "nearest" : "pixelart");
    out << "filter=" << fname << "\n";
}

void WM_SetLogicalSize(int w, int h) {
    if (w == g_logical_w && h == g_logical_h) return;
    g_logical_w = w;
    g_logical_h = h;
    recreate_texture();
}

void WM_GetLogicalSize(int& w, int& h) {
    w = g_logical_w;
    h = g_logical_h;
}

bool WM_IsFullscreen() { return g_fullscreen; }

void WM_ToggleFullscreen() {
    if (!g_sdl_win) return;
    if (!g_fullscreen) {
        SDL_GetWindowSize(g_sdl_win, &g_win_w, &g_win_h);
        SDL_GetWindowPosition(g_sdl_win, &g_win_x, &g_win_y);
    }
    g_fullscreen = !g_fullscreen;
    if (g_fullscreen) SDL_SetWindowAspectRatio(g_sdl_win, 0.0f, 0.0f);
    SDL_SetWindowFullscreen(g_sdl_win, g_fullscreen);
    if (!g_fullscreen) apply_aspect_ratio_lock();
    WM_MarkDirty();
    WM_Present(true);
}

PortFilterMode WM_GetFilterMode() { return g_filter_mode; }

void WM_SetFilterMode(PortFilterMode mode) {
    if (mode == g_filter_mode) return;
    g_filter_mode = mode;
    if (g_sdl_tex) {
        SDL_SetTextureScaleMode(g_sdl_tex,
            (g_filter_mode == PortFilterMode::LINEAR) ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
    }
    WM_SavePortPrefs();
    WM_MarkDirty();
    WM_Present(true);
}

void WM_ApplyScalePreset(float multiplier) {
    if (!g_sdl_win) return;
    if (g_fullscreen) {
        g_fullscreen = false;
        SDL_SetWindowFullscreen(g_sdl_win, false);
    }
    int w = static_cast<int>(std::lround(g_logical_w * multiplier));
    int h = static_cast<int>(std::lround(g_logical_h * multiplier));
    SDL_SetWindowSize(g_sdl_win, w, h);
    g_win_w = w;
    g_win_h = h;
    apply_aspect_ratio_lock();
    WM_SavePortPrefs();
    WM_MarkDirty();
    WM_Present(true);
}

int WM_GetMatchingScalePresetIndex() {
    if (!g_sdl_win || g_fullscreen) return -1;
    int w = 0, h = 0;
    SDL_GetWindowSize(g_sdl_win, &w, &h);
    for (int i = 0; i < 5; i++) {
        int pw = static_cast<int>(std::lround(g_logical_w * kScalePresets[i]));
        int ph = static_cast<int>(std::lround(g_logical_h * kScalePresets[i]));
        if (std::abs(w - pw) <= 4 && std::abs(h - ph) <= 4) return i;
    }
    return -1;
}

bool WM_IsAspectLocked() { return g_aspect_locked; }

void WM_SetAspectLocked(bool locked) {
    g_aspect_locked = locked;
    if (g_sdl_win && locked && !g_fullscreen) {
        int w = 0, h = 0;
        SDL_GetWindowSize(g_sdl_win, &w, &h);
        int snapped_h = (w * g_logical_h + g_logical_w / 2) / g_logical_w;
        if (snapped_h != h && snapped_h >= 480) {
            SDL_SetWindowSize(g_sdl_win, w, snapped_h);
        }
    }
    apply_aspect_ratio_lock();
    WM_SavePortPrefs();
    WM_MarkDirty();
    WM_Present(true);
}

int WM_GetGammaIndex() { return g_gamma_idx; }

void WM_SetGammaIndex(int idx) {
    int clamped = std::clamp(idx, 0, 3);
    if (clamped == g_gamma_idx) return;
    g_gamma_idx = clamped;
    WM_SavePortPrefs();
    WM_MarkDirty();
    WM_Present(true);
}

SDL_Window* WM_GetSDLWindow() { return g_sdl_win; }
SDL_Renderer* WM_GetSDLRenderer() { return g_sdl_ren; }

void WM_SetTextInputActive(bool active) {
    if (!g_sdl_win) return;
    if (active) SDL_StartTextInput(g_sdl_win);
    else SDL_StopTextInput(g_sdl_win);
}

void WM_MarkDirty() { g_dirty = true; }
bool WM_IsDirty() { return g_dirty; }

void WM_RenderAllWindows(ImageRGBA& screen, bool include_menu_bar) {
    screen.fill_rect(0, 0, screen.width, screen.height, 0x000000FFu);

    for (auto& win : g_windows) {
        if (!win->visible || !win->surface) continue;
        const Rect& wb = win->surface->bounds;
        if (win->is_dialog && win->proc_id == dBoxProc) {
            draw_dbox_chrome(screen, wb);
        } else {
            /* Standard 1px Classic Mac window/plainDBox outline */
            screen.hline(wb.left - 1, wb.right, wb.top - 1, 0x000000FFu);
            screen.hline(wb.left - 1, wb.right, wb.bottom, 0x000000FFu);
            screen.vline(wb.left - 1, wb.top, wb.bottom, 0x000000FFu);
            screen.vline(wb.right, wb.top, wb.bottom, 0x000000FFu);
        }
        Rect sr = {0, 0, static_cast<short>(win->surface->image.height), static_cast<short>(win->surface->image.width)};
        Rect dr = {wb.top, wb.left,
                   static_cast<short>(wb.top + win->surface->image.height),
                   static_cast<short>(wb.left + win->surface->image.width)};
        QD_BlitRGBA(screen, win->surface->image, sr, dr, srcCopy, 0x000000FFu, 0xFFFFFFFFu);

        if (win->is_dialog) {
            render_edit_items_overlay(*win, screen, wb.left, wb.top);
        }
    }

    if (include_menu_bar) {
        Menu_RenderOverlay(screen, 1.0f);
    }
}

const ImageRGBA& WM_GetCompositedScreen() {
    WM_RenderAllWindows(g_screen, true);
    return g_screen;
}

void WM_BlitFromGlobalImage(const ImageRGBA& src, const Rect& src_r, const Rect& global_dst_r,
                            int mode, uint32_t fg_col, uint32_t bg_col) {
    int sw = src_r.right - src_r.left;
    int sh = src_r.bottom - src_r.top;
    int dw = global_dst_r.right - global_dst_r.left;
    int dh = global_dst_r.bottom - global_dst_r.top;
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return;

    for (auto& win : g_windows) {
        if (!win->visible || !win->surface) continue;
        const Rect& wb = win->surface->bounds;
        Rect inter{};
        if (!SectRect(&global_dst_r, &wb, &inter)) continue;

        /* Map intersected global rect to both src_r and win local coordinates */
        Rect local_dst = {
            static_cast<short>(inter.top - wb.top),
            static_cast<short>(inter.left - wb.left),
            static_cast<short>(inter.bottom - wb.top),
            static_cast<short>(inter.right - wb.left)
        };
        Rect sub_src = {
            static_cast<short>(src_r.top + ((inter.top - global_dst_r.top) * sh) / dh),
            static_cast<short>(src_r.left + ((inter.left - global_dst_r.left) * sw) / dw),
            static_cast<short>(src_r.top + ((inter.bottom - global_dst_r.top) * sh) / dh),
            static_cast<short>(src_r.left + ((inter.right - global_dst_r.left) * sw) / dw)
        };
        QD_BlitRGBA(win->surface->image, src, sub_src, local_dst, mode, fg_col, bg_col);
    }
    WM_MarkDirty();
}

void WM_Present(bool force) {
    if (!g_sdl_ren || !g_sdl_tex || g_presenting) return;
    uint64_t now = SDL_GetTicks();
    if (!force && !g_dirty && (now - g_last_present_ms) < 16) return;
    if (!force && (now - g_last_present_ms) < 8) return;
    g_presenting = true;

    /* 1. Render game windows (without menu bar) into 800x600 / 640x480 framebuffer */
    WM_RenderAllWindows(g_screen, false);

    /* Apply optional Mac 1.8 display gamma correction to the game framebuffer */
    const uint32_t* upload_ptr = g_screen.pixels.data();
    if (g_gamma_idx > 0) {
        ensure_gamma_lut();
        size_t n = g_screen.pixels.size();
        g_gamma_buf.resize(n);
        for (size_t i = 0; i < n; i++) {
            uint32_t p = upload_ptr[i];
            g_gamma_buf[i] =
                (static_cast<uint32_t>(g_gamma_lut[(p >> 24) & 0xFF]) << 24) |
                (static_cast<uint32_t>(g_gamma_lut[(p >> 16) & 0xFF]) << 16) |
                (static_cast<uint32_t>(g_gamma_lut[(p >>  8) & 0xFF]) <<  8) |
                (p & 0xFFu);
        }
        upload_ptr = g_gamma_buf.data();
    }
    SDL_UpdateTexture(g_sdl_tex, nullptr, upload_ptr, g_screen.width * 4);

    /* 2. Present game framebuffer using chosen scaling mode */
    if (g_filter_mode == PortFilterMode::PIXEL_ART && g_pixelart_tex) {
        /* 2-pass sharp pixel-art scaler: 3x integer nearest -> smooth linear fit */
        SDL_SetRenderTarget(g_sdl_ren, g_pixelart_tex);
        SDL_RenderTexture(g_sdl_ren, g_sdl_tex, nullptr, nullptr);
        SDL_SetRenderTarget(g_sdl_ren, nullptr);
        SDL_SetRenderDrawColor(g_sdl_ren, 0, 0, 0, 255);
        SDL_RenderClear(g_sdl_ren);
        SDL_RenderTexture(g_sdl_ren, g_pixelart_tex, nullptr, nullptr);
    } else {
        SDL_SetRenderDrawColor(g_sdl_ren, 0, 0, 0, 255);
        SDL_RenderClear(g_sdl_ren);
        SDL_RenderTexture(g_sdl_ren, g_sdl_tex, nullptr, nullptr);
    }

    /* 3. Render HiDPI menu bar & dropdowns at native physical display pixel resolution */
    int out_w = g_logical_w, out_h = g_logical_h;
    SDL_GetCurrentRenderOutputSize(g_sdl_ren, &out_w, &out_h);
    float dpi_scale = std::min(static_cast<float>(out_w) / static_cast<float>(g_logical_w),
                               static_cast<float>(out_h) / static_cast<float>(g_logical_h));
    dpi_scale = std::clamp(dpi_scale, 1.0f, 3.5f);

    /* Keep custom Classic Mac color cursors scaled cleanly to the current window size */
    {
        float cur_s = dpi_scale;
#ifdef __APPLE__
        float disp_s = g_sdl_win ? SDL_GetWindowDisplayScale(g_sdl_win) : 1.0f;
        if (disp_s > 0.5f) cur_s /= disp_s;
#endif
        QD_UpdateCursorScale(static_cast<int>(std::lround(cur_s)));
    }

    bool tracking = Menu_IsTracking();
    int overlay_log_h = tracking ? g_logical_h : 20;
    int mw = std::max(1, static_cast<int>(std::lround(g_logical_w * dpi_scale)));
    int mh = std::max(1, static_cast<int>(std::lround(overlay_log_h * dpi_scale)));

    if (!g_menu_tex || g_menu_tex_w != mw || g_menu_tex_h != mh) {
        if (g_menu_tex) SDL_DestroyTexture(g_menu_tex);
        g_menu_tex = SDL_CreateTexture(g_sdl_ren, SDL_PIXELFORMAT_RGBA8888,
                                       SDL_TEXTUREACCESS_STREAMING, mw, mh);
        if (g_menu_tex) {
            SDL_SetTextureBlendMode(g_menu_tex, SDL_BLENDMODE_BLEND);
            SDL_SetTextureScaleMode(g_menu_tex, SDL_SCALEMODE_LINEAR);
        }
        g_menu_tex_w = mw;
        g_menu_tex_h = mh;
    }

    if (g_menu_tex) {
        g_menu_img.resize(mw, mh, 0x00000000u);
        Menu_RenderOverlay(g_menu_img, dpi_scale);
        SDL_UpdateTexture(g_menu_tex, nullptr, g_menu_img.pixels.data(), mw * 4);
        SDL_FRect dst_rect = {0.0f, 0.0f, static_cast<float>(g_logical_w), static_cast<float>(overlay_log_h)};
        SDL_RenderTexture(g_sdl_ren, g_menu_tex, nullptr, &dst_rect);
    }

    SDL_RenderPresent(g_sdl_ren);
    g_dirty = false;
    g_last_present_ms = now;
    g_presenting = false;
}

bool WM_SaveScreenshotBMP(const std::string& path) {
    WM_RenderAllWindows(g_screen, true);
    SDL_Surface* s = SDL_CreateSurfaceFrom(g_screen.width, g_screen.height,
                                           SDL_PIXELFORMAT_RGBA8888,
                                           g_screen.pixels.data(),
                                           g_screen.width * 4);
    if (!s) return false;
    bool ok = SDL_SaveBMP(s, path.c_str());
    SDL_DestroySurface(s);
    return ok;
}

void WM_UpdateTextCaret() {
    uint64_t now = SDL_GetTicks();
    if (now - g_caret_toggle_ms >= 500) {
        g_caret_on = !g_caret_on;
        g_caret_toggle_ms = now;
        WM_MarkDirty();
    }
}

WindowPtr WM_WindowAtPoint(Point global_pt) {
    for (auto it = g_windows.rbegin(); it != g_windows.rend(); ++it) {
        if (!(*it)->visible || !(*it)->surface) continue;
        if (PtInRect(global_pt, &(*it)->surface->bounds)) {
            return reinterpret_cast<WindowPtr>(&(*it)->rec.window.port);
        }
    }
    return nullptr;
}

static void edit_replace_selection(DialogItemObj& item, const std::string& ins) {
    size_t ss = std::min(item.sel_start, item.text.size());
    size_t se = std::min(item.sel_end, item.text.size());
    if (ss > se) std::swap(ss, se);
    if (se > ss) item.text.erase(ss, se - ss);
    size_t room = (item.text.size() < 250) ? (250 - item.text.size()) : 0;
    if (!ins.empty() && room > 0) {
        size_t take = std::min(ins.size(), room);
        item.text.insert(ss, ins.data(), take);
        ss += take;
    }
    item.sel_start = item.sel_end = ss;
}

bool WM_HandleTextInputForFrontDialog(const char* utf8) {
    if (!utf8 || !utf8[0]) return false;
    for (auto it = g_windows.rbegin(); it != g_windows.rend(); ++it) {
        auto& win = *it;
        if (!win->visible) continue;
        if (!win->is_dialog || win->focused_edit_idx < 0) return false;
        auto& item = *win->items[win->focused_edit_idx];
        if (item.type != DecodedDitlItem::EDIT_TEXT) return false;
        std::string filtered;
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(utf8); *p; ++p) {
            if (*p >= 32 && *p < 127) filtered.push_back(static_cast<char>(*p));
        }
        if (!filtered.empty()) {
            edit_replace_selection(item, filtered);
            g_caret_on = true;
            g_caret_toggle_ms = SDL_GetTicks();
            WM_MarkDirty();
            return true;
        }
        return false;
    }
    return false;
}

bool WM_HandleKeyForFrontDialog(uint8_t ch, uint8_t vk, uint16_t modifiers) {
    (void)vk;
    for (auto it = g_windows.rbegin(); it != g_windows.rend(); ++it) {
        auto& win = *it;
        if (!win->visible) continue;
        if (!win->is_dialog || win->focused_edit_idx < 0) return false;
        auto& item = *win->items[win->focused_edit_idx];
        if (item.type != DecodedDitlItem::EDIT_TEXT) return false;

        bool cmd = (modifiers & cmdKey) != 0;
        if (cmd) {
            char lc = static_cast<char>(std::tolower(ch));
            if (lc == 'a') {
                item.sel_start = 0;
                item.sel_end = item.text.size();
                WM_MarkDirty();
                return true;
            }
            if (lc == 'c' || lc == 'x') {
                size_t ss = std::min(item.sel_start, item.text.size());
                size_t se = std::min(item.sel_end, item.text.size());
                if (ss > se) std::swap(ss, se);
                if (se > ss) {
                    SDL_SetClipboardText(item.text.substr(ss, se - ss).c_str());
                    if (lc == 'x') edit_replace_selection(item, "");
                    WM_MarkDirty();
                }
                return true;
            }
            if (lc == 'v') {
                if (char* clip = SDL_GetClipboardText()) {
                    WM_HandleTextInputForFrontDialog(clip);
                    SDL_free(clip);
                }
                return true;
            }
        }

        size_t ss = std::min(item.sel_start, item.text.size());
        size_t se = std::min(item.sel_end, item.text.size());
        if (ss > se) std::swap(ss, se);

        if (ch == 8) { /* Backspace */
            if (se > ss) {
                item.text.erase(ss, se - ss);
                item.sel_start = item.sel_end = ss;
            } else if (ss > 0) {
                item.text.erase(ss - 1, 1);
                item.sel_start = item.sel_end = ss - 1;
            }
            g_caret_on = true; g_caret_toggle_ms = SDL_GetTicks();
            WM_MarkDirty();
            return true;
        }
        if (ch == 127) { /* Forward Delete */
            if (se > ss) {
                item.text.erase(ss, se - ss);
                item.sel_start = item.sel_end = ss;
            } else if (ss < item.text.size()) {
                item.text.erase(ss, 1);
            }
            g_caret_on = true; g_caret_toggle_ms = SDL_GetTicks();
            WM_MarkDirty();
            return true;
        }
        if (ch == 0x1C) { /* Left arrow */
            size_t np = (se > ss) ? ss : (ss > 0 ? ss - 1 : 0);
            item.sel_start = item.sel_end = np;
            g_caret_on = true; g_caret_toggle_ms = SDL_GetTicks();
            WM_MarkDirty();
            return true;
        }
        if (ch == 0x1D) { /* Right arrow */
            size_t np = (se > ss) ? se : std::min(item.text.size(), ss + 1);
            item.sel_start = item.sel_end = np;
            g_caret_on = true; g_caret_toggle_ms = SDL_GetTicks();
            WM_MarkDirty();
            return true;
        }
        if (ch == 0x01) { /* Home */
            item.sel_start = item.sel_end = 0;
            WM_MarkDirty();
            return true;
        }
        if (ch == 0x04) { /* End */
            item.sel_start = item.sel_end = item.text.size();
            WM_MarkDirty();
            return true;
        }
        if (ch == 9) { /* Tab cycles edit fields */
            size_t n = win->items.size();
            for (size_t step = 1; step <= n; step++) {
                size_t next = (win->focused_edit_idx + step) % n;
                if (win->items[next]->type == DecodedDitlItem::EDIT_TEXT) {
                    win->focused_edit_idx = static_cast<int>(next);
                    win->items[next]->sel_start = 0;
                    win->items[next]->sel_end = win->items[next]->text.size();
                    WM_MarkDirty();
                    break;
                }
            }
            return true;
        }
        /* When SDL text input is active, printable characters arrive via SDL_EVENT_TEXT_INPUT */
        if (ch >= 32 && ch < 127) {
            if (!g_sdl_win || !SDL_TextInputActive(g_sdl_win)) {
                edit_replace_selection(item, std::string(1, static_cast<char>(ch)));
                g_caret_on = true; g_caret_toggle_ms = SDL_GetTicks();
                WM_MarkDirty();
            }
            return true;
        }
        return false;
    }
    return false;
}

bool WM_HandleClickInWindow(WindowPtr, Point) { return false; }

extern "C" {

void InitWindows(void) { WM_Init(); }
void InitDialogs(void*) { WM_Init(); }
void TEInit(void) {}

WindowPtr GetNewCWindow(short windowID, void*, void* behind) {
    std::vector<uint8_t> raw;
    DecodedWind w{};
    if (ResMgr_GetRawResource(0x57494E44u /* 'WIND' */, windowID, raw) &&
        DecodeWIND(raw.data(), raw.size(), w)) {
    } else {
        w.bounds = {20, 0, 600, 800};
        w.visible = true;
    }
    RGBColor bg = {0xFFFF, 0xFFFF, 0xFFFF};
    std::vector<uint8_t> wctb;
    if (ResMgr_GetRawResource(0x77637462u /* 'wctb' */, windowID, wctb)) {
        DecodeColorTableBg(wctb.data(), wctb.size(), bg);
    }
    (void)behind;
    return create_window_internal(w.title, w.bounds, w.proc_id, w.visible, false, bg, {});
}

WindowPtr GetNewWindow(short windowID, void* storage, void* behind) {
    return GetNewCWindow(windowID, storage, behind);
}

void DisposeWindow(WindowPtr theWindow) {
    auto win = find_win(theWindow);
    if (!win) return;
    for (auto& ctl : win->controls) {
        g_ctl_map.erase(ctl->handle);
        DisposeHandle(reinterpret_cast<Handle>(ctl->handle));
    }
    for (auto& it : win->items) {
        if (!it->control && it->item_handle) {
            g_ditem_map.erase(it->item_handle);
            DisposeHandle(it->item_handle);
        }
    }
    bool was_visible = win->visible;
    QD_UnregisterPort(theWindow);
    g_win_map.erase(theWindow);
    g_windows.erase(std::remove(g_windows.begin(), g_windows.end(), win), g_windows.end());
    if (was_visible) {
        /* Prevent StillDown()/Button() from sticking on the surviving window underneath */
        Event_ResetMouseState();
    }
    sync_text_input_state();
    WM_MarkDirty();
    WM_Present(true);
}

void ShowWindow(WindowPtr theWindow) {
    auto win = find_win(theWindow);
    if (!win) return;
    win->visible = true;
    win->rec.window.visible = TRUE;
    sync_text_input_state();
    WM_MarkDirty();
    WM_Present(true);
}

void BringToFront(WindowPtr theWindow) {
    auto win = find_win(theWindow);
    if (!win) return;
    auto it = std::find(g_windows.begin(), g_windows.end(), win);
    if (it != g_windows.end()) {
        g_windows.erase(it);
        g_windows.push_back(win);
    }
    sync_text_input_state();
    WM_MarkDirty();
}

void SelectWindow(WindowPtr theWindow) {
    BringToFront(theWindow);
}

WindowPtr FrontWindow(void) {
    for (auto it = g_windows.rbegin(); it != g_windows.rend(); ++it) {
        if ((*it)->visible) {
            return reinterpret_cast<WindowPtr>(&(*it)->rec.window.port);
        }
    }
    return nullptr;
}

void MoveWindow(WindowPtr theWindow, short hGlobal, short vGlobal, Boolean front) {
    auto win = find_win(theWindow);
    if (!win || !win->surface) return;
    int w = win->surface->bounds.right - win->surface->bounds.left;
    int h = win->surface->bounds.bottom - win->surface->bounds.top;
    win->surface->bounds = {vGlobal, hGlobal, static_cast<short>(vGlobal + h), static_cast<short>(hGlobal + w)};
    if (front) BringToFront(theWindow);
    WM_MarkDirty();
}

void SizeWindow(WindowPtr theWindow, short w, short h, Boolean) {
    auto win = find_win(theWindow);
    if (!win || !win->surface) return;
    QD_ResizePort(theWindow, w, h, RGBColorToRGBA(win->bg_color));
    win->surface->bounds.right = static_cast<short>(win->surface->bounds.left + w);
    win->surface->bounds.bottom = static_cast<short>(win->surface->bounds.top + h);
    WM_MarkDirty();
}

void Platform_ApplyViewportMode(short is_large) {
    int forced = Platform_GetForcedViewport();
    if (forced == 640) is_large = 0;
    else if (forced == 800) is_large = 1;
    int lw = is_large ? 800 : 640;
    int lh = is_large ? 600 : 480;
    QD_SetMainDeviceSize(lw, lh);
    WM_SetLogicalSize(lw, lh);
}

void BeginUpdate(WindowPtr) {}
void EndUpdate(WindowPtr) { WM_Present(); }
void PaintOne(void*, RgnHandle) { WM_MarkDirty(); }

short FindWindow(Point thePoint, WindowPtr* theWindow) {
    if (Menu_PointInBar(thePoint)) {
        if (theWindow) *theWindow = nullptr;
        return inMenuBar;
    }
    WindowPtr w = WM_WindowAtPoint(thePoint);
    if (theWindow) *theWindow = w;
    return w ? inContent : inDesk;
}

DialogPtr GetNewDialog(short dialogID, void*, void* behind) {
    std::vector<uint8_t> raw;
    DecodedDlog d{};
    if (!ResMgr_GetRawResource(0x444C4F47u /* 'DLOG' */, dialogID, raw) ||
        !DecodeDLOG(raw.data(), raw.size(), d)) {
        d.bounds = {80, 120, 320, 520};
        d.visible = true;
        d.proc_id = dBoxProc;
    }
    RGBColor bg = {0xFFFF, 0xFFFF, 0xFFFF};
    std::vector<uint8_t> dctb;
    if (ResMgr_GetRawResource(0x64637462u /* 'dctb' */, dialogID, dctb)) {
        DecodeColorTableBg(dctb.data(), dctb.size(), bg);
    }

    std::vector<DecodedDitlItem> ditl_defs;
    std::vector<uint8_t> ditl_raw;
    if (d.ditl_id != 0 && ResMgr_GetRawResource(0x4449544Cu /* 'DITL' */, d.ditl_id, ditl_raw)) {
        DecodeDITL(ditl_raw.data(), ditl_raw.size(), ditl_defs);
    }

    std::vector<std::shared_ptr<DialogItemObj>> items;
    for (const auto& def : ditl_defs) {
        auto obj = std::make_shared<DialogItemObj>();
        obj->type = def.type;
        obj->rect = def.bounds;
        obj->enabled = def.enabled;
        obj->res_id = def.res_id;
        obj->text = def.text;

        if (def.type == DecodedDitlItem::BUTTON || def.type == DecodedDitlItem::CHECKBOX ||
            def.type == DecodedDitlItem::RADIO || def.type == DecodedDitlItem::RES_CTRL) {
            auto ctl = std::make_shared<ControlObj>();
            ctl->handle = reinterpret_cast<ControlHandle>(NewHandleClear(sizeof(ControlRecord)));
            ControlRecord& cr = **ctl->handle;
            cr.contrlRect = def.bounds;
            cr.contrlVis = 255;
            cr.contrlHilite = def.enabled ? 0 : 255;
            if (def.type == DecodedDitlItem::RES_CTRL) {
                std::vector<uint8_t> craw;
                DecodedCntl cd{};
                if (ResMgr_GetRawResource(0x434E544Cu /* 'CNTL' */, def.res_id, craw) &&
                    DecodeCNTL(craw.data(), craw.size(), cd)) {
                    cr.contrlValue = cd.value;
                    cr.contrlMin = cd.min;
                    cr.contrlMax = cd.max;
                    cr.contrlVis = cd.visible ? 255 : 0;
                    ctl->proc_id = cd.proc_id;
                    ctl->title = cd.title;
                }
            } else {
                ctl->proc_id = (def.type == DecodedDitlItem::BUTTON) ? 0 :
                               (def.type == DecodedDitlItem::CHECKBOX ? 1 : 2);
                ctl->title = def.text;
                cr.contrlMin = 0;
                cr.contrlMax = 1;
            }
            StdToPStr(cr.contrlTitle, ctl->title);
            obj->control = ctl;
            obj->item_handle = reinterpret_cast<Handle>(ctl->handle);
            g_ctl_map[ctl->handle] = ctl;
        } else {
            obj->item_handle = NewHandleClear(4);
        }
        g_ditem_map[obj->item_handle] = obj;
        items.push_back(obj);
    }
    (void)behind;
    return create_window_internal(d.title, d.bounds, d.proc_id, d.visible, true, bg, std::move(items));
}

void DisposeDialog(DialogPtr theDialog) { DisposeWindow(theDialog); }
void DisposDialog(DialogPtr theDialog) { DisposeWindow(theDialog); }

void DrawDialog(DialogPtr theDialog) {
    auto win = find_win(theDialog);
    if (!win) return;
    render_dialog_items_into_port(*win);
    WM_MarkDirty();
    WM_Present(true);
}

void GetDItem(DialogPtr theDialog, short itemNo, short* itemType, Handle* item, Rect* box) {
    auto win = find_win(theDialog);
    if (!win || itemNo < 1 || itemNo > static_cast<short>(win->items.size())) {
        if (itemType) *itemType = 0;
        if (item) *item = nullptr;
        if (box) *box = {0, 0, 0, 0};
        return;
    }
    const auto& obj = win->items[itemNo - 1];
    if (itemType) *itemType = static_cast<short>(obj->type) | (obj->enabled ? 0 : itemDisable);
    if (item) *item = obj->item_handle;
    if (box) *box = obj->rect;
}

void GetIText(Handle item, Str255 text) {
    if (!text) return;
    auto it = g_ditem_map.find(item);
    if (it == g_ditem_map.end()) { text[0] = 0; return; }
    StdToPStr(text, it->second->text);
}

void SetIText(Handle item, ConstStr255Param text) {
    auto it = g_ditem_map.find(item);
    if (it == g_ditem_map.end()) return;
    it->second->text = PStrToStd(text);
    it->second->sel_start = it->second->text.size();
    it->second->sel_end = it->second->text.size();
    /* Redraw owner window item immediately */
    for (auto& win : g_windows) {
        for (size_t idx = 0; idx < win->items.size(); idx++) {
            const auto& wi = win->items[idx];
            if (wi->item_handle == item && win->surface) {
                if (wi->type == DecodedDitlItem::STAT_TEXT) {
                    const Rect& r = wi->rect;
                    GrafPtr saved = thePort;
                    SetPort(&win->rec.window.port);
                    EraseRect(&r);
                    RGBColor fg_rgb{0, 0, 0};
                    GetForeColor(&fg_rgb);
                    short fid = win->rec.window.port.txFont;
                    short fsz = win->rec.window.port.txSize > 0 ? win->rec.window.port.txSize : 12;
                    Style fface = win->rec.window.port.txFace;
                    SetPort(saved);
                    FontMgr_DrawWrapped(win->surface->image, r, fid, fsz, fface,
                                        RGBColorToRGBA(fg_rgb), teJustLeft, wi->text, true);
                } else if (wi->type == DecodedDitlItem::EDIT_TEXT) {
                    draw_edit_box(*win, win->surface->image, wi->rect, *wi,
                                  static_cast<int>(idx) == win->focused_edit_idx, 0, 0);
                }
                WM_MarkDirty();
                return;
            }
        }
    }
}

void SelIText(DialogPtr theDialog, short itemNo, short strtSel, short endSel) {
    auto win = find_win(theDialog);
    if (!win) return;
    if (itemNo >= 1 && itemNo <= static_cast<short>(win->items.size())) {
        win->focused_edit_idx = itemNo - 1;
        auto& item = *win->items[itemNo - 1];
        size_t len = item.text.size();
        size_t ss = (strtSel < 0) ? 0 : std::min<size_t>(static_cast<size_t>(strtSel), len);
        size_t se = (endSel < 0) ? len : std::min<size_t>(static_cast<size_t>(endSel), len);
        if (ss > se) std::swap(ss, se);
        item.sel_start = ss;
        item.sel_end = se;
        sync_text_input_state();
        WM_MarkDirty();
    }
}

Boolean IsDialogEvent(const EventRecord* ev) {
    if (!ev) return FALSE;
    WindowPtr fw = FrontWindow();
    auto win = find_win(fw);
    if (!win || !win->is_dialog) return FALSE;
    if (ev->what == mouseDown) {
        return (WM_WindowAtPoint(ev->where) == fw) ? TRUE : FALSE;
    }
    if (ev->what == keyDown || ev->what == autoKey) {
        return (win->focused_edit_idx >= 0) ? TRUE : FALSE;
    }
    return FALSE;
}

Boolean DialogSelect(const EventRecord* ev, DialogPtr* theDialog, short* itemHit) {
    if (!ev) return FALSE;
    WindowPtr fw = FrontWindow();
    auto win = find_win(fw);
    if (!win || !win->is_dialog) return FALSE;
    if (theDialog) *theDialog = fw;

    if (ev->what == mouseDown) {
        Point local = {
            static_cast<short>(ev->where.v - win->surface->bounds.top),
            static_cast<short>(ev->where.h - win->surface->bounds.left)
        };
        for (size_t i = 0; i < win->items.size(); i++) {
            const auto& it = win->items[i];
            if (!PtInRect(local, &it->rect)) continue;
            if (it->type == DecodedDitlItem::EDIT_TEXT) {
                win->focused_edit_idx = static_cast<int>(i);
                sync_text_input_state();
                WM_MarkDirty();
                if (itemHit) *itemHit = static_cast<short>(i + 1);
                return TRUE;
            }
            if (it->enabled) {
                if (it->control && (it->control->proc_id == 16)) {
                    TrackControl(it->control->handle, local, nullptr);
                }
                if (itemHit) *itemHit = static_cast<short>(i + 1);
                return TRUE;
            }
        }
    } else if (ev->what == keyDown || ev->what == autoKey) {
        uint8_t ch = static_cast<uint8_t>(ev->message & 0xFF);
        uint8_t vk = static_cast<uint8_t>((ev->message >> 8) & 0xFF);
        if (ch == 13 || ch == 3) { /* Return / Enter -> default item 1 */
            if (itemHit) *itemHit = 1;
            return TRUE;
        }
        if (WM_HandleKeyForFrontDialog(ch, vk, static_cast<uint16_t>(ev->modifiers))) {
            return FALSE;
        }
    }
    return FALSE;
}

typedef Boolean (*ModalFilterFn)(DialogPtr, EventRecord*, short*);

void ModalDialog(void* modalFilter, short* itemHit) {
    WindowPtr fw = FrontWindow();
    auto win = find_win(fw);
    if (itemHit) *itemHit = 1;
    if (!win) return;

    WM_Present(true);
    EventRecord ev{};
    while (!Event_ShouldQuit()) {
        WM_UpdateTextCaret();
        WM_Present();
        if (!WaitNextEvent(everyEvent, &ev, 1, nullptr)) {
            continue;
        }
        if (modalFilter) {
            short hit = 0;
            auto fn = reinterpret_cast<ModalFilterFn>(modalFilter);
            if (fn(fw, &ev, &hit)) {
                if (itemHit) *itemHit = hit;
                return;
            }
        }
        if (ev.what == keyDown || ev.what == autoKey) {
            uint8_t ch = static_cast<uint8_t>(ev.message & 0xFF);
            uint8_t vk = static_cast<uint8_t>((ev.message >> 8) & 0xFF);
            if (ch == 13 || ch == 3) { /* Return / Enter */
                if (itemHit) *itemHit = 1;
                return;
            }
            if (ch == 27) { /* Escape -> cancel (2 if present, else 1) */
                if (itemHit) *itemHit = (win->items.size() >= 2 && win->items[1]->enabled) ? 2 : 1;
                return;
            }
            if (win->focused_edit_idx >= 0 && WM_HandleKeyForFrontDialog(ch, vk, static_cast<uint16_t>(ev.modifiers))) {
                continue;
            }
        }
        if (ev.what == mouseDown) {
            if (Menu_PointInBar(ev.where)) {
                continue;
            }
            Point local = {
                static_cast<short>(ev.where.v - win->surface->bounds.top),
                static_cast<short>(ev.where.h - win->surface->bounds.left)
            };
            for (size_t i = 0; i < win->items.size(); i++) {
                const auto& it = win->items[i];
                if (!PtInRect(local, &it->rect)) continue;
                if (it->type == DecodedDitlItem::EDIT_TEXT) {
                    win->focused_edit_idx = static_cast<int>(i);
                    sync_text_input_state();
                    WM_MarkDirty();
                    break;
                }
                if (it->enabled) {
                    if (it->control && it->control->proc_id == 16) {
                        TrackControl(it->control->handle, local, nullptr);
                    } else if (it->control && (it->type == DecodedDitlItem::BUTTON ||
                                               it->type == DecodedDitlItem::CHECKBOX ||
                                               it->type == DecodedDitlItem::RADIO)) {
                        if (TrackControl(it->control->handle, local, nullptr) == 0) {
                            break; /* Released outside button -> do not trigger */
                        }
                    } else {
                        while (Button()) {
                            Event_PumpSDL(8);
                            WM_Present();
                        }
                    }
                    Event_ResetMouseState();
                    if (itemHit) *itemHit = static_cast<short>(i + 1);
                    return;
                }
            }
        }
    }
    if (Event_ShouldQuit()) ExitToShell();
}

ControlHandle NewControl(WindowPtr theWindow, const Rect* boundsRect, ConstStr255Param title,
                         Boolean visible, short value, short minVal, short maxVal, short procID, SInt32 refCon) {
    auto win = find_win(theWindow);
    auto ctl = std::make_shared<ControlObj>();
    ctl->handle = reinterpret_cast<ControlHandle>(NewHandleClear(sizeof(ControlRecord)));
    ctl->owner = win.get();
    ctl->proc_id = procID;
    ctl->title = PStrToStd(title);

    ControlRecord& cr = **ctl->handle;
    cr.contrlOwner = theWindow;
    if (boundsRect) cr.contrlRect = *boundsRect;
    cr.contrlVis = visible ? 255 : 0;
    cr.contrlValue = value;
    cr.contrlMin = minVal;
    cr.contrlMax = maxVal;
    cr.contrlRfCon = static_cast<int32_t>(refCon);
    StdToPStr(cr.contrlTitle, ctl->title);

    if (win) {
        win->controls.push_back(ctl);
        if (visible && win->surface) {
            draw_control(win->surface->image, *ctl);
            WM_MarkDirty();
        }
    }
    g_ctl_map[ctl->handle] = ctl;
    return ctl->handle;
}

ControlHandle GetNewControl(short controlID, WindowPtr owner) {
    std::vector<uint8_t> raw;
    DecodedCntl cd{};
    if (!ResMgr_GetRawResource(0x434E544Cu /* 'CNTL' */, controlID, raw) ||
        !DecodeCNTL(raw.data(), raw.size(), cd)) {
        return nullptr;
    }
    Str255 ptitle;
    StdToPStr(ptitle, cd.title);
    return NewControl(owner, &cd.bounds, ptitle, cd.visible ? TRUE : FALSE,
                      cd.value, cd.min, cd.max, cd.proc_id, cd.ref_con);
}

short FindControl(Point thePoint, WindowPtr theWindow, ControlHandle* theControl) {
    if (theControl) *theControl = nullptr;
    auto win = find_win(theWindow);
    if (!win) return 0;

    for (auto it = win->controls.rbegin(); it != win->controls.rend(); ++it) {
        const auto& ctl = *it;
        if (!ctl->handle) continue;
        const ControlRecord& cr = **ctl->handle;
        if (!cr.contrlVis || cr.contrlHilite == 255) continue;
        if (!PtInRect(thePoint, &cr.contrlRect)) continue;
        if (theControl) *theControl = ctl->handle;
        if (ctl->proc_id == 16) return hit_test_scrollbar(*ctl, thePoint);
        int bp = ctl->proc_id & 0xFFF7;
        if (bp == 1 || bp == 2) return inCheckBox;
        return inButton;
    }
    return 0;
}

typedef void (*ControlActionFn)(ControlHandle, short);

short TrackControl(ControlHandle theControl, Point thePoint, void* actionProc) {
    auto it = g_ctl_map.find(theControl);
    if (it == g_ctl_map.end()) return 0;
    auto& ctl = *it->second;
    ControlRecord& cr = **theControl;
    auto action_fn = reinterpret_cast<ControlActionFn>(actionProc);

    if (ctl.proc_id == 16) {
        short part = hit_test_scrollbar(ctl, thePoint);
        if (part == 0) return 0;
        ctl.pressed_part = part;
        uint64_t next_repeat = 0;

        while (Button()) {
            Event_PumpSDL(8);
            Point cur = Event_GetGlobalMouse();
            if (ctl.owner && ctl.owner->surface) {
                cur.h -= ctl.owner->surface->bounds.left;
                cur.v -= ctl.owner->surface->bounds.top;
            }
            if (part == inThumb) {
                short prev_val = cr.contrlValue;
                update_scrollbar_from_thumb(ctl, cur);
                if (ctl.owner && ctl.owner->surface) {
                    draw_control(ctl.owner->surface->image, ctl);
                    WM_MarkDirty();
                }
                if (action_fn && cr.contrlValue != prev_val) {
                    action_fn(theControl, inThumb);
                }
            } else {
                uint64_t now = SDL_GetTicks();
                if (now >= next_repeat && hit_test_scrollbar(ctl, cur) == part) {
                    if (action_fn) {
                        action_fn(theControl, part);
                    } else {
                        if (part == inUpButton && cr.contrlValue > cr.contrlMin) cr.contrlValue--;
                        else if (part == inDownButton && cr.contrlValue < cr.contrlMax) cr.contrlValue++;
                    }
                    if (ctl.owner && ctl.owner->surface) {
                        draw_control(ctl.owner->surface->image, ctl);
                        WM_MarkDirty();
                    }
                    next_repeat = now + 80;
                }
            }
            WM_Present();
        }
        ctl.pressed_part = 0;
        if (ctl.owner && ctl.owner->surface) {
            draw_control(ctl.owner->surface->image, ctl);
            WM_MarkDirty();
        }
        WM_Present(true);
        return part;
    }

    /* Button / Checkbox / Radio tracking */
    while (Button()) {
        Event_PumpSDL(8);
        WM_Present();
    }
    Point endPt = Event_GetGlobalMouse();
    if (ctl.owner && ctl.owner->surface) {
        endPt.h -= ctl.owner->surface->bounds.left;
        endPt.v -= ctl.owner->surface->bounds.top;
    }
    if (!PtInRect(endPt, &cr.contrlRect)) return 0;
    int bp = ctl.proc_id & 0xFFF7;
    return (bp == 1 || bp == 2) ? inCheckBox : inButton;
}

void DrawControls(WindowPtr theWindow) {
    auto win = find_win(theWindow);
    if (!win || !win->surface) return;
    for (const auto& ctl : win->controls) {
        draw_control(win->surface->image, *ctl);
    }
    WM_MarkDirty();
}

void ShowControl(ControlHandle h) {
    auto it = g_ctl_map.find(h);
    if (it == g_ctl_map.end()) return;
    (*h)->contrlVis = 255;
    if (it->second->owner && it->second->owner->surface) {
        draw_control(it->second->owner->surface->image, *it->second);
        WM_MarkDirty();
    }
}

void HideControl(ControlHandle h) {
    auto it = g_ctl_map.find(h);
    if (it == g_ctl_map.end()) return;
    (*h)->contrlVis = 0;
    WM_MarkDirty();
}

void MoveControl(ControlHandle h, short left, short top) {
    if (!h) return;
    Rect& r = (*h)->contrlRect;
    short w = r.right - r.left, ht = r.bottom - r.top;
    r = {top, left, static_cast<short>(top + ht), static_cast<short>(left + w)};
    WM_MarkDirty();
}

void SizeControl(ControlHandle h, short w, short ht) {
    if (!h) return;
    Rect& r = (*h)->contrlRect;
    r.right = static_cast<short>(r.left + w);
    r.bottom = static_cast<short>(r.top + ht);
    WM_MarkDirty();
}

short GetCtlValue(ControlHandle h) { return h ? (*h)->contrlValue : 0; }
void SetCtlValue(ControlHandle h, short v) {
    if (!h) return;
    (*h)->contrlValue = std::clamp(v, (*h)->contrlMin, (*h)->contrlMax);
    auto it = g_ctl_map.find(h);
    if (it != g_ctl_map.end() && it->second->owner && it->second->owner->surface) {
        draw_control(it->second->owner->surface->image, *it->second);
        WM_MarkDirty();
    }
}
short GetCtlMin(ControlHandle h) { return h ? (*h)->contrlMin : 0; }
short GetCtlMax(ControlHandle h) { return h ? (*h)->contrlMax : 0; }
void SetCtlMax(ControlHandle h, short m) {
    if (!h) return;
    (*h)->contrlMax = m;
    auto it = g_ctl_map.find(h);
    if (it != g_ctl_map.end() && it->second->owner && it->second->owner->surface) {
        draw_control(it->second->owner->surface->image, *it->second);
        WM_MarkDirty();
    }
}
void GetCTitle(ControlHandle h, Str255 title) {
    if (!title) return;
    auto it = g_ctl_map.find(h);
    if (it != g_ctl_map.end()) StdToPStr(title, it->second->title);
    else title[0] = 0;
}

/* TextEdit implementation (used by scrolltext, movie, Note Keeper, Journal, textbox) */
static const TeStyleRun& te_style_at(const TextEditObj& te, size_t idx) {
    static const TeStyleRun kDefault{};
    if (te.styles.empty()) return kDefault;
    size_t best = 0;
    for (size_t i = 0; i < te.styles.size(); i++) {
        if (te.styles[i].start_char <= idx) best = i;
        else break;
    }
    return te.styles[best];
}

static void te_rebuild_styled_prerender(TextEditObj& te) {
    te.prerender_dirty = false;
    int dest_w = std::max(1, te.dest_rect.right - te.dest_rect.left);

    struct Span {
        std::string text;
        TeStyleRun style;
        int width = 0;
    };
    struct VisualLine {
        std::vector<Span> spans;
        int width = 0;
        int height = 14;
        int ascent = 11;
    };

    std::vector<VisualLine> lines;
    auto push_styled_piece = [&](VisualLine& vl, const std::string& piece, const TeStyleRun& st) {
        if (piece.empty()) return;
        int pw = FontMgr_MeasureString(st.font_id, st.size, st.face, piece);
        if (!vl.spans.empty()) {
            const auto& prev = vl.spans.back().style;
            if (prev.font_id == st.font_id && prev.size == st.size &&
                prev.face == st.face && prev.color == st.color) {
                vl.spans.back().text += piece;
                vl.spans.back().width += pw;
                vl.width += pw;
                return;
            }
        }
        vl.spans.push_back({piece, st, pw});
        vl.width += pw;
        vl.height = std::max<int>(vl.height, st.line_height);
        vl.ascent = std::max<int>(vl.ascent, st.ascent);
    };

    /* Split text into paragraphs separated by '\r' or '\n', preserving character offsets for style runs */
    size_t pos = 0;
    const size_t n = te.text.size();
    while (pos <= n) {
        size_t eol = pos;
        while (eol < n && te.text[eol] != '\r' && te.text[eol] != '\n') eol++;

        VisualLine cur_line;
        {
            const auto& st0 = te_style_at(te, pos);
            cur_line.height = std::max<int>(10, st0.line_height);
            cur_line.ascent = std::max<int>(8, st0.ascent);
        }

        size_t ci = pos;
        while (ci < eol) {
            /* Group whitespace or non-whitespace token (breaking at style run boundaries if needed) */
            bool is_ws = (te.text[ci] == ' ' || te.text[ci] == '\t');
            size_t tok_end = ci + 1;
            while (tok_end < eol && ((te.text[tok_end] == ' ' || te.text[tok_end] == '\t') == is_ws)) {
                tok_end++;
            }

            /* Measure token width across any style changes inside [ci, tok_end) */
            int tok_w = 0;
            {
                size_t p = ci;
                while (p < tok_end) {
                    const auto& st = te_style_at(te, p);
                    size_t seg_end = tok_end;
                    for (const auto& sr : te.styles) {
                        if (sr.start_char > p && sr.start_char < seg_end) {
                            seg_end = sr.start_char;
                            break;
                        }
                    }
                    tok_w += FontMgr_MeasureString(st.font_id, st.size, st.face, te.text.substr(p, seg_end - p));
                    p = seg_end;
                }
            }

            /* Wrap non-whitespace word to next line if it overflows dest_w */
            if (!is_ws && cur_line.width > 0 && cur_line.width + tok_w > dest_w) {
                lines.push_back(std::move(cur_line));
                cur_line = VisualLine{};
                const auto& st = te_style_at(te, ci);
                cur_line.height = std::max<int>(10, st.line_height);
                cur_line.ascent = std::max<int>(8, st.ascent);
            }

            /* Emit token spans */
            size_t p = ci;
            while (p < tok_end) {
                const auto& st = te_style_at(te, p);
                size_t seg_end = tok_end;
                for (const auto& sr : te.styles) {
                    if (sr.start_char > p && sr.start_char < seg_end) {
                        seg_end = sr.start_char;
                        break;
                    }
                }
                push_styled_piece(cur_line, te.text.substr(p, seg_end - p), st);
                p = seg_end;
            }
            ci = tok_end;
        }

        lines.push_back(std::move(cur_line));
        if (eol >= n) break;
        pos = eol + 1;
        if (pos < n && te.text[eol] == '\r' && te.text[pos] == '\n') pos++;
    }

    int total_h = 4;
    for (const auto& ln : lines) total_h += ln.height;
    te.prerendered.resize(dest_w, std::max(1, total_h), 0x00000000u);

    int y = 0;
    for (const auto& ln : lines) {
        int draw_x = 0;
        if (te.just == teJustCenter) draw_x = (dest_w - ln.width) / 2;
        else if (te.just == teJustRight) draw_x = dest_w - ln.width;
        if (draw_x < 0) draw_x = 0;
        int baseline_y = y + ln.ascent;
        for (const auto& sp : ln.spans) {
            int adv = 0;
            FontMgr_DrawString(te.prerendered, draw_x, baseline_y,
                               sp.style.font_id, sp.style.size, sp.style.face,
                               sp.style.color, sp.text, &adv);
            draw_x += adv;
        }
        y += ln.height;
    }
}

static void te_redraw(TextEditObj& te) {
    GrafPtr target = te.port ? te.port : thePort;
    auto* surf = QD_FindPortSurface(target);
    if (!surf) return;
    Rect r = te.view_rect;
    GrafPtr saved = thePort;
    SetPort(target);
    EraseRect(&r);

    if (te.has_styles) {
        if (te.prerender_dirty) te_rebuild_styled_prerender(te);
        int vx0 = std::max<int>(0, r.left);
        int vy0 = std::max<int>(0, r.top);
        int vx1 = std::min<int>(surf->image.width, r.right);
        int vy1 = std::min<int>(surf->image.height, r.bottom);
        int ox = te.dest_rect.left;
        int oy = te.dest_rect.top + te.scroll_y;
        for (int dy = vy0; dy < vy1; dy++) {
            int sy = dy - oy;
            if (sy < 0 || sy >= te.prerendered.height) continue;
            for (int dx = vx0; dx < vx1; dx++) {
                int sx = dx - ox;
                if (sx < 0 || sx >= te.prerendered.width) continue;
                uint32_t c = te.prerendered.get(sx, sy);
                if (RGBA_A(c) != 0) surf->image.blend(dx, dy, c);
            }
        }
    } else {
        Rect draw_r = te.dest_rect;
        draw_r.top += static_cast<short>(te.scroll_y);
        draw_r.bottom = std::max(draw_r.bottom, r.bottom);
        RGBColor frgb{};
        GetForeColor(&frgb);
        FontMgr_DrawWrapped(surf->image, draw_r, target ? target->txFont : 0,
                            target ? target->txSize : 12, target ? target->txFace : 0,
                            RGBColorToRGBA(frgb), te.just, te.text, false);
    }

    SetPort(saved);
    WM_MarkDirty();
}

TEHandle TENew(const Rect* destRect, const Rect* viewRect) {
    auto te = std::make_shared<TextEditObj>();
    te->handle = reinterpret_cast<TEHandle>(NewHandleClear(sizeof(TERec)));
    te->port = thePort;
    if (destRect) { te->dest_rect = *destRect; (*te->handle)->destRect = *destRect; }
    if (viewRect) { te->view_rect = *viewRect; (*te->handle)->viewRect = *viewRect; }
    (*te->handle)->lineHeight = 15;
    (*te->handle)->fontAscent = 12;
    (*te->handle)->hText = NewHandleClear(1);
    (*te->handle)->inPort = thePort;
    g_te_map[te->handle] = te;
    return te->handle;
}

TEHandle TEStylNew(const Rect* destRect, const Rect* viewRect) {
    return TENew(destRect, viewRect);
}

void TEDispose(TEHandle hTE) {
    if (!hTE) return;
    if ((*hTE)->hText) DisposeHandle((*hTE)->hText);
    g_te_map.erase(hTE);
    DisposeHandle(reinterpret_cast<Handle>(hTE));
}

void TEDelete(TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    auto& txt = it->second->text;
    size_t s = static_cast<size_t>(std::clamp<int>((*hTE)->selStart, 0, static_cast<int>(txt.size())));
    size_t e = static_cast<size_t>(std::clamp<int>((*hTE)->selEnd, static_cast<int>(s), static_cast<int>(txt.size())));
    if (e > s) {
        txt.erase(s, e - s);
    }
    (*hTE)->selEnd = static_cast<short>(s);
    (*hTE)->teLength = static_cast<short>(txt.size());
    (*hTE)->nLines = static_cast<short>(std::count(txt.begin(), txt.end(), '\r') +
                                        std::count(txt.begin(), txt.end(), '\n') + 1);
    if ((*hTE)->hText) {
        Mem_ReplaceHandleData((*hTE)->hText, txt.data(), txt.size());
    }
}

void TESetText(const void* text, SInt32 length, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    if (text && length > 0) {
        it->second->text.assign(static_cast<const char*>(text), static_cast<size_t>(length));
    } else {
        it->second->text.clear();
    }
    (*hTE)->teLength = static_cast<short>(it->second->text.size());
    (*hTE)->nLines = static_cast<short>(std::count(it->second->text.begin(), it->second->text.end(), '\r') +
                                        std::count(it->second->text.begin(), it->second->text.end(), '\n') + 1);
    if ((*hTE)->hText) {
        Mem_ReplaceHandleData((*hTE)->hText, it->second->text.data(), it->second->text.size());
    }
    /* Per Inside Macintosh: Text, TESetText updates the text buffer without drawing;
     * callers (e.g. textbox()) delete the Pascal length byte and call TEUpdate() next. */
}

void TEStylInsert(const void* text, SInt32 length, StScrpHandle hSt, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    auto& te = *it->second;
    size_t base_off = te.text.size();
    if (text && length > 0) {
        te.text.append(static_cast<const char*>(text), static_cast<size_t>(length));
    }
    te.has_styles = true;

    /* Parse Classic Mac big-endian StScrpRec (`styl` resource) */
    if (hSt && Mem_IsValidHandle(reinterpret_cast<Handle>(hSt))) {
        size_t ssz = Mem_GetHandleSize(reinterpret_cast<Handle>(hSt));
        if (ssz >= 2) {
            ByteReader r(*hSt, ssz);
            uint16_t nstyles = r.u16b();
            for (uint16_t i = 0; i < nstyles && r.remaining() >= 20; i++) {
                TeStyleRun sr;
                int32_t start_c = r.s32b();
                sr.start_char = base_off + static_cast<size_t>(std::max<int32_t>(0, start_c));
                sr.line_height = r.s16b();
                sr.ascent = r.s16b();
                sr.font_id = r.s16b();
                sr.face = r.u8();
                (void)r.u8(); /* filler */
                sr.size = r.s16b();
                if (sr.size <= 0) sr.size = 12;
                if (sr.line_height <= 0) sr.line_height = static_cast<int16_t>(sr.size + 4);
                if (sr.ascent <= 0) sr.ascent = static_cast<int16_t>(std::max<int>(8, sr.line_height - 3));
                uint16_t cr = r.u16b();
                uint16_t cg = r.u16b();
                uint16_t cb = r.u16b();
                sr.color = MakeRGBA(static_cast<uint8_t>(cr >> 8),
                                    static_cast<uint8_t>(cg >> 8),
                                    static_cast<uint8_t>(cb >> 8), 255);
                te.styles.push_back(sr);
            }
        }
    }
    te.prerender_dirty = true;
    (*hTE)->teLength = static_cast<short>(te.text.size());
    (*hTE)->nLines = static_cast<short>(std::count(te.text.begin(), te.text.end(), '\r') +
                                        std::count(te.text.begin(), te.text.end(), '\n') + 1);
    te_redraw(te);
}

void TESetSelect(SInt32 s, SInt32 e, TEHandle hTE) {
    if (!hTE) return;
    (*hTE)->selStart = static_cast<short>(s);
    (*hTE)->selEnd = static_cast<short>(e);
}

void TESetJust(short just, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    it->second->just = just;
    it->second->prerender_dirty = true;
    (*hTE)->just = just;
}

void TEScroll(short, short dv, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    it->second->scroll_y += dv;
    if (!it->second->has_styles) {
        te_redraw(*it->second);
    }
}

void TEUpdate(const Rect*, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    te_redraw(*it->second);
}

} // extern "C"
