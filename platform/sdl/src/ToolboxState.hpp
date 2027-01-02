#pragma once

#include "QuickDrawDecode.hpp"
#include <SDL3/SDL.h>
#include <memory>
#include <string>
#include <vector>

/* Backing surface attached to every GrafPort / CGrafPort / Window / GWorld / PixMap */
struct PortSurface {
    ImageRGBA image;
    Rect bounds = {0, 0, 0, 0};
    bool is_window = false;
    void* owner_window = nullptr; /* WindowObj* */
};

/* QuickDraw internal registry */
void QD_Init();
void QD_SetMainDeviceSize(int w, int h);
void QD_UpdateCursorScale(int scale);
PortSurface* QD_RegisterPort(GrafPtr port, const Rect& bounds, bool is_window, void* owner_window = nullptr);
void QD_UnregisterPort(GrafPtr port);
PortSurface* QD_FindPortSurface(const void* port_or_bitmap_or_pixmap);
void QD_ResizePort(GrafPtr port, int w, int h, uint32_t fill_rgba = 0xFFFFFFFFu);
const ImageRGBA* QD_GetCIconImage(int16_t icon_id);
const ImageRGBA* QD_GetPixPatImage(PixPatHandle pp);
const ImageRGBA* QD_GetPortBackPixPat(GrafPtr port);
void QD_BlitRGBA(ImageRGBA& dst, const ImageRGBA& src, const Rect& src_r, const Rect& dst_r,
                 int mode, uint32_t fg_col, uint32_t bg_col);
void QD_TilePixPat(ImageRGBA& dst, const ImageRGBA& pat, const Rect& r);
void QD_OnHandleDisposed(Handle h);
void QD_ClearResourceCaches();

/* Port display settings (shared between WindowManager & MenuManager's Port menu) */
enum class PortFilterMode {
    PIXEL_ART = 0,
    LINEAR = 1,
    NEAREST = 2
};

/* Window Manager internal hooks */
void WM_Init();
void WM_MarkDirty();
bool WM_IsDirty();
void WM_Present(bool force = false);
void WM_SetLogicalSize(int w, int h);
void WM_GetLogicalSize(int& w, int& h);
void WM_ToggleFullscreen();
bool WM_IsFullscreen();
PortFilterMode WM_GetFilterMode();
void WM_SetFilterMode(PortFilterMode mode);
void WM_ApplyScalePreset(float multiplier);
int WM_GetMatchingScalePresetIndex();
bool WM_IsAspectLocked();
void WM_SetAspectLocked(bool locked);
int WM_GetGammaIndex();
void WM_SetGammaIndex(int idx);
void WM_SavePortPrefs();
SDL_Window* WM_GetSDLWindow();
SDL_Renderer* WM_GetSDLRenderer();
void WM_RenderAllWindows(ImageRGBA& screen, bool include_menu_bar = true);
const ImageRGBA& WM_GetCompositedScreen();
void WM_BlitFromGlobalImage(const ImageRGBA& src, const Rect& src_r, const Rect& global_dst_r,
                            int mode, uint32_t fg_col, uint32_t bg_col);
void WM_UpdateTextCaret();
bool WM_HandleKeyForFrontDialog(uint8_t ch, uint8_t vk, uint16_t modifiers);
bool WM_HandleTextInputForFrontDialog(const char* utf8);
bool WM_HandleClickInWindow(WindowPtr win, Point global_pt);
WindowPtr WM_WindowAtPoint(Point global_pt);
void WM_SetTextInputActive(bool active);
bool WM_SaveScreenshotBMP(const std::string& path);

/* Menu Manager internal hooks */
void Menu_Init();
void Menu_RenderOverlay(ImageRGBA& screen, float dpi_scale = 1.0f);
bool Menu_PointInBar(Point global_pt);
SInt32 Menu_TrackBar(Point start_pt);
SInt32 Menu_FindKeyEquivalent(char ch);
bool Menu_IsTracking();

/* Event Manager internal hooks */
void Event_PumpSDL(uint32_t wait_ms = 0);
void Event_PushSyntheticMenu(short menu_id, short item_id);
void Event_ResetMouseState();
Point Event_GetGlobalMouse();
bool Event_IsButtonDown();
bool Event_ShouldQuit();
int Event_ConsumeMenuWheelY();
int Event_ConsumeMenuNavKey();

/* Resource Manager hooks */
void ResMgr_FlushAllWritable();
void ResMgr_OnHandleDisposed(Handle h);

/* Sound & Music internal hooks */
void Sound_Shutdown();
void Sound_OnHandleDisposed(Handle h);
void Menu_OnHandleDisposed(Handle h);
void Music_Shutdown();
