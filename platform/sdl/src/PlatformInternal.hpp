#pragma once

#include "MacHeaders.h"

#include <cstdint>
#include <cstring>
#include <functional>
#include <memory>
#include <string>
#include <vector>

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;

/* --------------------------------------------------------------------------
 * Platform config & CLI options
 * -------------------------------------------------------------------------- */
const std::string& Platform_GetDataDir();
const std::string& Platform_GetUserDir();
const std::string& Platform_GetAppResPath();
bool Platform_IsHeadless();
int Platform_GetForcedViewport(); /* 0 = auto, 640, or 800 */
const std::string& Platform_GetTestScript();

/* --------------------------------------------------------------------------
 * Big-endian reader / writer helpers
 * -------------------------------------------------------------------------- */
class ByteReader {
public:
    ByteReader(const uint8_t* data, size_t size) : data_(data), size_(size), pos_(0) {}
    ByteReader(const void* data, size_t size)
        : data_(static_cast<const uint8_t*>(data)), size_(size), pos_(0) {}

    size_t pos() const { return pos_; }
    size_t size() const { return size_; }
    size_t remaining() const { return (pos_ <= size_) ? (size_ - pos_) : 0; }
    bool eof() const { return pos_ >= size_; }
    const uint8_t* ptr() const { return data_ + pos_; }
    const uint8_t* base() const { return data_; }

    void seek(size_t p) { pos_ = (p <= size_) ? p : size_; }
    void skip(size_t n) { pos_ = (pos_ + n <= size_) ? (pos_ + n) : size_; }

    uint8_t u8() {
        if (pos_ >= size_) return 0;
        return data_[pos_++];
    }
    int8_t s8() { return static_cast<int8_t>(u8()); }

    uint16_t u16b() {
        if (pos_ + 2 > size_) { pos_ = size_; return 0; }
        uint16_t v = (static_cast<uint16_t>(data_[pos_]) << 8) | data_[pos_ + 1];
        pos_ += 2;
        return v;
    }
    int16_t s16b() { return static_cast<int16_t>(u16b()); }

    uint32_t u32b() {
        if (pos_ + 4 > size_) { pos_ = size_; return 0; }
        uint32_t v = (static_cast<uint32_t>(data_[pos_]) << 24) |
                     (static_cast<uint32_t>(data_[pos_ + 1]) << 16) |
                     (static_cast<uint32_t>(data_[pos_ + 2]) << 8) |
                     static_cast<uint32_t>(data_[pos_ + 3]);
        pos_ += 4;
        return v;
    }
    int32_t s32b() { return static_cast<int32_t>(u32b()); }

    uint16_t peek_u16b(size_t off) const {
        if (off + 2 > size_) return 0;
        return (static_cast<uint16_t>(data_[off]) << 8) | data_[off + 1];
    }
    uint32_t peek_u32b(size_t off) const {
        if (off + 4 > size_) return 0;
        return (static_cast<uint32_t>(data_[off]) << 24) |
               (static_cast<uint32_t>(data_[off + 1]) << 16) |
               (static_cast<uint32_t>(data_[off + 2]) << 8) |
               static_cast<uint32_t>(data_[off + 3]);
    }

    std::string pstr() {
        uint8_t len = u8();
        size_t avail = remaining();
        if (len > avail) len = static_cast<uint8_t>(avail);
        std::string s(reinterpret_cast<const char*>(data_ + pos_), len);
        pos_ += len;
        return s;
    }

    void read_bytes(void* dst, size_t n) {
        size_t avail = remaining();
        size_t take = (n < avail) ? n : avail;
        if (take > 0) std::memcpy(dst, data_ + pos_, take);
        if (take < n) std::memset(static_cast<uint8_t*>(dst) + take, 0, n - take);
        pos_ += take;
    }

    Rect rect() {
        Rect r;
        r.top = s16b();
        r.left = s16b();
        r.bottom = s16b();
        r.right = s16b();
        return r;
    }

private:
    const uint8_t* data_;
    size_t size_;
    size_t pos_;
};

class ByteWriter {
public:
    std::vector<uint8_t> buf;

