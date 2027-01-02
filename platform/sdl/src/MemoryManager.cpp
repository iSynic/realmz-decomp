#include "PlatformInternal.hpp"
#include "ToolboxState.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <random>
#include <unordered_map>

namespace {

struct HandleMeta {
    Ptr data = nullptr;
    size_t size = 0;
};

std::mutex g_mem_mtx;
std::unordered_map<Handle, std::unique_ptr<HandleMeta>> g_handles;
OSErr g_mem_err = noErr;

Handle alloc_handle_impl(size_t size, bool zero) {
    auto meta = std::make_unique<HandleMeta>();
    size_t alloc_sz = (size > 0) ? size : 1;
    meta->data = static_cast<Ptr>(zero ? std::calloc(1, alloc_sz) : std::malloc(alloc_sz));
    if (!meta->data) {
        g_mem_err = memFullErr;
        return nullptr;
    }
    meta->size = size;
    Handle h = &meta->data;
    {
        std::lock_guard<std::mutex> lk(g_mem_mtx);
        g_handles.emplace(h, std::move(meta));
    }
    g_mem_err = noErr;
    return h;
}

} // namespace

Handle Mem_NewHandleWithData(const void* data, size_t size) {
    Handle h = alloc_handle_impl(size, false);
    if (h && data && size > 0) {
        std::memcpy(*h, data, size);
    }
    return h;
}

bool Mem_IsValidHandle(Handle h) {
    if (!h) return false;
    std::lock_guard<std::mutex> lk(g_mem_mtx);
    return g_handles.find(h) != g_handles.end();
}

size_t Mem_GetHandleSize(Handle h) {
    if (!h) return 0;
    std::lock_guard<std::mutex> lk(g_mem_mtx);
    auto it = g_handles.find(h);
    if (it == g_handles.end()) return 0;
    return it->second->size;
}

void Mem_ReplaceHandleData(Handle h, const void* data, size_t size) {
    if (!h) return;
    std::lock_guard<std::mutex> lk(g_mem_mtx);
    auto it = g_handles.find(h);
    if (it == g_handles.end()) return;
    size_t alloc_sz = (size > 0) ? size : 1;
    Ptr nd = static_cast<Ptr>(std::malloc(alloc_sz));
    if (!nd) {
        g_mem_err = memFullErr;
        return;
    }
    if (data && size > 0) {
        std::memcpy(nd, data, size);
    }
    std::free(it->second->data);
    it->second->data = nd;
    it->second->size = size;
    g_mem_err = noErr;
}

std::string MacRomanToUTF8(const std::string& s) {
    static const uint16_t kMacRomanHigh[128] = {
        0x00C4, 0x00C5, 0x00C7, 0x00C9, 0x00D1, 0x00D6, 0x00DC, 0x00E1,
        0x00E0, 0x00E2, 0x00E4, 0x00E3, 0x00E5, 0x00E7, 0x00E9, 0x00E8,
        0x00EA, 0x00EB, 0x00ED, 0x00EC, 0x00EE, 0x00EF, 0x00F1, 0x00F3,
        0x00F2, 0x00F4, 0x00F6, 0x00F5, 0x00FA, 0x00F9, 0x00FB, 0x00FC,
        0x2020, 0x00B0, 0x00A2, 0x00A3, 0x00A7, 0x2022, 0x00B6, 0x00DF,
        0x00AE, 0x00A9, 0x2122, 0x00B4, 0x00A8, 0x2260, 0x00C6, 0x00D8,
        0x221E, 0x00B1, 0x2264, 0x2265, 0x00A5, 0x00B5, 0x2202, 0x2211,
        0x220F, 0x03C0, 0x222B, 0x00AA, 0x00BA, 0x03A9, 0x00E6, 0x00F8,
        0x00BF, 0x00A1, 0x00AC, 0x221A, 0x0192, 0x2248, 0x2206, 0x00AB,
        0x00BB, 0x2026, 0x00A0, 0x00C0, 0x00C3, 0x00D5, 0x0152, 0x0153,
        0x2013, 0x2014, 0x201C, 0x201D, 0x2018, 0x2019, 0x00F7, 0x25CA,
        0x00FF, 0x0178, 0x2044, 0x20AC, 0x2039, 0x203A, 0xFB01, 0xFB02,
        0x2021, 0x00B7, 0x201A, 0x201E, 0x2030, 0x00C2, 0x00CA, 0x00C1,
        0x00CB, 0x00C8, 0x00CD, 0x00CE, 0x00CF, 0x00CC, 0x00D3, 0x00D4,
        0xF8FF, 0x00D2, 0x00DA, 0x00DB, 0x00D9, 0x0131, 0x02C6, 0x02DC,
        0x00AF, 0x02D8, 0x02D9, 0x02DA, 0x00B8, 0x02DD, 0x02DB, 0x02C7,
    };
    std::string out;
    out.reserve(s.size());
    for (unsigned char c : s) {
        if (c < 0x80) {
            out.push_back(static_cast<char>(c));
        } else {
            uint16_t cp = kMacRomanHigh[c - 0x80];
            if (cp < 0x800) {
                out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
                out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
            } else {
                out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
                out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
            }
        }
    }
    return out;
}

