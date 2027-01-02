#include "ToolboxState.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <unordered_map>

namespace {

struct MenuObj {
    MenuHandle handle = nullptr;
    DecodedMenu data;
};

struct MenuBarObj {
    std::vector<std::shared_ptr<MenuObj>> menus;
    std::vector<std::shared_ptr<MenuObj>> submenus;
};

std::unordered_map<int16_t, std::shared_ptr<MenuObj>> g_menus_by_res_id;
std::unordered_map<MenuHandle, std::shared_ptr<MenuObj>> g_menus_by_handle;
std::unordered_map<Handle, std::shared_ptr<MenuBarObj>> g_mbars;
std::shared_ptr<MenuBarObj> g_cur_mbar;

/* Active dropdown tracking state (for in-window rendering) */
bool g_tracking = false;
int g_open_menu_idx = -1;
int g_hover_item_idx = -1; /* 0-based; -2 = scroll up arrow, -3 = scroll down arrow */
int g_menu_scroll_y = 0;   /* pixel scroll offset for tall dropdowns */
int g_open_sub_id = 0;
int g_hover_sub_idx = -1;
short g_hilited_menu_id = 0;

/* Popup menu tracking state */
std::shared_ptr<MenuObj> g_popup_menu;
Rect g_popup_rect = {0, 0, 0, 0};
int g_popup_hover = -1;
int g_popup_scroll_y = 0;
int g_popup_max_scroll = 0;

constexpr int kMenuBarH = 20;
constexpr int kItemH = 18;
constexpr int kIconItemH = 24;
constexpr int kScrollArrowH = 14;
constexpr char kSubmenuCmd = 0x1B;

/* Built-in cross-platform Port menu IDs (never collide with Realmz's 128..239) */
constexpr int16_t kPortMenuId = 245;
constexpr int16_t kPortFilterSubId = 240;
constexpr int16_t kPortScaleSubId = 241;
constexpr int16_t kPortGammaSubId = 242;

std::shared_ptr<MenuObj> make_port_menu() {
    auto obj = std::make_shared<MenuObj>();
    obj->data.menu_id = kPortMenuId;
    obj->data.title = "Port";
    obj->data.enabled = true;

    auto add = [&](const char* name, char key_eq, uint8_t mark, bool checked, bool enabled = true) {
        DecodedMenuItem it;
        it.name = name;
        it.key_equiv = key_eq;
        it.mark_char = static_cast<char>(mark);
        it.checked = checked;
        it.enabled = enabled;
        obj->data.items.push_back(std::move(it));
    };
    add("Filter", kSubmenuCmd, static_cast<uint8_t>(kPortFilterSubId), false);
    add("Scale", kSubmenuCmd, static_cast<uint8_t>(kPortScaleSubId), false);
    add("Lock Aspect Ratio", 0, WM_IsAspectLocked() ? 18 : 0, WM_IsAspectLocked());
    add("-", 0, 0, false, false);
    add("Color Correction", kSubmenuCmd, static_cast<uint8_t>(kPortGammaSubId), false);
    return obj;
}

std::shared_ptr<MenuObj> make_port_submenu(int16_t sub_id) {
    auto obj = std::make_shared<MenuObj>();
    obj->data.menu_id = sub_id;
    obj->data.enabled = true;
    auto add = [&](const char* name, bool checked, bool enabled = true) {
        DecodedMenuItem it;
        it.name = name;
        it.checked = checked;
        it.mark_char = checked ? 18 : 0;
        it.enabled = enabled;
        obj->data.items.push_back(std::move(it));
    };
    if (sub_id == kPortFilterSubId) {
        auto fm = WM_GetFilterMode();
        add("Pixel Art", fm == PortFilterMode::PIXEL_ART);
        add("Linear", fm == PortFilterMode::LINEAR);
        add("Nearest", fm == PortFilterMode::NEAREST);
        return obj;
    }
    if (sub_id == kPortScaleSubId) {
        int idx = WM_GetMatchingScalePresetIndex();
        bool fs = WM_IsFullscreen();
        add("1x (Default)", !fs && idx == 0);
        add("1.5x", !fs && idx == 1);
        add("2x", !fs && idx == 2);
        add("2.5x", !fs && idx == 3);
        add("3x", !fs && idx == 4);
        add("-", false, false);
        add("Fullscreen (F11)", fs);
        return obj;
    }
    if (sub_id == kPortGammaSubId) {
        int gi = WM_GetGammaIndex();
        add("Off", gi == 0);
        add("2.0", gi == 1);
        add("2.2", gi == 2);
        add("2.59 (SheepShaver)", gi == 3);
        return obj;
    }
    return nullptr;
}

bool handle_port_menu_choice(int16_t menu_id, int item_1based) {
    if (menu_id == kPortMenuId) {
        if (item_1based == 3) {
            WM_SetAspectLocked(!WM_IsAspectLocked());
        }
        return true;
    }
    if (menu_id == kPortFilterSubId) {
        if (item_1based == 1) WM_SetFilterMode(PortFilterMode::PIXEL_ART);
        else if (item_1based == 2) WM_SetFilterMode(PortFilterMode::LINEAR);
        else if (item_1based == 3) WM_SetFilterMode(PortFilterMode::NEAREST);
        return true;
    }
    if (menu_id == kPortScaleSubId) {
        static const float kScales[5] = {1.0f, 1.5f, 2.0f, 2.5f, 3.0f};
        if (item_1based >= 1 && item_1based <= 5) {
            WM_ApplyScalePreset(kScales[item_1based - 1]);
        } else if (item_1based == 7) {
            WM_ToggleFullscreen();
        }
        return true;
    }
    if (menu_id == kPortGammaSubId) {
        if (item_1based >= 1 && item_1based <= 4) {
            WM_SetGammaIndex(item_1based - 1);
        }
        return true;
    }
    return false;
}

std::shared_ptr<MenuObj> load_or_get_menu(short res_id) {
    auto it = g_menus_by_res_id.find(res_id);
    if (it != g_menus_by_res_id.end()) return it->second;

    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x4D454E55u /* 'MENU' */, res_id, raw)) return nullptr;
    auto obj = std::make_shared<MenuObj>();
    if (!DecodeMENU(raw.data(), raw.size(), obj->data)) return nullptr;

    obj->handle = reinterpret_cast<MenuHandle>(NewHandleClear(sizeof(MenuInfo)));
    (*obj->handle)->menuID = obj->data.menu_id;
    StdToPStr((*obj->handle)->menuData, obj->data.title);

    g_menus_by_res_id[res_id] = obj;
    g_menus_by_handle[obj->handle] = obj;
    return obj;
}

