#include "PlatformInternal.hpp"
#include "ToolboxState.hpp"

#include <SDL3/SDL_filesystem.h>
#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <unordered_map>

namespace fs = std::filesystem;

namespace {

struct ResEntry {
    ResType type = 0;
    short id = 0;
    uint8_t attrs = 0;
    std::string name;
    std::vector<uint8_t> raw;
    Handle handle = nullptr;
    bool modified = false;
};

struct ResFile {
    short refnum = 0;
    std::string host_path;
    std::string mac_path;
    bool writable = false;
    bool dirty = false;
    std::vector<std::shared_ptr<ResEntry>> entries;

    std::shared_ptr<ResEntry> find(ResType type, short id) const {
        for (const auto& e : entries) {
            if (e->type == type && e->id == id) return e;
        }
        return nullptr;
    }

    std::shared_ptr<ResEntry> find_by_handle(Handle h) const {
        for (const auto& e : entries) {
            if (e->handle == h) return e;
        }
        return nullptr;
    }
};

std::vector<std::shared_ptr<ResFile>> g_files;
size_t g_search_start = 0;
short g_next_refnum = 1;
OSErr g_res_err = noErr;

/* Extract raw Mac resource fork bytes from either a bare resource fork or AppleSingle/AppleDouble. */
bool extract_resource_fork(const std::vector<uint8_t>& file_bytes, const uint8_t*& out_ptr, size_t& out_len) {
    if (file_bytes.size() < 16) return false;
    ByteReader r(file_bytes.data(), file_bytes.size());
    uint32_t magic = r.peek_u32b(0);
    if (magic == 0x00051607u || magic == 0x00051600u) {
        if (file_bytes.size() < 26) return false;
        uint16_t num_entries = r.peek_u16b(24);
        for (uint16_t i = 0; i < num_entries; i++) {
            size_t off = 26 + static_cast<size_t>(i) * 12;
            if (off + 12 > file_bytes.size()) break;
            uint32_t eid = r.peek_u32b(off);
            uint32_t eoff = r.peek_u32b(off + 4);
            uint32_t elen = r.peek_u32b(off + 8);
            if (eid == 2 && static_cast<size_t>(eoff) + elen <= file_bytes.size()) {
                out_ptr = file_bytes.data() + eoff;
                out_len = elen;
                return elen >= 16;
            }
        }
        return false;
    }
    out_ptr = file_bytes.data();
    out_len = file_bytes.size();
    return true;
}

bool parse_resource_fork(const std::vector<uint8_t>& file_bytes, std::vector<std::shared_ptr<ResEntry>>& out_entries) {
    if (file_bytes.empty()) return true; /* Empty newly created resource file */
    const uint8_t* ptr = nullptr;
    size_t len = 0;
    if (!extract_resource_fork(file_bytes, ptr, len)) return false;

    ByteReader r(ptr, len);
    uint32_t data_off = r.u32b();
    uint32_t map_off = r.u32b();
    uint32_t data_len = r.u32b();
    uint32_t map_len = r.u32b();
    (void)data_len;
    (void)map_len;
    if (map_off + 30 > len) return false;

    uint16_t tlist_rel = r.peek_u16b(map_off + 24);
    uint16_t nlist_rel = r.peek_u16b(map_off + 26);
    size_t tbase = static_cast<size_t>(map_off) + tlist_rel;
    size_t nbase = static_cast<size_t>(map_off) + nlist_rel;
    if (tbase + 2 > len) return false;

    uint16_t num_types_m1 = r.peek_u16b(tbase);
    if (num_types_m1 == 0xFFFF) return true; /* 0 types */
    size_t num_types = static_cast<size_t>(num_types_m1) + 1;

    for (size_t ti = 0; ti < num_types; ti++) {
        size_t te_off = tbase + 2 + ti * 8;
        if (te_off + 8 > len) break;
        ResType rtype = r.peek_u32b(te_off);
        uint16_t count_m1 = r.peek_u16b(te_off + 4);
        uint16_t ref_rel = r.peek_u16b(te_off + 6);
        size_t rbase = tbase + ref_rel;
        size_t count = static_cast<size_t>(count_m1) + 1;

        for (size_t ri = 0; ri < count; ri++) {
            size_t re_off = rbase + ri * 12;
            if (re_off + 12 > len) break;
            short rid = static_cast<short>(r.peek_u16b(re_off));
            uint16_t name_rel = r.peek_u16b(re_off + 2);
            uint32_t attr_doff = r.peek_u32b(re_off + 4);
            uint8_t attrs = static_cast<uint8_t>((attr_doff >> 24) & 0xFF);
            uint32_t item_doff = data_off + (attr_doff & 0x00FFFFFFu);
            if (item_doff + 4 > len) continue;
            uint32_t rlen = r.peek_u32b(item_doff);
            if (static_cast<size_t>(item_doff) + 4 + rlen > len) continue;

            auto entry = std::make_shared<ResEntry>();
            entry->type = rtype;
            entry->id = rid;
            entry->attrs = attrs;
            entry->raw.assign(ptr + item_doff + 4, ptr + item_doff + 4 + rlen);

            if (name_rel != 0xFFFF && nbase + name_rel < len) {
                uint8_t nlen = ptr[nbase + name_rel];
                if (nbase + name_rel + 1 + nlen <= len) {
                    entry->name.assign(reinterpret_cast<const char*>(ptr + nbase + name_rel + 1), nlen);
                }
            }
            out_entries.push_back(std::move(entry));
        }
    }
    return true;
}

std::vector<uint8_t> serialize_resource_fork(const std::vector<std::shared_ptr<ResEntry>>& entries) {
    /* Standard Mac Resource Fork format (Inside Macintosh: More Macintosh Toolbox) */
    std::map<ResType, std::vector<std::shared_ptr<ResEntry>>> by_type;
    for (const auto& e : entries) {
        by_type[e->type].push_back(e);
    }

    ByteWriter data_sec;
    std::unordered_map<const ResEntry*, uint32_t> data_offsets;
    for (const auto& [type, list] : by_type) {
        for (const auto& e : list) {
            data_offsets[e.get()] = static_cast<uint32_t>(data_sec.buf.size());
            data_sec.u32b(static_cast<uint32_t>(e->raw.size()));
            if (!e->raw.empty()) data_sec.write(e->raw.data(), e->raw.size());
        }
    }

    ByteWriter name_sec;
    std::unordered_map<const ResEntry*, uint16_t> name_offsets;
    for (const auto& [type, list] : by_type) {
        for (const auto& e : list) {
            if (!e->name.empty()) {
                name_offsets[e.get()] = static_cast<uint16_t>(name_sec.buf.size());
                uint8_t nl = static_cast<uint8_t>(std::min<size_t>(255, e->name.size()));
                name_sec.u8(nl);
                name_sec.write(e->name.data(), nl);
            } else {
                name_offsets[e.get()] = 0xFFFF;
            }
        }
    }

    ByteWriter map_sec;
    map_sec.zeros(16); /* Header copy filled below */
    map_sec.zeros(4);  /* Next map handle */
    map_sec.u16b(0);   /* File ref num */
    map_sec.u16b(0);   /* Fork attributes */
    uint16_t tlist_off = 28;
    size_t type_list_bytes = 2 + by_type.size() * 8;
    size_t ref_list_bytes = 0;
    for (const auto& [type, list] : by_type) ref_list_bytes += list.size() * 12;
    uint16_t nlist_off = static_cast<uint16_t>(tlist_off + type_list_bytes + ref_list_bytes);
    map_sec.u16b(tlist_off);
    map_sec.u16b(nlist_off);

    map_sec.u16b(by_type.empty() ? 0xFFFF : static_cast<uint16_t>(by_type.size() - 1));
    size_t cur_ref_off = type_list_bytes;
    for (const auto& [type, list] : by_type) {
        map_sec.u32b(type);
        map_sec.u16b(static_cast<uint16_t>(list.size() - 1));
        map_sec.u16b(static_cast<uint16_t>(cur_ref_off));
        cur_ref_off += list.size() * 12;
    }
    for (const auto& [type, list] : by_type) {
        for (const auto& e : list) {
            map_sec.s16b(e->id);
            map_sec.u16b(name_offsets[e.get()]);
            uint32_t doff = data_offsets[e.get()] & 0x00FFFFFFu;
            map_sec.u32b((static_cast<uint32_t>(e->attrs) << 24) | doff);
            map_sec.u32b(0);
        }
    }
    if (!name_sec.buf.empty()) map_sec.write(name_sec.buf.data(), name_sec.buf.size());

    uint32_t data_off = 256;
    uint32_t data_len = static_cast<uint32_t>(data_sec.buf.size());
    uint32_t map_off = data_off + data_len;
    uint32_t map_len = static_cast<uint32_t>(map_sec.buf.size());

    map_sec.patch_u32b(0, data_off);
    map_sec.patch_u32b(4, map_off);
    map_sec.patch_u32b(8, data_len);
    map_sec.patch_u32b(12, map_len);

    ByteWriter out;
    out.u32b(data_off);
    out.u32b(map_off);
    out.u32b(data_len);
    out.u32b(map_len);
    out.zeros(256 - 16);
    if (!data_sec.buf.empty()) out.write(data_sec.buf.data(), data_sec.buf.size());
    out.write(map_sec.buf.data(), map_sec.buf.size());
    return out.buf;
}

/*
 * PRFN #128 (PrefRecord33) host <-> big-endian 68k conversion!
 * PrefRecord33 layout in variables.h (0x140 = 320 bytes on 68k/Win64):
 *   +0x00: short delayspeed, oldspeed, oldvolume, volume (4 shorts = 8 B)
 *   +0x08: 30 char flags (30 B, +0x08..+0x25)
 *   +0x26: short defaultfont (2 B)
 *   +0x28: long serial (4 B on 68k; Note: on LP64 sizeof(long)==8, handled below)
 *   +0x2C: Str255 name_str (256 B)
 *   +0x12C: char autonote, blank1, blank2, blank3 (4 B)
 *   +0x130: short blank4..blank11 (8 shorts = 16 B)
 * Total on-disk 68k size: 320 bytes (0x140). Older Mac pref files may be 64..318 bytes
 * with variable-length name_str — handled cleanly!
 */
constexpr size_t kPrfnDiskSize = 320;

/* Decode big-endian PRFN #128 disk bytes into host-endian 320-byte PrefRecord33 memory
 * (stage_c_sources.py normalizes `long serial` -> `SInt32 serial` on all platforms, incl. LP64!) */
std::vector<uint8_t> decode_prfn_for_host(const std::vector<uint8_t>& raw) {
    constexpr size_t off_defaultfont = 8 + 30; /* 0x26 */
    constexpr size_t off_serial_host = 0x28;
    constexpr size_t off_name_host = 0x2C;
    constexpr size_t off_autonote_host = 0x12C;
    constexpr size_t off_blank4_host = 0x130;
    constexpr size_t total_host = 0x140; /* 320 bytes */

    std::vector<uint8_t> out(total_host, 0);
    if (raw.size() < 44) return out;

    ByteReader r(raw.data(), raw.size());
    /* 4 shorts */
    for (int i = 0; i < 4; i++) {
        int16_t v = r.s16b();
        std::memcpy(out.data() + i * 2, &v, 2);
    }
    /* 30 char flags */
    r.read_bytes(out.data() + 8, 30);
    /* defaultfont */
    {
        int16_t df = r.s16b();
        std::memcpy(out.data() + off_defaultfont, &df, 2);
    }
    /* 32-bit big-endian serial -> host SInt32 */
    {
        SInt32 ser = r.s32b();
        std::memcpy(out.data() + off_serial_host, &ser, sizeof(SInt32));
    }

    if (raw.size() >= 316) {
        /* Full-size fixed Str255[256] format */
        r.read_bytes(out.data() + off_name_host, 256);
        r.read_bytes(out.data() + off_autonote_host, 4);
        for (int i = 0; i < 8 && r.remaining() >= 2; i++) {
            int16_t b = r.s16b();
            std::memcpy(out.data() + off_blank4_host + i * 2, &b, 2);
        }
    } else {
        /* Compact legacy 64-byte resource with variable-length Pascal name_str */
        uint8_t nlen = r.u8();
        out[off_name_host] = nlen;
        r.read_bytes(out.data() + off_name_host + 1, nlen);
        if (r.remaining() >= 4) {
            r.read_bytes(out.data() + off_autonote_host, 4);
        }
        for (int i = 0; i < 8 && r.remaining() >= 2; i++) {
            int16_t b = r.s16b();
            std::memcpy(out.data() + off_blank4_host + i * 2, &b, 2);
        }
    }
    return out;
}

/* Encode host-endian PrefRecord33 memory into big-endian 68k disk bytes */
std::vector<uint8_t> encode_prfn_for_disk(const uint8_t* data, size_t size) {
    constexpr size_t off_defaultfont = 0x26;
    constexpr size_t off_serial_host = 0x28;
    constexpr size_t off_name_host = 0x2C;
    constexpr size_t off_autonote_host = 0x12C;
    constexpr size_t off_blank4_host = 0x130;
    constexpr size_t total_host = 0x140;

    if (size < total_host) return std::vector<uint8_t>(data, data + size);

    ByteWriter w;
    for (int i = 0; i < 4; i++) {
        int16_t v = 0;
        std::memcpy(&v, data + i * 2, 2);
        w.s16b(v);
    }
    w.write(data + 8, 30);
    {
        int16_t df = 0;
        std::memcpy(&df, data + off_defaultfont, 2);
        w.s16b(df);
    }
    {
        SInt32 ser = 0;
        std::memcpy(&ser, data + off_serial_host, sizeof(SInt32));
        w.s32b(ser);
    }
    w.write(data + off_name_host, 256);
    w.write(data + off_autonote_host, 4);
    for (int i = 0; i < 8; i++) {
        int16_t b = 0;
        std::memcpy(&b, data + off_blank4_host + i * 2, 2);
        w.s16b(b);
    }
    return w.buf;
}

std::shared_ptr<ResFile> find_file(short refnum) {
    for (const auto& f : g_files) {
        if (f->refnum == refnum) return f;
    }
    return nullptr;
}

Handle ensure_entry_handle(const std::shared_ptr<ResEntry>& e) {
    if (!e->handle) {
        if (e->type == 0x5052464Eu /* 'PRFN' */ && e->id == 128) {
            auto host_bytes = decode_prfn_for_host(e->raw);
            e->handle = Mem_NewHandleWithData(host_bytes.data(), host_bytes.size());
        } else {
            e->handle = Mem_NewHandleWithData(e->raw.data(), e->raw.size());
        }
    }
    return e->handle;
}

void write_res_file(const std::shared_ptr<ResFile>& f) {
    if (!f || !f->dirty) return;
    /* Always sync modified handle bytes back to e->raw so in-memory reads stay coherent */
    for (auto& e : f->entries) {
        if (e->modified && e->handle && Mem_IsValidHandle(e->handle)) {
            size_t sz = Mem_GetHandleSize(e->handle);
            const auto* p = reinterpret_cast<const uint8_t*>(*e->handle);
            if (e->type == 0x5052464Eu /* 'PRFN' */ && e->id == 128) {
                e->raw = encode_prfn_for_disk(p, sz);
            } else {
                e->raw.assign(p, p + sz);
            }
            e->modified = false;
        }
    }
    if (!f->writable && !f->mac_path.empty()) {
        /* Copy-on-write into user_root for files opened via OpenResFile (never mutate data_root) */
        std::string cow_path = VFS_ResolveResourceWritePath(f->mac_path, false);
        if (!cow_path.empty()) {
            f->host_path = cow_path;
            f->writable = true;
        }
    }
    if (f->writable && !f->host_path.empty()) {
        auto bytes = serialize_resource_fork(f->entries);
        VFS_WriteWholeFile(f->host_path, bytes.data(), bytes.size());
    }
    f->dirty = false;
}

short open_res_file_host(const std::string& host_path, bool writable, const std::string& mac_path = {}) {
    if (host_path.empty()) {
        g_res_err = fnfErr;
        return -1;
    }
    bool ok = false;
    auto bytes = VFS_ReadWholeFile(host_path, &ok);
    if (!ok) {
        g_res_err = fnfErr;
        return -1;
    }
    auto f = std::make_shared<ResFile>();
    f->refnum = g_next_refnum++;
    f->host_path = host_path;
    f->mac_path = mac_path;
    f->writable = writable;
    if (!parse_resource_fork(bytes, f->entries)) {
        g_res_err = resFNotFound;
        return -1;
    }
    g_files.insert(g_files.begin(), f);
    g_search_start = 0;
    g_res_err = noErr;
    QD_ClearResourceCaches();
    std::fprintf(stderr, "[ResMgr] Opened ref=%d (%zu resources): %s\n",
                 f->refnum, f->entries.size(), host_path.c_str());
    return f->refnum;
}

} // namespace

