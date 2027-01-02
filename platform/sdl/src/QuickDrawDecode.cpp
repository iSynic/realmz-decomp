#include "QuickDrawDecode.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {

/* Standard Classic Mac 8-bit system CLUT fallback (color cube + ramp) */
std::vector<uint32_t> default_mac_clut(int depth) {
    if (depth == 1) {
        return {0xFFFFFFFFu, 0x000000FFu};
    }
    if (depth == 2) {
        return {0xFFFFFFFFu, 0xAAAAAAFFu, 0x555555FFu, 0x000000FFu};
    }
    if (depth == 4) {
        static const uint32_t kClut4[16] = {
            0xFFFFFFFFu, 0xFCF305FFu, 0xFF6402FFu, 0xDD0806FFu,
            0xF20884FFu, 0x4600A5FFu, 0x0000D4FFu, 0x02ABEAFFu,
            0x1FB714FFu, 0x006411FFu, 0x562C05FFu, 0x90713AFFu,
            0xC0C0C0FFu, 0x808080FFu, 0x404040FFu, 0x000000FFu
        };
        return std::vector<uint32_t>(kClut4, kClut4 + 16);
    }
    /* Standard 256-color Mac System CLUT (6x6x6 cube + 40 ramps) */
    std::vector<uint32_t> pal(256, 0x000000FFu);
    static const uint8_t levels[6] = {0xFF, 0xCC, 0x99, 0x66, 0x33, 0x00};
    int idx = 0;
    for (int r = 0; r < 6; r++) {
        for (int g = 0; g < 6; g++) {
            for (int b = 0; b < 6; b++) {
                if (idx < 215) pal[idx] = MakeRGBA(levels[r], levels[g], levels[b], 255);
                idx++;
            }
        }
    }
    static const uint8_t ramp[10] = {0xEE, 0xDD, 0xBB, 0xAA, 0x88, 0x77, 0x55, 0x44, 0x22, 0x11};
    for (int i = 0; i < 10; i++) pal[215 + i] = MakeRGBA(ramp[i], 0, 0, 255);
    for (int i = 0; i < 10; i++) pal[225 + i] = MakeRGBA(0, ramp[i], 0, 255);
    for (int i = 0; i < 10; i++) pal[235 + i] = MakeRGBA(0, 0, ramp[i], 255);
    for (int i = 0; i < 10; i++) pal[245 + i] = MakeRGBA(ramp[i], ramp[i], ramp[i], 255);
    pal[255] = 0x000000FFu;
    return pal;
}

std::vector<uint32_t> read_clut(ByteReader& r) {
    uint32_t ct_seed = r.u32b();
    uint16_t ct_flags = r.u16b();
    uint16_t ct_size = r.u16b();
    (void)ct_seed;
    size_t count = static_cast<size_t>(ct_size) + 1;
    std::vector<uint32_t> pal(std::max<size_t>(256, count), 0x000000FFu);
    bool is_device = (ct_flags & 0x8000u) != 0;
    for (size_t i = 0; i < count; i++) {
        uint16_t val = r.u16b();
        uint16_t red = r.u16b();
        uint16_t grn = r.u16b();
        uint16_t blu = r.u16b();
        size_t slot = is_device ? i : (val & 0xFFu);
        if (slot < pal.size()) {
            pal[slot] = MakeRGBA(static_cast<uint8_t>(red >> 8),
                                 static_cast<uint8_t>(grn >> 8),
                                 static_cast<uint8_t>(blu >> 8), 255);
        }
    }
    return pal;
}

/* Unpack a single PackBits row (word_size = 1 for byte RLE, 2 for 16-bit RLE). */
void unpack_packbits_row(const uint8_t* src, size_t src_len, uint8_t* dst, size_t dst_len, int word_size) {
    size_t si = 0, di = 0;
    while (si < src_len && di < dst_len) {
        int8_t flag = static_cast<int8_t>(src[si++]);
        if (flag >= 0) {
            size_t count = static_cast<size_t>(flag) + 1;
            size_t bytes = count * static_cast<size_t>(word_size);
            size_t avail = std::min(bytes, src_len - si);
            size_t write_n = std::min(avail, dst_len - di);
            if (write_n > 0) std::memcpy(dst + di, src + si, write_n);
            si += avail;
            di += write_n;
        } else if (flag != -128) {
            size_t count = static_cast<size_t>(1 - static_cast<int>(flag));
            if (si + static_cast<size_t>(word_size) > src_len) break;
            for (size_t k = 0; k < count && di + static_cast<size_t>(word_size) <= dst_len; k++) {
                std::memcpy(dst + di, src + si, static_cast<size_t>(word_size));
                di += static_cast<size_t>(word_size);
            }
            si += static_cast<size_t>(word_size);
        }
    }
}

uint32_t sample_indexed_row(const uint8_t* row, size_t row_bytes, int x, int pixel_size, const std::vector<uint32_t>& pal) {
    if (x < 0) return 0x000000FFu;
    uint32_t idx = 0;
    if (pixel_size == 8) {
        if (static_cast<size_t>(x) >= row_bytes) return 0x000000FFu;
        idx = row[x];
    } else if (pixel_size == 4) {
        size_t bi = static_cast<size_t>(x >> 1);
        if (bi >= row_bytes) return 0x000000FFu;
        uint8_t b = row[bi];
        idx = (x & 1) ? (b & 0x0Fu) : (b >> 4);
    } else if (pixel_size == 2) {
        size_t bi = static_cast<size_t>(x >> 2);
        if (bi >= row_bytes) return 0x000000FFu;
        uint8_t b = row[bi];
        idx = (b >> (6 - 2 * (x & 3))) & 0x03u;
    } else if (pixel_size == 1) {
        size_t bi = static_cast<size_t>(x >> 3);
        if (bi >= row_bytes) return 0x000000FFu;
        uint8_t b = row[bi];
        idx = (b >> (7 - (x & 7))) & 0x01u;
    }
    return (idx < pal.size()) ? pal[idx] : 0x000000FFu;
}