extern "C" {

Handle NewHandle(Size byteCount) {
    return alloc_handle_impl(byteCount > 0 ? static_cast<size_t>(byteCount) : 0, false);
}

Handle NewHandleClear(Size byteCount) {
    return alloc_handle_impl(byteCount > 0 ? static_cast<size_t>(byteCount) : 0, true);
}

Ptr NewPtr(Size byteCount) {
    Ptr p = static_cast<Ptr>(std::malloc(byteCount > 0 ? static_cast<size_t>(byteCount) : 1));
    g_mem_err = static_cast<OSErr>(p ? noErr : memFullErr);
    return p;
}

Ptr NewPtrClear(Size byteCount) {
    Ptr p = static_cast<Ptr>(std::calloc(1, byteCount > 0 ? static_cast<size_t>(byteCount) : 1));
    g_mem_err = static_cast<OSErr>(p ? noErr : memFullErr);
    return p;
}

void DisposeHandle(Handle h) {
    if (!h) return;
    ResMgr_OnHandleDisposed(h);
    QD_OnHandleDisposed(h);
    Sound_OnHandleDisposed(h);
    Menu_OnHandleDisposed(h);
    std::unique_ptr<HandleMeta> meta;
    {
        std::lock_guard<std::mutex> lk(g_mem_mtx);
        auto it = g_handles.find(h);
        if (it == g_handles.end()) {
            g_mem_err = memWZErr;
            return;
        }
        meta = std::move(it->second);
        g_handles.erase(it);
    }
    if (meta && meta->data) {
        std::free(meta->data);
        meta->data = nullptr;
    }
    g_mem_err = noErr;
}

void DisposHandle(Handle h) { DisposeHandle(h); }
void DisposePtr(Ptr p) { std::free(p); g_mem_err = noErr; }
void DisposPtr(Ptr p) { DisposePtr(p); }

Size GetHandleSize(Handle h) {
    if (!h) { g_mem_err = nilHandleErr; return 0; }
    std::lock_guard<std::mutex> lk(g_mem_mtx);
    auto it = g_handles.find(h);
    if (it == g_handles.end()) { g_mem_err = memWZErr; return 0; }
    g_mem_err = noErr;
    return static_cast<Size>(it->second->size);
}

Size realmz_GetHandleSize(Handle h) { return GetHandleSize(h); }

void SetHandleSize(Handle h, Size newSize) {
    if (!h || newSize < 0) { g_mem_err = paramErr; return; }
    std::lock_guard<std::mutex> lk(g_mem_mtx);
    auto it = g_handles.find(h);
    if (it == g_handles.end()) { g_mem_err = memWZErr; return; }
    size_t sz = static_cast<size_t>(newSize);
    Ptr nd = static_cast<Ptr>(std::realloc(it->second->data, sz > 0 ? sz : 1));
    if (!nd) { g_mem_err = memFullErr; return; }
    if (sz > it->second->size) {
        std::memset(nd + it->second->size, 0, sz - it->second->size);
    }
    it->second->data = nd;
    it->second->size = sz;
    g_mem_err = noErr;
}

void HLock(Handle) { g_mem_err = noErr; }
void HLockHi(Handle) { g_mem_err = noErr; }
void HUnlock(Handle) { g_mem_err = noErr; }
void HPurge(Handle) { g_mem_err = noErr; }
void HNoPurge(Handle) { g_mem_err = noErr; }
OSErr MemError(void) { return g_mem_err; }

void BlockMove(const void* srcPtr, void* destPtr, Size byteCount) {
    if (srcPtr && destPtr && byteCount > 0) {
        std::memmove(destPtr, srcPtr, static_cast<size_t>(byteCount));
    }
}

void BlockMoveData(const void* srcPtr, void* destPtr, Size byteCount) {
    BlockMove(srcPtr, destPtr, byteCount);
}

Size MaxMem(Size* grow) {
    if (grow) *grow = 0;
    return 64 * 1024 * 1024;
}

Size CompactMem(Size) { return 64 * 1024 * 1024; }
void MaxApplZone(void) {}
void MoreMasters(void) {}

OSErr realmz_HandToHand(Handle* theHndl) {
    if (!theHndl || !*theHndl) return nilHandleErr;
    size_t sz = Mem_GetHandleSize(*theHndl);
    Handle copy = Mem_NewHandleWithData(**theHndl, sz);
    if (!copy) return memFullErr;
    *theHndl = copy;
    return noErr;
}

SInt32 BitAnd(SInt32 value1, SInt32 value2) { return value1 & value2; }

void BitClr(void* bytePtr, SInt32 bitOffset) {
    if (!bytePtr || bitOffset < 0) return;
    auto* data = static_cast<uint8_t*>(bytePtr);
    data[bitOffset >> 3] &= static_cast<uint8_t>(~(0x80u >> (bitOffset & 7)));
}

void BitSet(void* bytePtr, SInt32 bitOffset) {
    if (!bytePtr || bitOffset < 0) return;
    auto* data = static_cast<uint8_t*>(bytePtr);
    data[bitOffset >> 3] |= static_cast<uint8_t>(0x80u >> (bitOffset & 7));
}

Boolean BitTst(const void* bytePtr, SInt32 bitOffset) {
    if (!bytePtr || bitOffset < 0) return FALSE;
    const auto* data = static_cast<const uint8_t*>(bytePtr);
    return (data[bitOffset >> 3] & static_cast<uint8_t>(0x80u >> (bitOffset & 7))) ? TRUE : FALSE;
}

void mac_BitClrW(void* ptr, SInt32 bitOffset, size_t elemSize) {
    if (!ptr || bitOffset < 0) return;
    if (elemSize == 2 && bitOffset < 16) {
        uint16_t v;
        std::memcpy(&v, ptr, 2);
        v &= static_cast<uint16_t>(~(0x8000u >> bitOffset));
        std::memcpy(ptr, &v, 2);
        return;
    }
    if (elemSize == 4 && bitOffset < 32) {
        uint32_t v;
        std::memcpy(&v, ptr, 4);
        v &= ~(0x80000000u >> bitOffset);
        std::memcpy(ptr, &v, 4);
        return;
    }
    BitClr(ptr, bitOffset);
}

void mac_BitSetW(void* ptr, SInt32 bitOffset, size_t elemSize) {
    if (!ptr || bitOffset < 0) return;
    if (elemSize == 2 && bitOffset < 16) {
        uint16_t v;
        std::memcpy(&v, ptr, 2);
        v |= static_cast<uint16_t>(0x8000u >> bitOffset);
        std::memcpy(ptr, &v, 2);
        return;
    }
    if (elemSize == 4 && bitOffset < 32) {
        uint32_t v;
        std::memcpy(&v, ptr, 4);
        v |= (0x80000000u >> bitOffset);
        std::memcpy(ptr, &v, 4);
        return;
    }
    BitSet(ptr, bitOffset);
}

Boolean mac_BitTstW(const void* ptr, SInt32 bitOffset, size_t elemSize) {
    if (!ptr || bitOffset < 0) return FALSE;
    if (elemSize == 2 && bitOffset < 16) {
        uint16_t v;
        std::memcpy(&v, ptr, 2);
        return (v & static_cast<uint16_t>(0x8000u >> bitOffset)) ? TRUE : FALSE;
    }
    if (elemSize == 4 && bitOffset < 32) {
        uint32_t v;
        std::memcpy(&v, ptr, 4);
        return (v & (0x80000000u >> bitOffset)) ? TRUE : FALSE;
    }
    return BitTst(ptr, bitOffset);
}

short HiWord(SInt32 x) { return static_cast<short>((static_cast<uint32_t>(x) >> 16) & 0xFFFF); }
short LoWord(SInt32 x) { return static_cast<short>(static_cast<uint32_t>(x) & 0xFFFF); }

short Random(void) {
    /* Classic Mac QuickDraw Random() returns -32767..32767 (never -32768) */
    static std::mt19937 rng([]() {
        std::random_device rd;
        return rd();
    }());
    std::uniform_int_distribution<int> dist(-32767, 32767);
    return static_cast<short>(dist(rng));
}

void setfree(SInt32) {}

unsigned char* CtoPstr(void* vp) {
    if (!vp) return nullptr;
    char* s = static_cast<char*>(vp);
    size_t len = std::strlen(s);
    if (len > 255) len = 255;
    std::memmove(s + 1, s, len);
    s[0] = static_cast<char>(static_cast<unsigned char>(len));
    return reinterpret_cast<unsigned char*>(s);
}

char* PtoCstr(void* vp) {
    if (!vp) return nullptr;
    unsigned char* s = static_cast<unsigned char*>(vp);
    size_t len = s[0];
    std::memmove(s, s + 1, len);
    s[len] = '\0';
    return reinterpret_cast<char*>(s);
}

unsigned char* CtoPstr_glue(void* vp) { return CtoPstr(vp); }
char* PtoCstr_glue(void* vp) { return PtoCstr(vp); }

void NumToString(SInt32 theNum, Str255 theString) {
    char tmp[64];
    std::snprintf(tmp, sizeof(tmp), "%d", static_cast<int>(theNum));
    size_t len = std::strlen(tmp);
    if (len > 255) len = 255;
    theString[0] = static_cast<unsigned char>(len);
    std::memcpy(theString + 1, tmp, len);
    if (len < 255) theString[len + 1] = 0;
}

void StringToNum(ConstStr255Param theString, SInt32* theNum) {
    if (!theNum) return;
    if (!theString) { *theNum = 0; return; }
    char tmp[256];
    size_t len = theString[0];
    std::memcpy(tmp, theString + 1, len);
    tmp[len] = '\0';
    *theNum = static_cast<SInt32>(std::strtol(tmp, nullptr, 10));
}

void realmz_NumToString(SInt32 theNum, Str255 theString) { NumToString(theNum, theString); }
void realmz_StringToNum(ConstStr255Param theString, SInt32* theNum) { StringToNum(theString, theNum); }

} // extern "C"
