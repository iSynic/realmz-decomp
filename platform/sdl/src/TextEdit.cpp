#include "ToolboxState.hpp"

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct TeStyleRun {
    size_t start_char = 0;
    int16_t line_height = 15;
    int16_t ascent = 12;
    int16_t font_id = 1;
    Style face = 0;
    int16_t size = 12;
    uint32_t color = 0x000000FFu;
};

struct TextEditObj {
    TEHandle handle = nullptr;
    GrafPtr port = nullptr;
    Rect dest_rect = {0, 0, 0, 0};
    Rect view_rect = {0, 0, 0, 0};
    short just = teJustLeft;
    int scroll_y = 0;
    std::string text;
    bool has_styles = false;
    std::vector<TeStyleRun> styles;
    ImageRGBA prerendered;
    bool prerender_dirty = true;
};

std::unordered_map<TEHandle, std::shared_ptr<TextEditObj>> g_te_map;

/* TextEdit implementation (used by scrolltext, movie, Note Keeper, Journal, textbox) */
const TeStyleRun& te_style_at(const TextEditObj& te, size_t idx) {
    static const TeStyleRun kDefault{};
    if (te.styles.empty()) return kDefault;
    size_t best = 0;
    for (size_t i = 0; i < te.styles.size(); i++) {
        if (te.styles[i].start_char <= idx) best = i;
        else break;
    }
    return te.styles[best];
}

void te_rebuild_styled_prerender(TextEditObj& te) {
    te.prerender_dirty = false;
    int dest_w = std::max(1, te.dest_rect.right - te.dest_rect.left);

    struct Span {
        std::string text;
        TeStyleRun style;
        int width = 0;
    };
    struct VisualLine {
        std::vector<Span> spans;
        int width = 0;
        int height = 14;
        int ascent = 11;
    };

    std::vector<VisualLine> lines;
    auto push_styled_piece = [&](VisualLine& vl, const std::string& piece, const TeStyleRun& st) {
        if (piece.empty()) return;
        int pw = FontMgr_MeasureString(st.font_id, st.size, st.face, piece);
        if (!vl.spans.empty()) {
            const auto& prev = vl.spans.back().style;
            if (prev.font_id == st.font_id && prev.size == st.size &&
                prev.face == st.face && prev.color == st.color) {
                vl.spans.back().text += piece;
                vl.spans.back().width += pw;
                vl.width += pw;
                return;
            }
        }
        vl.spans.push_back({piece, st, pw});
        vl.width += pw;
        vl.height = std::max<int>(vl.height, st.line_height);
        vl.ascent = std::max<int>(vl.ascent, st.ascent);
    };

    /* Split text into paragraphs separated by '\r' or '\n', preserving character offsets for style runs */
    size_t pos = 0;
    const size_t n = te.text.size();
    while (pos <= n) {
        size_t eol = pos;
        while (eol < n && te.text[eol] != '\r' && te.text[eol] != '\n') eol++;

        VisualLine cur_line;
        {
            const auto& st0 = te_style_at(te, pos);
            cur_line.height = std::max<int>(10, st0.line_height);
            cur_line.ascent = std::max<int>(8, st0.ascent);
        }

        size_t ci = pos;
        while (ci < eol) {
            /* Group whitespace or non-whitespace token (breaking at style run boundaries if needed) */
            bool is_ws = (te.text[ci] == ' ' || te.text[ci] == '\t');
            size_t tok_end = ci + 1;
            while (tok_end < eol && ((te.text[tok_end] == ' ' || te.text[tok_end] == '\t') == is_ws)) {
                tok_end++;
            }

            /* Measure token width across any style changes inside [ci, tok_end) */
            int tok_w = 0;
            {
                size_t p = ci;
                while (p < tok_end) {
                    const auto& st = te_style_at(te, p);
                    size_t seg_end = tok_end;
                    for (const auto& sr : te.styles) {
                        if (sr.start_char > p && sr.start_char < seg_end) {
                            seg_end = sr.start_char;
                            break;
                        }
                    }
                    tok_w += FontMgr_MeasureString(st.font_id, st.size, st.face, te.text.substr(p, seg_end - p));
                    p = seg_end;
                }
            }

            /* Wrap non-whitespace word to next line if it overflows dest_w */
            if (!is_ws && cur_line.width > 0 && cur_line.width + tok_w > dest_w) {
                lines.push_back(std::move(cur_line));
                cur_line = VisualLine{};
                const auto& st = te_style_at(te, ci);
                cur_line.height = std::max<int>(10, st.line_height);
                cur_line.ascent = std::max<int>(8, st.ascent);
            }

            /* Emit token spans */
            size_t p = ci;
            while (p < tok_end) {
                const auto& st = te_style_at(te, p);
                size_t seg_end = tok_end;
                for (const auto& sr : te.styles) {
                    if (sr.start_char > p && sr.start_char < seg_end) {
                        seg_end = sr.start_char;
                        break;
                    }
                }
                push_styled_piece(cur_line, te.text.substr(p, seg_end - p), st);
                p = seg_end;
            }
            ci = tok_end;
        }

        lines.push_back(std::move(cur_line));
        if (eol >= n) break;
        pos = eol + 1;
        if (pos < n && te.text[eol] == '\r' && te.text[pos] == '\n') pos++;
    }

    int total_h = 4;
    for (const auto& ln : lines) total_h += ln.height;
    te.prerendered.resize(dest_w, std::max(1, total_h), 0x00000000u);

    int y = 0;
    for (const auto& ln : lines) {
        int draw_x = 0;
        if (te.just == teJustCenter) draw_x = (dest_w - ln.width) / 2;
        else if (te.just == teJustRight) draw_x = dest_w - ln.width;
        if (draw_x < 0) draw_x = 0;
        int baseline_y = y + ln.ascent;
        for (const auto& sp : ln.spans) {
            int adv = 0;
            FontMgr_DrawString(te.prerendered, draw_x, baseline_y,
                               sp.style.font_id, sp.style.size, sp.style.face,
                               sp.style.color, sp.text, &adv);
            draw_x += adv;
        }
        y += ln.height;
    }
}