std::shared_ptr<MenuObj> find_submenu(int16_t sub_id) {
    if (sub_id == kPortFilterSubId || sub_id == kPortScaleSubId || sub_id == kPortGammaSubId) {
        return make_port_submenu(sub_id);
    }
    if (g_cur_mbar) {
        for (const auto& sm : g_cur_mbar->submenus) {
            if (sm->data.menu_id == sub_id) return sm;
        }
    }
    auto it = g_menus_by_res_id.find(sub_id);
    return (it != g_menus_by_res_id.end()) ? it->second : nullptr;
}

struct MenuTitleBox {
    int x0, x1;
    std::shared_ptr<MenuObj> menu;
};

std::vector<MenuTitleBox> compute_bar_layout() {
    std::vector<MenuTitleBox> boxes;
    if (!g_cur_mbar) return boxes;
    int x = 8;
    for (const auto& m : g_cur_mbar->menus) {
        std::string label = m->data.title;
        if (label.empty() || (label.size() == 1 && (static_cast<unsigned char>(label[0]) < 0x20 ||
                                                    static_cast<unsigned char>(label[0]) == 0xF0))) {
            label = "Info"; /* Classic Mac Apple glyph */
        }
        int tw = FontMgr_MeasureString(0, 12, bold, label);
        int w = std::max(28, tw + 14);
        boxes.push_back({x, x + w, m});
        x += w;
    }
    /* Append cross-platform Port menu on the right side of the menu bar */
    auto pm = make_port_menu();
    int pw = std::max(36, FontMgr_MeasureString(0, 12, bold, pm->data.title) + 14);
    boxes.push_back({x, x + pw, pm});
    return boxes;
}

int item_row_height(const DecodedMenuItem& it) {
    if (!it.name.empty() && it.name[0] == '-') return 8;
    return (it.icon_id > 0) ? kIconItemH : kItemH;
}

struct MenuLayout {
    Rect rect;
    int content_h = 0;
    int max_scroll = 0;
    bool scrollable = false;
};

std::string format_menu_shortcut(char key_equiv) {
    char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(key_equiv)));
#ifdef __APPLE__
    return std::string("Cmd+") + ch;
#else
    return std::string("Ctrl+") + ch;
#endif
}

MenuLayout compute_menu_layout(const DecodedMenu& m, int left, int top, int screen_w, int screen_h) {
    int max_w = 110;
    int total_h = 4;
    for (const auto& it : m.items) {
        total_h += item_row_height(it);
        int w = 24 + FontMgr_MeasureString(0, 12, 0, it.name) + 16;
        if (it.icon_id > 0) w += 24;
        if (it.key_equiv && it.key_equiv != kSubmenuCmd) {
            w += FontMgr_MeasureString(1, 11, 0, format_menu_shortcut(it.key_equiv)) + 18;
        }
        if (it.key_equiv == kSubmenuCmd) w += 18;
        if (w > max_w) max_w = w;
    }
    if (left + max_w > screen_w - 2) left = std::max(2, screen_w - 2 - max_w);
    int max_avail_h = std::max(kItemH * 4, screen_h - kMenuBarH - 2);
    MenuLayout lay;
    lay.content_h = total_h - 4;
    if (total_h > max_avail_h) {
        lay.scrollable = true;
        top = kMenuBarH;
        int rect_h = max_avail_h;
        lay.rect = {static_cast<short>(top), static_cast<short>(left),
                    static_cast<short>(top + rect_h), static_cast<short>(left + max_w)};
        int inner_h = rect_h - 4;
        lay.max_scroll = std::max(0, lay.content_h - inner_h);
    } else {
        if (top + total_h > screen_h - 2) top = std::max(kMenuBarH, screen_h - 2 - total_h);
        lay.rect = {static_cast<short>(top), static_cast<short>(left),
                    static_cast<short>(top + total_h), static_cast<short>(left + max_w)};
        lay.scrollable = false;
        lay.max_scroll = 0;
    }
    return lay;
}

Rect compute_menu_rect(const DecodedMenu& m, int left, int top, int screen_w, int screen_h) {
    return compute_menu_layout(m, left, top, screen_w, screen_h).rect;
}