    void u8(uint8_t v) { buf.push_back(v); }
    void u16b(uint16_t v) {
        buf.push_back(static_cast<uint8_t>(v >> 8));
        buf.push_back(static_cast<uint8_t>(v & 0xFF));
    }
    void s16b(int16_t v) { u16b(static_cast<uint16_t>(v)); }
    void u32b(uint32_t v) {
        buf.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
        buf.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
        buf.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
        buf.push_back(static_cast<uint8_t>(v & 0xFF));
    }
    void s32b(int32_t v) { u32b(static_cast<uint32_t>(v)); }
    void write(const void* data, size_t n) {
        const auto* p = static_cast<const uint8_t*>(data);
        buf.insert(buf.end(), p, p + n);
    }
    void zeros(size_t n) { buf.insert(buf.end(), n, 0); }
    void patch_u32b(size_t off, uint32_t v) {
        buf[off + 0] = static_cast<uint8_t>((v >> 24) & 0xFF);
        buf[off + 1] = static_cast<uint8_t>((v >> 16) & 0xFF);
        buf[off + 2] = static_cast<uint8_t>((v >> 8) & 0xFF);
        buf[off + 3] = static_cast<uint8_t>(v & 0xFF);
    }
    void patch_u16b(size_t off, uint16_t v) {
        buf[off + 0] = static_cast<uint8_t>((v >> 8) & 0xFF);
        buf[off + 1] = static_cast<uint8_t>(v & 0xFF);
    }
};

/* --------------------------------------------------------------------------
 * Pascal string helpers
 * -------------------------------------------------------------------------- */
inline std::string PStrToStd(ConstStr255Param p) {
    if (!p) return {};
    return std::string(reinterpret_cast<const char*>(p + 1), p[0]);
}

inline void StdToPStr(Str255 dst, const std::string& s) {
    size_t len = s.size();
    if (len > 255) len = 255;
    dst[0] = static_cast<unsigned char>(len);
    if (len > 0) std::memcpy(dst + 1, s.data(), len);
    if (len < 255) dst[len + 1] = 0;
}

std::string MacRomanToUTF8(const std::string& s);

/* --------------------------------------------------------------------------
 * Memory Manager internal helpers
 * -------------------------------------------------------------------------- */
Handle Mem_NewHandleWithData(const void* data, size_t size);
bool Mem_IsValidHandle(Handle h);
size_t Mem_GetHandleSize(Handle h);
void Mem_ReplaceHandleData(Handle h, const void* data, size_t size);

/* --------------------------------------------------------------------------
 * VFS / File Manager internal helpers
 * -------------------------------------------------------------------------- */
void VFS_Init();
std::string VFS_ResolveReadPath(const std::string& mac_path);
std::string VFS_ResolveWritePath(const std::string& mac_path);
std::string VFS_ResolveResourceReadPath(const std::string& mac_path, bool is_pref_folder);
std::string VFS_ResolveResourceWritePath(const std::string& mac_path, bool is_pref_folder);
std::vector<uint8_t> VFS_ReadWholeFile(const std::string& host_path, bool* ok = nullptr);
bool VFS_WriteWholeFile(const std::string& host_path, const void* data, size_t size);

/* --------------------------------------------------------------------------
 * Resource Manager internal helpers
 * -------------------------------------------------------------------------- */
void ResMgr_Init();
bool ResMgr_GetRawResource(ResType type, short id, std::vector<uint8_t>& out, bool current_only = false);
bool ResMgr_GetFirstOfType(ResType type, std::vector<uint8_t>& out, short* out_id = nullptr);
std::string ResMgr_GetIndStringStd(short strListID, short index);

/* --------------------------------------------------------------------------
 * Software RGBA8888 Image Buffer (pixels stored as 0xRRGGBBAA in uint32_t)
 * -------------------------------------------------------------------------- */
inline uint32_t MakeRGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
    return (static_cast<uint32_t>(r) << 24) |
           (static_cast<uint32_t>(g) << 16) |
           (static_cast<uint32_t>(b) << 8) |
           static_cast<uint32_t>(a);
}
inline uint8_t RGBA_R(uint32_t c) { return static_cast<uint8_t>(c >> 24); }
inline uint8_t RGBA_G(uint32_t c) { return static_cast<uint8_t>(c >> 16); }
inline uint8_t RGBA_B(uint32_t c) { return static_cast<uint8_t>(c >> 8); }
inline uint8_t RGBA_A(uint32_t c) { return static_cast<uint8_t>(c); }

inline uint32_t RGBColorToRGBA(const RGBColor& c) {
    return MakeRGBA(static_cast<uint8_t>(c.red >> 8),
                    static_cast<uint8_t>(c.green >> 8),
                    static_cast<uint8_t>(c.blue >> 8), 255);
}