uint32_t sample_direct_row(const uint8_t* row, int x, int w, int pixel_size, int cmp_count, int cmp_size) {
    if (pixel_size == 16) {
        uint16_t v = (static_cast<uint16_t>(row[x * 2]) << 8) | row[x * 2 + 1];
        uint8_t r = static_cast<uint8_t>(((v >> 10) & 0x1F) * 255 / 31);
        uint8_t g = static_cast<uint8_t>(((v >> 5) & 0x1F) * 255 / 31);
        uint8_t b = static_cast<uint8_t>((v & 0x1F) * 255 / 31);
        return MakeRGBA(r, g, b, 255);
    }
    if (pixel_size == 32 && cmp_size == 8) {
        /* Planar R, G, B (or A, R, G, B) per scanline in PackType 4 */
        if (cmp_count == 3) {
            return MakeRGBA(row[x], row[w + x], row[2 * w + x], 255);
        } else if (cmp_count == 4) {
            return MakeRGBA(row[w + x], row[2 * w + x], row[3 * w + x], 255);
        }
    }
    return 0xFF00FFFFu;
}

void blit_image_to_pict(ImageRGBA& dst, const ImageRGBA& src,
                        const Rect& src_r, const Rect& dst_r,
                        const Rect& pic_frame, int16_t mode,
                        uint32_t fg_col, uint32_t bg_col) {
    int sw = src_r.right - src_r.left;
    int sh = src_r.bottom - src_r.top;
    int dw = dst_r.right - dst_r.left;
    int dh = dst_r.bottom - dst_r.top;
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return;

    int ox = dst_r.left - pic_frame.left;
    int oy = dst_r.top - pic_frame.top;

    for (int y = 0; y < dh; y++) {
        int dy = oy + y;
        if (dy < 0 || dy >= dst.height) continue;
        int sy = src_r.top + (y * sh) / dh;
        if (sy < 0 || sy >= src.height) continue;
        for (int x = 0; x < dw; x++) {
            int dx = ox + x;
            if (dx < 0 || dx >= dst.width) continue;
            int sx = src_r.left + (x * sw) / dw;
            if (sx < 0 || sx >= src.width) continue;
            uint32_t sc = src.get(sx, sy);
            int base_mode = mode & 0x3F;
            if (base_mode == 36 /* transparent */ && sc == bg_col) continue;
            if (base_mode == 1 /* srcOr */ && sc == 0xFFFFFFFFu) continue;
            if (base_mode == 1 && sc == 0x000000FFu) sc = fg_col;
            dst.set(dx, dy, sc);
        }
    }
}

void skip_region(ByteReader& r) {
    uint16_t sz = r.u16b();
    if (sz >= 2) r.skip(sz - 2);
}

void decode_pict_bits(ByteReader& r, ImageRGBA& canvas, const Rect& pic_frame,
                      bool is_packed, bool has_region, bool is_direct,
                      uint32_t fg_col, uint32_t bg_col) {
    if (is_direct) {
        r.u32b(); /* baseAddr (0x000000FF) */
    }
    uint16_t row_bytes_raw = r.u16b();
    bool is_pixmap = (row_bytes_raw & 0x8000u) != 0;
    uint16_t row_bytes = row_bytes_raw & 0x3FFFu;
    Rect bounds = r.rect();

    int pixel_size = 1;
    int pack_type = 0;
    int cmp_count = 1;
    int cmp_size = 1;
    std::vector<uint32_t> pal;

    if (is_pixmap) {
        r.u16b(); /* pmVersion */
        pack_type = r.s16b();
        r.u32b(); /* packSize */
        r.u32b(); /* hRes */
        r.u32b(); /* vRes */
        r.u16b(); /* pixelType */
        pixel_size = r.u16b();
        cmp_count = r.u16b();
        cmp_size = r.u16b();
        r.u32b(); /* planeBytes */
        r.u32b(); /* pmTable */
        r.u32b(); /* pmReserved */
        if (!is_direct) {
            pal = read_clut(r);
        }
    } else {
        pal = default_mac_clut(1);
    }

    Rect src_rect = r.rect();
    Rect dst_rect = r.rect();
    int16_t mode = r.s16b();
    if (has_region) {
        skip_region(r);
    }

    int bw = bounds.right - bounds.left;
    int bh = bounds.bottom - bounds.top;
    if (bw <= 0 || bh <= 0 || row_bytes == 0) return;

    /* Decode scanlines */
    ImageRGBA tmp(bw, bh, 0xFFFFFFFFu);
    size_t unpacked_row_len = row_bytes;
    if (is_direct && pixel_size == 32 && pack_type == 4) {
        unpacked_row_len = static_cast<size_t>(bw) * static_cast<size_t>(cmp_count);
    }
    std::vector<uint8_t> row_buf(std::max<size_t>(unpacked_row_len, static_cast<size_t>(bw) * 4), 0);

    bool use_packbits = is_packed || (is_direct && (pack_type == 3 || pack_type == 4));
    if (row_bytes < 8 && !is_direct) use_packbits = false;
    if (is_direct && pack_type == 1) use_packbits = false;

    for (int y = 0; y < bh; y++) {
        if (use_packbits) {
            size_t packed_len = (row_bytes > 250 || (is_direct && pixel_size >= 16))
                                    ? r.u16b()
                                    : r.u8();
            if (packed_len > r.remaining()) packed_len = r.remaining();
            const uint8_t* psrc = r.ptr();
            r.skip(packed_len);
            std::fill(row_buf.begin(), row_buf.end(), uint8_t{0});
            int wsize = (is_direct && pixel_size == 16 && pack_type == 3) ? 2 : 1;
            unpack_packbits_row(psrc, packed_len, row_buf.data(), unpacked_row_len, wsize);
        } else {
            size_t raw_len = (is_direct && pixel_size == 32) ? (static_cast<size_t>(bw) * 4) : row_bytes;
            r.read_bytes(row_buf.data(), raw_len);
        }

        for (int x = 0; x < bw; x++) {
            uint32_t col = 0xFFFFFFFFu;
            if (is_direct) {
                if (!use_packbits && pixel_size == 32) {
                    col = MakeRGBA(row_buf[x * 4 + 1], row_buf[x * 4 + 2], row_buf[x * 4 + 3], 255);
                } else {
                    col = sample_direct_row(row_buf.data(), x, bw, pixel_size, cmp_count, cmp_size);
                }
            } else {
                col = sample_indexed_row(row_buf.data(), row_buf.size(), x, pixel_size, pal);
            }
            tmp.set(x, y, col);
        }
    }

    Rect local_src = {
        static_cast<short>(src_rect.top - bounds.top),
        static_cast<short>(src_rect.left - bounds.left),
        static_cast<short>(src_rect.bottom - bounds.top),
        static_cast<short>(src_rect.right - bounds.left)
    };
    blit_image_to_pict(canvas, tmp, local_src, dst_rect, pic_frame, mode, fg_col, bg_col);
}

} // namespace