int hit_test_menu_items(const DecodedMenu& m, const Rect& r, Point pt,
                        int scroll_y = 0, int max_scroll = 0, int* out_item_top = nullptr) {
    if (!PtInRect(pt, &r)) return -1;
    bool has_up = (max_scroll > 0 && scroll_y > 0);
    bool has_dn = (max_scroll > 0 && scroll_y < max_scroll);
    int vis_top = r.top + 2 + (has_up ? kScrollArrowH : 0);
    int vis_bot = r.bottom - 2 - (has_dn ? kScrollArrowH : 0);
    if (has_up && pt.v < vis_top) return -2;
    if (has_dn && pt.v >= vis_bot) return -3;
    int y = r.top + 2 - scroll_y;
    for (size_t i = 0; i < m.items.size(); i++) {
        int h = item_row_height(m.items[i]);
        if (pt.v >= y && pt.v < y + h && y + h > vis_top && y < vis_bot) {
            if (out_item_top) *out_item_top = y;
            return static_cast<int>(i);
        }
        y += h;
    }
    return -1;
}

void draw_menu_popup(ImageRGBA& dst, const DecodedMenu& m, const Rect& r, int hover_idx, float s,
                     int scroll_y = 0, int max_scroll = 0) {
    auto S = [s](float v) -> int { return static_cast<int>(std::lround(v * s)); };
    int rl = S(static_cast<float>(r.left));
    int rt = S(static_cast<float>(r.top));
    int rr = S(static_cast<float>(r.right));
    int rb = S(static_cast<float>(r.bottom));
    int w = rr - rl, h = rb - rt;
    if (w <= 0 || h <= 0) return;

    int bw = std::max(1, S(1.0f));
    int sh = std::max(2, S(2.0f));

    /* Drop shadow */
    dst.fill_rect(rl + sh, rt + sh, w, h, 0x00000088u);
    /* White background + crisp border */
    dst.fill_rect(rl, rt, w, h, 0xFFFFFFFFu);
    dst.fill_rect(rl, rt, w, bw, 0x000000FFu);
    dst.fill_rect(rl, rb - bw, w, bw, 0x000000FFu);
    dst.fill_rect(rl, rt, bw, h, 0x000000FFu);
    dst.fill_rect(rr - bw, rt, bw, h, 0x000000FFu);

    bool has_up = (max_scroll > 0 && scroll_y > 0);
    bool has_dn = (max_scroll > 0 && scroll_y < max_scroll);
    int vis_top = r.top + 2 + (has_up ? kScrollArrowH : 0);
    int vis_bot = r.bottom - 2 - (has_dn ? kScrollArrowH : 0);

    int ly = r.top + 2 - scroll_y;
    for (size_t i = 0; i < m.items.size(); i++) {
        const auto& it = m.items[i];
        int rh = item_row_height(it);
        if (ly < vis_top || ly + rh > vis_bot) {
            ly += rh;
            continue;
        }
        int py0 = S(static_cast<float>(ly));
        int py1 = S(static_cast<float>(ly + rh));
        int prh = std::max(1, py1 - py0);
        bool is_sep = (!it.name.empty() && it.name[0] == '-');
        bool is_sub = (it.key_equiv == kSubmenuCmd && it.mark_char != 0);
        bool active = it.enabled && !is_sep;
        bool hi = (static_cast<int>(i) == hover_idx && active);

        if (is_sep) {
            dst.fill_rect(rl + bw + 2, py0 + prh / 2, w - (bw + 2) * 2, bw, 0xAAAAAAFFu);
            ly += rh;
            continue;
        }
        if (hi) {
            dst.fill_rect(rl + bw, py0, w - bw * 2, prh, 0x000080FFu);
        }

        uint32_t fg = hi ? 0xFFFFFFFFu : (active ? 0x000000FFu : 0x888888FFu);

        /* Checkmark or diamond mark (0x13) */
        if (it.checked || (!is_sub && it.mark_char != 0)) {
            int cx = S(static_cast<float>(r.left + 8));
            int cy = py0 + prh / 2;
            int rad = std::max(3, S(3.0f));
            if (it.mark_char == 19) {
                for (int dy = -rad; dy <= rad; dy++) {
                    int sp = rad - std::abs(dy);
                    dst.hline(cx - sp, cx + sp, cy + dy, fg);
                }
            } else {
                /* Crisp scaled checkmark */
                int t = std::max(1, S(1.2f));
                for (int k = 0; k <= rad; k++) {
                    dst.fill_rect(cx - rad + k, cy + (k * 2) / 3, t, t, fg);
                }
                for (int k = 0; k <= rad + 1; k++) {
                    dst.fill_rect(cx + k, cy + (rad * 2) / 3 - k, t, t, fg);
                }
            }
        }

        int ltx = r.left + 16;
        if (it.icon_id > 0) {
            if (const ImageRGBA* ic = QD_GetCIconImage(it.icon_id)) {
                int iw = std::min(20, ic->width), ih = std::min(20, ic->height);
                Rect sr = {0, 0, static_cast<short>(ic->height), static_cast<short>(ic->width)};
                Rect dr = {
                    static_cast<short>(S(static_cast<float>(ly + (rh - ih) / 2))),
                    static_cast<short>(S(static_cast<float>(ltx))),
                    static_cast<short>(S(static_cast<float>(ly + (rh - ih) / 2 + ih))),
                    static_cast<short>(S(static_cast<float>(ltx + iw)))
                };
                QD_BlitRGBA(dst, *ic, sr, dr, srcCopy, 0x000000FFu, 0xFFFFFFFFu);
            }
            ltx += 24;
        }

        FontMgr_DrawStringHiDPI(dst, static_cast<float>(ltx) * s, static_cast<float>(ly + rh - 5) * s,
                                1, 12.0f * s, 0, fg, it.name);

        if (is_sub) {
            int ax = S(static_cast<float>(r.right - 10));
            int ay = py0 + prh / 2;
            int ar = std::max(3, S(3.5f));
            for (int d = 0; d <= ar; d++) dst.vline(ax + d, ay - (ar - d), ay + (ar - d), fg);
        } else if (it.key_equiv) {
            std::string sc = format_menu_shortcut(it.key_equiv);
            int sw = FontMgr_MeasureStringHiDPI(1, 11.0f * s, 0, sc);
            FontMgr_DrawStringHiDPI(dst, static_cast<float>(rr - sw - S(8.0f)),
                                    static_cast<float>(ly + rh - 5) * s, 1, 11.0f * s, 0, fg, sc);
        }

        ly += rh;
    }

    /* Classic Mac scroll indicator bars (▲ / ▼) when dropdown overflows screen height */
    if (has_up) {
        int ay0 = rt + bw;
        int ay1 = S(static_cast<float>(vis_top));
        bool ahi = (hover_idx == -2);
        dst.fill_rect(rl + bw, ay0, w - bw * 2, std::max(1, ay1 - ay0), ahi ? 0x000080FFu : 0xF0F0F0FFu);
        dst.fill_rect(rl + bw, ay1 - bw, w - bw * 2, bw, 0xCCCCCCFFu);
        uint32_t afg = ahi ? 0xFFFFFFFFu : 0x222222FFu;
        int cx = (rl + rr) / 2;
        int ar = std::max(3, S(4.0f));
        int cy = (ay0 + ay1) / 2 - ar / 2;
        for (int d = 0; d <= ar; d++) dst.hline(cx - d, cx + d, cy + d, afg);
    }
    if (has_dn) {
        int ay0 = S(static_cast<float>(vis_bot));
        int ay1 = rb - bw;
        bool ahi = (hover_idx == -3);
        dst.fill_rect(rl + bw, ay0, w - bw * 2, std::max(1, ay1 - ay0), ahi ? 0x000080FFu : 0xF0F0F0FFu);
        dst.fill_rect(rl + bw, ay0, w - bw * 2, bw, 0xCCCCCCFFu);
        uint32_t afg = ahi ? 0xFFFFFFFFu : 0x222222FFu;
        int cx = (rl + rr) / 2;
        int ar = std::max(3, S(4.0f));
        int cy = (ay0 + ay1) / 2 + ar / 2;
        for (int d = 0; d <= ar; d++) dst.hline(cx - d, cx + d, cy - d, afg);
    }
}

} // namespace

