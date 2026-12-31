/*
 * Big-endian binary record byte-swappers for Realmz 8.07 Native SDL3 Port.
 *
 * Every function is an in-place involution (calling it twice restores original
 * bytes), so the same helper converts big-endian disk -> host on read AND
 * host -> big-endian disk on write (or wraps a copy before fwrite).
 *
 * On Classic Mac 68k (THINK_C), REALMZ_SDL_BUILD is not defined and none of
 * these are called (zero overhead).
 */
#ifndef REALMZ_SDL_RECORDIO_H
#define REALMZ_SDL_RECORDIO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void BE_Swap16(void *p);
void BE_Swap32(void *p);
void BE_SwapShorts(void *p, size_t count);
void BE_SwapLongs(void *p, size_t count);

void BE_SwapCharRecord(void *char_rec_872);
void BE_SwapItemTable(void *table_20000);       /* 200 x 100B ItemAttr */
void BE_SwapRaceRec(void *race_408);            /* 0x198 B */
void BE_SwapCasteRec(void *caste_576);          /* 0x240 B */
void BE_SwapTileDefTable(void *tiledef_8040);   /* 0x1F68 B = 4020 shorts */
void BE_SwapMonsterRec(void *mon_210);          /* 0xD2 B */
void BE_SwapBattleRec(void *battle_346);        /* 0x15A B */
void BE_SwapDoorRec(void *door_40);             /* 0x28 B */
void BE_SwapDoorArray(void *doors_4000, size_t count);
void BE_SwapRandLevelRec(void *randlvl_644);    /* 0x284 B */
void BE_SwapEnc1Rec(void *enc1_106);            /* 0x6A B */
void BE_SwapEnc2Rec(void *enc2_160);            /* 0xA0 B */
void BE_SwapThiefRec(void *thief_118);          /* 0x76 B */
void BE_SwapTreasureRec(void *treas_48);        /* 0x30 B */
void BE_SwapDoTimeRec(void *dotime_40);         /* 0x28 B */
void BE_SwapNoteRec(void *note_268);            /* 0x10C B */
void BE_SwapMapRec(void *map_340);              /* 0x154 B */
void BE_SwapShopRec(void *shop_3002);           /* 1000 shorts + 1000 bytes + 1 short */
void BE_SwapDataI1SB(void *sb_556);             /* 556 B Data I1 core block */
void BE_SwapHoldover(void *hold_4200);          /* 0x1068 B = 20 x 210 B (105 shorts? no, 20 x 0xD2 Monster!) */
void BE_SwapQuickSpells(void *qs_480);          /* 0x1E0 B */
void BE_SwapSaveBlock4442(void *blk_1080);      /* 0x438 B = 6 x 30 ItemSlot (6B each) */
void BE_SwapTyme(void *tyme_18);                /* 9 shorts */
void BE_SwapExtraSave33(void *extra_30);        /* bankmoney[3] longs + temple_id short */
void BE_SwapMenuPos(void *menupos, size_t bytes);

#ifdef __cplusplus
}
#endif

#endif /* REALMZ_SDL_RECORDIO_H */
