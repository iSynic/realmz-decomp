#include "RecordIO.h"

#include <cstring>
#include <utility>

static inline void swap16(uint8_t* p) {
    std::swap(p[0], p[1]);
}

static inline void swap32(uint8_t* p) {
    std::swap(p[0], p[3]);
    std::swap(p[1], p[2]);
}

static inline void swap_shorts_at(uint8_t* base, size_t offset, size_t count) {
    uint8_t* p = base + offset;
    for (size_t i = 0; i < count; i++) {
        swap16(p + i * 2);
    }
}

static inline void swap_longs_at(uint8_t* base, size_t offset, size_t count) {
    uint8_t* p = base + offset;
    for (size_t i = 0; i < count; i++) {
        swap32(p + i * 4);
    }
}

extern "C" {

void BE_Swap16(void* p) {
    if (p) swap16(static_cast<uint8_t*>(p));
}

void BE_Swap32(void* p) {
    if (p) swap32(static_cast<uint8_t*>(p));
}

void BE_SwapShorts(void* p, size_t count) {
    if (!p) return;
    swap_shorts_at(static_cast<uint8_t*>(p), 0, count);
}

void BE_SwapLongs(void* p, size_t count) {
    if (!p) return;
    swap_longs_at(static_cast<uint8_t*>(p), 0, count);
}

/* 872-byte (0x368) CharRecord */
void BE_SwapCharRecord(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x000..+0x123: 146 shorts (version .. verify2) */
    swap_shorts_at(b, 0x000, 146);
    /* +0x124..+0x1D7: 30 x ItemSlot (6 bytes each: short id, char equip, char ident, short charge) */
    for (size_t i = 0; i < 30; i++) {
        size_t off = 0x124 + i * 6;
        swap16(b + off + 0);
        swap16(b + off + 4);
    }
    /* +0x1D8..+0x1EB: scrollcase[5] (all bytes) */
    /* +0x1EC..+0x1F3: age, exp (2 longs) */
    swap_longs_at(b, 0x1EC, 2);
    /* +0x1F4..+0x1FD: load, loadmax, money[3] (5 shorts) */
    swap_shorts_at(b, 0x1F4, 5);
    /* +0x1FE..+0x27D: flags, stats, pad_20b, spellbook[7][12], name[30] (all bytes) */
    /* +0x27E..+0x27F: verify3 (1 short) */
    swap16(b + 0x27E);
    /* +0x280..+0x2B3: 13 career stats (13 longs) */
    swap_longs_at(b, 0x280, 13);
    /* +0x2B4..+0x307: quickspell_515[10][4] (40 shorts) + max_spells_round + spells_cast_round (42 shorts) */
    swap_shorts_at(b, 0x2B4, 42);
    /* +0x308..+0x367: spare[96] (bytes) */
}

/* 200 x 100-byte ItemAttr table (20,000 bytes) */
void BE_SwapItemTable(void* ptr) {
    if (!ptr) return;
    auto* base = static_cast<uint8_t*>(ptr);
    for (size_t i = 0; i < 200; i++) {
        uint8_t* b = base + i * 100;
        /* +0x00..+0x23: 18 shorts */
        swap_shorts_at(b, 0x00, 18);
        /* +0x24..+0x2B: 64-bit itemcat bit-vector (accessed via char* BitTst -> keep big-endian) */
        /* +0x2C..+0x2F: race/caste forbid bit-vectors (accessed via char* BitTst -> keep big-endian) */
        /* +0x30..+0x33: 2 shorts */
        swap_shorts_at(b, 0x30, 2);
        /* +0x34..+0x37: race/caste allow bit-vectors (accessed via char* BitTst -> keep big-endian) */
        /* +0x38..+0x63: 22 shorts */
        swap_shorts_at(b, 0x38, 22);
    }
}

/* 408-byte (0x198) Race record */
void BE_SwapRaceRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x000..+0x0CF: 104 shorts */
    swap_shorts_at(b, 0x000, 104);
    /* +0x0D0..+0x0ED: cancaste[30] (bytes) */
    /* +0x0EE..+0x101: agerange[5][2] (10 shorts) */
    swap_shorts_at(b, 0x0EE, 10);
    /* +0x102..+0x14D: agechange[5][15] + canregenerate (76 bytes) */
    /* +0x14E..+0x14F: defaulticonset (1 short) */
    swap16(b + 0x14E);
    /* +0x150..+0x157: 64-bit itemtypes bit-vector (accessed via char* BitTst -> keep big-endian) */
    /* +0x158..+0x159: 16-bit descriptors bit-vector (accessed via char* BitTst -> keep big-endian) */
    /* +0x15A..+0x197: spacer[31] (31 shorts) */
    swap_shorts_at(b, 0x15A, 31);
}