void te_redraw(TextEditObj& te) {
    GrafPtr target = te.port ? te.port : thePort;
    auto* surf = QD_FindPortSurface(target);
    if (!surf) return;
    Rect r = te.view_rect;
    GrafPtr saved = thePort;
    SetPort(target);
    EraseRect(&r);

    if (te.has_styles) {
        if (te.prerender_dirty) te_rebuild_styled_prerender(te);
        int vx0 = std::max<int>(0, r.left);
        int vy0 = std::max<int>(0, r.top);
        int vx1 = std::min<int>(surf->image.width, r.right);
        int vy1 = std::min<int>(surf->image.height, r.bottom);
        int ox = te.dest_rect.left;
        int oy = te.dest_rect.top + te.scroll_y;
        for (int dy = vy0; dy < vy1; dy++) {
            int sy = dy - oy;
            if (sy < 0 || sy >= te.prerendered.height) continue;
            for (int dx = vx0; dx < vx1; dx++) {
                int sx = dx - ox;
                if (sx < 0 || sx >= te.prerendered.width) continue;
                uint32_t c = te.prerendered.get(sx, sy);
                if (RGBA_A(c) != 0) surf->image.blend(dx, dy, c);
            }
        }
    } else {
        int vw = r.right - r.left;
        int vh = r.bottom - r.top;
        if (vw > 0 && vh > 0) {
            /* Render into a view_rect-sized buffer so scrolled/overflowing text never bleeds outside viewRect */
            ImageRGBA clipped(vw, vh, 0x00000000u);
            Rect local_draw = {
                static_cast<short>(te.dest_rect.top + te.scroll_y - r.top),
                static_cast<short>(te.dest_rect.left - r.left),
                static_cast<short>(std::max<int>(te.dest_rect.bottom + te.scroll_y, r.bottom) - r.top),
                static_cast<short>(te.dest_rect.right - r.left)
            };
            RGBColor frgb{};
            GetForeColor(&frgb);
            FontMgr_DrawWrapped(clipped, local_draw, target ? target->txFont : 0,
                                target ? target->txSize : 12, target ? target->txFace : 0,
                                RGBColorToRGBA(frgb), te.just, te.text, false);
            int vx0 = std::max<int>(0, r.left);
            int vy0 = std::max<int>(0, r.top);
            int vx1 = std::min<int>(surf->image.width, r.right);
            int vy1 = std::min<int>(surf->image.height, r.bottom);
            for (int dy = vy0; dy < vy1; dy++) {
                int sy = dy - r.top;
                for (int dx = vx0; dx < vx1; dx++) {
                    uint32_t c = clipped.get(dx - r.left, sy);
                    if (RGBA_A(c) != 0) surf->image.blend(dx, dy, c);
                }
            }
        }
    }

    SetPort(saved);
    WM_MarkDirty();
}

} // namespace

