#include "ToolboxState.hpp"

#include <SDL3/SDL_dialog.h>
#include <SDL3/SDL_filesystem.h>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <vector>

namespace fs = std::filesystem;

namespace {

fs::path g_data_root;
fs::path g_user_root;
bool g_vfs_inited = false;

std::string to_lower_ascii(std::string s) {
    for (char& ch : s) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return s;
}

/* Split Classic Mac ':' path into relative path segments. */
std::vector<std::string> split_mac_path(const std::string& mac_path) {
    std::vector<std::string> parts;
    std::string cur;
    for (size_t i = 0; i < mac_path.size(); i++) {
        char ch = mac_path[i];
        if (ch == ':' || ch == '/' || ch == '\\') {
            if (!cur.empty()) {
                parts.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) parts.push_back(cur);
    return parts;
}

/* Case-insensitive resolution of `parts` under `base_dir` for Linux/macOS/Windows portability. */
fs::path resolve_ci(const fs::path& base_dir, const std::vector<std::string>& parts, bool must_exist) {
    fs::path cur = base_dir;
    for (size_t i = 0; i < parts.size(); i++) {
        fs::path direct = cur / parts[i];
        std::error_code ec;
        if (fs::exists(direct, ec)) {
            cur = direct;
            continue;
        }
        bool found = false;
        if (fs::is_directory(cur, ec)) {
            std::string want = to_lower_ascii(parts[i]);
            for (const auto& entry : fs::directory_iterator(cur, ec)) {
                if (to_lower_ascii(entry.path().filename().string()) == want) {
                    cur = entry.path();
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            if (must_exist) return {};
            cur = direct;
        }
    }
    return cur;
}

bool looks_like_realmz_data(const fs::path& dir) {
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) return false;
    auto df = resolve_ci(dir, {"Data Files", "The Family Jewels.rsrc"}, true);
    if (!df.empty()) return true;
    auto df2 = resolve_ci(dir, {"Data Files", "._The Family Jewels"}, true);
    if (!df2.empty()) return true;
    auto df3 = resolve_ci(dir, {"Data Files", "The Family Jewels"}, true);
    return !df3.empty();
}

} // namespace

void VFS_Init() {
    if (g_vfs_inited) return;
    g_vfs_inited = true;

    /* 1. Determine data directory */
    if (!Platform_GetDataDir().empty()) {
        g_data_root = fs::path(Platform_GetDataDir());
    } else if (const char* env_dir = std::getenv("REALMZ_DATA_DIR"); env_dir && env_dir[0]) {
        g_data_root = fs::path(env_dir);
    } else {
        std::vector<fs::path> candidates;
        if (const char* base = SDL_GetBasePath()) {
            fs::path bp(base);
            candidates.push_back(bp);
            candidates.push_back(bp.parent_path());
            candidates.push_back(bp.parent_path().parent_path());
        }
        std::error_code ec;
        candidates.push_back(fs::current_path(ec));
        for (const auto& c : candidates) {
            if (!c.empty() && looks_like_realmz_data(c)) {
                g_data_root = c;
                break;
            }
        }
        if (g_data_root.empty()) {
            g_data_root = candidates.empty() ? fs::current_path(ec) : candidates.front();
        }
    }

    /* 2. Determine writable user directory */
    if (!Platform_GetUserDir().empty()) {
        g_user_root = fs::path(Platform_GetUserDir());
    } else {
        char* pref = SDL_GetPrefPath("Fantasoft", "Realmz");
        if (pref) {
            g_user_root = fs::path(pref);
            SDL_free(pref);
        } else {
            g_user_root = g_data_root / "userdata";
        }
    }

    std::error_code ec;
    fs::create_directories(g_user_root, ec);
    fs::create_directories(g_user_root / "Save", ec);
    fs::create_directories(g_user_root / "Character Files", ec);
    fs::create_directories(g_user_root / "Data Files", ec);

    std::fprintf(stderr, "[VFS] data_dir = %s\n", g_data_root.string().c_str());
    std::fprintf(stderr, "[VFS] user_dir = %s\n", g_user_root.string().c_str());
}

std::string VFS_ResolveReadPath(const std::string& mac_path) {
    VFS_Init();
    auto parts = split_mac_path(mac_path);
    if (parts.empty()) return {};

    /* User overrides take precedence over bundled/read-only data dir */
    fs::path u = resolve_ci(g_user_root, parts, true);
    if (!u.empty()) return u.string();

    fs::path d = resolve_ci(g_data_root, parts, true);
    if (!d.empty()) return d.string();

    return {};
}

std::string VFS_ResolveWritePath(const std::string& mac_path) {
    VFS_Init();
    auto parts = split_mac_path(mac_path);
    if (parts.empty()) return {};

    fs::path target = resolve_ci(g_user_root, parts, false);
    std::error_code ec;
    fs::create_directories(target.parent_path(), ec);
    return target.string();
}

static std::string find_rsrc_variant(const fs::path& root, const std::vector<std::string>& parts) {
    if (parts.empty()) return {};
    std::vector<std::string> dir_parts(parts.begin(), parts.end() - 1);
    std::string leaf = parts.back();

    /* Candidate leaf names: leaf.rsrc, leaf.rsf, ._leaf, macOS native fork, bare leaf */
    std::vector<std::string> leaves = {
        leaf + ".rsrc",
        leaf + ".rsf",
        "._" + leaf,
        leaf
    };
    for (const auto& l : leaves) {
        std::vector<std::string> cand = dir_parts;
        cand.push_back(l);
        fs::path p = resolve_ci(root, cand, true);
        std::error_code ec;
#ifdef __APPLE__
        if (!p.empty() && l == leaf) {
            fs::path nf = p / "..namedfork" / "rsrc";
            if (fs::exists(nf, ec) && fs::file_size(nf, ec) >= 16) {
                return nf.string();
            }
        }
#endif
        if (!p.empty() && fs::is_regular_file(p, ec) && fs::file_size(p, ec) >= 16) {
            return p.string();
        }
    }
    return {};
}

std::string VFS_ResolveResourceReadPath(const std::string& mac_path, bool is_pref_folder) {
    VFS_Init();
    auto parts = split_mac_path(mac_path);
    if (parts.empty()) return {};

    if (is_pref_folder) {
        std::vector<std::string> pref_parts = {"Preferences"};
        pref_parts.insert(pref_parts.end(), parts.begin(), parts.end());
        return find_rsrc_variant(g_user_root, pref_parts);
    }

    std::string u = find_rsrc_variant(g_user_root, parts);
    if (!u.empty()) return u;

    return find_rsrc_variant(g_data_root, parts);
}

std::string VFS_ResolveResourceWritePath(const std::string& mac_path, bool is_pref_folder) {
    VFS_Init();
    auto parts = split_mac_path(mac_path);
    if (parts.empty()) return {};

    std::vector<std::string> target_parts;
    if (is_pref_folder) target_parts.push_back("Preferences");
    target_parts.insert(target_parts.end(), parts.begin(), parts.end());
    std::string& leaf = target_parts.back();
    if (leaf.size() < 5 || to_lower_ascii(leaf.substr(leaf.size() - 5)) != ".rsrc") {
        leaf += ".rsrc";
    }
    fs::path p = resolve_ci(g_user_root, target_parts, false);
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    return p.string();
}

std::vector<uint8_t> VFS_ReadWholeFile(const std::string& host_path, bool* ok) {
    std::ifstream in(host_path, std::ios::binary | std::ios::ate);
    if (!in) {
        if (ok) *ok = false;
        return {};
    }
    std::streamsize sz = in.tellg();
    if (sz < 0) {
        if (ok) *ok = false;
        return {};
    }
    in.seekg(0, std::ios::beg);
    std::vector<uint8_t> buf(static_cast<size_t>(sz));
    if (sz > 0 && !in.read(reinterpret_cast<char*>(buf.data()), sz)) {
        if (ok) *ok = false;
        return {};
    }
    if (ok) *ok = true;
    return buf;
}

bool VFS_WriteWholeFile(const std::string& host_path, const void* data, size_t size) {
    std::error_code ec;
    fs::create_directories(fs::path(host_path).parent_path(), ec);
    std::ofstream out(host_path, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    if (size > 0) {
        out.write(static_cast<const char*>(data), static_cast<std::streamsize>(size));
    }
    return out.good();
}

extern "C" {

FILE* mac_fopen(const char* filename, const char* mode) {
    if (!filename || filename[0] == '\0' || !mode || mode[0] == '\0') {
        return nullptr;
    }
    VFS_Init();

    bool is_write = (mode[0] == 'w' || mode[0] == 'a');
    bool is_rw = (std::strchr(mode, '+') != nullptr);

    std::string host_path;
    if (is_write) {
        host_path = VFS_ResolveWritePath(filename);
    } else if (is_rw) {
        /* Copy-on-write: if file exists only in data_root, copy to user_root first */
        std::string write_path = VFS_ResolveWritePath(filename);
        std::error_code ec;
        if (!fs::exists(write_path, ec)) {
            std::string read_path = VFS_ResolveReadPath(filename);
            if (!read_path.empty() && fs::is_regular_file(read_path, ec)) {
                fs::copy_file(read_path, write_path, fs::copy_options::overwrite_existing, ec);
            }
        }
        host_path = write_path;
    } else {
        host_path = VFS_ResolveReadPath(filename);
        /* Special case: Realmz checks ":Realmz Manual" which may only exist as .rsrc */
        if (host_path.empty()) {
            std::string rsrc = VFS_ResolveResourceReadPath(filename, false);
            if (!rsrc.empty()) host_path = rsrc;
        }
    }

    if (host_path.empty()) return nullptr;

    std::error_code ec;
    if (fs::is_directory(host_path, ec)) {
        return nullptr;
    }

    /* Always open binary mode so CR/LF translation never corrupts Mac records */
    std::string bmode = mode;
    if (bmode.find('b') == std::string::npos) bmode.push_back('b');

    return std::fopen(host_path.c_str(), bmode.c_str());
}

int mac_remove(const char* filename) {
    if (!filename || filename[0] == '\0') return -1;
    VFS_Init();
    std::string p = VFS_ResolveWritePath(filename);
    if (p.empty()) return -1;
    std::error_code ec;
    return fs::remove(p, ec) ? 0 : -1;
}

OSErr FSMakeFSSpec(short vRefNum, SInt32 dirID, ConstStr255Param fileName, FSSpecPtr spec) {
    if (!spec) return paramErr;
    spec->vRefNum = vRefNum;
    spec->parID = dirID;
    if (fileName) {
        size_t len = fileName[0];
        if (len > 63) len = 63;
        spec->name[0] = static_cast<unsigned char>(len);
        std::memcpy(spec->name + 1, fileName + 1, len);
    } else {
        spec->name[0] = 0;
    }
    return noErr;
}

OSErr FSpDelete(const FSSpec* spec) {
    if (!spec) return paramErr;
    std::string name = PStrToStd(spec->name);
    if (name.empty()) return noErr;
    std::string p = VFS_ResolveResourceWritePath(name, spec->parID == 1);
    std::error_code ec;
    if (!p.empty()) fs::remove(p, ec);
    return noErr;
}

OSErr FindFolder(short, OSType, Boolean, short* foundVRefNum, SInt32* foundDirID) {
    if (foundVRefNum) *foundVRefNum = 0;
    if (foundDirID) *foundDirID = 1; /* Sentinel 1 = Preferences folder */
    return noErr;
}

OSErr FindFolder_glue(short a, OSType b, Boolean c, short* v, SInt32* d) {
    return FindFolder(a, b, c, v, d);
}

OSErr GetVInfo_glue(short, StringPtr volName, short* vRefNum, SInt32* freeBytes) {
    if (volName) StdToPStr(volName, "Macintosh HD");
    if (vRefNum) *vRefNum = 0;
    if (freeBytes) *freeBytes = 512 * 1024 * 1024;
    return noErr;
}

OSErr realmz_GetVInfo(short a, StringPtr b, short* v, SInt32* f) {
    return GetVInfo_glue(a, b, v, f);
}

OSErr realmz_GetFInfo(ConstStr255Param fileName, short, FInfo* fndrInfo) {
    if (fndrInfo) {
        std::memset(fndrInfo, 0, sizeof(*fndrInfo));
        /* Default to 'Warr' so imported Realmz character files pass partyselect's fdType check */
        fndrInfo->fdType = 0x57617272u; /* 'Warr' */
        fndrInfo->fdCreator = 0x524C4D5Au; /* 'RLMZ' */
        if (fileName && fileName[0] > 0) {
            std::string nm = PStrToStd(fileName);
            std::string host = VFS_ResolveReadPath(":Character Files:" + nm);
            std::error_code ec;
            if (!host.empty() && fs::is_regular_file(host, ec) && fs::file_size(host, ec) == 872) {
                fndrInfo->fdType = 0x57617272u; /* 'Warr' */
            }
        }
    }
    return noErr;
}

OSErr realmz_SetFInfo(ConstStr255Param, short, const FInfo*) {
    return noErr;
}

void GetAppParms(Str255 apName, short* apRefNum, Handle* apParam) {
    if (apName) StdToPStr(apName, "Realmz");
    if (apRefNum) *apRefNum = 1;
    if (apParam) *apParam = nullptr;
}

struct SFDialogState {
    bool done = false;
    std::string chosen_path;
};

static void SDLCALL sf_get_file_cb(void* userdata, const char* const* filelist, int) {
    auto* st = static_cast<SFDialogState*>(userdata);
    if (filelist && filelist[0] && filelist[0][0]) {
        st->chosen_path = filelist[0];
    }
    st->done = true;
}

void SFGetFile(Point, ConstStr255Param, void*, short, SFTypeList, void*, SFReply* reply) {
    if (!reply) return;
    std::memset(reply, 0, sizeof(*reply));
    reply->good = FALSE;
    if (Platform_IsHeadless()) return;

    VFS_Init();
    fs::path default_dir = g_user_root / "Character Files";
    std::error_code ec;
    if (!fs::is_directory(default_dir, ec)) {
        default_dir = g_data_root / "Character Files";
    }
    std::string default_loc = default_dir.string();

    SFDialogState st;
    SDL_ShowOpenFileDialog(sf_get_file_cb, &st, WM_GetSDLWindow(), nullptr, 0,
                           default_loc.empty() ? nullptr : default_loc.c_str(), false);

    while (!st.done && !Event_ShouldQuit()) {
        Event_PumpSDL(16);
        WM_Present();
    }
    Event_ResetMouseState();

    if (st.chosen_path.empty()) return;
    fs::path src(st.chosen_path);
    if (!fs::is_regular_file(src, ec)) return;

    std::string leaf = src.filename().string();
    /* Ensure the selected character file is accessible under :Character Files:<leaf> */
    fs::path dst = g_user_root / "Character Files" / leaf;
    fs::create_directories(dst.parent_path(), ec);
    if (!fs::equivalent(src, dst, ec)) {
        fs::copy_file(src, dst, fs::copy_options::overwrite_existing, ec);
    }

    reply->good = TRUE;
    reply->vRefNum = 0;
    reply->fType = 0x57617272u; /* 'Warr' */
    StdToPStr(reply->fName, leaf);
}

OSErr PBControl_glue(ParmBlkPtr, Boolean) { return noErr; }
OSErr PBStatus_glue(ParmBlkPtr, Boolean) { return noErr; }

} // extern "C"
