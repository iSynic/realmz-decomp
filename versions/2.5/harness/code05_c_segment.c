/*
 * Realmz 2.0.4 — CODE 5 Unit B, Part 1 (0xA0052294..0xA00535F8, 3 functions).
 *
 * Combat turn scheduler (getup), keyword prompt (getword), and gender picker (Gender).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) 2.0.4 monster record */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;           /* +0x02 agility */
	unsigned char pict;    /* +0x03 */
	char movementmax;      /* +0x04 */
	char pad0_5[3];        /* +0x05 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char type0;            /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[6];       /* +0x0C .. +0x11 */
	char numattacks;       /* +0x12 */
	char pad2a_13;         /* +0x13 */
	char attacks[6][4];    /* +0x14 .. +0x2B */
	char pad2a_2c[2];      /* +0x2C .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short spellpoints;     /* +0x64 .. +0x65 */
	short pad66;           /* +0x66 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char guarding;         /* +0x75 */
	char pad4_b;           /* +0x76 */
	char beenattacked;     /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char pad6[45];         /* +0xA5 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

typedef struct {
	char pad[9];           /* +0x00 .. +0x08 */
	char duration;         /* +0x09 */
	char pad2[2];          /* +0x0A .. +0x0B */
	char phase;            /* +0x0C */
	char pad3[7];          /* +0x0D .. +0x13 (total 0x14 = 20) */
} QueRecord;

extern MonsterRecord204 monster204[];
#define monster monster204

extern QueRecord que[60];
extern char q33[110];
#define q q33
extern char flag_3b3e, flag_3b3f, flag_3b42, flag_3c72, flag_3f8a;
extern short special_enc;
extern char up, aimindex, monsterup;
extern short monsterturn204;
extern char blankround, combatround, numenemy;
extern unsigned char usescroll;
extern short canundo204, memoryspell204, itemused204;
extern short inspell204, key_g, poss204, didattack204, nospell204;
extern short reply204;
extern short gStop204;
extern short damage;
extern short poisoned204, regenerate204;
extern char undox204, undoy204;
extern char numchannel;
extern char showbleedmessage, shownextroundmessage;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern char gotword[256];
extern PicHandle on, non, gen;

extern void sound(short id);
extern void quiet(short chan);
extern void ploticon3(short id, Rect r);
extern void updatecharshort(short who, short mode);
extern void updatepictbox(short who, short flag);
extern void updatecontrols(void);
extern void updatelight(short who, short mode);
extern void centerfield(short fx, short fy);
extern void combatupdate2(short who);
extern void cleartarget(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void flashmessage(Str255 strc, short x, short y, short duration, short toplay);
extern void partyloss(short mode);
extern void killbody(short who, short mode);
extern void booty(short mode);
extern void reduce(void);
extern void collide(short who, short mode, short mode2);
extern void showresults(short who, short code);
extern void movecalc(short who);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void loaddoor2(short id);
extern void do_enc_macro(long a, long b, short c_arg, long d);
extern void check_combat_hook(void);
extern short Rand(short max);

extern short inwindow();

#include "getup.c"