void Menu_Init() {}

bool Menu_IsTracking() { return g_tracking || g_popup_menu != nullptr; }

bool Menu_PointInBar(Point global_pt) {
    return (global_pt.v >= 0 && global_pt.v < kMenuBarH);
}

void Menu_RenderOverlay(ImageRGBA& screen, float dpi_scale) {
    float s = (dpi_scale > 0.5f) ? dpi_scale : 1.0f;
    auto S = [s](float v) -> int { return static_cast<int>(std::lround(v * s)); };
    int bar_h = S(static_cast<float>(kMenuBarH));
    int bw = std::max(1, S(1.0f));
    int sw_log = 800, sh_log = 600;
    WM_GetLogicalSize(sw_log, sh_log);

    /* Crisp native-DPI menu bar background */
    screen.fill_rect(0, 0, screen.width, std::max(1, bar_h - bw), 0xFFFFFFFFu);
    screen.fill_rect(0, std::max(0, bar_h - bw), screen.width, bw, 0x000000FFu);

    auto boxes = compute_bar_layout();
    for (size_t i = 0; i < boxes.size(); i++) {
        const auto& b = boxes[i];
        bool active_hi = (g_tracking && static_cast<int>(i) == g_open_menu_idx) ||
                         (g_hilited_menu_id != 0 && b.menu->data.menu_id == g_hilited_menu_id);
        int bx0 = S(static_cast<float>(b.x0));
        int bx1 = S(static_cast<float>(b.x1));
        if (active_hi) {
            screen.fill_rect(bx0, 0, std::max(1, bx1 - bx0), std::max(1, bar_h - bw), 0x000080FFu);
        }
        uint32_t fg = active_hi ? 0xFFFFFFFFu : (b.menu->data.enabled ? 0x000000FFu : 0x888888FFu);
        std::string label = b.menu->data.title;
        if (label.empty() || (label.size() == 1 && (static_cast<unsigned char>(label[0]) < 0x20 ||
                                                    static_cast<unsigned char>(label[0]) == 0xF0))) label = "Info";
        FontMgr_DrawStringHiDPI(screen, static_cast<float>(b.x0 + 7) * s, 14.0f * s,
                                0, 12.0f * s, bold, fg, label);
    }

    /* Draw active dropdown + optional hierarchical submenu */
    if (g_tracking && g_open_menu_idx >= 0 && g_open_menu_idx < static_cast<int>(boxes.size())) {
        const auto& b = boxes[g_open_menu_idx];
        MenuLayout lay = compute_menu_layout(b.menu->data, b.x0, kMenuBarH, sw_log, sh_log);
        int sy = std::clamp(g_menu_scroll_y, 0, lay.max_scroll);
        draw_menu_popup(screen, b.menu->data, lay.rect, g_hover_item_idx, s, sy, lay.max_scroll);

        if (g_open_sub_id != 0) {
            if (auto sub = find_submenu(static_cast<int16_t>(g_open_sub_id))) {
                int y = lay.rect.top + 2 - sy;
                for (int j = 0; j < g_hover_item_idx && j < static_cast<int>(b.menu->data.items.size()); j++) {
                    y += item_row_height(b.menu->data.items[j]);
                }
                Rect sr = compute_menu_rect(sub->data, lay.rect.right - 2, y, sw_log, sh_log);
                draw_menu_popup(screen, sub->data, sr, g_hover_sub_idx, s);
            }
        }
    }

    if (g_popup_menu) {
        draw_menu_popup(screen, g_popup_menu->data, g_popup_rect, g_popup_hover, s,
                        g_popup_scroll_y, g_popup_max_scroll);
    }
}