void ResMgr_Init() {
    if (!g_files.empty()) return;
    VFS_Init();

    /* Load the application resource fork (Realmz_807_68k_resources.rsrc / Realmz.rsrc) as ref 1 */
    std::vector<fs::path> candidates;
    if (!Platform_GetAppResPath().empty()) {
        candidates.emplace_back(Platform_GetAppResPath());
    }
    if (const char* base = SDL_GetBasePath()) {
        std::string bs(base);
        while (!bs.empty() && (bs.back() == '/' || bs.back() == '\\')) bs.pop_back();
        fs::path bp(bs);
        candidates.push_back(bp / "Realmz_807_68k_resources.rsrc");
        candidates.push_back(bp / "Realmz.rsrc");
        candidates.push_back(bp / "resources" / "Realmz_807_68k_resources.rsrc");
        fs::path cur = bp;
        for (int up = 0; up < 4; up++) {
            cur = cur.parent_path();
            if (cur.empty()) break;
            candidates.push_back(cur / "resources" / "Realmz_807_68k_resources.rsrc");
        }
    }
    std::error_code ec;
    candidates.push_back(fs::current_path(ec) / "resources" / "Realmz_807_68k_resources.rsrc");

    for (const auto& c : candidates) {
        if (fs::is_regular_file(c, ec)) {
            if (open_res_file_host(c.string(), false) > 0) return;
        }
    }

    /* Fallback: create an empty application resource fork ref=1 so CurResFile() is always valid */
    auto f = std::make_shared<ResFile>();
    f->refnum = g_next_refnum++;
    f->host_path = "<builtin>";
    g_files.push_back(f);
    std::fprintf(stderr, "[ResMgr] WARNING: App resource file not found; using empty ref 1\n");
}

