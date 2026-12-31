#include "ToolboxState.hpp"

#include <algorithm>
#include <cctype>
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

std::unordered_map<int16_t, std::shared_ptr<MenuObj>> g_menus_by_id;
std::unordered_map<MenuHandle, std::shared_ptr<MenuObj>> g_menus_by_handle;
std::unordered_map<Handle, std::shared_ptr<MenuBarObj>> g_mbars;
std::shared_ptr<MenuBarObj> g_cur_mbar;

/* Active dropdown tracking state (for in-window rendering) */
bool g_tracking = false;
int g_open_menu_idx = -1;
int g_hover_item_idx = -1; /* 0-based */
int g_open_sub_id = 0;
int g_hover_sub_idx = -1;
short g_hilited_menu_id = 0;

/* Popup menu tracking state */
std::shared_ptr<MenuObj> g_popup_menu;
Rect g_popup_rect = {0, 0, 0, 0};
int g_popup_hover = -1;

constexpr int kMenuBarH = 20;
constexpr int kItemH = 18;
constexpr int kIconItemH = 24;
constexpr char kSubmenuCmd = 0x1B;

std::shared_ptr<MenuObj> load_or_get_menu(short res_id) {
    auto it = g_menus_by_id.find(res_id);
    if (it != g_menus_by_id.end()) return it->second;

    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x4D454E55u /* 'MENU' */, res_id, raw)) return nullptr;
    auto obj = std::make_shared<MenuObj>();
    if (!DecodeMENU(raw.data(), raw.size(), obj->data)) return nullptr;

    obj->handle = reinterpret_cast<MenuHandle>(NewHandleClear(sizeof(MenuInfo)));
    (*obj->handle)->menuID = obj->data.menu_id;
    StdToPStr((*obj->handle)->menuData, obj->data.title);

    g_menus_by_id[obj->data.menu_id] = obj;
    if (res_id != obj->data.menu_id) g_menus_by_id[res_id] = obj;
    g_menus_by_handle[obj->handle] = obj;
    return obj;
}

std::shared_ptr<MenuObj> find_submenu(int16_t sub_id) {
    if (g_cur_mbar) {
        for (const auto& sm : g_cur_mbar->submenus) {
            if (sm->data.menu_id == sub_id) return sm;
        }
    }
    auto it = g_menus_by_id.find(sub_id);
    return (it != g_menus_by_id.end()) ? it->second : nullptr;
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
    return boxes;
}

int item_row_height(const DecodedMenuItem& it) {
    if (!it.name.empty() && it.name[0] == '-') return 8;
    return (it.icon_id > 0) ? kIconItemH : kItemH;
}

Rect compute_menu_rect(const DecodedMenu& m, int left, int top, int screen_w, int screen_h) {
    int max_w = 110;
    int total_h = 4;
    for (const auto& it : m.items) {
        total_h += item_row_height(it);
        int w = 24 + FontMgr_MeasureString(0, 12, 0, it.name) + 16;
        if (it.icon_id > 0) w += 24;
        if (it.key_equiv && it.key_equiv != kSubmenuCmd) w += 42;
        if (it.key_equiv == kSubmenuCmd) w += 18;
        if (w > max_w) max_w = w;
    }
    if (left + max_w > screen_w - 2) left = std::max(2, screen_w - 2 - max_w);
    if (top + total_h > screen_h - 2) top = std::max(kMenuBarH, screen_h - 2 - total_h);
    return {static_cast<short>(top), static_cast<short>(left),
            static_cast<short>(top + total_h), static_cast<short>(left + max_w)};
}

int hit_test_menu_items(const DecodedMenu& m, const Rect& r, Point pt, int* out_item_top = nullptr) {
    if (!PtInRect(pt, &r)) return -1;
    int y = r.top + 2;
    for (size_t i = 0; i < m.items.size(); i++) {
        int h = item_row_height(m.items[i]);
        if (pt.v >= y && pt.v < y + h) {
            if (out_item_top) *out_item_top = y;
            return static_cast<int>(i);
        }
        y += h;
    }
    return -1;
}

