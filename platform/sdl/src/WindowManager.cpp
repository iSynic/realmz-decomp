#include "WindowManagerInternal.h"
#include "AppIconData.hpp"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>

namespace realmz_sdl {

/* Ordered bottom-to-top (back = frontmost window) */
std::vector<std::shared_ptr<WindowObj>> g_windows;
std::unordered_map<WindowPtr, std::shared_ptr<WindowObj>> g_win_map;

bool g_caret_on = true;
uint64_t g_caret_toggle_ms = 0;

} // namespace realmz_sdl

using namespace realmz_sdl;

namespace {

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

} // namespace

namespace realmz_sdl {

std::shared_ptr<WindowObj> find_win(WindowPtr w) {
    auto it = g_win_map.find(w);
    return (it != g_win_map.end()) ? it->second : nullptr;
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

} // namespace realmz_sdl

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
    if (SDL_Surface* icon = SDL_CreateSurfaceFrom(
            kAppIconWidth, kAppIconHeight, SDL_PIXELFORMAT_RGBA32,
            const_cast<uint8_t*>(kAppIconRGBA), kAppIconWidth * 4)) {
        SDL_SetWindowIcon(g_sdl_win, icon);
        SDL_DestroySurface(icon);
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

    /* Only write each global pixel (gx, gy) into the TOPMOST visible window covering it,
     * matching Classic Mac physical screenBits semantics so hidden windows underneath
     * (such as gWindow behind look) are never polluted by warn()/flashmessage() restores. */
    int base_mode = mode & 0x3F;
    for (int y = 0; y < dh; y++) {
        int gy = global_dst_r.top + y;
        int sy = src_r.top + (y * sh) / dh;
        if (sy < 0 || sy >= src.height) continue;
        for (int x = 0; x < dw; x++) {
            int gx = global_dst_r.left + x;
            int sx = src_r.left + (x * sw) / dw;
            if (sx < 0 || sx >= src.width) continue;

            uint32_t sc = src.get(sx, sy);
            if (RGBA_A(sc) == 0) continue;
            if (base_mode == 36 /* transparent */ && (sc & 0xFFFFFF00u) == (bg_col & 0xFFFFFF00u)) continue;
            if (base_mode == 1 /* srcOr */ && (sc & 0xFFFFFF00u) == 0xFFFFFF00u) continue;
            if (base_mode == 1 && (sc & 0xFFFFFF00u) == 0x00000000u) sc = fg_col;
            sc |= 0x000000FFu;

            for (auto it = g_windows.rbegin(); it != g_windows.rend(); ++it) {
                auto& win = *it;
                if (!win->visible || !win->surface) continue;
                const Rect& wb = win->surface->bounds;
                if (gx >= wb.left && gx < wb.right && gy >= wb.top && gy < wb.bottom) {
                    win->surface->image.set(gx - wb.left, gy - wb.top, sc);
                    break;
                }
            }
        }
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

bool WM_HandleClickInWindow(WindowPtr, Point) { return false; }

extern "C" {

void InitWindows(void) { WM_Init(); }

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
        if (it->item_handle) {
            g_ditem_map.erase(it->item_handle);
            if (!it->control) {
                DisposeHandle(it->item_handle);
            }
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
    win->surface->bounds.right = static_cast<short>(win->surface->bounds.left + win->surface->image.width);
    win->surface->bounds.bottom = static_cast<short>(win->surface->bounds.top + win->surface->image.height);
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
    return static_cast<short>(w ? inContent : inDesk);
}

} // extern "C"