bool DecodePICT(const uint8_t* data, size_t size, ImageRGBA& out, Rect* out_frame) {
    if (!data || size < 14) return false;
    ByteReader r(data, size);
    r.u16b(); /* picSize (ignored in PICT v2) */
    Rect frame = r.rect();
    if (out_frame) *out_frame = frame;

    int w = frame.right - frame.left;
    int h = frame.bottom - frame.top;
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096) return false;

    out.resize(w, h, 0xFFFFFFFFu);

    uint32_t fg_col = 0x000000FFu;
    uint32_t bg_col = 0xFFFFFFFFu;
    Rect last_rect = {0, 0, 0, 0};

    /* Detect PICT v1 (0x11 0x01) vs PICT v2 (0x0011 0x02FF) */
    bool is_v2 = false;
    if (r.peek_u16b(10) == 0x0011 && r.peek_u16b(12) == 0x02FF) {
        is_v2 = true;
        r.skip(4);
    } else if (data[10] == 0x11 && data[11] == 0x01) {
        is_v2 = false;
        r.skip(2);
    } else {
        /* Some v1 PICTs have leading opcodes before 0x1101 */
        is_v2 = false;
    }

    while (!r.eof()) {
        if (is_v2 && (r.pos() & 1)) r.skip(1);
        if (r.eof()) break;

        uint16_t op = is_v2 ? r.u16b() : r.u8();
        if (op == 0x00FF) break; /* OpEndPic */

        switch (op) {
            case 0x0000: break; /* NOP */
            case 0x0001: skip_region(r); break; /* Clip */
            case 0x0002: r.skip(8); break; /* BkPat */
            case 0x0003: r.skip(2); break; /* TxFont */
            case 0x0004: r.skip(1); break; /* TxFace */
            case 0x0005: r.skip(2); break; /* TxMode */
            case 0x0006: r.skip(4); break; /* SpExtra */
            case 0x0007: r.skip(4); break; /* PnSize */
            case 0x0008: r.skip(2); break; /* PnMode */
            case 0x0009: r.skip(8); break; /* PnPat */
            case 0x000A: r.skip(8); break; /* FillPat */
            case 0x000B: r.skip(4); break; /* OvSize */
            case 0x000C: r.skip(4); break; /* Origin */
            case 0x000D: r.skip(2); break; /* TxSize */
            case 0x000E: r.skip(4); break; /* FgColor */
            case 0x000F: r.skip(4); break; /* BkColor */
            case 0x0010: r.skip(8); break; /* TxRatio */
            case 0x0011: { /* Version */
                if (!is_v2) r.skip(1);
                else r.skip(2);
                break;
            }
            case 0x0015: r.skip(2); break; /* PnLocHFrac */
            case 0x0016: r.skip(2); break; /* ChExtra */
            case 0x001A: { /* RGBFgCol */
                uint8_t cr = static_cast<uint8_t>(r.u16b() >> 8);
                uint8_t cg = static_cast<uint8_t>(r.u16b() >> 8);
                uint8_t cb = static_cast<uint8_t>(r.u16b() >> 8);
                fg_col = MakeRGBA(cr, cg, cb, 255);
                break;
            }
            case 0x001B: { /* RGBBkCol */
                uint8_t cr = static_cast<uint8_t>(r.u16b() >> 8);
                uint8_t cg = static_cast<uint8_t>(r.u16b() >> 8);
                uint8_t cb = static_cast<uint8_t>(r.u16b() >> 8);
                bg_col = MakeRGBA(cr, cg, cb, 255);
                break;
            }
            case 0x001C: break; /* HiliteMode */
            case 0x001D: r.skip(6); break; /* HiliteColor */
            case 0x001E: break; /* DefHilite */
            case 0x001F: r.skip(6); break; /* OpColor */
            case 0x0020: r.skip(8); break; /* Line */
            case 0x0021: r.skip(4); break; /* LineFrom */
            case 0x0022: r.skip(6); break; /* ShortLine */
            case 0x0023: r.skip(2); break; /* ShortLineFrom */
            case 0x0028: { r.skip(4); uint8_t n = r.u8(); r.skip(n); break; } /* LongText */
            case 0x0029: { r.skip(1); uint8_t n = r.u8(); r.skip(n); break; } /* DHText */
            case 0x002A: { r.skip(1); uint8_t n = r.u8(); r.skip(n); break; } /* DVText */
            case 0x002B: { r.skip(2); uint8_t n = r.u8(); r.skip(n); break; } /* DHDVText */
            case 0x002C: { uint16_t len = r.u16b(); r.skip(len); break; } /* FontName */
            case 0x002E: { uint16_t len = r.u16b(); r.skip(len); break; } /* GlyphState */
            case 0x0030: case 0x0031: case 0x0032: case 0x0033: case 0x0034: {
                last_rect = r.rect();
                int rx = last_rect.left - frame.left;
                int ry = last_rect.top - frame.top;
                int rw = last_rect.right - last_rect.left;
                int rh = last_rect.bottom - last_rect.top;
                if (op == 0x0031 || op == 0x0034) out.fill_rect(rx, ry, rw, rh, fg_col);
                else if (op == 0x0032) out.fill_rect(rx, ry, rw, rh, bg_col);
                break;
            }
            case 0x0038: case 0x0039: case 0x003A: case 0x003B: case 0x003C: {
                int rx = last_rect.left - frame.left;
                int ry = last_rect.top - frame.top;
                int rw = last_rect.right - last_rect.left;
                int rh = last_rect.bottom - last_rect.top;
                if (op == 0x0039 || op == 0x003C) out.fill_rect(rx, ry, rw, rh, fg_col);
                else if (op == 0x003A) out.fill_rect(rx, ry, rw, rh, bg_col);
                break;
            }
            case 0x0040: case 0x0041: case 0x0042: case 0x0043: case 0x0044:
            case 0x0050: case 0x0051: case 0x0052: case 0x0053: case 0x0054:
                r.skip(8);
                break;
            case 0x0090:
                decode_pict_bits(r, out, frame, false, false, false, fg_col, bg_col);
                break;
            case 0x0091:
                decode_pict_bits(r, out, frame, false, true, false, fg_col, bg_col);
                break;
            case 0x0098:
                decode_pict_bits(r, out, frame, true, false, false, fg_col, bg_col);
                break;
            case 0x0099:
                decode_pict_bits(r, out, frame, true, true, false, fg_col, bg_col);
                break;
            case 0x009A:
                decode_pict_bits(r, out, frame, false, false, true, fg_col, bg_col);
                break;
            case 0x009B:
                decode_pict_bits(r, out, frame, false, true, true, fg_col, bg_col);
                break;
            case 0x00A0: r.skip(2); break; /* ShortComment */
            case 0x00A1: { r.skip(2); uint16_t len = r.u16b(); r.skip(len); break; } /* LongComment */
            case 0x0C00: r.skip(24); break; /* HeaderOp */
            default: {
                /* Standard PICT v2 reserved opcode size rules (Inside Mac: Imaging with QD App A) */
                if (op >= 0x0100 && op <= 0x01FF) r.skip(2);
                else if (op >= 0x0200 && op <= 0x02FF) r.skip(4);
                else if (op >= 0x0300 && op <= 0x0BFF) r.skip(2 * ((op >> 8) & 0x0F));
                else if (op >= 0x0C01 && op <= 0x7FFF) r.skip(24);
                else if (op >= 0x8000 && op <= 0x80FF) {}
                else if (op >= 0x8100) { uint32_t len = r.u32b(); r.skip(len); }
                else {
                    /* Unknown v1/low opcode: stop cleanly */
                    return true;
                }
                break;
            }
        }
    }
    return true;
}

