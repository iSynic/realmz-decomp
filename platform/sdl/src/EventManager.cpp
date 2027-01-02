#include "ToolboxState.hpp"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <unordered_map>

namespace {

std::deque<EventRecord> g_queue;
Point g_mouse_global = {0, 0};
uint16_t g_modifiers = btnState | activeFlag;
bool g_quit_requested = false;
int g_menu_wheel_y = 0;
int g_menu_nav_key = 0; /* 1=up, 2=down, 3=pgup, 4=pgdn, 5=esc */

struct ScriptStep {
    uint64_t at_ms = 0;
    std::string cmd;
    int a = 0, b = 0;
    std::string arg;
};
bool g_script_parsed = false;
std::vector<ScriptStep> g_script_steps;
size_t g_script_idx = 0;
uint64_t g_script_start_ms = 0;

void parse_test_script_once() {
    if (g_script_parsed) return;
    g_script_parsed = true;
    const std::string& s = Platform_GetTestScript();
    if (s.empty()) return;
    g_script_start_ms = SDL_GetTicks();
    /* Format: "ms:shot:path;ms:click:x,y;ms:key:char;ms:cmdkey:char;ms:quit" */
    size_t pos = 0;
    while (pos < s.size()) {
        size_t semi = s.find(';', pos);
        std::string tok = (semi == std::string::npos) ? s.substr(pos) : s.substr(pos, semi - pos);
        size_t c1 = tok.find(':');
        if (c1 != std::string::npos) {
            ScriptStep st;
            st.at_ms = std::strtoull(tok.substr(0, c1).c_str(), nullptr, 10);
            size_t c2 = tok.find(':', c1 + 1);
            st.cmd = (c2 == std::string::npos) ? tok.substr(c1 + 1) : tok.substr(c1 + 1, c2 - c1 - 1);
            st.arg = (c2 == std::string::npos) ? "" : tok.substr(c2 + 1);
            if (st.cmd == "click" || st.cmd == "mousedown" || st.cmd == "mouseup") {
                size_t cm = st.arg.find(',');
                if (cm != std::string::npos) {
                    st.a = std::atoi(st.arg.substr(0, cm).c_str());
                    st.b = std::atoi(st.arg.substr(cm + 1).c_str());
                }
            }
            g_script_steps.push_back(std::move(st));
        }
        if (semi == std::string::npos) break;
        pos = semi + 1;
    }
}

void run_test_script_steps() {
    parse_test_script_once();
    if (g_script_idx >= g_script_steps.size()) return;
    uint64_t elapsed = SDL_GetTicks() - g_script_start_ms;
    while (g_script_idx < g_script_steps.size() && elapsed >= g_script_steps[g_script_idx].at_ms) {
        const auto& st = g_script_steps[g_script_idx++];
        if (st.cmd == "shot") {
            bool ok = WM_SaveScreenshotBMP(st.arg);
            std::fprintf(stderr, "[TestScript] shot '%s' -> %s\n", st.arg.c_str(), ok ? "OK" : "FAIL");
        } else if (st.cmd == "click") {
            g_mouse_global = {static_cast<short>(st.b), static_cast<short>(st.a)};
            EventRecord ev{};
            ev.what = mouseDown;
            ev.when = static_cast<long>(TickCount());
            ev.where = g_mouse_global;
            ev.modifiers = activeFlag;
            g_queue.push_back(ev);
            EventRecord up = ev;
            up.what = mouseUp;
            up.modifiers = activeFlag | btnState;
            g_queue.push_back(up);
        } else if (st.cmd == "mousedown") {
            g_mouse_global = {static_cast<short>(st.b), static_cast<short>(st.a)};
            g_modifiers &= ~btnState;
            EventRecord ev{};
            ev.what = mouseDown;
            ev.when = static_cast<long>(TickCount());
            ev.where = g_mouse_global;
            ev.modifiers = static_cast<short>(g_modifiers);
            g_queue.push_back(ev);
        } else if (st.cmd == "mouseup") {
            g_mouse_global = {static_cast<short>(st.b), static_cast<short>(st.a)};
            g_modifiers |= btnState;
            EventRecord ev{};
            ev.what = mouseUp;
            ev.when = static_cast<long>(TickCount());
            ev.where = g_mouse_global;
            ev.modifiers = static_cast<short>(g_modifiers);
            g_queue.push_back(ev);
        } else if (st.cmd == "key" || st.cmd == "cmdkey") {
            char ch = st.arg.empty() ? 13 : st.arg[0];
            if (st.arg == "RET") ch = 13;
            else if (st.arg == "ESC") ch = 27;
            EventRecord ev{};
            ev.what = keyDown;
            ev.message = static_cast<unsigned char>(ch);
            ev.when = static_cast<long>(TickCount());
            ev.where = g_mouse_global;
            ev.modifiers = static_cast<short>(activeFlag | btnState | (st.cmd == "cmdkey" ? cmdKey : 0));
            g_queue.push_back(ev);
        } else if (st.cmd == "quit") {
            g_quit_requested = true;
            ExitToShell();
        }
    }
}

static const std::unordered_map<SDL_Keycode, int> kMacVK = {
    {SDLK_A, 0x00}, {SDLK_S, 0x01}, {SDLK_D, 0x02}, {SDLK_F, 0x03},
    {SDLK_H, 0x04}, {SDLK_G, 0x05}, {SDLK_Z, 0x06}, {SDLK_X, 0x07},
    {SDLK_C, 0x08}, {SDLK_V, 0x09}, {SDLK_B, 0x0B}, {SDLK_Q, 0x0C},
    {SDLK_W, 0x0D}, {SDLK_E, 0x0E}, {SDLK_R, 0x0F}, {SDLK_Y, 0x10},
    {SDLK_T, 0x11}, {SDLK_1, 0x12}, {SDLK_2, 0x13}, {SDLK_3, 0x14},
    {SDLK_4, 0x15}, {SDLK_6, 0x16}, {SDLK_5, 0x17}, {SDLK_EQUALS, 0x18},
    {SDLK_9, 0x19}, {SDLK_7, 0x1A}, {SDLK_MINUS, 0x1B}, {SDLK_8, 0x1C},
    {SDLK_0, 0x1D}, {SDLK_RIGHTBRACKET, 0x1E}, {SDLK_O, 0x1F}, {SDLK_U, 0x20},
    {SDLK_LEFTBRACKET, 0x21}, {SDLK_I, 0x22}, {SDLK_P, 0x23}, {SDLK_RETURN, 0x24},
    {SDLK_L, 0x25}, {SDLK_J, 0x26}, {SDLK_APOSTROPHE, 0x27}, {SDLK_K, 0x28},
    {SDLK_SEMICOLON, 0x29}, {SDLK_BACKSLASH, 0x2A}, {SDLK_COMMA, 0x2B}, {SDLK_SLASH, 0x2C},
    {SDLK_N, 0x2D}, {SDLK_M, 0x2E}, {SDLK_PERIOD, 0x2F}, {SDLK_TAB, 0x30},
    {SDLK_SPACE, 0x31}, {SDLK_GRAVE, 0x32}, {SDLK_BACKSPACE, 0x33}, {SDLK_ESCAPE, 0x35},
    {SDLK_KP_PERIOD, 0x41}, {SDLK_KP_MULTIPLY, 0x43}, {SDLK_KP_PLUS, 0x45},
    {SDLK_KP_DIVIDE, 0x4B}, {SDLK_KP_ENTER, 0x4C}, {SDLK_KP_MINUS, 0x4E},
    {SDLK_KP_0, 0x52}, {SDLK_KP_1, 0x53}, {SDLK_KP_2, 0x54}, {SDLK_KP_3, 0x55},
    {SDLK_KP_4, 0x56}, {SDLK_KP_5, 0x57}, {SDLK_KP_6, 0x58}, {SDLK_KP_7, 0x59},
    {SDLK_KP_8, 0x5B}, {SDLK_KP_9, 0x5C},
    {SDLK_LEFT, 0x7B}, {SDLK_RIGHT, 0x7C}, {SDLK_DOWN, 0x7D}, {SDLK_UP, 0x7E},
    {SDLK_DELETE, 0x75}, {SDLK_HOME, 0x73}, {SDLK_END, 0x77},
    {SDLK_PAGEUP, 0x74}, {SDLK_PAGEDOWN, 0x79},
    {SDLK_F1, 0x7A}, {SDLK_F2, 0x78}, {SDLK_F3, 0x63}, {SDLK_F4, 0x76},
    {SDLK_F5, 0x60}, {SDLK_F6, 0x61}, {SDLK_F7, 0x62}, {SDLK_F8, 0x64},
    {SDLK_F9, 0x65}, {SDLK_F10, 0x6D}, {SDLK_F11, 0x67}, {SDLK_F12, 0x6F}
};

uint32_t mac_key_message(SDL_Keycode key, SDL_Keymod mod) {
    uint8_t vk = 0;
    auto it = kMacVK.find(key);
    if (it != kMacVK.end()) vk = static_cast<uint8_t>(it->second);

    uint8_t ch = 0;
    bool shift = (mod & SDL_KMOD_SHIFT) != 0;
    bool caps = (mod & SDL_KMOD_CAPS) != 0;

    if (key >= SDLK_A && key <= SDLK_Z) {
        ch = static_cast<uint8_t>('a' + (key - SDLK_A));
        if (shift ^ caps) ch = static_cast<uint8_t>(ch - 'a' + 'A');
    } else if (key >= SDLK_0 && key <= SDLK_9) {
        static const char shifted[10] = {')','!','@','#','$','%','^','&','*','('};
        ch = shift ? static_cast<uint8_t>(shifted[key - SDLK_0]) : static_cast<uint8_t>('0' + (key - SDLK_0));
    } else {
        switch (key) {
            case SDLK_RETURN:      ch = 0x0D; break;
            case SDLK_KP_ENTER:    ch = 0x03; break;
            case SDLK_BACKSPACE:   ch = 0x08; break;
            case SDLK_DELETE:      ch = 0x7F; break;
            case SDLK_TAB:         ch = 0x09; break;
            case SDLK_ESCAPE:      ch = 0x1B; break;
            case SDLK_SPACE:       ch = ' '; break;
            case SDLK_LEFT:        ch = 0x1C; break;
            case SDLK_RIGHT:       ch = 0x1D; break;
            case SDLK_UP:          ch = 0x1E; break;
            case SDLK_DOWN:        ch = 0x1F; break;
            case SDLK_HOME:        ch = 0x01; break;
            case SDLK_END:         ch = 0x04; break;
            case SDLK_PAGEUP:      ch = 0x0B; break;
            case SDLK_PAGEDOWN:    ch = 0x0C; break;
            case SDLK_MINUS:       ch = shift ? '_' : '-'; break;
            case SDLK_EQUALS:      ch = shift ? '+' : '='; break;
            case SDLK_LEFTBRACKET: ch = shift ? '{' : '['; break;
            case SDLK_RIGHTBRACKET:ch = shift ? '}' : ']'; break;
            case SDLK_BACKSLASH:   ch = shift ? '|' : '\\'; break;
            case SDLK_GRAVE:       ch = shift ? '~' : '`'; break;
            case SDLK_COMMA:       ch = shift ? '<' : ','; break;
            case SDLK_PERIOD:      ch = shift ? '>' : '.'; break;
            case SDLK_SLASH:       ch = shift ? '?' : '/'; break;
            case SDLK_SEMICOLON:   ch = shift ? ':' : ';'; break;
            case SDLK_APOSTROPHE:  ch = shift ? '"' : '\''; break;
            case SDLK_KP_0:        ch = '0'; break;
            case SDLK_KP_1:        ch = '1'; break;
            case SDLK_KP_2:        ch = '2'; break;
            case SDLK_KP_3:        ch = '3'; break;
            case SDLK_KP_4:        ch = '4'; break;
            case SDLK_KP_5:        ch = '5'; break;
            case SDLK_KP_6:        ch = '6'; break;
            case SDLK_KP_7:        ch = '7'; break;
            case SDLK_KP_8:        ch = '8'; break;
            case SDLK_KP_9:        ch = '9'; break;
            case SDLK_KP_PERIOD:   ch = '.'; break;
            case SDLK_KP_PLUS:     ch = '+'; break;
            case SDLK_KP_MINUS:    ch = '-'; break;
            case SDLK_KP_MULTIPLY: ch = '*'; break;
            case SDLK_KP_DIVIDE:   ch = '/'; break;
            default:
                if (key >= 32 && key < 127) ch = static_cast<uint8_t>(key);
                break;
        }
    }
    return (static_cast<uint32_t>(vk) << 8) | ch;
}

void update_modifiers(SDL_Keymod mod) {
    uint16_t m = g_modifiers & (btnState | activeFlag);
    if (mod & SDL_KMOD_SHIFT) m |= shiftKey;
    if (mod & SDL_KMOD_ALT)   m |= optionKey;
#ifdef __APPLE__
    if (mod & SDL_KMOD_GUI)   m |= cmdKey;
    if (mod & SDL_KMOD_CTRL)  m |= controlKey;
#else
    /* Map Ctrl to Classic Mac Command key on Windows & Linux */
    if (mod & SDL_KMOD_CTRL)  m |= cmdKey;
#endif
    /* Do NOT set alphaLock from SDL_KMOD_CAPS unless you want Realmz's warn(21) "Caps Lock is on!" popup */
    g_modifiers = m;
}

void handle_sdl_event(SDL_Event& e) {
    if (auto* ren = WM_GetSDLRenderer()) {
        SDL_ConvertEventToRenderCoordinates(ren, &e);
    }

    switch (e.type) {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            g_quit_requested = true;
            ExitToShell();
            break;

        case SDL_EVENT_WINDOW_RESIZED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        case SDL_EVENT_WINDOW_EXPOSED:
            WM_MarkDirty();
            break;

        case SDL_EVENT_WINDOW_FOCUS_LOST:
            /* Release stuck modifier keys and mouse button if user Alt-Tabs out */
            g_modifiers = btnState;
            break;

        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            g_modifiers |= activeFlag;
            break;

        case SDL_EVENT_MOUSE_MOTION:
            g_mouse_global.h = static_cast<short>(e.motion.x);
            g_mouse_global.v = static_cast<short>(e.motion.y);
            break;

        case SDL_EVENT_MOUSE_WHEEL:
            if (Menu_IsTracking()) {
                int dy = static_cast<int>(std::lround(e.wheel.y));
                if (dy == 0 && e.wheel.y != 0.0f) dy = (e.wheel.y > 0.0f) ? 1 : -1;
                g_menu_wheel_y += dy;
            }
            break;

        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (e.button.button == SDL_BUTTON_LEFT) {
                g_mouse_global.h = static_cast<short>(e.button.x);
                g_mouse_global.v = static_cast<short>(e.button.y);
                if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                    g_modifiers &= ~btnState;
                } else {
                    g_modifiers |= btnState;
                }
                if (!Menu_IsTracking()) {
                    EventRecord ev{};
                    ev.what = static_cast<short>((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) ? mouseDown : mouseUp);
                    ev.when = static_cast<long>(TickCount());
                    ev.where = g_mouse_global;
                    ev.modifiers = static_cast<short>(g_modifiers);
                    g_queue.push_back(ev);
                }
            }
            break;

        case SDL_EVENT_TEXT_INPUT:
            if (!Menu_IsTracking() && e.text.text && e.text.text[0]) {
                WM_HandleTextInputForFrontDialog(e.text.text);
            }
            break;

        case SDL_EVENT_KEY_DOWN: {
            /* F11 or Alt+Enter toggles fullscreen */
            if (e.key.key == SDLK_F11 ||
                (e.key.key == SDLK_RETURN && (e.key.mod & SDL_KMOD_ALT))) {
                WM_ToggleFullscreen();
                break;
            }
            update_modifiers(e.key.mod);
            if (Menu_IsTracking()) {
                if (e.key.key == SDLK_UP) g_menu_nav_key = 1;
                else if (e.key.key == SDLK_DOWN) g_menu_nav_key = 2;
                else if (e.key.key == SDLK_PAGEUP) g_menu_nav_key = 3;
                else if (e.key.key == SDLK_PAGEDOWN) g_menu_nav_key = 4;
                else if (e.key.key == SDLK_ESCAPE) g_menu_nav_key = 5;
                break;
            }
            uint32_t msg = mac_key_message(e.key.key, e.key.mod);
            if (msg != 0 && !Menu_IsTracking()) {
                /* Emit keyDown for repeats too (Realmz checks == keyDown almost everywhere)
                 * and scan the whole queue backwards to drop duplicate pending keyDowns. */
                bool dup = false;
                for (auto it = g_queue.rbegin(); it != g_queue.rend(); ++it) {
                    if (it->what == keyDown && it->message == static_cast<long>(msg)) {
                        dup = true;
                        break;
                    }
                }
                if (dup) break;

                EventRecord ev{};
                ev.what = keyDown;
                ev.message = static_cast<long>(msg);
                ev.when = static_cast<long>(TickCount());
                ev.where = g_mouse_global;
                ev.modifiers = static_cast<short>(g_modifiers);
                g_queue.push_back(ev);
            }
            break;
        }

        case SDL_EVENT_KEY_UP:
            update_modifiers(e.key.mod);
            break;

        default:
            break;
    }
}

} // namespace