SInt32 Menu_TrackBar(Point start_pt) {
    auto boxes = compute_bar_layout();
    if (boxes.empty()) return 0;

    int sw = 800, sh = 600;
    WM_GetLogicalSize(sw, sh);

    g_tracking = true;
    g_open_menu_idx = -1;
    g_hover_item_idx = -1;
    g_menu_scroll_y = 0;
    g_open_sub_id = 0;
    g_hover_sub_idx = -1;
    Event_ConsumeMenuWheelY();
    Event_ConsumeMenuNavKey();

    for (size_t i = 0; i < boxes.size(); i++) {
        if (start_pt.h >= boxes[i].x0 && start_pt.h < boxes[i].x1 && boxes[i].menu->data.enabled) {
            g_open_menu_idx = static_cast<int>(i);
            break;
        }
    }
    if (g_open_menu_idx < 0) {
        g_tracking = false;
        return 0;
    }

    WM_MarkDirty();
    WM_Present(true);

    /* Support both classic press-drag-release AND modern click-open-click-select! */
    bool released_in_bar = false;
    bool was_down = Event_IsButtonDown();
    uint64_t last_auto_scroll_ms = 0;
    long chosen = 0;

    while (!Event_ShouldQuit()) {
        Event_PumpSDL(8);
        Point pt = Event_GetGlobalMouse();
        bool down = Event_IsButtonDown();

        /* Switching menu bar titles on hover */
        if (pt.v >= 0 && pt.v < kMenuBarH) {
            for (size_t i = 0; i < boxes.size(); i++) {
                if (pt.h >= boxes[i].x0 && pt.h < boxes[i].x1 && boxes[i].menu->data.enabled) {
                    if (g_open_menu_idx != static_cast<int>(i)) {
                        g_open_menu_idx = static_cast<int>(i);
                        g_hover_item_idx = -1;
                        g_menu_scroll_y = 0;
                        g_open_sub_id = 0;
                        g_hover_sub_idx = -1;
                        WM_MarkDirty();
                    }
                    break;
                }
            }
        }

        const auto& b = boxes[g_open_menu_idx];
        MenuLayout lay = compute_menu_layout(b.menu->data, b.x0, kMenuBarH, sw, sh);
        const Rect& mr = lay.rect;

        /* Mouse wheel & keyboard navigation for tall scrollable dropdowns */
        int nav_key = Event_ConsumeMenuNavKey();
        if (nav_key == 5) { /* Escape closes menu */
            chosen = 0;
            break;
        }
        int wheel_y = Event_ConsumeMenuWheelY();
        int scroll_delta = 0;
        if (wheel_y != 0) scroll_delta -= wheel_y * kItemH * 3;
        if (nav_key == 1) scroll_delta -= kItemH;
        else if (nav_key == 2) scroll_delta += kItemH;
        else if (nav_key == 3) scroll_delta -= kItemH * 10;
        else if (nav_key == 4) scroll_delta += kItemH * 10;
        if (scroll_delta != 0 && lay.max_scroll > 0) {
            int next_sy = std::clamp(g_menu_scroll_y + scroll_delta, 0, lay.max_scroll);
            if (next_sy != g_menu_scroll_y) {
                g_menu_scroll_y = next_sy;
                WM_MarkDirty();
            }
        }
        g_menu_scroll_y = std::clamp(g_menu_scroll_y, 0, lay.max_scroll);

        /* Check submenu hover first if open */
        bool in_sub = false;
        if (g_open_sub_id != 0) {
            if (auto sub = find_submenu(static_cast<int16_t>(g_open_sub_id))) {
                int y = mr.top + 2 - g_menu_scroll_y;
                for (int j = 0; j < g_hover_item_idx && j < static_cast<int>(b.menu->data.items.size()); j++) {
                    y += item_row_height(b.menu->data.items[j]);
                }
                Rect sr = compute_menu_rect(sub->data, mr.right - 2, y, sw, sh);
                int shover = hit_test_menu_items(sub->data, sr, pt);
                if (PtInRect(pt, &sr)) {
                    in_sub = true;
                    if (shover != g_hover_sub_idx) {
                        g_hover_sub_idx = shover;
                        WM_MarkDirty();
                    }
                } else if (g_hover_sub_idx != -1) {
                    g_hover_sub_idx = -1;
                    WM_MarkDirty();
                }
            }
        }

        if (!in_sub) {
            int hover = hit_test_menu_items(b.menu->data, mr, pt, g_menu_scroll_y, lay.max_scroll);
            if (hover != g_hover_item_idx) {
                g_hover_item_idx = hover;
                g_hover_sub_idx = -1;
                if (hover >= 0 && hover < static_cast<int>(b.menu->data.items.size()) &&
                    b.menu->data.items[hover].key_equiv == kSubmenuCmd &&
                    b.menu->data.items[hover].enabled) {
                    g_open_sub_id = static_cast<uint8_t>(b.menu->data.items[hover].mark_char);
                } else {
                    g_open_sub_id = 0;
                }
                WM_MarkDirty();
            }
            /* Classic Mac OS hover-at-arrow auto-scroll */
            if ((hover == -2 || hover == -3) && lay.max_scroll > 0) {
                uint64_t now_ms = SDL_GetTicks();
                if (now_ms - last_auto_scroll_ms >= 50) {
                    int next_sy = std::clamp(g_menu_scroll_y + (hover == -3 ? kItemH : -kItemH), 0, lay.max_scroll);
                    if (next_sy != g_menu_scroll_y) {
                        g_menu_scroll_y = next_sy;
                        WM_MarkDirty();
                    }
                    last_auto_scroll_ms = now_ms;
                }
            }
        }

        WM_Present();

        /* Mouse release / second click completes selection */
        if (was_down && !down) {
            if (pt.v >= 0 && pt.v < kMenuBarH && !released_in_bar) {
                /* User clicked a menu title and released -> keep menu open for click-select! */
                released_in_bar = true;
            } else if ((g_hover_item_idx == -2 || g_hover_item_idx == -3) && lay.max_scroll > 0) {
                /* Clicking a scroll arrow bar scrolls without dismissing the menu */
                int step = (g_hover_item_idx == -3 ? 3 : -3) * kItemH;
                g_menu_scroll_y = std::clamp(g_menu_scroll_y + step, 0, lay.max_scroll);
                released_in_bar = true;
                WM_MarkDirty();
            } else {
                if (g_open_sub_id != 0 && g_hover_sub_idx >= 0) {
                    if (auto sub = find_submenu(static_cast<int16_t>(g_open_sub_id))) {
                        if (g_hover_sub_idx < static_cast<int>(sub->data.items.size()) &&
                            sub->data.items[g_hover_sub_idx].enabled) {
                            chosen = (static_cast<long>(sub->data.menu_id) << 16) | (g_hover_sub_idx + 1);
                        }
                    }
                } else if (g_hover_item_idx >= 0 && g_hover_item_idx < static_cast<int>(b.menu->data.items.size())) {
                    const auto& it = b.menu->data.items[g_hover_item_idx];
                    if (it.enabled && it.key_equiv != kSubmenuCmd && (it.name.empty() || it.name[0] != '-')) {
                        chosen = (static_cast<long>(b.menu->data.menu_id) << 16) | (g_hover_item_idx + 1);
                    }
                }
                break;
            }
        }
        was_down = down;
    }

    g_tracking = false;
    g_open_menu_idx = -1;
    g_hover_item_idx = -1;
    g_menu_scroll_y = 0;
    g_open_sub_id = 0;
    g_hover_sub_idx = -1;
    WM_MarkDirty();
    WM_Present(true);

    if (chosen != 0) {
        int16_t mid = static_cast<int16_t>((chosen >> 16) & 0xFFFF);
        int item = static_cast<int>(chosen & 0xFFFF);
        if (handle_port_menu_choice(mid, item)) {
            return 0; /* Handled internally by SDL port layer */
        }
    }
    return chosen;
}