bool DecodeCIcon(const uint8_t* data, size_t size, DecodedCIcon& out) {
    if (!data || size < 82) return false;
    ByteReader r(data, size);

    /* PixMap (50 bytes) */
    r.u32b(); /* baseAddr */
    uint16_t pm_row_bytes = r.u16b() & 0x3FFFu;
    Rect pm_bounds = r.rect();
    r.u16b(); /* pmVersion */
    r.u16b(); /* packType */
    r.u32b(); /* packSize */
    r.u32b(); /* hRes */
    r.u32b(); /* vRes */
    r.u16b(); /* pixelType */
    uint16_t pixel_size = r.u16b();
    r.u16b(); /* cmpCount */
    r.u16b(); /* cmpSize */
    r.u32b(); /* planeBytes */
    r.u32b(); /* pmTable */
    r.u32b(); /* pmReserved */

    /* Mask BitMap (14 bytes) */
    r.u32b(); /* baseAddr */
    uint16_t mask_row_bytes = r.u16b() & 0x3FFFu;
    Rect mask_bounds = r.rect();

    /* B&W BitMap (14 bytes) */
    r.u32b(); /* baseAddr */
    uint16_t bw_row_bytes = r.u16b() & 0x3FFFu;
    Rect bw_bounds = r.rect();

    r.u32b(); /* iconData handle placeholder */

    int w = pm_bounds.right - pm_bounds.left;
    int h = pm_bounds.bottom - pm_bounds.top;
    if (w <= 0 || h <= 0 || w > 512 || h > 512) return false;

    int mh = mask_bounds.bottom - mask_bounds.top;
    size_t mask_bytes = static_cast<size_t>(mask_row_bytes) * static_cast<size_t>(std::max(0, mh));
    std::vector<uint8_t> mask_data(mask_bytes, 0xFF);
    if (mask_bytes > 0) r.read_bytes(mask_data.data(), mask_bytes);

    int bwh = bw_bounds.bottom - bw_bounds.top;
    size_t bw_bytes = static_cast<size_t>(bw_row_bytes) * static_cast<size_t>(std::max(0, bwh));
    std::vector<uint8_t> bw_data(bw_bytes, 0);
    if (bw_bytes > 0) r.read_bytes(bw_data.data(), bw_bytes);

    auto pal = read_clut(r);

    size_t pix_bytes = static_cast<size_t>(pm_row_bytes) * static_cast<size_t>(h);
    std::vector<uint8_t> pix_data(pix_bytes, 0);
    if (pix_bytes > 0) r.read_bytes(pix_data.data(), pix_bytes);

    out.color.resize(w, h, 0x00000000u);
    for (int y = 0; y < h; y++) {
        const uint8_t* prow = pix_data.data() + static_cast<size_t>(y) * pm_row_bytes;
        const uint8_t* mrow = (mask_row_bytes > 0 && y < mh)
                                  ? (mask_data.data() + static_cast<size_t>(y) * mask_row_bytes)
                                  : nullptr;
        for (int x = 0; x < w; x++) {
            bool opaque = true;
            if (mrow && static_cast<size_t>(x >> 3) < mask_row_bytes) {
                opaque = ((mrow[x >> 3] >> (7 - (x & 7))) & 1) != 0;
            }
            if (!opaque) {
                out.color.set(x, y, 0x00000000u);
            } else {
                uint32_t c = sample_indexed_row(prow, pm_row_bytes, x, pixel_size, pal);
                out.color.set(x, y, c | 0x000000FFu);
            }
        }
    }

    /* Decode raw 1-bit iconBMap (independent of iconMask; white=0, black=1).
     * When bw_row_bytes==0 (e.g. non-area spell cicn 10210..10214), leave all white. */
    out.bw.resize(w, h, 0xFFFFFFFFu);
    if (bw_bytes > 0 && bwh > 0 && bw_row_bytes > 0) {
        out.has_bw = true;
        for (int y = 0; y < std::min(h, bwh); y++) {
            const uint8_t* brow = bw_data.data() + static_cast<size_t>(y) * bw_row_bytes;
            for (int x = 0; x < w; x++) {
                if (static_cast<size_t>(x >> 3) >= bw_row_bytes) break;
                bool is_black = ((brow[x >> 3] >> (7 - (x & 7))) & 1) != 0;
                out.bw.set(x, y, is_black ? 0x000000FFu : 0xFFFFFFFFu);
            }
        }
    }
    return true;
}