void Event_PumpSDL(uint32_t wait_ms) {
    run_test_script_steps();
    SDL_Event e;
    if (wait_ms > 0 && SDL_WaitEventTimeout(&e, static_cast<Sint32>(wait_ms))) {
        handle_sdl_event(e);
    }
    while (SDL_PollEvent(&e)) {
        handle_sdl_event(e);
    }
}

void Event_PushSyntheticMenu(short menu_id, short item_id) {
    (void)menu_id; (void)item_id;
}

void Event_ResetMouseState() {
    g_modifiers |= btnState;
    g_queue.erase(std::remove_if(g_queue.begin(), g_queue.end(),
        [](const EventRecord& ev) { return ev.what == mouseUp || ev.what == mouseDown; }),
        g_queue.end());
}

Point Event_GetGlobalMouse() { return g_mouse_global; }
bool Event_IsButtonDown() { return (g_modifiers & btnState) == 0; }
bool Event_ShouldQuit() { return g_quit_requested; }
int Event_ConsumeMenuWheelY() { int v = g_menu_wheel_y; g_menu_wheel_y = 0; return v; }
int Event_ConsumeMenuNavKey() { int v = g_menu_nav_key; g_menu_nav_key = 0; return v; }

extern "C" {

UInt32 TickCount(void) {
    /* Present any dirty frames immediately so delay()-driven combat animations,
     * spells, missiles, damage popups, and movie() scroll loops animate live! */
    static uint64_t last_poll_ms = 0;
    static bool in_tick = false;
    uint64_t now = SDL_GetTicks();
    if (!in_tick) {
        in_tick = true;
        if (WM_IsDirty()) {
            WM_Present(true);
        }
        if (now == last_poll_ms) {
            Event_PumpSDL(0);
            SDL_Delay(1);
            now = SDL_GetTicks();
        }
        last_poll_ms = now;
        in_tick = false;
    }
    return static_cast<UInt32>((now * 60ULL) / 1000ULL);
}

UInt32 GetDblTime(void) { return 20; }

void FlushEvents(short, short) {
    Event_PumpSDL(0);
    g_queue.clear();
}

Boolean GetNextEvent(short mask, EventRecord* theEvent) {
    Event_PumpSDL(0);
    WM_Present();
    uint16_t umask = static_cast<uint16_t>(mask);
    for (auto it = g_queue.begin(); it != g_queue.end(); ++it) {
        if (mask == everyEvent ||
            (it->what >= 0 && it->what < 16 && ((umask & (1u << it->what)) != 0))) {
            if (theEvent) *theEvent = *it;
            g_queue.erase(it);
            return TRUE;
        }
    }
    if (theEvent) {
        theEvent->what = nullEvent;
        theEvent->message = 0;
        theEvent->when = static_cast<long>(TickCount());
        theEvent->where = g_mouse_global;
        theEvent->modifiers = static_cast<short>(g_modifiers);
    }
    return FALSE;
}

Boolean WaitNextEvent(short mask, EventRecord* theEvent, UInt32 sleep, RgnHandle) {
    if (g_queue.empty()) {
        uint32_t wait_ms = (sleep > 0) ? std::min<uint32_t>(static_cast<uint32_t>(sleep * 16), 16) : 4;
        Event_PumpSDL(wait_ms);
    }
    return GetNextEvent(mask, theEvent);
}

void SystemTask(void) {
    Event_PumpSDL(0);
    WM_Present();
    SDL_Delay(4);
}

void SystemClick(const EventRecord*, WindowPtr) {}
short OpenDeskAcc(ConstStr255Param) { return 0; }

Boolean Button(void) {
    Event_PumpSDL(0);
    WM_Present();
    return Event_IsButtonDown() ? TRUE : FALSE;
}

Boolean StillDown(void) {
    /* Present live drag frames (e.g. moveicon shop item dragging) and yield briefly */
    if (WM_IsDirty()) WM_Present(true);
    if (!Button()) return FALSE;
    for (const auto& ev : g_queue) {
        if (ev.what == mouseUp || ev.what == mouseDown) {
            return FALSE;
        }
    }
    if (!Platform_IsHeadless()) {
        SDL_Delay(1);
    }
    return TRUE;
}

void GetMouse(Point* mouseLoc) {
    Event_PumpSDL(0);
    if (!mouseLoc) return;
    *mouseLoc = g_mouse_global;
    GlobalToLocal(mouseLoc);
}

void Platform_WarpMouse(short hGlobal, short vGlobal) {
    SDL_Window* w = WM_GetSDLWindow();
    SDL_Renderer* r = WM_GetSDLRenderer();
    if (w && r) {
        float wx = static_cast<float>(hGlobal), wy = static_cast<float>(vGlobal);
        SDL_RenderCoordinatesToWindow(r, wx, wy, &wx, &wy);
        SDL_WarpMouseInWindow(w, wx, wy);
    }
    g_mouse_global = {vGlobal, hGlobal};
}

void SysBeep(short) {}

void ExitToShell(void) {
    WM_SavePortPrefs();
    ResMgr_FlushAllWritable();
    Music_Shutdown();
    Sound_Shutdown();
    SDL_Quit();
    std::exit(0);
}

OSErr Gestalt(OSType selector, SInt32* response) {
    if (!response) return paramErr;
    if (selector == 0x70726F63u /* 'proc' */) {
        *response = 5; /* 68040+ fast CPU */
        return noErr;
    }
    if (selector == 0x73797376u /* 'sysv' */) {
        *response = 0x0755; /* System 7.5.5 */
        return noErr;
    }
    if (selector == 0x71647276u /* 'qdrv' */) {
        *response = 0x0230; /* 32-bit Color QuickDraw */
        return noErr;
    }
    *response = 0;
    return noErr;
}

OSErr realmz_Gestalt(OSType a, SInt32* r) { return Gestalt(a, r); }
ProcPtr GetTrapAddress(short) { return nullptr; }
SInt32 realmz_NGetTrapAddress(short trapNum, short) { return (trapNum == 0x60) ? 1 : 0; }
OSErr realmz_DIBadMount(Point, SInt32) { return noErr; }

} // extern "C"