void draw_menu_popup(ImageRGBA& dst, const DecodedMenu& m, const Rect& r, int hover_idx) {
    int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0) return;

    /* Shadow */
    dst.fill_rect(r.left + 2, r.top + 2, w, h, 0x000000FFu);
    /* White background + black border */
    dst.fill_rect(r.left, r.top, w, h, 0xFFFFFFFFu);
    dst.hline(r.left, r.right - 1, r.top, 0x000000FFu);
    dst.hline(r.left, r.right - 1, r.bottom - 1, 0x000000FFu);
    dst.vline(r.left, r.top, r.bottom - 1, 0x000000FFu);
    dst.vline(r.right - 1, r.top, r.bottom - 1, 0x000000FFu);

    int y = r.top + 2;
    for (size_t i = 0; i < m.items.size(); i++) {
        const auto& it = m.items[i];
        int rh = item_row_height(it);
        bool is_sep = (!it.name.empty() && it.name[0] == '-');
        bool is_sub = (it.key_equiv == kSubmenuCmd && it.mark_char != 0);
        bool active = it.enabled && !is_sep;
        bool hi = (static_cast<int>(i) == hover_idx && active);

        if (is_sep) {
            dst.hline(r.left + 2, r.right - 3, y + rh / 2, 0xAAAAAAFFu);
            y += rh;
            continue;
        }
        if (hi) {
            dst.fill_rect(r.left + 1, y, w - 2, rh, 0x000080FFu);
        }

        uint32_t fg = hi ? 0xFFFFFFFFu : (active ? 0x000000FFu : 0x888888FFu);

        /* Checkmark or diamond mark (0x13) */
        if (it.checked || (!is_sub && it.mark_char != 0)) {
            int cx = r.left + 8, cy = y + rh / 2;
            if (it.mark_char == 19) {
                /* Diamond mark (used for Realmz Music resume-position tracks!) */
                for (int dy = -3; dy <= 3; dy++) {
                    int sp = 3 - std::abs(dy);
                    dst.hline(cx - sp, cx + sp, cy + dy, fg);
                }
            } else {
                /* Checkmark */
                dst.set(cx - 3, cy, fg); dst.set(cx - 2, cy + 1, fg); dst.set(cx - 1, cy + 2, fg);
                dst.set(cx, cy + 1, fg); dst.set(cx + 1, cy, fg); dst.set(cx + 2, cy - 1, fg); dst.set(cx + 3, cy - 2, fg);
            }
        }

        int tx = r.left + 16;
        if (it.icon_id > 0) {
            if (const ImageRGBA* ic = QD_GetCIconImage(it.icon_id)) {
                int iw = std::min(20, ic->width), ih = std::min(20, ic->height);
                Rect sr = {0, 0, static_cast<short>(ic->height), static_cast<short>(ic->width)};
                Rect dr = {static_cast<short>(y + (rh - ih) / 2), static_cast<short>(tx),
                           static_cast<short>(y + (rh - ih) / 2 + ih), static_cast<short>(tx + iw)};
                QD_BlitRGBA(dst, *ic, sr, dr, srcCopy, 0x000000FFu, 0xFFFFFFFFu);
            }
            tx += 24;
        }

        FontMgr_DrawString(dst, tx, y + rh - 5, 0, 12, 0, fg, it.name);

        if (is_sub) {
            /* Right-pointing submenu arrow */
            int ax = r.right - 10, ay = y + rh / 2;
            for (int d = 0; d < 4; d++) dst.vline(ax + d, ay - (3 - d), ay + (3 - d), fg);
        } else if (it.key_equiv) {
            char sc[16];
            std::snprintf(sc, sizeof(sc), "^%c", std::toupper(static_cast<unsigned char>(it.key_equiv)));
            int sw = FontMgr_MeasureString(0, 11, 0, sc);
            FontMgr_DrawString(dst, r.right - sw - 8, y + rh - 5, 0, 11, 0, fg, sc);
        }

        y += rh;
    }
}

} // namespace

void Menu_Init() {}

bool Menu_IsTracking() { return g_tracking || g_popup_menu != nullptr; }

bool Menu_PointInBar(Point global_pt) {
    return (global_pt.v >= 0 && global_pt.v < kMenuBarH);
}

