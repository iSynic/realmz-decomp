/*
 * Realmz 3.3 - CODE 4 Unit C (7 utility/UI functions)
 *
 * Functions:
 *   combatinfo    (0xA0042752, 328 B)
 *   checkdelay    (0xA004289A,  56 B)
 *   compactitems  (0xA0047044, 306 B)
 *   delay         (0xA0047176,  48 B)
 *   Display       (0xA00471A6, 534 B)
 *   drawbody      (0xA00473BC, 618 B)
 *   dropitem      (0xA0047626, 246 B)
 */

#include "realmz_globals.h"

/* 3.3 210-byte (0xD2) MonsterRecord (same layout as 2.0.4) */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[10];      /* +0x0C .. +0x15 */
	char attacks[6][4];    /* +0x16 .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short pad64[2];        /* +0x64 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4_a;           /* +0x75 */
	char pad4_b;           /* +0x76 */
	char pad4_c;           /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char pad6[6];          /* +0xA4 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord33;

extern MonsterRecord33 monster33[];
#define monster monster33
extern short incombat33;
#define incombat incombat33
extern short inspell33;
#define inspell inspell33
extern short lg33;
#define lg lg33

/* Extra CODE 4 globals (defined in code04_c_stubs.c) */
extern short infocombat;
extern long oldtime;
extern short oldspeed;
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert;
extern ControlHandle shopitemsvert;
extern short curControlValue;
extern char displaytag;
extern short gshopitem;
extern char cr;
extern short shop;
extern short shopselection;
extern short skiptest, skip;
extern Rect bodyrect;
extern BitMap **gthePixels_bm;
extern BitMap **gbuff1;
extern short shopitems[];
extern long freemem;

/* Cross-segment prototypes */
extern void bodyground(short who, short mode);
extern void combatupdate2(short body);
extern void loaditem(short id);
extern void movecalc(short who);
extern void sound(short id);
extern void playmusic(short mode, short track);
extern short removeitem(short who, short slot, short a, short b);
extern void updateshop(void);
extern void ploticon(short id, short mode);
extern void showcharge2(short ch, short id);

#define NIL 0L

/* Forward declarations for intra-segment calls */
void drawbody();

#include "combatinfo-combatchoice_seg04.c"
#include "compactitems.c"
#include "delay.c"
#include "Display.c"
#include "drawbody.c"
#include "dropitem.c"