bool DecodePixPat(const uint8_t* data, size_t size, ImageRGBA& out) {
    if (!data || size < 28) return false;
    ByteReader r(data, size);
    uint16_t pat_type = r.u16b();
    uint32_t pat_map_off = r.u32b();
    uint32_t pat_data_off = r.u32b();
    (void)pat_type;
    if (pat_map_off + 50 > size) return false;

    r.seek(pat_map_off);
    r.u32b(); /* baseAddr */
    uint16_t row_bytes = r.u16b() & 0x3FFFu;
    Rect bounds = r.rect();
    r.skip(18); /* pmVersion..pixelType */
    uint16_t pixel_size = r.u16b();
    r.skip(8);  /* cmpCount, cmpSize, planeBytes */
    uint32_t clut_off = r.u32b();

    int w = bounds.right - bounds.left;
    int h = bounds.bottom - bounds.top;
    if (w <= 0 || h <= 0 || w > 512 || h > 512) return false;

    std::vector<uint32_t> pal;
    if (clut_off > 0 && clut_off + 8 <= size) {
        r.seek(clut_off);
        pal = read_clut(r);
    } else {
        pal = default_mac_clut(pixel_size);
    }

    out.resize(w, h, 0x808080FFu);
    if (pat_data_off >= size) return true;
    for (int y = 0; y < h; y++) {
        size_t roff = pat_data_off + static_cast<size_t>(y) * row_bytes;
        if (roff + row_bytes > size) break;
        const uint8_t* row = data + roff;
        for (int x = 0; x < w; x++) {
            out.set(x, y, sample_indexed_row(row, row_bytes, x, pixel_size, pal) | 0x000000FFu);
        }
    }
    return true;
}