void Menu_RenderOverlay(ImageRGBA& screen) {
    /* Bar background */
    screen.fill_rect(0, 0, screen.width, kMenuBarH - 1, 0xFFFFFFFFu);
    screen.hline(0, screen.width - 1, kMenuBarH - 1, 0x000000FFu);

    auto boxes = compute_bar_layout();
    for (size_t i = 0; i < boxes.size(); i++) {
        const auto& b = boxes[i];
        bool active_hi = (g_tracking && static_cast<int>(i) == g_open_menu_idx) ||
                         (g_hilited_menu_id != 0 && b.menu->data.menu_id == g_hilited_menu_id);
        if (active_hi) {
            screen.fill_rect(b.x0, 0, b.x1 - b.x0, kMenuBarH - 1, 0x000080FFu);
        }
        uint32_t fg = active_hi ? 0xFFFFFFFFu : (b.menu->data.enabled ? 0x000000FFu : 0x888888FFu);
        std::string label = b.menu->data.title;
        if (label.empty() || (label.size() == 1 && (static_cast<unsigned char>(label[0]) < 0x20 ||
                                                    static_cast<unsigned char>(label[0]) == 0xF0))) label = "Info";
        FontMgr_DrawString(screen, b.x0 + 7, 14, 0, 12, bold, fg, label);
    }

    /* Draw active dropdown + optional hierarchical submenu */
    if (g_tracking && g_open_menu_idx >= 0 && g_open_menu_idx < static_cast<int>(boxes.size())) {
        const auto& b = boxes[g_open_menu_idx];
        Rect mr = compute_menu_rect(b.menu->data, b.x0, kMenuBarH, screen.width, screen.height);
        draw_menu_popup(screen, b.menu->data, mr, g_hover_item_idx);

        if (g_open_sub_id != 0) {
            if (auto sub = find_submenu(static_cast<int16_t>(g_open_sub_id))) {
                int sub_top = mr.top;
                int y = mr.top + 2;
                for (int j = 0; j < g_hover_item_idx && j < static_cast<int>(b.menu->data.items.size()); j++) {
                    y += item_row_height(b.menu->data.items[j]);
                }
                sub_top = y;
                Rect sr = compute_menu_rect(sub->data, mr.right - 2, sub_top, screen.width, screen.height);
                draw_menu_popup(screen, sub->data, sr, g_hover_sub_idx);
            }
        }
    }

    if (g_popup_menu) {
        draw_menu_popup(screen, g_popup_menu->data, g_popup_rect, g_popup_hover);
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
    g_open_sub_id = 0;
    g_hover_sub_idx = -1;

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
                        g_open_sub_id = 0;
                        g_hover_sub_idx = -1;
                        WM_MarkDirty();
                    }
                    break;
                }
            }
        }

        const auto& b = boxes[g_open_menu_idx];
        Rect mr = compute_menu_rect(b.menu->data, b.x0, kMenuBarH, sw, sh);

        /* Check submenu hover first if open */
        bool in_sub = false;
        if (g_open_sub_id != 0) {
            if (auto sub = find_submenu(static_cast<int16_t>(g_open_sub_id))) {
                int y = mr.top + 2;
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
            int hover = hit_test_menu_items(b.menu->data, mr, pt);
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
        }

        WM_Present();

        /* Mouse release / second click completes selection */
        if (was_down && !down) {
            if (pt.v >= 0 && pt.v < kMenuBarH && !released_in_bar) {
                /* User clicked a menu title and released -> keep menu open for click-select! */
                released_in_bar = true;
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
    g_open_sub_id = 0;
    g_hover_sub_idx = -1;
    WM_MarkDirty();
    WM_Present(true);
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
        g_cur_mbar->menus.push_back(it->second);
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
    g_popup_rect = compute_menu_rect(g_popup_menu->data, left, top, sw, sh);
    g_popup_hover = -1;
    WM_MarkDirty();
    WM_Present(true);

    bool was_down = Event_IsButtonDown();
    long chosen = 0;
    while (!Event_ShouldQuit()) {
        Event_PumpSDL(8);
        Point pt = Event_GetGlobalMouse();
        bool down = Event_IsButtonDown();
        int hover = hit_test_menu_items(g_popup_menu->data, g_popup_rect, pt);
        if (hover != g_popup_hover) {
            g_popup_hover = hover;
            WM_MarkDirty();
        }
        WM_Present();
        if (was_down && !down) {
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
    WM_MarkDirty();
    WM_Present(true);
    return chosen;
}

MCTableHandle GetMCInfo(void) {
    return reinterpret_cast<MCTableHandle>(NewHandleClear(sizeof(MCEntry)));
}

} // extern "C"