extern "C" {

void TEInit(void) {}

TEHandle TENew(const Rect* destRect, const Rect* viewRect) {
    auto te = std::make_shared<TextEditObj>();
    te->handle = reinterpret_cast<TEHandle>(NewHandleClear(sizeof(TERec)));
    te->port = thePort;
    if (destRect) { te->dest_rect = *destRect; (*te->handle)->destRect = *destRect; }
    if (viewRect) { te->view_rect = *viewRect; (*te->handle)->viewRect = *viewRect; }
    (*te->handle)->lineHeight = 15;
    (*te->handle)->fontAscent = 12;
    (*te->handle)->hText = NewHandleClear(1);
    (*te->handle)->inPort = thePort;
    g_te_map[te->handle] = te;
    return te->handle;
}

TEHandle TEStylNew(const Rect* destRect, const Rect* viewRect) {
    return TENew(destRect, viewRect);
}

void TEDispose(TEHandle hTE) {
    if (!hTE || !Mem_IsValidHandle(reinterpret_cast<Handle>(hTE))) return;
    if ((*hTE)->hText) DisposeHandle((*hTE)->hText);
    g_te_map.erase(hTE);
    DisposeHandle(reinterpret_cast<Handle>(hTE));
}

void TEDelete(TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    auto& txt = it->second->text;
    size_t s = static_cast<size_t>(std::clamp<int>((*hTE)->selStart, 0, static_cast<int>(txt.size())));
    size_t e = static_cast<size_t>(std::clamp<int>((*hTE)->selEnd, static_cast<int>(s), static_cast<int>(txt.size())));
    if (e > s) {
        txt.erase(s, e - s);
    }
    (*hTE)->selEnd = static_cast<short>(s);
    (*hTE)->teLength = static_cast<short>(txt.size());
    (*hTE)->nLines = static_cast<short>(std::count(txt.begin(), txt.end(), '\r') +
                                        std::count(txt.begin(), txt.end(), '\n') + 1);
    if ((*hTE)->hText) {
        Mem_ReplaceHandleData((*hTE)->hText, txt.data(), txt.size());
    }
    it->second->prerender_dirty = true;
}

void TESetText(const void* text, SInt32 length, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    if (text && length > 0) {
        it->second->text.assign(static_cast<const char*>(text), static_cast<size_t>(length));
    } else {
        it->second->text.clear();
    }
    (*hTE)->teLength = static_cast<short>(it->second->text.size());
    (*hTE)->nLines = static_cast<short>(std::count(it->second->text.begin(), it->second->text.end(), '\r') +
                                        std::count(it->second->text.begin(), it->second->text.end(), '\n') + 1);
    if ((*hTE)->hText) {
        Mem_ReplaceHandleData((*hTE)->hText, it->second->text.data(), it->second->text.size());
    }
    it->second->prerender_dirty = true;
    /* Per Inside Macintosh: Text, TESetText updates the text buffer without drawing;
     * callers (e.g. textbox()) delete the Pascal length byte and call TEUpdate() next. */
}

void TEStylInsert(const void* text, SInt32 length, StScrpHandle hSt, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    auto& te = *it->second;
    size_t base_off = te.text.size();
    if (text && length > 0) {
        te.text.append(static_cast<const char*>(text), static_cast<size_t>(length));
    }
    te.has_styles = true;

    /* Parse Classic Mac big-endian StScrpRec (`styl` resource) */
    if (hSt && Mem_IsValidHandle(reinterpret_cast<Handle>(hSt))) {
        size_t ssz = Mem_GetHandleSize(reinterpret_cast<Handle>(hSt));
        if (ssz >= 2) {
            ByteReader r(*hSt, ssz);
            uint16_t nstyles = r.u16b();
            for (uint16_t i = 0; i < nstyles && r.remaining() >= 20; i++) {
                TeStyleRun sr;
                int32_t start_c = r.s32b();
                sr.start_char = base_off + static_cast<size_t>(std::max<int32_t>(0, start_c));
                sr.line_height = r.s16b();
                sr.ascent = r.s16b();
                sr.font_id = r.s16b();
                sr.face = r.u8();
                (void)r.u8(); /* filler */
                sr.size = r.s16b();
                if (sr.size <= 0) sr.size = 12;
                if (sr.line_height <= 0) sr.line_height = static_cast<int16_t>(sr.size + 4);
                if (sr.ascent <= 0) sr.ascent = static_cast<int16_t>(std::max<int>(8, sr.line_height - 3));
                uint16_t cr = r.u16b();
                uint16_t cg = r.u16b();
                uint16_t cb = r.u16b();
                sr.color = MakeRGBA(static_cast<uint8_t>(cr >> 8),
                                    static_cast<uint8_t>(cg >> 8),
                                    static_cast<uint8_t>(cb >> 8), 255);
                te.styles.push_back(sr);
            }
        }
    }
    te.prerender_dirty = true;
    (*hTE)->teLength = static_cast<short>(te.text.size());
    (*hTE)->nLines = static_cast<short>(std::count(te.text.begin(), te.text.end(), '\r') +
                                        std::count(te.text.begin(), te.text.end(), '\n') + 1);
    if ((*hTE)->hText) {
        Mem_ReplaceHandleData((*hTE)->hText, te.text.data(), te.text.size());
    }
    te_redraw(te);
}

void TESetSelect(SInt32 s, SInt32 e, TEHandle hTE) {
    if (!hTE) return;
    (*hTE)->selStart = static_cast<short>(s);
    (*hTE)->selEnd = static_cast<short>(e);
}

void TESetJust(short just, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    it->second->just = just;
    it->second->prerender_dirty = true;
    (*hTE)->just = just;
}

void TEScroll(short, short dv, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    it->second->scroll_y += dv;
    if (!it->second->has_styles) {
        te_redraw(*it->second);
    }
}

void TEUpdate(const Rect*, TEHandle hTE) {
    auto it = g_te_map.find(hTE);
    if (it == g_te_map.end()) return;
    te_redraw(*it->second);
}

} // extern "C"