bool DecodeCursor(const uint8_t* data, size_t size, DecodedCursor& out) {
    if (!data || size < 96) return false;
    ByteReader r(data, size);
    r.u16b(); /* crsrType (0x8001) */
    uint32_t pm_off = r.u32b();
    uint32_t data_off = r.u32b();
    r.skip(10); /* crsrXData(4) + crsrXValid(2) + crsrXHandle(4) */
    uint8_t bw_bits[32];
    uint8_t mask_bits[32];
    r.read_bytes(bw_bits, 32);
    r.read_bytes(mask_bits, 32);
    out.hot_y = r.s16b();
    out.hot_x = r.s16b();

    out.image.resize(16, 16, 0x00000000u);
    if (pm_off > 0 && pm_off + 50 <= size && data_off < size) {
        r.seek(pm_off);
        r.u32b();
        uint16_t row_bytes = r.u16b() & 0x3FFFu;
        Rect bounds = r.rect();
        (void)bounds;
        r.skip(18);
        uint16_t pixel_size = r.u16b();
        r.skip(8);
        uint32_t clut_off = r.u32b();

        std::vector<uint32_t> pal = (clut_off > 0 && clut_off + 8 <= size)
                                        ? (r.seek(clut_off), read_clut(r))
                                        : default_mac_clut(pixel_size);

        for (int y = 0; y < 16; y++) {
            size_t roff = data_off + static_cast<size_t>(y) * row_bytes;
            if (roff + row_bytes > size) break;
            const uint8_t* row = data + roff;
            for (int x = 0; x < 16; x++) {
                bool m = ((mask_bits[y * 2 + (x >> 3)] >> (7 - (x & 7))) & 1) != 0;
                bool b = ((bw_bits[y * 2 + (x >> 3)] >> (7 - (x & 7))) & 1) != 0;
                if (!m && !b) {
                    out.image.set(x, y, 0x00000000u);
                } else {
                    uint32_t c = sample_indexed_row(row, row_bytes, x, pixel_size, pal);
                    out.image.set(x, y, c | 0x000000FFu);
                }
            }
        }
    } else {
        for (int y = 0; y < 16; y++) {
            for (int x = 0; x < 16; x++) {
                bool m = ((mask_bits[y * 2 + (x >> 3)] >> (7 - (x & 7))) & 1) != 0;
                bool b = ((bw_bits[y * 2 + (x >> 3)] >> (7 - (x & 7))) & 1) != 0;
                if (m) out.image.set(x, y, b ? 0x000000FFu : 0xFFFFFFFFu);
                else if (b) out.image.set(x, y, 0x000000FFu);
            }
        }
    }
    return true;
}

bool DecodeBitmapFont(const uint8_t* data, size_t size, DecodedFont& out) {
    if (!data || size < 26) return false;
    ByteReader r(data, size);
    out.font_type = r.s16b();
    out.first_char = r.s16b();
    out.last_char = r.s16b();
    out.wid_max = r.s16b();
    out.kern_max = r.s16b();
    out.n_descent = r.s16b();
    out.f_rect_width = r.s16b();
    out.f_rect_height = r.s16b();
    uint16_t ow_tl_off_words = r.u16b(); /* word offset from THIS field (byte 16) */
    out.ascent = r.s16b();
    out.descent = r.s16b();
    out.leading = r.s16b();
    out.row_words = r.s16b();

    if (out.f_rect_height <= 0 || out.row_words <= 0 || out.last_char < out.first_char) return false;
    size_t img_bytes = static_cast<size_t>(out.row_words) * 2 * static_cast<size_t>(out.f_rect_height);
    if (26 + img_bytes > size) return false;

    out.bit_image.resize(img_bytes);
    r.read_bytes(out.bit_image.data(), img_bytes);

    size_t num_glyphs = static_cast<size_t>(out.last_char - out.first_char) + 2; /* +1 missing glyph */
    out.loc_table.resize(num_glyphs + 1, 0);
    for (size_t i = 0; i <= num_glyphs && r.remaining() >= 2; i++) {
        out.loc_table[i] = r.u16b();
    }

    size_t ow_byte_off = 16 + static_cast<size_t>(ow_tl_off_words) * 2;
    out.ow_table.assign(num_glyphs, -1);
    if (ow_byte_off < size) {
        r.seek(ow_byte_off);
        for (size_t i = 0; i < num_glyphs && r.remaining() >= 2; i++) {
            out.ow_table[i] = r.s16b();
        }
    }
    return true;
}

bool DecodeWIND(const uint8_t* data, size_t size, DecodedWind& out) {
    if (!data || size < 18) return false;
    ByteReader r(data, size);
    out.bounds = r.rect();
    out.proc_id = r.s16b();
    out.visible = (r.u16b() != 0);
    out.go_away = (r.u16b() != 0);
    out.ref_con = r.s32b();
    if (!r.eof()) out.title = r.pstr();
    return true;
}

bool DecodeDLOG(const uint8_t* data, size_t size, DecodedDlog& out) {
    if (!data || size < 20) return false;
    ByteReader r(data, size);
    out.bounds = r.rect();
    out.proc_id = r.s16b();
    out.visible = (r.u8() != 0);
    r.u8(); /* filler1 */
    out.go_away = (r.u8() != 0);
    r.u8(); /* filler2 */
    out.ref_con = r.s32b();
    out.ditl_id = r.s16b();
    if (!r.eof()) out.title = r.pstr();
    return true;
}

bool DecodeDITL(const uint8_t* data, size_t size, std::vector<DecodedDitlItem>& out) {
    out.clear();
    if (!data || size < 2) return false;
    ByteReader r(data, size);
    uint16_t count_m1 = r.u16b();
    size_t count = static_cast<size_t>(count_m1) + 1;
    for (size_t i = 0; i < count && r.remaining() >= 14; i++) {
        r.u32b(); /* placeholder handle */
        DecodedDitlItem item;
        item.bounds = r.rect();
        item.raw_type = r.u8();
        item.enabled = (item.raw_type & 0x80u) == 0;
        uint8_t base_t = item.raw_type & 0x7Fu;
        item.type = static_cast<DecodedDitlItem::Type>(base_t);
        uint8_t dlen = r.u8();
        size_t start = r.pos();
        if (base_t == DecodedDitlItem::RES_CTRL ||
            base_t == DecodedDitlItem::ICON ||
            base_t == DecodedDitlItem::PICT) {
            if (dlen >= 2) item.res_id = r.s16b();
        } else if (dlen > 0) {
            size_t take = std::min<size_t>(dlen, r.remaining());
            item.text.assign(reinterpret_cast<const char*>(r.ptr()), take);
        }
        r.seek(start + dlen);
        if (dlen & 1) r.skip(1); /* DITL items are word-aligned */
        out.push_back(std::move(item));
    }
    return true;
}