SInt32 Menu_FindKeyEquivalent(char ch) {
    if (!g_cur_mbar || !ch) return 0;
    char u = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    auto scan = [&](const std::vector<std::shared_ptr<MenuObj>>& list) -> long {
        for (const auto& m : list) {
            if (!m->data.enabled) continue;
            for (size_t i = 0; i < m->data.items.size(); i++) {
                const auto& it = m->data.items[i];
                if (!it.enabled || it.key_equiv == 0 || it.key_equiv == kSubmenuCmd) continue;
                if (std::toupper(static_cast<unsigned char>(it.key_equiv)) == u) {
                    return (static_cast<long>(m->data.menu_id) << 16) | static_cast<long>(i + 1);
                }
            }
        }
        return 0;
    };
    long r = scan(g_cur_mbar->menus);
    return r ? r : scan(g_cur_mbar->submenus);
}

extern "C" {

void InitMenus(void) { Menu_Init(); }

Handle GetNewMBar(short menuBarID) {
    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x4D424152u /* 'MBAR' */, menuBarID, raw)) return nullptr;
    if (raw.size() < 2) return nullptr;
    ByteReader r(raw.data(), raw.size());
    uint16_t count = r.u16b();

    auto mb = std::make_shared<MenuBarObj>();
    for (uint16_t i = 0; i < count && r.remaining() >= 2; i++) {
        short mid = r.s16b();
        if (auto m = load_or_get_menu(mid)) {
            mb->menus.push_back(m);
        }
    }
    Handle h = NewHandleClear(4);
    g_mbars[h] = mb;
    return h;
}

