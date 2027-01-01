#pragma once

#include "ToolboxState.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace realmz_sdl {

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

/* Ordered bottom-to-top (back = frontmost window) */
extern std::vector<std::shared_ptr<WindowObj>> g_windows;
extern std::unordered_map<WindowPtr, std::shared_ptr<WindowObj>> g_win_map;
extern std::unordered_map<ControlHandle, std::shared_ptr<ControlObj>> g_ctl_map;
extern std::unordered_map<Handle, std::shared_ptr<DialogItemObj>> g_ditem_map;

/* Blinking edit-box caret state */
extern bool g_caret_on;
extern uint64_t g_caret_toggle_ms;

/* WindowManager helpers */
std::shared_ptr<WindowObj> find_win(WindowPtr w);
void sync_text_input_state();
WindowPtr create_window_internal(const std::string& title, const Rect& bounds, int16_t proc_id,
                                 bool visible, bool is_dialog, const RGBColor& bg,
                                 std::vector<std::shared_ptr<DialogItemObj>> items);

/* ControlManager rendering helpers */
void draw_button(ImageRGBA& dst, const Rect& r, const std::string& title, bool enabled, bool pressed, bool is_default);
void draw_checkbox(ImageRGBA& dst, const Rect& r, const std::string& title, bool checked, bool enabled);
void draw_radio(ImageRGBA& dst, const Rect& r, const std::string& title, bool checked, bool enabled);
void draw_control(ImageRGBA& dst, const ControlObj& ctl);

/* DialogManager rendering helpers */
void render_dialog_items_into_port(WindowObj& win);
void render_edit_items_overlay(WindowObj& win, ImageRGBA& screen, int ox, int oy);

} // namespace realmz_sdl