bool DecodeCNTL(const uint8_t* data, size_t size, DecodedCntl& out) {
    if (!data || size < 22) return false;
    ByteReader r(data, size);
    out.bounds = r.rect();
    out.value = r.s16b();
    out.visible = (r.u16b() != 0);
    out.max = r.s16b();
    out.min = r.s16b();
    out.proc_id = r.s16b();
    out.ref_con = r.s32b();
    if (!r.eof()) out.title = r.pstr();
    return true;
}

bool DecodeColorTableBg(const uint8_t* data, size_t size, RGBColor& out_bg) {
    if (!data || size < 8) return false;
    ByteReader r(data, size);
    r.u32b(); /* seed */
    r.u16b(); /* flags */
    uint16_t count_m1 = r.u16b();
    size_t count = static_cast<size_t>(count_m1) + 1;
    for (size_t i = 0; i < count && r.remaining() >= 8; i++) {
        uint16_t part = r.u16b();
        uint16_t cr = r.u16b();
        uint16_t cg = r.u16b();
        uint16_t cb = r.u16b();
        if (part == 0 /* wContentColor */) {
            out_bg = {cr, cg, cb};
            return true;
        }
    }
    return false;
}

bool DecodeMENU(const uint8_t* data, size_t size, DecodedMenu& out) {
    if (!data || size < 14) return false;
    ByteReader r(data, size);
    out.menu_id = r.s16b();
    r.s16b(); /* width */
    r.s16b(); /* height */
    out.proc_id = r.s16b();
    r.s16b(); /* filler */
    uint32_t enable_flags = r.u32b();
    out.enabled = (enable_flags & 1u) != 0;
    out.title = r.pstr();
    out.items.clear();

    int idx = 1;
    while (!r.eof()) {
        uint8_t len = r.u8();
        if (len == 0) break;
        DecodedMenuItem item;
        size_t take = std::min<size_t>(len, r.remaining());
        item.name.assign(reinterpret_cast<const char*>(r.ptr()), take);
        r.skip(take);
        uint8_t icon_num = r.u8();
        item.icon_id = icon_num ? static_cast<int16_t>(256 + icon_num) : 0;
        item.key_equiv = static_cast<char>(r.u8());
        item.mark_char = static_cast<char>(r.u8());
        item.style = r.u8();
        if (idx < 32) {
            item.enabled = ((enable_flags >> idx) & 1u) != 0;
        } else {
            item.enabled = true;
        }
        if (!item.name.empty() && item.name[0] == '-') {
            item.enabled = false;
        }
        out.items.push_back(std::move(item));
        idx++;
    }
    return true;
}

/* IMA4 ADPCM decoder for Classic Mac 'ima4' cmpSH sounds */
static void decode_ima4(const uint8_t* src, size_t src_bytes, int channels, std::vector<int16_t>& out) {
    static const int kStepTable[89] = {
        7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,
        130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,
        1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,
        5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,
        27086,29794,32767
    };
    static const int kIdxTable[16] = {-1,-1,-1,-1,2,4,6,8,-1,-1,-1,-1,2,4,6,8};

    size_t packet_sz = 34;
    size_t num_packets = src_bytes / (packet_sz * channels);
    out.resize(num_packets * 64 * channels);

    for (size_t p = 0; p < num_packets; p++) {
        for (int ch = 0; ch < channels; ch++) {
            const uint8_t* pkt = src + (p * channels + ch) * packet_sz;
            uint16_t hdr = (static_cast<uint16_t>(pkt[0]) << 8) | pkt[1];
            int pred = static_cast<int16_t>(hdr & 0xFF80u);
            int idx = std::clamp<int>(hdr & 0x7Fu, 0, 88);
            for (int i = 0; i < 64; i++) {
                uint8_t byte = pkt[2 + (i >> 1)];
                int nibble = (i & 1) ? (byte >> 4) : (byte & 0x0F);
                int step = kStepTable[idx];
                int diff = step >> 3;
                if (nibble & 1) diff += step >> 2;
                if (nibble & 2) diff += step >> 1;
                if (nibble & 4) diff += step;
                if (nibble & 8) pred -= diff; else pred += diff;
                pred = std::clamp(pred, -32768, 32767);
                idx = std::clamp(idx + kIdxTable[nibble], 0, 88);
                out[(p * 64 + i) * channels + ch] = static_cast<int16_t>(pred);
            }
        }
    }
}