void SetMenuBar(Handle menuList) {
    auto it = g_mbars.find(menuList);
    if (it != g_mbars.end()) {
        g_cur_mbar = it->second;
        WM_MarkDirty();
    }
}

void DrawMenuBar(void) {
    WM_MarkDirty();
    WM_Present();
}

MenuHandle GetMenu(short resourceID) {
    auto m = load_or_get_menu(resourceID);
    return m ? m->handle : nullptr;
}

} // extern "C"

void Menu_OnHandleDisposed(Handle h) {
    g_mbars.erase(h);
    MenuHandle mh = reinterpret_cast<MenuHandle>(h);
    auto it = g_menus_by_handle.find(mh);
    if (it == g_menus_by_handle.end()) return;
    auto obj = it->second;
    g_menus_by_handle.erase(it);
    for (auto rit = g_menus_by_res_id.begin(); rit != g_menus_by_res_id.end(); ) {
        if (rit->second == obj) rit = g_menus_by_res_id.erase(rit);
        else ++rit;
    }
}

extern "C" {

MenuHandle GetMHandle(short menuID) {
    if (g_cur_mbar) {
        for (const auto& m : g_cur_mbar->menus) {
            if (m->data.menu_id == menuID) return m->handle;
        }
        for (const auto& m : g_cur_mbar->submenus) {
            if (m->data.menu_id == menuID) return m->handle;
        }
    }
    return nullptr;
}

void InsertMenu(MenuHandle theMenu, short beforeID) {
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end() || !g_cur_mbar) return;
    if (beforeID == -1) {
        for (auto& sm : g_cur_mbar->submenus) {
            if (sm->data.menu_id == it->second->data.menu_id) {
                sm = it->second;
                return;
            }
        }
        g_cur_mbar->submenus.push_back(it->second);
    } else {
        for (const auto& m : g_cur_mbar->menus) {
            if (m->data.menu_id == it->second->data.menu_id) return;
        }
        if (beforeID > 0) {
            auto pos = std::find_if(g_cur_mbar->menus.begin(), g_cur_mbar->menus.end(),
                [beforeID](const std::shared_ptr<MenuObj>& m) { return m->data.menu_id == beforeID; });
            g_cur_mbar->menus.insert(pos, it->second);
        } else {
            g_cur_mbar->menus.push_back(it->second);
        }
        WM_MarkDirty();
    }
}

void DeleteMenu(short menuID) {
    if (!g_cur_mbar) return;
    auto rem = [&](std::vector<std::shared_ptr<MenuObj>>& vec) {
        vec.erase(std::remove_if(vec.begin(), vec.end(),
            [&](const std::shared_ptr<MenuObj>& m) { return m->data.menu_id == menuID; }),
            vec.end());
    };
    rem(g_cur_mbar->menus);
    rem(g_cur_mbar->submenus);
    WM_MarkDirty();
}

void DelMenuItem(MenuHandle theMenu, short item) {
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end()) return;
    if (item >= 1 && item <= static_cast<short>(it->second->data.items.size())) {
        it->second->data.items.erase(it->second->data.items.begin() + (item - 1));
        WM_MarkDirty();
    }
}

void AppendMenu(MenuHandle menu, ConstStr255Param data) {
    auto it = g_menus_by_handle.find(menu);
    if (it == g_menus_by_handle.end() || !data) return;
    std::string s = PStrToStd(data);
    DecodedMenuItem item;
    item.name = s;
    item.enabled = (!s.empty() && s[0] != '(' && s[0] != '-');
    if (!s.empty() && s[0] == '(') item.name = s.substr(1);
    it->second->data.items.push_back(std::move(item));
}

void EnableItem(MenuHandle theMenu, short item) {
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end()) return;
    if (item == 0) it->second->data.enabled = true;
    else if (item >= 1 && item <= static_cast<short>(it->second->data.items.size()))
        it->second->data.items[item - 1].enabled = true;
    WM_MarkDirty();
}

void DisableItem(MenuHandle theMenu, short item) {
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end()) return;
    if (item == 0) it->second->data.enabled = false;
    else if (item >= 1 && item <= static_cast<short>(it->second->data.items.size()))
        it->second->data.items[item - 1].enabled = false;
    WM_MarkDirty();
}

void CheckItem(MenuHandle theMenu, short item, Boolean checked) {
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end()) return;
    if (item >= 1 && item <= static_cast<short>(it->second->data.items.size())) {
        it->second->data.items[item - 1].checked = (checked != 0);
        if (!checked) it->second->data.items[item - 1].mark_char = 0;
    }
}

void SetItem(MenuHandle theMenu, short item, ConstStr255Param itemString) {
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end()) return;
    if (item >= 1 && item <= static_cast<short>(it->second->data.items.size())) {
        it->second->data.items[item - 1].name = PStrToStd(itemString);
    }
}

void GetItem(MenuHandle theMenu, short item, Str255 itemString) {
    if (!itemString) return;
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end() || item < 1 || item > static_cast<short>(it->second->data.items.size())) {
        itemString[0] = 0;
        return;
    }
    StdToPStr(itemString, it->second->data.items[item - 1].name);
}

void SetItemMark(MenuHandle theMenu, short item, short markChar) {
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end()) return;
    if (item >= 1 && item <= static_cast<short>(it->second->data.items.size())) {
        it->second->data.items[item - 1].mark_char = static_cast<char>(markChar);
        it->second->data.items[item - 1].checked = (markChar == 18);
    }
}

