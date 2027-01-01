#pragma once

#include "PlatformInternal.hpp"

#include <cstdint>
#include <string>
#include <vector>

struct DecodedCIcon {
    ImageRGBA color;
    ImageRGBA bw;
    bool has_bw = false;
};

struct DecodedCursor {
    ImageRGBA image;
    int hot_x = 0;
    int hot_y = 0;
};

struct DecodedFont {
    int16_t font_type = 0;
    int16_t first_char = 0;
    int16_t last_char = 0;
    int16_t wid_max = 0;
    int16_t kern_max = 0;
    int16_t n_descent = 0;
    int16_t f_rect_width = 0;
    int16_t f_rect_height = 0;
    int16_t ascent = 0;
    int16_t descent = 0;
    int16_t leading = 0;
    int16_t row_words = 0;
    std::vector<uint8_t> bit_image;
    std::vector<uint16_t> loc_table;
    std::vector<int16_t> ow_table;
};

struct DecodedWind {
    Rect bounds = {0, 0, 0, 0};
    int16_t proc_id = 0;
    bool visible = false;
    bool go_away = false;
    int32_t ref_con = 0;
    std::string title;
};

struct DecodedDlog {
    Rect bounds = {0, 0, 0, 0};
    int16_t proc_id = 0;
    bool visible = false;
    bool go_away = false;
    int32_t ref_con = 0;
    int16_t ditl_id = 0;
    std::string title;
};

struct DecodedDitlItem {
    enum Type {
        USER_ITEM = 0,
        BUTTON = 4,
        CHECKBOX = 5,
        RADIO = 6,
        RES_CTRL = 7,
        STAT_TEXT = 8,
        EDIT_TEXT = 16,
        ICON = 32,
        PICT = 64
    };
    Rect bounds = {0, 0, 0, 0};
    uint8_t raw_type = 0;
    Type type = USER_ITEM;
    bool enabled = true;
    int16_t res_id = 0;
    std::string text;
};

struct DecodedCntl {
    Rect bounds = {0, 0, 0, 0};
    int16_t value = 0;
    bool visible = true;
    int16_t max = 0;
    int16_t min = 0;
    int16_t proc_id = 0;
    int32_t ref_con = 0;
    std::string title;
};

struct DecodedMenuItem {
    std::string name;
    int16_t icon_id = 0; /* 0 = none, else 256 + icon_num */
    char key_equiv = 0;
    char mark_char = 0;
    uint8_t style = 0;
    bool enabled = true;
    bool checked = false;
};

struct DecodedMenu {
    int16_t menu_id = 0;
    int16_t proc_id = 0;
    bool enabled = true;
    std::string title;
    std::vector<DecodedMenuItem> items;
};

struct DecodedSound {
    uint32_t sample_rate = 22050;
    uint8_t channels = 1;
    std::vector<int16_t> pcm_s16; /* interleaved S16LE host samples */
};

bool DecodePICT(const uint8_t* data, size_t size, ImageRGBA& out, Rect* out_frame = nullptr);
bool DecodeCIcon(const uint8_t* data, size_t size, DecodedCIcon& out);
bool DecodePixPat(const uint8_t* data, size_t size, ImageRGBA& out);
bool DecodeCursor(const uint8_t* data, size_t size, DecodedCursor& out);
bool DecodeBitmapFont(const uint8_t* data, size_t size, DecodedFont& out);
bool DecodeWIND(const uint8_t* data, size_t size, DecodedWind& out);
bool DecodeDLOG(const uint8_t* data, size_t size, DecodedDlog& out);
bool DecodeDITL(const uint8_t* data, size_t size, std::vector<DecodedDitlItem>& out);
bool DecodeCNTL(const uint8_t* data, size_t size, DecodedCntl& out);
bool DecodeColorTableBg(const uint8_t* data, size_t size, RGBColor& out_bg);
bool DecodeMENU(const uint8_t* data, size_t size, DecodedMenu& out);
bool DecodeSound(const uint8_t* data, size_t size, DecodedSound& out);

/* Font Manager internal helpers */
void FontMgr_Init();
void FontMgr_DrawString(ImageRGBA& dst, int x, int y, short font_id, short size, Style face,
                        uint32_t color, const std::string& text, int* out_advance = nullptr);
void FontMgr_DrawStringHiDPI(ImageRGBA& dst, float x, float y, short font_id, float size_px, Style face,
                             uint32_t color, const std::string& text, int* out_advance = nullptr);
void FontMgr_DrawWrapped(ImageRGBA& dst, const Rect& box, short font_id, short size, Style face,
                         uint32_t color, short just, const std::string& text, bool apply_param_text = true);
int FontMgr_MeasureString(short font_id, short size, Style face, const std::string& text);
int FontMgr_MeasureStringHiDPI(short font_id, float size_px, Style face, const std::string& text);
std::string FontMgr_ReplaceParamText(const std::string& text);