bool DecodeSound(const uint8_t* data, size_t size, DecodedSound& out) {
    if (!data || size < 10) return false;
    ByteReader r(data, size);
    uint16_t fmt = r.u16b();
    uint16_t num_cmds = 0;

    if (fmt == 1) {
        uint16_t num_mods = r.u16b();
        r.skip(static_cast<size_t>(num_mods) * 6);
        num_cmds = r.u16b();
    } else if (fmt == 2) {
        r.u16b(); /* refCount */
        num_cmds = r.u16b();
    } else {
        return false;
    }

    size_t sh_off = 0;
    bool found = false;
    for (uint16_t i = 0; i < num_cmds && r.remaining() >= 8; i++) {
        uint16_t cmd = r.u16b() & 0x7FFFu;
        r.u16b(); /* param1 */
        uint32_t param2 = r.u32b();
        if (cmd == 80 /* soundCmd */ || cmd == 81 /* bufferCmd */) {
            sh_off = param2;
            found = true;
            break;
        }
    }
    /* Classic SoundEdit Format 2 quirk: param2 == 20 when SoundHeader actually starts at byte 14 */
    if (found && fmt == 2 && sh_off == 20 && size >= 36) {
        uint32_t len14 = (static_cast<uint32_t>(data[18]) << 24) | (static_cast<uint32_t>(data[19]) << 16) |
                         (static_cast<uint32_t>(data[20]) << 8)  | static_cast<uint32_t>(data[21]);
        uint8_t enc14 = data[14 + 20];
        bool valid_at_14 = (enc14 == 0x00 || enc14 == 0xFF || enc14 == 0xFE) &&
                           ((14 + 22 + static_cast<size_t>(len14) <= size + 8 &&
                             14 + 22 + static_cast<size_t>(len14) + 16 >= size) ||
                            sh_off + 22 > size);
        if (valid_at_14) {
            sh_off = 14;
        }
    }
    if (!found || sh_off + 22 > size) return false;

    r.seek(sh_off);
    r.u32b(); /* samplePtr */
    uint32_t len_or_ch = r.u32b();
    uint32_t rate_fixed = r.u32b();
    r.u32b(); /* loopStart */
    r.u32b(); /* loopEnd */
    uint8_t encode = r.u8();
    r.u8();   /* baseFrequency */

    out.sample_rate = (rate_fixed >> 16);
    /* Realmz uses low-rate SFX down to ~1112 Hz (snd 624, 139, 82..91); preserve exact rate! */
    if (out.sample_rate < 500 || out.sample_rate > 96000) out.sample_rate = 22254;
    out.pcm_s16.clear();

    if (encode == 0x00 /* stdSH */) {
        out.channels = 1;
        size_t avail = std::min<size_t>(len_or_ch, r.remaining());
        out.pcm_s16.resize(avail);
        const uint8_t* p = r.ptr();
        for (size_t i = 0; i < avail; i++) {
            out.pcm_s16[i] = static_cast<int16_t>((static_cast<int>(p[i]) - 128) << 8);
        }
        return !out.pcm_s16.empty();
    } else if (encode == 0xFF /* extSH */) {
        if (sh_off + 64 > size) return false;
        out.channels = static_cast<uint8_t>(std::clamp<uint32_t>(len_or_ch, 1, 2));
        uint32_t num_frames = r.u32b();
        r.skip(22); /* AIFFSampleRate(10) + marker(4) + instr(4) + AES(4) */
        uint16_t sample_size = r.u16b();
        r.skip(14); /* futureUse1..4 */
        size_t total_samples = static_cast<size_t>(num_frames) * out.channels;
        if (sample_size == 16) {
            size_t avail = std::min(total_samples, r.remaining() / 2);
            out.pcm_s16.resize(avail);
            for (size_t i = 0; i < avail; i++) out.pcm_s16[i] = r.s16b();
        } else {
            size_t avail = std::min(total_samples, r.remaining());
            out.pcm_s16.resize(avail);
            const uint8_t* p = r.ptr();
            for (size_t i = 0; i < avail; i++) {
                out.pcm_s16[i] = static_cast<int16_t>((static_cast<int>(p[i]) - 128) << 8);
            }
        }
        return !out.pcm_s16.empty();
    } else if (encode == 0xFE /* cmpSH */) {
        if (sh_off + 64 > size) return false;
        out.channels = static_cast<uint8_t>(std::clamp<uint32_t>(len_or_ch, 1, 2));
        uint32_t num_frames = r.u32b();
        r.skip(14); /* AIFFSampleRate(10) + marker(4) */
        uint32_t format = r.u32b();
        r.skip(12); /* futureUse2 + stateVars + leftOver */
        int16_t comp_id = r.s16b();
        r.u16b(); /* packetSize */
        r.u16b(); /* snthID */
        uint16_t sample_size = r.u16b();
        (void)num_frames;
        if (format == 0x696D6134u /* 'ima4' */) {
            decode_ima4(r.ptr(), r.remaining(), out.channels, out.pcm_s16);
            return !out.pcm_s16.empty();
        } else if (format == 0x74776F73u /* 'twos' */ || comp_id == 0) {
            size_t avail = r.remaining() / (sample_size == 16 ? 2 : 1);
            out.pcm_s16.resize(avail);
            if (sample_size == 16) {
                for (size_t i = 0; i < avail; i++) out.pcm_s16[i] = r.s16b();
            } else {
                const uint8_t* p = r.ptr();
                for (size_t i = 0; i < avail; i++) out.pcm_s16[i] = static_cast<int16_t>(static_cast<int8_t>(p[i]) << 8);
            }
            return !out.pcm_s16.empty();
        } else if (format == 0x736F7774u /* 'sowt' */) {
            size_t avail = r.remaining() / 2;
            out.pcm_s16.resize(avail);
            const uint8_t* p = r.ptr();
            for (size_t i = 0; i < avail; i++) {
                out.pcm_s16[i] = static_cast<int16_t>(p[i * 2] | (p[i * 2 + 1] << 8));
            }
            return !out.pcm_s16.empty();
        }
    }
    return false;
}