struct ImageRGBA {
    int width = 0;
    int height = 0;
    std::vector<uint32_t> pixels;

    ImageRGBA() = default;
    ImageRGBA(int w, int h, uint32_t fill = 0x000000FF) { resize(w, h, fill); }

    void resize(int w, int h, uint32_t fill = 0x000000FF) {
        if (w < 0) w = 0;
        if (h < 0) h = 0;
        width = w;
        height = h;
        pixels.assign(static_cast<size_t>(w) * static_cast<size_t>(h), fill);
    }

    bool in_bounds(int x, int y) const {
        return x >= 0 && y >= 0 && x < width && y < height;
    }

    uint32_t get(int x, int y) const {
        if (!in_bounds(x, y)) return 0;
        return pixels[static_cast<size_t>(y) * width + x];
    }

    void set(int x, int y, uint32_t c) {
        if (in_bounds(x, y)) {
            pixels[static_cast<size_t>(y) * width + x] = c;
        }
    }

    void blend(int x, int y, uint32_t src) {
        if (!in_bounds(x, y)) return;
        uint8_t sa = RGBA_A(src);
        if (sa == 0) return;
        if (sa == 255) {
            pixels[static_cast<size_t>(y) * width + x] = src;
            return;
        }
        uint32_t dst = pixels[static_cast<size_t>(y) * width + x];
        uint8_t da = RGBA_A(dst);
        if (da == 0) {
            /* Preserve glyph RGB and alpha when rendering onto a transparent offscreen buffer */
            pixels[static_cast<size_t>(y) * width + x] = src;
            return;
        }
        uint32_t inv = 255 - sa;
        if (da == 255) {
            uint8_t r = static_cast<uint8_t>((RGBA_R(src) * sa + RGBA_R(dst) * inv) / 255);
            uint8_t g = static_cast<uint8_t>((RGBA_G(src) * sa + RGBA_G(dst) * inv) / 255);
            uint8_t b = static_cast<uint8_t>((RGBA_B(src) * sa + RGBA_B(dst) * inv) / 255);
            pixels[static_cast<size_t>(y) * width + x] = MakeRGBA(r, g, b, 255);
            return;
        }
        /* General Porter-Duff source-over for translucent destinations */
        uint32_t out_a = sa + (da * inv + 127) / 255;
        if (out_a == 0) return;
        uint32_t da_inv = (da * inv) / 255;
        uint8_t r = static_cast<uint8_t>((RGBA_R(src) * sa + RGBA_R(dst) * da_inv) / out_a);
        uint8_t g = static_cast<uint8_t>((RGBA_G(src) * sa + RGBA_G(dst) * da_inv) / out_a);
        uint8_t b = static_cast<uint8_t>((RGBA_B(src) * sa + RGBA_B(dst) * da_inv) / out_a);
        pixels[static_cast<size_t>(y) * width + x] = MakeRGBA(r, g, b, static_cast<uint8_t>(out_a));
    }

    void fill_rect(int x, int y, int w, int h, uint32_t c) {
        int x0 = (x < 0) ? 0 : x;
        int y0 = (y < 0) ? 0 : y;
        int x1 = (x + w > width) ? width : (x + w);
        int y1 = (y + h > height) ? height : (y + h);
        for (int py = y0; py < y1; py++) {
            uint32_t* row = pixels.data() + static_cast<size_t>(py) * width;
            for (int px = x0; px < x1; px++) row[px] = c;
        }
    }

    void hline(int x0, int x1, int y, uint32_t c) {
        if (y < 0 || y >= height) return;
        if (x0 > x1) std::swap(x0, x1);
        if (x0 < 0) x0 = 0;
        if (x1 >= width) x1 = width - 1;
        uint32_t* row = pixels.data() + static_cast<size_t>(y) * width;
        for (int x = x0; x <= x1; x++) row[x] = c;
    }

    void vline(int x, int y0, int y1, uint32_t c) {
        if (x < 0 || x >= width) return;
        if (y0 > y1) std::swap(y0, y1);
        if (y0 < 0) y0 = 0;
        if (y1 >= height) y1 = height - 1;
        for (int y = y0; y <= y1; y++) {
            pixels[static_cast<size_t>(y) * width + x] = c;
        }
    }
};