void ResMgr_FlushAllWritable() {
    for (const auto& f : g_files) {
        write_res_file(f);
    }
}

void ResMgr_OnHandleDisposed(Handle h) {
    if (!h) return;
    for (const auto& f : g_files) {
        auto e = f->find_by_handle(h);
        if (e) {
            e->handle = nullptr;
            e->modified = false;
        }
    }
}

bool ResMgr_GetRawResource(ResType type, short id, std::vector<uint8_t>& out, bool current_only) {
    if (g_files.empty()) ResMgr_Init();
    size_t end = current_only ? std::min(g_search_start + 1, g_files.size()) : g_files.size();
    for (size_t i = g_search_start; i < end; i++) {
        auto e = g_files[i]->find(type, id);
        if (e) {
            out = e->raw;
            g_res_err = noErr;
            return true;
        }
    }
    g_res_err = resNotFound;
    return false;
}

bool ResMgr_GetFirstOfType(ResType type, std::vector<uint8_t>& out, short* out_id) {
    if (g_files.empty()) ResMgr_Init();
    for (size_t i = g_search_start; i < g_files.size(); i++) {
        for (const auto& e : g_files[i]->entries) {
            if (e->type == type) {
                out = e->raw;
                if (out_id) *out_id = e->id;
                return true;
            }
        }
    }
    return false;
}

