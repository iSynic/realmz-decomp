#include "QuickDrawDecode.hpp"

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb_truetype.h>

#include <SDL3/SDL_filesystem.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <unordered_map>

namespace fs = std::filesystem;

namespace {

struct TtfFace {
    std::vector<uint8_t> bytes;
    stbtt_fontinfo info{};
    bool valid = false;
    bool is_mac_roman_cmap = false;
};

TtfFace g_black_chancery;
TtfFace g_black_chancery_bold;
TtfFace g_ui_font;
TtfFace g_ui_bold_font;
TtfFace g_chicago_font;
TtfFace g_serif_font;
TtfFace g_serif_bold_font;
TtfFace g_mono_font;
std::unordered_map<short, DecodedFont> g_bm_fonts;
std::array<std::string, 4> g_param_text;
bool g_fonts_inited = false;
bool g_sfnt_tried = false;

bool patch_mac_roman_cmap(std::vector<uint8_t>& data) {
    if (data.size() < 12) return false;
    auto r16 = [&](size_t o) -> uint16_t {
        return static_cast<uint16_t>((data[o] << 8) | data[o + 1]);
    };
    auto r32 = [&](size_t o) -> uint32_t {
        return (static_cast<uint32_t>(data[o]) << 24) | (static_cast<uint32_t>(data[o + 1]) << 16) |
               (static_cast<uint32_t>(data[o + 2]) << 8) | static_cast<uint32_t>(data[o + 3]);
    };
    uint16_t ntables = r16(4);
    if (12 + static_cast<size_t>(ntables) * 16 > data.size()) return false;
    uint32_t cmap_off = 0, cmap_len = 0;
    for (uint16_t i = 0; i < ntables; i++) {
        size_t rec = 12 + static_cast<size_t>(i) * 16;
        if (data[rec] == 'c' && data[rec + 1] == 'm' && data[rec + 2] == 'a' && data[rec + 3] == 'p') {
            cmap_off = r32(rec + 8);
            cmap_len = r32(rec + 12);
            break;
        }
    }
    if (cmap_off == 0 || cmap_off + 4 > data.size() || cmap_off + cmap_len > data.size()) return false;
    uint16_t nsub = r16(cmap_off + 2);
    if (cmap_off + 4 + static_cast<size_t>(nsub) * 8 > data.size()) return false;
    for (uint16_t i = 0; i < nsub; i++) {
        size_t er = cmap_off + 4 + static_cast<size_t>(i) * 8;
        uint16_t pid = r16(er);
        uint16_t eid = r16(er + 2);
        uint32_t suboff = r32(er + 4);
        if (pid == 1 && eid == 0 && cmap_off + suboff + 2 <= data.size()) {
            uint16_t fmt = r16(cmap_off + suboff);
            if (fmt == 0 || fmt == 6) {
                /* Classic Mac sfnt resources (e.g. Black Chancery sfnt 19240) often contain only
                 * a Mac Roman cmap (platformID=1, encodingID=0, format=0), which stb_truetype
                 * skips in stbtt_InitFont even though stbtt_FindGlyphIndex handles format=0.
                 * Re-tag platformID 1 -> 0 in our in-memory copy and feed raw Mac Roman bytes. */
                data[er] = 0;
                data[er + 1] = 0;
                return true;
            }
        }
    }
    return false;
}

bool load_ttf_from_memory(TtfFace& face, std::vector<uint8_t> data) {
    if (data.size() < 64) return false;
    face.bytes = std::move(data);
    face.is_mac_roman_cmap = false;
    int offset = stbtt_GetFontOffsetForIndex(face.bytes.data(), 0);
    if (offset < 0) return false;
    if (!stbtt_InitFont(&face.info, face.bytes.data(), offset)) {
        if (!patch_mac_roman_cmap(face.bytes)) return false;
        if (!stbtt_InitFont(&face.info, face.bytes.data(), offset)) return false;
        face.is_mac_roman_cmap = true;
    }
    face.valid = true;
    return true;
}

bool load_ttf_from_file(TtfFace& face, const fs::path& p) {
    std::error_code ec;
    if (!fs::is_regular_file(p, ec)) return false;
    bool ok = false;
    auto bytes = VFS_ReadWholeFile(p.string(), &ok);
    if (!ok) return false;
    return load_ttf_from_memory(face, std::move(bytes));
}

void try_load_embedded_sfnt() {
    if (g_sfnt_tried || g_black_chancery.valid) return;
    std::vector<uint8_t> sfnt;
    if (ResMgr_GetFirstOfType(0x73666E74u /* 'sfnt' */, sfnt)) {
        g_sfnt_tried = true;
        if (load_ttf_from_memory(g_black_chancery, std::move(sfnt))) {
            std::fprintf(stderr, "[FontMgr] Loaded embedded Black Chancery sfnt from resource fork!\n");
        }
    }
}

/* Minimal 5x7 crisp built-in fallback bitmap glyph table (ASCII 32..126) in case no TTF exists */
static const uint8_t kFallback5x7[96][5] = {
    {0x00,0x00,0x00,0x00,0x00},{0x00,0x00,0x5F,0x00,0x00},{0x00,0x07,0x00,0x07,0x00},{0x14,0x7F,0x14,0x7F,0x14},
    {0x24,0x2A,0x7F,0x2A,0x12},{0x23,0x13,0x08,0x64,0x62},{0x36,0x49,0x55,0x22,0x50},{0x00,0x05,0x03,0x00,0x00},
    {0x00,0x1C,0x22,0x41,0x00},{0x00,0x41,0x22,0x1C,0x00},{0x14,0x08,0x3E,0x08,0x14},{0x08,0x08,0x3E,0x08,0x08},
    {0x00,0x50,0x30,0x00,0x00},{0x08,0x08,0x08,0x08,0x08},{0x00,0x60,0x60,0x00,0x00},{0x20,0x10,0x08,0x04,0x02},
    {0x3E,0x51,0x49,0x45,0x3E},{0x00,0x42,0x7F,0x40,0x00},{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4B,0x31},
    {0x18,0x14,0x12,0x7F,0x10},{0x27,0x45,0x45,0x45,0x39},{0x3C,0x4A,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1E},{0x00,0x36,0x36,0x00,0x00},{0x00,0x56,0x36,0x00,0x00},
    {0x08,0x14,0x22,0x41,0x00},{0x14,0x14,0x14,0x14,0x14},{0x00,0x41,0x22,0x14,0x08},{0x02,0x01,0x51,0x09,0x06},
    {0x32,0x49,0x79,0x41,0x3E},{0x7E,0x11,0x11,0x11,0x7E},{0x7F,0x49,0x49,0x49,0x36},{0x3E,0x41,0x41,0x41,0x22},
    {0x7F,0x41,0x41,0x22,0x1C},{0x7F,0x49,0x49,0x49,0x41},{0x7F,0x09,0x09,0x09,0x01},{0x3E,0x41,0x49,0x49,0x7A},
    {0x7F,0x08,0x08,0x08,0x7F},{0x00,0x41,0x7F,0x41,0x00},{0x20,0x40,0x41,0x3F,0x01},{0x7F,0x08,0x14,0x22,0x41},
    {0x7F,0x40,0x40,0x40,0x40},{0x7F,0x02,0x0C,0x02,0x7F},{0x7F,0x04,0x08,0x10,0x7F},{0x3E,0x41,0x41,0x41,0x3E},
    {0x7F,0x09,0x09,0x09,0x06},{0x3E,0x41,0x51,0x21,0x5E},{0x7F,0x09,0x19,0x29,0x46},{0x46,0x49,0x49,0x49,0x31},
    {0x01,0x01,0x7F,0x01,0x01},{0x3F,0x40,0x40,0x40,0x3F},{0x1F,0x20,0x40,0x20,0x1F},{0x3F,0x40,0x38,0x40,0x3F},
    {0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},{0x00,0x7F,0x41,0x41,0x00},
    {0x02,0x04,0x08,0x10,0x20},{0x00,0x41,0x41,0x7F,0x00},{0x04,0x02,0x01,0x02,0x04},{0x40,0x40,0x40,0x40,0x40},
    {0x00,0x01,0x02,0x04,0x00},{0x20,0x54,0x54,0x54,0x78},{0x7F,0x48,0x44,0x44,0x38},{0x38,0x44,0x44,0x44,0x20},
    {0x38,0x44,0x44,0x48,0x7F},{0x38,0x54,0x54,0x54,0x18},{0x08,0x7E,0x09,0x01,0x02},{0x0C,0x52,0x52,0x52,0x3E},
    {0x7F,0x08,0x04,0x04,0x78},{0x00,0x44,0x7D,0x40,0x00},{0x20,0x40,0x44,0x3D,0x00},{0x7F,0x10,0x28,0x44,0x00},
    {0x00,0x41,0x7F,0x40,0x00},{0x7C,0x04,0x18,0x04,0x78},{0x7C,0x08,0x04,0x04,0x78},{0x38,0x44,0x44,0x44,0x38},
    {0x7C,0x14,0x14,0x14,0x08},{0x08,0x14,0x14,0x18,0x7C},{0x7C,0x08,0x04,0x04,0x08},{0x48,0x54,0x54,0x54,0x20},
    {0x04,0x3F,0x44,0x40,0x20},{0x3C,0x40,0x40,0x20,0x7C},{0x1C,0x20,0x40,0x20,0x1C},{0x3C,0x40,0x30,0x40,0x3C},
    {0x44,0x28,0x10,0x28,0x44},{0x0C,0x50,0x50,0x50,0x3C},{0x44,0x64,0x54,0x4C,0x44},{0x00,0x08,0x36,0x41,0x00},
    {0x00,0x00,0x7F,0x00,0x00},{0x00,0x41,0x36,0x08,0x00},{0x10,0x08,0x08,0x10,0x08},{0x00,0x00,0x00,0x00,0x00}
};

const DecodedFont* get_bitmap_font(short font_id) {
    auto it = g_bm_fonts.find(font_id);
    if (it != g_bm_fonts.end()) return &it->second;
    std::vector<uint8_t> raw;
    if (!ResMgr_GetRawResource(0x464F4E54u /* 'FONT' */, font_id, raw)) {
        if (!ResMgr_GetRawResource(0x4E464E54u /* 'NFNT' */, font_id, raw)) return nullptr;
    }
    DecodedFont df;
    if (!DecodeBitmapFont(raw.data(), raw.size(), df)) return nullptr;
    auto [ins, ok] = g_bm_fonts.emplace(font_id, std::move(df));
    return &ins->second;
}

const TtfFace* select_ttf(short font_id, Style face_style, bool* out_used_real_bold) {
    FontMgr_Init();
    try_load_embedded_sfnt();
    bool want_bold = (face_style & bold) != 0;
    if (out_used_real_bold) *out_used_real_bold = false;

    /* Classic Mac font IDs:
     *   0 = Chicago; 1/3/21 = Geneva/Helvetica (UI sans);
     *   4/22 = Monaco/Courier (monospace);
     *   2/16/20/2001/2010 = New York/Palatino/Times (serif);
     *   1602/2011 = Black Chancery */
    if (font_id == 1602 || font_id == 2011) {
        if (want_bold && g_black_chancery_bold.valid) {
            if (out_used_real_bold) *out_used_real_bold = true;
            return &g_black_chancery_bold;
        }
        if (g_black_chancery.valid) return &g_black_chancery;
    }
    if (font_id == 0 && g_chicago_font.valid) {
        if (out_used_real_bold) *out_used_real_bold = true;
        return &g_chicago_font;
    }
    if ((font_id == 4 || font_id == 22) && g_mono_font.valid) {
        return &g_mono_font;
    }
    if (font_id == 2 || font_id == 16 || font_id == 20 || font_id == 2001 || font_id == 2010) {
        if (want_bold && g_serif_bold_font.valid) {
            if (out_used_real_bold) *out_used_real_bold = true;
            return &g_serif_bold_font;
        }
        if (g_serif_font.valid) return &g_serif_font;
    }
    if (want_bold && g_ui_bold_font.valid) {
        if (out_used_real_bold) *out_used_real_bold = true;
        return &g_ui_bold_font;
    }
    if (g_ui_font.valid) return &g_ui_font;
    if (g_chicago_font.valid) {
        if (out_used_real_bold) *out_used_real_bold = true;
        return &g_chicago_font;
    }
    if (g_black_chancery.valid) return &g_black_chancery;
    return nullptr;
}

int draw_bitmap_font_line(ImageRGBA* dst, int x, int baseline_y, const DecodedFont& f,
                          uint32_t color, const std::string& text) {
    int pen_x = x;
    int top_y = baseline_y - f.ascent;
    int stride_bytes = f.row_words * 2;
    size_t missing_idx = static_cast<size_t>(f.last_char - f.first_char) + 1;

    for (unsigned char ch : text) {
        if (ch < 0x20 || ch == 0x7F) continue;
        size_t gi = (ch >= f.first_char && ch <= f.last_char)
                        ? static_cast<size_t>(ch - f.first_char)
                        : missing_idx;
        if (gi + 1 >= f.loc_table.size()) continue;
        int16_t ow = (gi < f.ow_table.size()) ? f.ow_table[gi] : -1;
        if (ow == -1) {
            gi = missing_idx;
            ow = (gi < f.ow_table.size()) ? f.ow_table[gi] : 0x0006;
        }
        int offset = (ow >> 8) & 0xFF;
        int width = ow & 0xFF;
        int loc0 = f.loc_table[gi];
        int loc1 = f.loc_table[gi + 1];
        int img_w = loc1 - loc0;

        if (dst && img_w > 0) {
            int gx = pen_x + offset + f.kern_max;
            for (int r = 0; r < f.f_rect_height; r++) {
                const uint8_t* row = f.bit_image.data() + static_cast<size_t>(r) * stride_bytes;
                for (int c = 0; c < img_w; c++) {
                    int bit = loc0 + c;
                    if ((row[bit >> 3] >> (7 - (bit & 7))) & 1) {
                        dst->set(gx + c, top_y + r, color);
                    }
                }
            }
        }
        pen_x += width;
    }
    return pen_x - x;
}

enum class RasterMode {
    SMOOTH_2X,      /* 2x2 supersampled smooth AA for crisp, non-grainy in-game text */
    SMOOTH_HIDPI    /* Full smooth AA for native HiDPI menu bar / dropdown overlays */
};

int draw_ttf_line(ImageRGBA* dst, float x, float baseline_y, const TtfFace& face,
                  float px_h, Style face_style, bool used_real_bold, RasterMode rmode,
                  uint32_t color, const std::string& text) {
    if (px_h <= 0.0f) px_h = 12.0f;
    /* Classic Mac sfnt TrueType scales 1:1 by point-size / unitsPerEm (em-to-pixels),
     * whereas modern OS sans/serif fonts have larger ascent-descent ratios and need a 1.15x boost. */
    float scale = face.is_mac_roman_cmap
        ? stbtt_ScaleForMappingEmToPixels(&face.info, px_h)
        : stbtt_ScaleForPixelHeight(&face.info, px_h * 1.15f);
    float pen_x = x;
    bool faux_bold = ((face_style & bold) != 0) && !used_real_bold;
    bool is_italic = (face_style & italic) != 0;
    bool is_outline = (face_style & outline) != 0;
    uint8_t cr = RGBA_R(color), cg = RGBA_G(color), cb = RGBA_B(color);
    uint32_t solid_col = MakeRGBA(cr, cg, cb, 255);
    int base_y_i = static_cast<int>(std::lround(baseline_y));

    std::string utf8;
    const unsigned char* p = nullptr;
    const unsigned char* end = nullptr;
    if (face.is_mac_roman_cmap) {
        p = reinterpret_cast<const unsigned char*>(text.data());
        end = p + text.size();
    } else {
        utf8 = MacRomanToUTF8(text);
        p = reinterpret_cast<const unsigned char*>(utf8.data());
        end = p + utf8.size();
    }

    int prev_cp = 0;
    while (p < end) {
        int cp = 0;
        if (face.is_mac_roman_cmap) {
            cp = *p++;
            if (cp == 0xCA) cp = ' '; /* Mac Roman NBSP */
        } else if (*p < 0x80) {
            cp = *p++;
        } else if ((*p & 0xE0) == 0xC0 && p + 1 < end) {
            cp = ((*p & 0x1F) << 6) | (p[1] & 0x3F);
            p += 2;
        } else if ((*p & 0xF0) == 0xE0 && p + 2 < end) {
            cp = ((*p & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
            p += 3;
        } else {
            p++;
            continue;
        }

        /* Classic Mac TextEdit treats TAB (0x09) as a space advance (never a tofu box),
         * and QuickDraw never draws visible .notdef boxes for NUL/control bytes
         * (e.g. placeholder "\x00" items in MENU 130 Adventure). */
        if (cp == 0x09) {
            int adv = 0, lsb = 0;
            stbtt_GetCodepointHMetrics(&face.info, ' ', &adv, &lsb);
            pen_x += adv * scale;
            prev_cp = ' ';
            continue;
        }
        if (cp < 0x20 || cp == 0x7F) {
            continue;
        }
        if (cp != 0x20 && cp != 0xA0 && stbtt_FindGlyphIndex(&face.info, cp) == 0) {
            continue;
        }

        if (prev_cp) {
            pen_x += stbtt_GetCodepointKernAdvance(&face.info, prev_cp, cp) * scale;
        }

        int adv = 0, lsb = 0;
        stbtt_GetCodepointHMetrics(&face.info, cp, &adv, &lsb);

        if (dst) {
            if (rmode == RasterMode::SMOOTH_2X) {
                /* 2x2 supersampling eliminates unhinted thin-stem dropouts and graininess */
                int gw2 = 0, gh2 = 0, xoff2 = 0, yoff2 = 0;
                unsigned char* bm2 = stbtt_GetCodepointBitmap(&face.info, scale * 2.0f, scale * 2.0f, cp,
                                                              &gw2, &gh2, &xoff2, &yoff2);
                if (bm2) {
                    int gx0 = (xoff2 >= 0) ? (xoff2 / 2) : ((xoff2 - 1) / 2);
                    int gy0 = (yoff2 >= 0) ? (yoff2 / 2) : ((yoff2 - 1) / 2);
                    int gx1 = (xoff2 + gw2 + 1) / 2;
                    int gy1 = (yoff2 + gh2 + 1) / 2;
                    int pen_i = static_cast<int>(std::floor(pen_x + 0.5f));
                    if (is_outline) {
                        /* Classic Mac hollow 1px outline (Realmz Castle PR #314: unidentified items) */
                        int cw = std::max(0, gx1 - gx0);
                        int ch = std::max(0, gy1 - gy0);
                        std::vector<uint8_t> cov(static_cast<size_t>(cw * ch), 0);
                        for (int py = gy0; py < gy1; py++) {
                            for (int px = gx0; px < gx1; px++) {
                                int sum = 0;
                                for (int sy = 0; sy < 2; sy++) {
                                    int by = py * 2 + sy - yoff2;
                                    if (by < 0 || by >= gh2) continue;
                                    for (int sx = 0; sx < 2; sx++) {
                                        int bx = px * 2 + sx - xoff2;
                                        if (bx < 0 || bx >= gw2) continue;
                                        sum += bm2[by * gw2 + bx];
                                    }
                                }
                                int boosted = std::min(255, ((sum / 4) * 290) / 255);
                                cov[static_cast<size_t>((py - gy0) * cw + (px - gx0))] =
                                    static_cast<uint8_t>(boosted);
                            }
                        }
                        auto sample_cov = [&](int px, int py) -> uint8_t {
                            if (px < gx0 || px >= gx1 || py < gy0 || py >= gy1) return 0;
                            return cov[static_cast<size_t>((py - gy0) * cw + (px - gx0))];
                        };
                        for (int py = gy0 - 1; py <= gy1; py++) {
                            int dy = base_y_i + py;
                            int shear = is_italic ? ((base_y_i - dy) / 4) : 0;
                            for (int px = gx0 - 1; px <= gx1; px++) {
                                uint8_t dil = 0;
                                for (int oy = -1; oy <= 1; oy++) {
                                    for (int ox = -1; ox <= 1; ox++) {
                                        dil = std::max(dil, sample_cov(px + ox, py + oy));
                                    }
                                }
                                if (dil <= 12) continue;
                                uint8_t inside = sample_cov(px, py);
                                uint8_t ring_a = static_cast<uint8_t>((static_cast<int>(dil) * (255 - inside)) / 255);
                                if (ring_a <= 12) continue;
                                dst->blend(pen_i + px + shear, dy, MakeRGBA(cr, cg, cb, ring_a));
                            }
                        }
                    } else {
                        for (int py = gy0; py < gy1; py++) {
                            int dy = base_y_i + py;
                            int shear = is_italic ? ((base_y_i - dy) / 4) : 0;
                            for (int px = gx0; px < gx1; px++) {
                                int sum = 0;
                                for (int sy = 0; sy < 2; sy++) {
                                    int by = py * 2 + sy - yoff2;
                                    if (by < 0 || by >= gh2) continue;
                                    for (int sx = 0; sx < 2; sx++) {
                                        int bx = px * 2 + sx - xoff2;
                                        if (bx < 0 || bx >= gw2) continue;
                                        sum += bm2[by * gw2 + bx];
                                    }
                                }
                                int avg = sum / 4;
                                if (avg <= 12) continue;
                                /* Mild coverage boost keeps small text punchy without dropping stems */
                                int boosted = std::min(255, (avg * 290) / 255);
                                uint8_t a = static_cast<uint8_t>(boosted);
                                int dx = pen_i + px + shear;
                                dst->blend(dx, dy, MakeRGBA(cr, cg, cb, a));
                                if (faux_bold && a >= 64) {
                                    dst->blend(dx + 1, dy, MakeRGBA(cr, cg, cb, static_cast<uint8_t>((a * 3) / 4)));
                                }
                            }
                        }
                    }
                    stbtt_FreeBitmap(bm2, nullptr);
                }
            } else {
                int gw = 0, gh = 0, xoff = 0, yoff = 0;
                unsigned char* bm = stbtt_GetCodepointBitmap(&face.info, scale, scale, cp, &gw, &gh, &xoff, &yoff);
                if (bm) {
                    int draw_x = static_cast<int>(std::floor(pen_x + 0.5f)) + xoff;
                    int draw_y = base_y_i + yoff;
                    for (int gy = 0; gy < gh; gy++) {
                        int shear = is_italic ? ((base_y_i - (draw_y + gy)) / 4) : 0;
                        for (int gx = 0; gx < gw; gx++) {
                            uint8_t alpha = bm[gy * gw + gx];
                            if (alpha > 8) {
                                dst->blend(draw_x + gx + shear, draw_y + gy, MakeRGBA(cr, cg, cb, alpha));
                                if (faux_bold) {
                                    dst->blend(draw_x + gx + shear + 1, draw_y + gy, MakeRGBA(cr, cg, cb, alpha));
                                }
                            }
                        }
                    }
                    stbtt_FreeBitmap(bm, nullptr);
                }
            }
        }
        pen_x += adv * scale + (faux_bold ? 0.5f : 0.0f) + (is_outline ? 1.0f : 0.0f);
        prev_cp = cp;
    }

    int total_w = static_cast<int>(std::ceil(pen_x - x));
    if (dst && (face_style & underline) && total_w > 0) {
        dst->hline(static_cast<int>(std::floor(x)), static_cast<int>(std::floor(x)) + total_w, base_y_i + 1, solid_col);
    }
    return total_w;
}

int draw_fallback_line(ImageRGBA* dst, int x, int baseline_y, uint32_t color, const std::string& text) {
    int pen_x = x;
    int top_y = baseline_y - 7;
    for (unsigned char ch : text) {
        int idx = (ch >= 32 && ch < 128) ? (ch - 32) : 0;
        if (dst) {
            for (int col = 0; col < 5; col++) {
                uint8_t bits = kFallback5x7[idx][col];
                for (int row = 0; row < 7; row++) {
                    if ((bits >> row) & 1) dst->set(pen_x + col, top_y + row, color);
                }
            }
        }
        pen_x += 6;
    }
    return pen_x - x;
}

} // namespace

void FontMgr_Init() {
    if (g_fonts_inited) return;
    g_fonts_inited = true;

    /* Try loading optional TTFs next to exe or standard OS system fonts */
    std::vector<fs::path> search_dirs;
    if (const char* base = SDL_GetBasePath()) search_dirs.emplace_back(base);
    if (!Platform_GetDataDir().empty()) search_dirs.emplace_back(Platform_GetDataDir());

    for (const auto& d : search_dirs) {
        if (!g_black_chancery.valid) load_ttf_from_file(g_black_chancery, d / "Black Chancery.ttf");
        if (!g_black_chancery_bold.valid) load_ttf_from_file(g_black_chancery_bold, d / "Black Chancery Bold.ttf");
        if (!g_chicago_font.valid) load_ttf_from_file(g_chicago_font, d / "ChicagoFLF.ttf");
        if (!g_ui_font.valid) load_ttf_from_file(g_ui_font, d / "InterVariable.ttf");
    }

    /* Standard OS system font fallbacks (Windows / Linux / macOS) */
    const char* ui_candidates[] = {
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/tahoma.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/Geneva.ttf",
        "/System/Library/Fonts/Helvetica.ttc"
    };
    const char* bold_candidates[] = {
        "C:/Windows/Fonts/segoeuib.ttf",
        "C:/Windows/Fonts/arialbd.ttf",
        "C:/Windows/Fonts/tahomabd.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
        "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
        "/System/Library/Fonts/Helvetica.ttc"
    };

    for (const char* p : ui_candidates) {
        if (!g_ui_font.valid && load_ttf_from_file(g_ui_font, p)) break;
    }
    for (const char* p : bold_candidates) {
        if (!g_ui_bold_font.valid && load_ttf_from_file(g_ui_bold_font, p)) break;
    }
    for (const char* p : bold_candidates) {
        if (!g_chicago_font.valid && load_ttf_from_file(g_chicago_font, p)) break;
    }

    const char* serif_candidates[] = {
        "C:/Windows/Fonts/georgia.ttf",
        "C:/Windows/Fonts/times.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSerif-Regular.ttf",
        "/System/Library/Fonts/Supplemental/Georgia.ttf",
        "/System/Library/Fonts/Times.ttc"
    };
    const char* serif_bold_candidates[] = {
        "C:/Windows/Fonts/georgiab.ttf",
        "C:/Windows/Fonts/timesbd.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSerif-Bold.ttf",
        "/System/Library/Fonts/Supplemental/Georgia Bold.ttf",
        "/System/Library/Fonts/Supplemental/Times New Roman Bold.ttf"
    };
    const char* mono_candidates[] = {
        "C:/Windows/Fonts/consola.ttf",
        "C:/Windows/Fonts/cour.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf",
        "/System/Library/Fonts/Supplemental/Courier New.ttf",
        "/System/Library/Fonts/Menlo.ttc"
    };
    for (const char* p : serif_candidates) {
        if (!g_serif_font.valid && load_ttf_from_file(g_serif_font, p)) break;
    }
    for (const char* p : serif_bold_candidates) {
        if (!g_serif_bold_font.valid && load_ttf_from_file(g_serif_bold_font, p)) break;
    }
    for (const char* p : mono_candidates) {
        if (!g_mono_font.valid && load_ttf_from_file(g_mono_font, p)) break;
    }
}

std::string FontMgr_ReplaceParamText(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        if (ch == '\0') break;
        if (ch == '^' && i + 1 < text.size() && text[i + 1] >= '0' && text[i + 1] <= '3') {
            int idx = text[++i] - '0';
            out += g_param_text[idx];
        } else if (ch == '\r') {
            out.push_back('\n');
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

int FontMgr_MeasureString(short font_id, short size, Style face, const std::string& text) {
    if (text.empty()) return 0;
    if (font_id == 1601) {
        if (const DecodedFont* bf = get_bitmap_font(font_id)) {
            return draw_bitmap_font_line(nullptr, 0, 0, *bf, 0, text);
        }
    }
    bool real_bold = false;
    if (const TtfFace* tf = select_ttf(font_id, face, &real_bold)) {
        float px_h = (size > 0) ? static_cast<float>(size) : 12.0f;
        return draw_ttf_line(nullptr, 0.0f, 0.0f, *tf, px_h, face, real_bold, RasterMode::SMOOTH_2X, 0, text);
    }
    return draw_fallback_line(nullptr, 0, 0, 0, text);
}

int FontMgr_MeasureStringHiDPI(short font_id, float size_px, Style face, const std::string& text) {
    if (text.empty()) return 0;
    bool real_bold = false;
    if (const TtfFace* tf = select_ttf(font_id, face, &real_bold)) {
        return draw_ttf_line(nullptr, 0.0f, 0.0f, *tf, size_px, face, real_bold, RasterMode::SMOOTH_HIDPI, 0, text);
    }
    return draw_fallback_line(nullptr, 0, 0, 0, text);
}

void FontMgr_DrawString(ImageRGBA& dst, int x, int y, short font_id, short size, Style face,
                        uint32_t color, const std::string& text, int* out_advance) {
    int adv = 0;
    if (!text.empty()) {
        if (font_id == 1601) {
            if (const DecodedFont* bf = get_bitmap_font(font_id)) {
                adv = draw_bitmap_font_line(&dst, x, y, *bf, color, text);
                if (out_advance) *out_advance = adv;
                return;
            }
        }
        bool real_bold = false;
        if (const TtfFace* tf = select_ttf(font_id, face, &real_bold)) {
            float px_h = (size > 0) ? static_cast<float>(size) : 12.0f;
            adv = draw_ttf_line(&dst, static_cast<float>(x), static_cast<float>(y), *tf,
                                px_h, face, real_bold, RasterMode::SMOOTH_2X, color, text);
        } else {
            adv = draw_fallback_line(&dst, x, y, color, text);
        }
    }
    if (out_advance) *out_advance = adv;
}

void FontMgr_DrawStringHiDPI(ImageRGBA& dst, float x, float y, short font_id, float size_px, Style face,
                             uint32_t color, const std::string& text, int* out_advance) {
    int adv = 0;
    if (!text.empty()) {
        bool real_bold = false;
        if (const TtfFace* tf = select_ttf(font_id, face, &real_bold)) {
            RasterMode rmode = (size_px >= 16.0f) ? RasterMode::SMOOTH_HIDPI : RasterMode::SMOOTH_2X;
            adv = draw_ttf_line(&dst, x, y, *tf, size_px, face, real_bold, rmode, color, text);
        } else {
            adv = draw_fallback_line(&dst, static_cast<int>(x), static_cast<int>(y), color, text);
        }
    }
    if (out_advance) *out_advance = adv;
}

void FontMgr_DrawWrapped(ImageRGBA& dst, const Rect& box, short font_id, short size, Style face,
                         uint32_t color, short just, const std::string& text, bool apply_param_text) {
    std::string processed;
    if (apply_param_text) {
        processed = FontMgr_ReplaceParamText(text);
    } else {
        processed.reserve(text.size());
        for (char ch : text) {
            if (ch == '\0') break;
            processed.push_back(ch == '\r' ? '\n' : ch);
        }
    }
    /* Trim trailing whitespace-only padding (e.g. STR# 3 255-space buffer in textbox()) */
    while (!processed.empty() && processed.back() == ' ') {
        processed.pop_back();
    }
    if (processed.empty()) return;

    int box_w = box.right - box.left;
    int box_h = box.bottom - box.top;
    if (box_w <= 0 || box_h <= 0) return;

    /* Match Classic Mac QuickDraw line spacing (12pt -> 15px, 17pt -> 17px so DITL 145 aligns cleanly) */
    int eff_size = (size > 0) ? size : 12;
    int line_h = (eff_size <= 12) ? (eff_size + 3) : eff_size;
    if (font_id == 1601) {
        if (const DecodedFont* bf = get_bitmap_font(font_id)) {
            line_h = std::max<int>(12, bf->ascent + bf->descent + bf->leading);
        }
    }

    /* Split into wrapped lines */
    std::vector<std::string> lines;
    size_t pos = 0;
    while (pos <= processed.size()) {
        size_t nl = processed.find('\n', pos);
        std::string para = (nl == std::string::npos) ? processed.substr(pos) : processed.substr(pos, nl - pos);
        if (para.empty()) {
            lines.emplace_back("");
        } else {
            std::string cur;
            size_t wi = 0;
            while (wi < para.size()) {
                size_t sp = para.find(' ', wi);
                std::string word = (sp == std::string::npos) ? para.substr(wi) : para.substr(wi, sp - wi);
                std::string cand = cur.empty() ? word : (cur + " " + word);
                if (!cur.empty() && FontMgr_MeasureString(font_id, size, face, cand) > box_w) {
                    lines.push_back(cur);
                    cur = word;
                } else {
                    cur = cand;
                }
                if (sp == std::string::npos) break;
                wi = sp + 1;
            }
            if (!cur.empty()) lines.push_back(cur);
        }
        if (nl == std::string::npos) break;
        pos = nl + 1;
    }

    int ascent_off = std::max(10, line_h - 3);
    int cur_y = box.top + ascent_off;
    for (const auto& ln : lines) {
        if (cur_y > box.bottom + 2) break;
        int lw = FontMgr_MeasureString(font_id, size, face, ln);
        int draw_x = box.left;
        if (just == teJustCenter) draw_x = box.left + (box_w - lw) / 2;
        else if (just == teJustRight) draw_x = box.right - lw;
        FontMgr_DrawString(dst, draw_x, cur_y, font_id, size, face, color, ln);
        cur_y += line_h;
    }
}

extern "C" {

void InitFonts(void) {
    FontMgr_Init();
}

void ParamText(ConstStr255Param p0, ConstStr255Param p1, ConstStr255Param p2, ConstStr255Param p3) {
    g_param_text[0] = PStrToStd(p0);
    g_param_text[1] = PStrToStd(p1);
    g_param_text[2] = PStrToStd(p2);
    g_param_text[3] = PStrToStd(p3);
}

} // extern "C"
