#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER
#include <windows.h>
#include <dbghelp.h>
#endif

#include "PlatformInternal.hpp"

#include <SDL3/SDL.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#ifdef _WIN32
static LONG WINAPI realmz_crash_handler(EXCEPTION_POINTERS* ep) {
    std::fprintf(stderr, "\n[CRASH] Exception 0x%08lX at %p\n",
                 ep->ExceptionRecord->ExceptionCode,
                 ep->ExceptionRecord->ExceptionAddress);
    HANDLE proc = GetCurrentProcess();
    SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
    SymInitialize(proc, nullptr, TRUE);

    STACKFRAME64 frame{};
    CONTEXT ctx = *ep->ContextRecord;
#ifdef _M_X64
    DWORD machine = IMAGE_FILE_MACHINE_AMD64;
    frame.AddrPC.Offset = ctx.Rip;
    frame.AddrFrame.Offset = ctx.Rbp;
    frame.AddrStack.Offset = ctx.Rsp;
#else
    DWORD machine = IMAGE_FILE_MACHINE_I386;
    frame.AddrPC.Offset = ctx.Eip;
    frame.AddrFrame.Offset = ctx.Ebp;
    frame.AddrStack.Offset = ctx.Esp;
#endif
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrFrame.Mode = AddrModeFlat;
    frame.AddrStack.Mode = AddrModeFlat;

    HANDLE thread = GetCurrentThread();
    char sym_buf[sizeof(SYMBOL_INFO) + 256];
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(sym_buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;

    for (int i = 0; i < 24; i++) {
        if (!StackWalk64(machine, proc, thread, &frame, &ctx, nullptr,
                         SymFunctionTableAccess64, SymGetModuleBase64, nullptr)) {
            break;
        }
        if (frame.AddrPC.Offset == 0) break;
        DWORD64 disp = 0;
        IMAGEHLP_LINE64 line{};
        line.SizeOfStruct = sizeof(line);
        DWORD line_disp = 0;
        const char* name = SymFromAddr(proc, frame.AddrPC.Offset, &disp, sym) ? sym->Name : "???";
        if (SymGetLineFromAddr64(proc, frame.AddrPC.Offset, &line_disp, &line)) {
            std::fprintf(stderr, "  #%02d %s + 0x%llX (%s:%lu)\n",
                         i, name, static_cast<unsigned long long>(disp), line.FileName, line.LineNumber);
        } else {
            std::fprintf(stderr, "  #%02d %s + 0x%llX (0x%llX)\n",
                         i, name, static_cast<unsigned long long>(disp),
                         static_cast<unsigned long long>(frame.AddrPC.Offset));
        }
    }
    std::fflush(stderr);
    return EXCEPTION_EXECUTE_HANDLER;
}
#endif

static std::string g_data_dir;
static std::string g_user_dir;
static std::string g_app_res_path;
static bool g_headless = false;
static int g_forced_viewport = 0;
static std::string g_test_script;

const std::string& Platform_GetDataDir() { return g_data_dir; }
const std::string& Platform_GetUserDir() { return g_user_dir; }
const std::string& Platform_GetAppResPath() { return g_app_res_path; }
bool Platform_IsHeadless() { return g_headless; }
int Platform_GetForcedViewport() { return g_forced_viewport; }
const std::string& Platform_GetTestScript() { return g_test_script; }

int main(int argc, char** argv) {
#ifdef _WIN32
    SetUnhandledExceptionFilter(realmz_crash_handler);
#endif
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--data-dir") == 0 && i + 1 < argc) {
            g_data_dir = argv[++i];
        } else if (std::strcmp(argv[i], "--user-dir") == 0 && i + 1 < argc) {
            g_user_dir = argv[++i];
        } else if (std::strcmp(argv[i], "--app-res") == 0 && i + 1 < argc) {
            g_app_res_path = argv[++i];
        } else if (std::strcmp(argv[i], "--headless") == 0) {
            g_headless = true;
        } else if (std::strcmp(argv[i], "--640") == 0) {
            g_forced_viewport = 640;
        } else if (std::strcmp(argv[i], "--800") == 0) {
            g_forced_viewport = 800;
        } else if (std::strcmp(argv[i], "--test-script") == 0 && i + 1 < argc) {
            g_test_script = argv[++i];
        }
    }

    if (g_headless) {
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
        SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS)) {
        std::fprintf(stderr, "[RealmzSDL] SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    VFS_Init();
    ResMgr_Init();

    realmz_game_main();

    SDL_Quit();
    return 0;
}
