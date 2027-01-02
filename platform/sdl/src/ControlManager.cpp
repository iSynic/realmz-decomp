#include "WindowManagerInternal.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>

namespace realmz_sdl {

std::unordered_map<ControlHandle, std::shared_ptr<ControlObj>> g_ctl_map;

} // namespace realmz_sdl

using namespace realmz_sdl;

namespace {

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
    if (cr.contrlMax <= cr.contrlMin) {
        cr.contrlValue = cr.contrlMin;
        return;
    }
    const Rect& r = cr.contrlRect;
    int w = r.right - r.left, h = r.bottom - r.top;
    bool vertical = (h >= w);
    int btn = vertical ? w : h;
    int track = std::max(1, (vertical ? h : w) - btn * 3);
    int pos = (vertical ? (pt.v - (r.top + btn + btn / 2)) : (pt.h - (r.left + btn + btn / 2)));
    float frac = std::clamp(static_cast<float>(pos) / static_cast<float>(track), 0.0f, 1.0f);
    cr.contrlValue = static_cast<short>(cr.contrlMin + std::lround(frac * (cr.contrlMax - cr.contrlMin)));
}

bool control_has_visual(const ControlObj& ctl) {
    if (!ctl.handle || !(*ctl.handle)->contrlVis) return false;
    int base_proc = ctl.proc_id & 0xFFF7;
    if (ctl.proc_id == 16) return true;
    if (base_proc == 1 || base_proc == 2) return true;
    if (base_proc == 0 && !ctl.title.empty()) return true;
    return false;
}

void erase_control_rect(WindowObj* owner, const Rect& r) {
    if (!owner || !owner->surface) return;
    GrafPtr saved = thePort;
    SetPort(reinterpret_cast<GrafPtr>(&owner->rec));
    EraseRect(&r);
    SetPort(saved);
}

} // namespace

namespace realmz_sdl {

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

} // namespace realmz_sdl

extern "C" {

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

    /* Classic Mac Control Manager FindControl returns the earliest-created matching control
     * (e.g. booty.c creates Drop/Identify buttons CNTL 178..189 before full-roster charb). */
    for (auto it = win->controls.begin(); it != win->controls.end(); ++it) {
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
    return static_cast<short>((bp == 1 || bp == 2) ? inCheckBox : inButton);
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
    bool had_visual = control_has_visual(*it->second);
    (*h)->contrlVis = 0;
    if (had_visual) {
        erase_control_rect(it->second->owner, (*h)->contrlRect);
    }
    WM_MarkDirty();
}

void MoveControl(ControlHandle h, short left, short top) {
    if (!h) return;
    Rect old_r = (*h)->contrlRect;
    if (old_r.left == left && old_r.top == top) return;
    auto it = g_ctl_map.find(h);
    bool has_visual = (it != g_ctl_map.end() && control_has_visual(*it->second) &&
                       it->second->owner && it->second->owner->surface);
    if (has_visual) {
        erase_control_rect(it->second->owner, old_r);
    }
    Rect& r = (*h)->contrlRect;
    short w = r.right - r.left, ht = r.bottom - r.top;
    r = {top, left, static_cast<short>(top + ht), static_cast<short>(left + w)};
    if (has_visual) {
        draw_control(it->second->owner->surface->image, *it->second);
    }
    WM_MarkDirty();
}

void SizeControl(ControlHandle h, short w, short ht) {
    if (!h) return;
    Rect old_r = (*h)->contrlRect;
    auto it = g_ctl_map.find(h);
    bool has_visual = (it != g_ctl_map.end() && control_has_visual(*it->second) &&
                       it->second->owner && it->second->owner->surface);
    if (has_visual) {
        erase_control_rect(it->second->owner, old_r);
    }
    Rect& r = (*h)->contrlRect;
    r.right = static_cast<short>(r.left + w);
    r.bottom = static_cast<short>(r.top + ht);
    if (has_visual) {
        draw_control(it->second->owner->surface->image, *it->second);
    }
    WM_MarkDirty();
}

short GetCtlValue(ControlHandle h) { return h ? (*h)->contrlValue : 0; }

void SetCtlValue(ControlHandle h, short v) {
    if (!h) return;
    short lo = (*h)->contrlMin;
    short hi = (*h)->contrlMax;
    (*h)->contrlValue = (lo <= hi) ? std::clamp(v, lo, hi) : lo;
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
    if ((*h)->contrlMax < (*h)->contrlMin) {
        (*h)->contrlValue = (*h)->contrlMin;
    } else if ((*h)->contrlValue > m) {
        (*h)->contrlValue = m;
    }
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

} // extern "C"