/* 576-byte (0x240) Caste record */
void BE_SwapCasteRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x000..+0x107: 132 shorts */
    swap_shorts_at(b, 0x000, 132);
    /* +0x108..+0x17F: victory[30] (30 longs) */
    swap_longs_at(b, 0x108, 30);
    /* +0x180..+0x1A9: startmoney + startitems[20] (21 shorts) */
    swap_shorts_at(b, 0x180, 21);
    /* +0x1AA..+0x1B3: attacks[10] (bytes) */
    /* +0x1B4..+0x1BB: 64-bit itemtypes bit-vector (accessed via char* BitTst -> keep big-endian) */
    /* +0x1BC..+0x23F: defaulticon + maxspellsattacks + spellssofar + spacer[63] (66 shorts) */
    swap_shorts_at(b, 0x1BC, 66);
}

/* 0x1F68 (8040 bytes) TileDef table (201 x 40B = 4020 shorts) */
void BE_SwapTileDefTable(void* ptr) {
    BE_SwapShorts(ptr, 0x1F68 / 2);
}

/* 210-byte (0xD2) Monster record */
void BE_SwapMonsterRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x00..+0x39: 58 bytes (hd..spellimmune[6]) */
    /* +0x3A..+0x65: money[3](3) + spells[10](10) + items[6](6) + weapon(1) + iconid(1) + spellpoints(1) + exp(1)
     *             = 23 shorts (46 bytes: +0x3A..+0x67 -> wait: let's verify exact offset!)
     * Check structs.h:
     *   hd..dist = 8 B (+0x00..+0x07)
     *   traiter(1) + size(1) + type[8](8) + noofattacks(1) + noofmagattacks(1) + attacks[5][4](20) = 32 B (+0x08..+0x27)
     *   damplus..cansum = 6 B (+0x28..+0x2D)
     *   save[6](6) + spellimmune[6](6) = 12 B (+0x2E..+0x39)  --> 58 = 0x3A!
     *   money[3](6) + spells[10](20) + items[6](12) + weapon(2) + iconid(2) + spellpoints(2) + exp(2)
     *     + stamina(2) + staminamax(2) + underneath[2][2](8) = 29 shorts = 58 B (+0x3A..+0x73)!
     *   target..bonusattack = 50 B (+0x74..+0xA5): 6 + 40 + 4 = 50 B!
     *   todoondeath(2) + maxspellpoints(2) = 2 shorts = 4 B (+0xA6..+0xA9)!
     *   monname[40] = 40 B (+0xAA..+0xD1)! Total = 0xD2 = 210 B! EXACT! */
    swap_shorts_at(b, 0x3A, 29);
    swap_shorts_at(b, 0xA6, 2);
}

/* 346-byte (0x15A) Battle record */
void BE_SwapBattleRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x000..+0x151: battle[13][13] (169 shorts) */
    swap_shorts_at(b, 0x000, 169);
    /* +0x152..+0x153: char dist + pad */
    /* +0x154..+0x159: messagebefore, messageafter, battlemacro (3 shorts) */
    swap_shorts_at(b, 0x154, 3);
}

/* 40-byte (0x28) Door record */
void BE_SwapDoorRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x00: long doorid */
    swap32(b + 0x00);
    /* +0x04..+0x07: landid, landx, landy, percent (bytes) */
    /* +0x08..+0x27: code[8] + id[8] (16 shorts) */
    swap_shorts_at(b, 0x08, 16);
}

void BE_SwapDoorArray(void* ptr, size_t count) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    for (size_t i = 0; i < count; i++) {
        BE_SwapDoorRec(b + i * 40);
    }
}

/* 644-byte (0x284) RandLevel record */
void BE_SwapRandLevelRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x000..+0x207: randrect[20](80 shorts) + percent[20](20) + battlerange[20][2](40)
     *               + randdoor[20][3](60) + randdoorpercent[20][3](60) = 260 shorts = 520 B (0x208) */
    swap_shorts_at(b, 0x000, 260);
    /* +0x208..+0x233: landlook(1) + isdark(1) + uselos(1) + pad?(1)? Wait:
     *   Verify: 0x208 + 1 + 1 + 1 + 20 + 20 = 0x233 -> + 1 pad = 0x234!
     *   0x234 + sound[20](40) + text[20](40) = 0x234 + 0x50 = 0x284! EXACT! */
    swap_shorts_at(b, 0x234, 40);
}

/* 106-byte (0x6A) Enc1 record */
void BE_SwapEnc1Rec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x00..+0x1F: code[4][8] (bytes) */
    /* +0x20..+0x5F: id[4][8] (32 shorts) */
    swap_shorts_at(b, 0x20, 32);
    /* +0x60..+0x67: choiceresult[4], canbackout, maxtimes, castesuccess, pad */
    /* +0x68..+0x69: prompt (1 short) */
    swap16(b + 0x68);
}