void GetItemMark(MenuHandle theMenu, short item, short* markChar) {
    if (!markChar) return;
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end() || item < 1 || item > static_cast<short>(it->second->data.items.size())) {
        *markChar = 0;
        return;
    }
    *markChar = static_cast<unsigned char>(it->second->data.items[item - 1].mark_char);
}

void SetItemIcon(MenuHandle theMenu, short item, short iconIndex) {
    auto it = g_menus_by_handle.find(theMenu);
    if (it == g_menus_by_handle.end()) return;
    if (item >= 1 && item <= static_cast<short>(it->second->data.items.size())) {
        it->second->data.items[item - 1].icon_id = iconIndex ? static_cast<int16_t>(256 + iconIndex) : 0;
    }
}

short CountMItems(MenuHandle theMenu) {
    auto it = g_menus_by_handle.find(theMenu);
    return (it != g_menus_by_handle.end()) ? static_cast<short>(it->second->data.items.size()) : 0;
}

void HiliteMenu(short menuID) {
    g_hilited_menu_id = menuID;
    WM_MarkDirty();
}

SInt32 MenuSelect(Point startPt) {
    return Menu_TrackBar(startPt);
}

SInt32 MenuKey(short ch) {
    return Menu_FindKeyEquivalent(static_cast<char>(ch & 0xFF));
}

SInt32 PopUpMenuSelect(MenuHandle menu, short top, short left, short) {
    auto it = g_menus_by_handle.find(menu);
    if (it == g_menus_by_handle.end()) return 0;
    int sw = 800, sh = 600;
    WM_GetLogicalSize(sw, sh);

    g_popup_menu = it->second;
    MenuLayout lay = compute_menu_layout(g_popup_menu->data, left, top, sw, sh);
    g_popup_rect = lay.rect;
    g_popup_scroll_y = 0;
    g_popup_max_scroll = lay.max_scroll;
    g_popup_hover = -1;
    Event_ConsumeMenuWheelY();
    Event_ConsumeMenuNavKey();
    WM_MarkDirty();
    WM_Present(true);

    bool was_down = Event_IsButtonDown();
    uint64_t last_auto_scroll_ms = 0;
    long chosen = 0;
    while (!Event_ShouldQuit()) {
        Event_PumpSDL(8);
        Point pt = Event_GetGlobalMouse();
        bool down = Event_IsButtonDown();

        int nav_key = Event_ConsumeMenuNavKey();
        if (nav_key == 5) { /* Escape closes popup */
            chosen = 0;
            break;
        }
        int wheel_y = Event_ConsumeMenuWheelY();
        int scroll_delta = 0;
        if (wheel_y != 0) scroll_delta -= wheel_y * kItemH * 3;
        if (nav_key == 1) scroll_delta -= kItemH;
        else if (nav_key == 2) scroll_delta += kItemH;
        else if (nav_key == 3) scroll_delta -= kItemH * 10;
        else if (nav_key == 4) scroll_delta += kItemH * 10;
        if (scroll_delta != 0 && g_popup_max_scroll > 0) {
            int next_sy = std::clamp(g_popup_scroll_y + scroll_delta, 0, g_popup_max_scroll);
            if (next_sy != g_popup_scroll_y) {
                g_popup_scroll_y = next_sy;
                WM_MarkDirty();
            }
        }

        int hover = hit_test_menu_items(g_popup_menu->data, g_popup_rect, pt,
                                        g_popup_scroll_y, g_popup_max_scroll);
        if (hover != g_popup_hover) {
            g_popup_hover = hover;
            WM_MarkDirty();
        }
        if ((hover == -2 || hover == -3) && g_popup_max_scroll > 0) {
            uint64_t now_ms = SDL_GetTicks();
            if (now_ms - last_auto_scroll_ms >= 50) {
                int next_sy = std::clamp(g_popup_scroll_y + (hover == -3 ? kItemH : -kItemH), 0, g_popup_max_scroll);
                if (next_sy != g_popup_scroll_y) {
                    g_popup_scroll_y = next_sy;
                    WM_MarkDirty();
                }
                last_auto_scroll_ms = now_ms;
            }
        }
        WM_Present();
        if (was_down && !down) {
            if ((g_popup_hover == -2 || g_popup_hover == -3) && g_popup_max_scroll > 0) {
                int step = (g_popup_hover == -3 ? 3 : -3) * kItemH;
                g_popup_scroll_y = std::clamp(g_popup_scroll_y + step, 0, g_popup_max_scroll);
                WM_MarkDirty();
                was_down = down;
                continue;
            }
            if (g_popup_hover >= 0 && g_popup_hover < static_cast<int>(g_popup_menu->data.items.size())) {
                const auto& item = g_popup_menu->data.items[g_popup_hover];
                if (item.enabled && (item.name.empty() || item.name[0] != '-')) {
                    chosen = (static_cast<long>(g_popup_menu->data.menu_id) << 16) | (g_popup_hover + 1);
                }
            }
            break;
        }
        was_down = down;
    }

    g_popup_menu.reset();
    g_popup_hover = -1;
    g_popup_scroll_y = 0;
    g_popup_max_scroll = 0;
    WM_MarkDirty();
    WM_Present(true);
    return chosen;
}

MCTableHandle GetMCInfo(void) {
    return reinterpret_cast<MCTableHandle>(NewHandleClear(sizeof(MCEntry)));
}

} // extern "C"