std::string ResMgr_GetIndStringStd(short strListID, short index) {
    if (index < 1) return {};
    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x53545223u /* 'STR#' */, strListID, raw)) {
        return {};
    }
    if (raw.size() < 2) return {};
    ByteReader r(raw.data(), raw.size());
    uint16_t count = r.u16b();
    if (static_cast<uint16_t>(index) > count) return {};
    for (uint16_t i = 1; i <= count; i++) {
        std::string s = r.pstr();
        if (static_cast<short>(i) == index) return s;
    }
    return {};
}

extern "C" {

void FSpCreateResFile(const FSSpec* spec, OSType, OSType, ScriptCode) {
    if (!spec) { g_res_err = paramErr; return; }
    std::string name = PStrToStd(spec->name);
    std::string host = VFS_ResolveResourceWritePath(name, spec->parID == 1);
    if (host.empty()) { g_res_err = ioErr; return; }
    std::error_code ec;
    if (!fs::exists(host, ec)) {
        std::vector<std::shared_ptr<ResEntry>> empty;
        auto bytes = serialize_resource_fork(empty);
        VFS_WriteWholeFile(host, bytes.data(), bytes.size());
    }
    g_res_err = noErr;
}

short FSpOpenResFile(const FSSpec* spec, signed char permission) {
    if (!spec) { g_res_err = paramErr; return -1; }
    std::string name = PStrToStd(spec->name);
    bool is_pref = (spec->parID == 1);
    bool writable = (permission == fsCurPerm || permission == fsWrPerm ||
                     permission == fsRdWrPerm || permission == fsRdWrShPerm);
    std::string host = VFS_ResolveResourceReadPath(name, is_pref);
    if (host.empty() && writable) {
        host = VFS_ResolveResourceWritePath(name, is_pref);
    }
    return open_res_file_host(host, writable);
}

short OpenResFile(ConstStr255Param fileName) {
    if (!fileName) { g_res_err = paramErr; return -1; }
    std::string name = PStrToStd(fileName);
    std::string host = VFS_ResolveResourceReadPath(name, false);
    if (host.empty() && name.find("Realmz Update Gem 8") != std::string::npos) {
        /* Fallback to bundled resources/Realmz_Update_Gem_8.rsrc (restores 24-item Music menu) */
        std::vector<fs::path> cands;
        if (!Platform_GetAppResPath().empty()) {
            cands.push_back(fs::path(Platform_GetAppResPath()).parent_path() / "Realmz_Update_Gem_8.rsrc");
        }
        if (const char* base = SDL_GetBasePath()) {
            std::string bs(base);
            while (!bs.empty() && (bs.back() == '/' || bs.back() == '\\')) bs.pop_back();
            fs::path bp(bs);
            cands.push_back(bp / "Realmz_Update_Gem_8.rsrc");
            cands.push_back(bp / "resources" / "Realmz_Update_Gem_8.rsrc");
            fs::path cur = bp;
            for (int up = 0; up < 4; up++) {
                cur = cur.parent_path();
                if (cur.empty()) break;
                cands.push_back(cur / "resources" / "Realmz_Update_Gem_8.rsrc");
            }
        }
        std::error_code ec;
        cands.push_back(fs::current_path(ec) / "resources" / "Realmz_Update_Gem_8.rsrc");
        for (const auto& c : cands) {
            if (fs::is_regular_file(c, ec)) { host = c.string(); break; }
        }
    }
    if (host.empty()) {
        g_res_err = fnfErr;
        return -1;
    }
    /* Pass mac_path so OpenResFile files copy-on-write to user_root if modified */
    return open_res_file_host(host, false, name);
}

void CloseResFile(short refNum) {
    for (size_t idx = 0; idx < g_files.size(); ++idx) {
        if (g_files[idx]->refnum == refNum) {
            auto f = g_files[idx];
            write_res_file(f);
            std::vector<Handle> to_dispose;
            for (auto& e : f->entries) {
                if (e->handle) {
                    to_dispose.push_back(e->handle);
                    e->handle = nullptr;
                }
            }
            g_files.erase(g_files.begin() + static_cast<std::ptrdiff_t>(idx));
            if (idx < g_search_start) {
                --g_search_start;
            } else if (idx == g_search_start || g_search_start >= g_files.size()) {
                g_search_start = 0;
            }
            for (Handle h : to_dispose) {
                if (Mem_IsValidHandle(h)) DisposeHandle(h);
            }
            QD_ClearResourceCaches();
            g_res_err = noErr;
            return;
        }
    }
    g_res_err = noErr;
}

short CurResFile(void) {
    if (g_files.empty()) ResMgr_Init();
    if (g_search_start < g_files.size()) return g_files[g_search_start]->refnum;
    return g_files.empty() ? 0 : g_files.front()->refnum;
}

void UseResFile(short refNum) {
    if (refNum == 0) {
        g_search_start = 0;
        g_res_err = noErr;
        return;
    }
    for (size_t i = 0; i < g_files.size(); i++) {
        if (g_files[i]->refnum == refNum) {
            g_search_start = i;
            g_res_err = noErr;
            return;
        }
    }
    g_res_err = resFNotFound;
}

OSErr ResError(void) { return g_res_err; }

short CountResources(ResType theType) {
    short cnt = 0;
    for (size_t i = g_search_start; i < g_files.size(); i++) {
        for (const auto& e : g_files[i]->entries) {
            if (e->type == theType) cnt++;
        }
    }
    g_res_err = noErr;
    return cnt;
}

void GetResInfo(Handle theResource, short* theID, ResType* theType, Str255 name) {
    for (const auto& f : g_files) {
        auto e = f->find_by_handle(theResource);
        if (e) {
            if (theID) *theID = e->id;
            if (theType) *theType = e->type;
            if (name) StdToPStr(name, e->name);
            g_res_err = noErr;
            return;
        }
    }
    g_res_err = resNotFound;
}

short GetResAttrs(Handle theResource) {
    for (const auto& f : g_files) {
        auto e = f->find_by_handle(theResource);
        if (e) {
            g_res_err = noErr;
            return e->attrs;
        }
    }
    g_res_err = resNotFound;
    return 0;
}

void SetResAttrs(Handle theResource, short attrs) {
    for (const auto& f : g_files) {
        auto e = f->find_by_handle(theResource);
        if (e) {
            e->attrs = static_cast<uint8_t>(attrs & 0xFF);
            g_res_err = noErr;
            return;
        }
    }
    g_res_err = resNotFound;
}

Handle GetResource(ResType theType, short theID) {
    if (g_files.empty()) ResMgr_Init();
    for (size_t i = g_search_start; i < g_files.size(); i++) {
        auto e = g_files[i]->find(theType, theID);
        if (e) {
            g_res_err = noErr;
            return ensure_entry_handle(e);
        }
    }
    g_res_err = resNotFound;
    return nullptr;
}

Handle Get1Resource(ResType theType, short theID) {
    if (g_files.empty()) ResMgr_Init();
    if (g_search_start < g_files.size()) {
        auto e = g_files[g_search_start]->find(theType, theID);
        if (e) {
            g_res_err = noErr;
            return ensure_entry_handle(e);
        }
    }
    g_res_err = resNotFound;
    return nullptr;
}

SInt32 SizeResource(Handle theResource) {
    if (!theResource) { g_res_err = resNotFound; return -1; }
    g_res_err = noErr;
    return static_cast<SInt32>(Mem_GetHandleSize(theResource));
}

void AddResource(Handle theData, ResType theType, short theID, ConstStr255Param name) {
    if (!theData || g_files.empty() || g_search_start >= g_files.size()) {
        g_res_err = addResFailed;
        return;
    }
    auto f = g_files[g_search_start];
    /* Replace if existing */
    auto& entries = f->entries;
    entries.erase(std::remove_if(entries.begin(), entries.end(),
        [&](const std::shared_ptr<ResEntry>& e) { return e->type == theType && e->id == theID; }),
        entries.end());

    auto e = std::make_shared<ResEntry>();
    e->type = theType;
    e->id = theID;
    e->name = name ? PStrToStd(name) : "";
    e->handle = theData;
    e->modified = true;
    size_t sz = Mem_GetHandleSize(theData);
    const auto* p = reinterpret_cast<const uint8_t*>(*theData);
    if (theType == 0x5052464Eu && theID == 128) {
        e->raw = encode_prfn_for_disk(p, sz);
    } else if (sz > 0) {
        e->raw.assign(p, p + sz);
    }
    entries.push_back(std::move(e));
    f->dirty = true;
    g_res_err = noErr;
}

void ChangedResource(Handle theResource) {
    for (const auto& f : g_files) {
        auto e = f->find_by_handle(theResource);
        if (e) {
            e->modified = true;
            f->dirty = true;
            g_res_err = noErr;
            return;
        }
    }
    g_res_err = resNotFound;
}

void WriteResource(Handle theResource) {
    for (const auto& f : g_files) {
        auto e = f->find_by_handle(theResource);
        if (e) {
            e->modified = true;
            f->dirty = true;
            write_res_file(f);
            g_res_err = noErr;
            return;
        }
    }
    g_res_err = resNotFound;
}

void RmveResource(Handle theResource) {
    for (const auto& f : g_files) {
        auto& entries = f->entries;
        for (auto it = entries.begin(); it != entries.end(); ++it) {
            if ((*it)->handle == theResource) {
                (*it)->handle = nullptr; /* Caller owns memory after RmveResource */
                entries.erase(it);
                f->dirty = true;
                g_res_err = noErr;
                return;
            }
        }
    }
    g_res_err = rmvResFailed;
}

void UpdateResFile(short refNum) {
    auto f = find_file(refNum);
    if (!f) { g_res_err = resFNotFound; return; }
    write_res_file(f);
    g_res_err = noErr;
}

void ReleaseResource(Handle theResource) {
    if (!theResource) return;
    for (const auto& f : g_files) {
        auto e = f->find_by_handle(theResource);
        if (e) {
            if (!e->modified) {
                e->handle = nullptr;
                DisposeHandle(theResource);
            }
            g_res_err = noErr;
            return;
        }
    }
    /* Not tracked as resource: still safe to dispose if valid handle */
    if (Mem_IsValidHandle(theResource)) {
        DisposeHandle(theResource);
    }
    g_res_err = noErr;
}

void DetachResource(Handle theResource) {
    for (const auto& f : g_files) {
        auto e = f->find_by_handle(theResource);
        if (e) {
            if (!e->modified) {
                e->handle = nullptr;
            }
            g_res_err = noErr;
            return;
        }
    }
    g_res_err = noErr;
}

void GetIndString(Str255 theString, short strListID, short index) {
    if (!theString) return;
    std::string s = ResMgr_GetIndStringStd(strListID, index);
    StdToPStr(theString, s);
}

void realmz_GetIndString(Str255 theString, short strListID, short index) {
    GetIndString(theString, strListID, index);
}

} // extern "C"