/* 160-byte (0xA0) Enc2 record */
void BE_SwapEnc2Rec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x00..+0x1F: op[4][8] (bytes) */
    /* +0x20..+0x5F: val[4][8] (32 shorts) */
    swap_shorts_at(b, 0x20, 32);
    /* +0x60..+0x69: choiceresult, wordresult, group[8] (bytes) */
    /* +0x6A..+0x7D: spellid[10] (10 shorts) */
    swap_shorts_at(b, 0x6A, 10);
    /* +0x7E..+0x87: spellresult[10] (bytes) */
    /* +0x88..+0x91: itemid[5] (5 shorts) */
    swap_shorts_at(b, 0x88, 5);
    /* +0x92..+0x9D: itemresult[5] .. pad9d (bytes) */
    /* +0x9E..+0x9F: prompt (1 short) */
    swap16(b + 0x9E);
}

/* 118-byte (0x76) Thief record */
void BE_SwapThiefRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x00..+0x21: type[10] + modifer[8] + codes[8] + codef[8] (34 bytes) */
    /* +0x22..+0x75: 42 shorts (texts[8]..sound[3]) */
    swap_shorts_at(b, 0x22, 42);
}

/* 48-byte (0x30) Treasure record (24 shorts) */
void BE_SwapTreasureRec(void* ptr) {
    BE_SwapShorts(ptr, 24);
}

/* 40-byte (0x28) DoTime / TimeEncounter record (20 shorts) */
void BE_SwapDoTimeRec(void* ptr) {
    BE_SwapShorts(ptr, 20);
}

/* 268-byte (0x10C) NoteRecord204 */
void BE_SwapNoteRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x000..+0x0FF: Str255 string */
    /* +0x100..+0x103: long id */
    swap32(b + 0x100);
    /* +0x104..+0x105: isdung, wasdark */
    /* +0x106..+0x10B: x, y, level (3 shorts) */
    swap_shorts_at(b, 0x106, 3);
}

/* 340-byte (0x154) MapRecord */
void BE_SwapMapRec(void* ptr) {
    if (!ptr) return;
    /* First 0x54 bytes = 42 shorts, followed by 256-byte note */
    swap_shorts_at(static_cast<uint8_t*>(ptr), 0, 42);
}

/* 3002-byte Shop record (logdata): short id[1000], char num[1000], short inflation */
void BE_SwapShopRec(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    swap_shorts_at(b, 0, 1000);
    swap16(b + 3000);
}

/* 556-byte Data I1 core block (`sb` in loadsavedgame.c / save-direction-order.c) */
void BE_SwapDataI1SB(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    /* +0x000..+0x019: 13 shorts (currentscenario, howhard, fat, partycondition[10]) */
    swap_shorts_at(b, 0x000, 13);
    /* +0x01A..+0x021: 2 floats (percent, hardpercent) */
    swap_longs_at(b, 0x01A, 2);
    /* +0x022..+0x1DF: 446 bytes (deltax .. lastpix) */
    /* +0x1E0..+0x22B: 19 longs (x .. moneypool[2]) */
    swap_longs_at(b, 0x1E0, 19);
}

/* 0x1068 (4200 bytes) holdover / save_extra2 = 20 x 210-byte Monster records */
void BE_SwapHoldover(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    for (size_t i = 0; i < 20; i++) {
        BE_SwapMonsterRec(b + i * 210);
    }
}

/* 0x1E0 (480 bytes) quickspells = 60 x 8B (4 shorts each -> 240 shorts) */
void BE_SwapQuickSpells(void* ptr) {
    BE_SwapShorts(ptr, 0x1E0 / 2);
}

/* 0x438 (1080 bytes) save_block_4442 = 6 x 30 ItemSlot (6 bytes each) */
void BE_SwapSaveBlock4442(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    for (size_t i = 0; i < 180; i++) {
        swap16(b + i * 6 + 0);
        swap16(b + i * 6 + 4);
    }
}

/* 18-byte TymeStruct (9 shorts) */
void BE_SwapTyme(void* ptr) {
    BE_SwapShorts(ptr, 9);
}

/* 30-byte extra_save33: [4..15]=bankmoney[3] (3 longs), [16..17]=temple_id (1 short) */
void BE_SwapExtraSave33(void* ptr) {
    if (!ptr) return;
    auto* b = static_cast<uint8_t*>(ptr);
    swap_longs_at(b, 4, 3);
    swap16(b + 16);
}

void BE_SwapMenuPos(void* ptr, size_t bytes) {
    /* Data MENU is a 2D array of shorts */
    BE_SwapShorts(ptr, bytes / 2);
}

} // extern "C"
