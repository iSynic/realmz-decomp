#include "WindowManagerInternal.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cctype>

namespace realmz_sdl {

std::unordered_map<Handle, std::shared_ptr<DialogItemObj>> g_ditem_map;

} // namespace realmz_sdl

using namespace realmz_sdl;

namespace {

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

void edit_replace_selection(DialogItemObj& item, const std::string& ins) {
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

} // namespace

namespace realmz_sdl {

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

} // namespace realmz_sdl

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
            SDL_Window* sdl_win = WM_GetSDLWindow();
            if (!sdl_win || !SDL_TextInputActive(sdl_win)) {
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

extern "C" {

void InitDialogs(void*) { WM_Init(); }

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
        if (!win->surface) return FALSE;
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
            if (!win->surface) continue;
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
                    if (it->control && it->control->handle && (*it->control->handle)->contrlHilite == 255) {
                        break;
                    }
                    if (it->control && it->control->proc_id == 16) {
                        TrackControl(it->control->handle, local, nullptr);
                    } else if (it->control && (it->type == DecodedDitlItem::BUTTON ||
                                               it->type == DecodedDitlItem::CHECKBOX ||
                                               it->type == DecodedDitlItem::RADIO ||
                                               it->type == DecodedDitlItem::RES_CTRL)) {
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

} // extern "C"
