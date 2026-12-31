/*
 * Realmz 3.3 -- CODE 2 part A2 (0xA0021120..0xA0023729) decompilation target.
 *
 * attack2, bodyfield, bodyground.
 */

#include "realmz_globals.h"

/* 210-byte monster record with exact CODE 2 field offsets */
typedef struct {
	unsigned char f00;      /* +0x00 */
	char pad0_1;            /* +0x01 */
	char pad0_2;            /* +0x02 */
	unsigned char pict;     /* +0x03 */
	unsigned char hd;       /* +0x04 */
	char ac;                /* +0x05 */
	char movementmax;       /* +0x06 */
	char weaponimmune;      /* +0x07 */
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
#define ITEM_ID      (*(short *)((char *)&item + 0x02))
#define ITEM_MAT     (*(short *)((char *)&item + 0x08))
#define ITEM_VSSMALL (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE (*(short *)((char *)&item + 0x48))
#define ITEM_HEAT    (*(short *)((char *)&item + 0x4A))
#define ITEM_COLD    (*(short *)((char *)&item + 0x4C))
#define ITEM_ELEC    (*(short *)((char *)&item + 0x4E))
#define ITEM_VSUNDEAD (*(short *)((char *)&item + 0x50))
#define ITEM_VSDD    (*(short *)((char *)&item + 0x52))
#define ITEM_VSEVIL  (*(short *)((char *)&item + 0x54))
#define ITEM_SP3     (*(short *)((char *)&item + 0x5A))
#define ITEM_SP4     (*(short *)((char *)&item + 0x5C))
#define ITEM_SP5     (*(short *)((char *)&item + 0x5E))

#define CHAR_EXP(idx) (*(long *)((char *)&c[idx] + 0x44))

extern short reply_33, incombat_33, blankround_33, didattack_33;
extern char canundo_33, nummon_33, monsterup_33;
extern char partyattacked_33, nofumble_33;
extern short charunder_33[10];
extern short tyme_yday;
extern short damage, specdamage;
extern char behind;
extern char numenemy, attackloop;
extern long templong;
#define reply reply_33
#define incombat incombat_33
#define blankround blankround_33
#define didattack didattack_33

extern void sound(short id);
extern void loaditem(short id);
extern void fastplot(short tile, Rect r, short a, short b, short c_arg);
extern void loadspell2(short id);
extern void combatupdate2(short who);
extern short Rand(short max);
extern short savevs(short type, short who);
extern void showresults(short target, short type, short who);
extern void killbody(short who, short mode);
extern void drawbody(short who, short a, short b);
extern short randrange(short lo, short hi);
extern short monhasatt(short mon, short attid);

short attack2();
short bodyfield(short mon);
short bodyground();

#include "attack.c"
#include "bodyfield.c"
#include "bodyground.c"
