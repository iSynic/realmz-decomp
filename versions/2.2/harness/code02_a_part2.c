/*
 * Realmz 2.0.4 -- CODE 2 part A2 (0xA00228CA..0xA0023315) decompilation target.
 *
 * beast, bodyfield, bodyground.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString

/* 170-byte monster record with exact CODE 2 field offsets */
typedef struct {
	unsigned char f00;      /* +0x00 */
	char pad0_1;            /* +0x01 */
	char pad0_2;            /* +0x02 */
	unsigned char pict;     /* +0x03 */
	unsigned char hd;       /* +0x04 */
	char ac;                /* +0x05 */
	char movementmax;       /* +0x06 */
	char pad07;             /* +0x07 */
	char traiter;           /* +0x08 */
	char size;              /* +0x09 */
	char type[7];           /* +0x0A .. +0x10 */
	char pad11_a;           /* +0x11 */
	char pad11_b;           /* +0x12 */
	char magres;            /* +0x13 */
	char attacks[5][4];     /* +0x14 .. +0x27 */
	char damplus;           /* +0x28 */
	char pad29_a;           /* +0x29 */
	char pad2a[4];          /* +0x2A .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad3a[26];         /* +0x3A .. +0x53 */
	short items[6];         /* +0x54 .. +0x5F */
	short weapon;           /* +0x60 .. +0x61 */
	short iconid;           /* +0x62 .. +0x63 */
	short pad64[2];         /* +0x64 .. +0x67 */
	short stamina;          /* +0x68 .. +0x69 */
	short staminamax;       /* +0x6A .. +0x6B */
	short underneath[2][2]; /* +0x6C .. +0x73 */
	char target;            /* +0x74 */
	char pad75;             /* +0x75 */
	char pad76;             /* +0x76 */
	char pad77;             /* +0x77 */
	char movement;          /* +0x78 */
	char pad79;             /* +0x79 */
	char condition[40];     /* +0x7A .. +0xA1 */
	char lr;                /* +0xA2 */
	char pad_a3;            /* +0xA3 */
	char pad_a4[6];         /* +0xA4 .. +0xA9 */
	char monname[40];       /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonRec2;

extern MonRec2 monster2[];
#define MON2 monster2
#define ITEM_VSSMALL (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE (*(short *)((char *)&item + 0x48))

extern short maxmonsters;
extern MonRec2 monpick;
extern short incombat_204;
#define incombat incombat_204
extern char reducesound_204, numchannel_204, needdungeonupdate_204;
extern Rect backrect;
extern MenuHandle gBeast;
extern short menupos[256];
extern char gotword[40];
extern long compact_grow;

extern void in(void);
extern void out(void);
extern void pict(short id, Rect r);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void ploticon3(short id, Rect r);
extern void sound(short id);
extern void getfilename(char *name);
extern void scratch2(short code);
extern void loaditem(short id);
extern void fastplot(short tile, Rect r, short a, short b);
extern void quiet(short ch);
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr

void beast(short who, short mode);
void bodyfield(short mon);
void bodyground();

#include "beast.c"
#include "bodyfield.c"
#include "bodyground.c"
