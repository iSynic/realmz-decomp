/*
 * Realmz 2.0.4 - CODE 4 Part B, File 1 (10 functions)
 *
 * Functions:
 *   combatinfo    (0xA0040004,  328 B)
 *   checkdelay    (0xA004014C,   56 B)
 *   combatsetup   (0xA0044458, 3972 B)
 *   combatupdate  (0xA00453DC,  198 B)
 *   combatupdate2 (0xA00454A2, 2092 B)
 *   compactitems  (0xA0045CCE,  306 B)
 *   delay         (0xA0045E00,   48 B)
 *   Display       (0xA0045E30,  518 B)
 *   drawbody      (0xA0046036,  618 B)
 *   dropitem      (0xA00462A0,  234 B)
 */

#include <math.h>
#include "realmz_globals.h"

/* 2.0.4 210-byte (0xD2) MonsterRecord (adds 40-byte monname at +0xAA) */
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
} MonsterRecord204;

extern MonsterRecord204 monster204[];
#define monster monster204
extern short incombat204;
#define incombat incombat204
extern short inspell204;
#define inspell inspell204
extern short reply204;
#define reply reply204
extern short nummon204;
#define nummon nummon204
extern short undead204;
#define undead undead204
extern short lg204;
#define lg lg204
extern char incr204;
#define incr incr204

/* 2.0.4 CharRecord with char toggle at +0xF6 */
typedef struct {
	long age;
	short tohit;
	char dodge;
	char missile;
	char pad0c;
	char traiter;
	char normattacks;
	char pad1a;
	char pad1b;
	char target;
	char numitems;
	char weaponsound;
	char pad2_10;
	char staminadice;
	char attackbonus;
	char magco;
	char position;
	char maglu;
	char pad3_16;
	char magst;
	char pad3[2];
	char st;
	char in;
	char wi;
	char de;
	char co;
	char lu;
	char ch;
	char movebonus;
	char ac;
	char magres;
	char damage;
	char race;
	char pad3c_b;
	char gender;
	char level;
	char pad3d;
	char movementmax;
	char pad3b_odd;
	char pad3b[7];
	char inbattle;
	unsigned short load;
	unsigned short loadmax;
	short stamina;
	short staminamax;
	short portrait;
	short iconid;
	short spellpoints;
	short spellpointsmax;
	char pad5_44[4];
	char name[30];
	unsigned short money[3];
	char caste;
	char pad5c;
	char condition[40];
	char spellbook[7][12];
	char special[12];
	char toggle;
	char pad6a3;
	short nohands;
	short armor[20];
	short weaponnum;
	short missilenum;
	ItemSlot items[30];
	ScrollSlot scrollcase[5];
	char hasturned;
	char f1ef;
	char bleeding;
	char f1f1;
	char spec[14];
	char save[8];
} CharRecord204;

extern CharRecord204 c204[];
#define c c204

/* Extra CODE 4 globals (defined in code04_b_stubs.c) */
extern short infocombat;
extern long oldtime;
extern short oldspeed;
extern short mapshiftx, mapshifty;
extern unsigned char land_solid_max;
extern short battlenum;
extern short messageafter;
extern char numenemy;
extern short numfoes;
extern short howhard;
extern char track[10];
extern MenuHandle gFile;
extern short lastshown;
extern Rect buttons;
extern Rect info;
extern Rect infosmall;
extern ControlHandle melee;
extern ControlHandle combatitem;
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert;
extern ControlHandle shopitemsvert;
extern short curControlValue;
extern char displaytag;
extern short gshopitem;
extern char cl, cr;
extern short shop;
extern short shopselection;
extern short skiptest, skip;
extern Rect bodyrect;
extern BitMap **gthePixels_bm;
extern BitMap **gbuff1;
extern short shopitems[];
extern long freemem;
extern short tyme_yday;
extern char gotword[256];

/* Cross-segment prototypes */
extern void bodyground(short who, short mode);
extern short twixt(short val, short lo, short hi);
extern short randrange(short lo, short hi);
extern short Rand(short max);
extern void getfilename(char *name);
extern void scratch(short code);
extern void placemonster(short x, short y, short num);
extern void bodyfield(short who);
extern void loaditem(short id);
extern void movecalc(short who);
extern void getbattleorder(short suprise);
extern void updatelight(short who, short mode);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void centercombat(short x, short y);
extern void getup(short mode);
extern void string(short val);
extern void pict(short id, Rect r);
extern void number(void);
extern void flashrange(short a, short b);
extern short cansee(short x1, short y1, short x2, short y2);
extern void upbutton(short mode);
extern short getselection(short id);
extern void sound(short id);
extern void removeitem(short who, short slot, short a, short b);
extern void updateshop(void);
extern void ploticon(short id, short mode);
extern void showcharge2(short ch);
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);

#define NIL 0L
#define GetIndString stub_GetIndString
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

/* Forward declarations for intra-segment calls */
void combatupdate(short body);
void combatupdate2();
void compactitems();
void drawbody();

typedef struct {
	short battle[13][13]; /* +0x000 */
	char dist;            /* +0x152 */
	char pad153;          /* +0x153 */
	short pad154;         /* +0x154 */
	short messageafter;   /* +0x156 */
	short pad158;         /* +0x158 */
} BattleRecord;

#include "combatinfo-combatchoice_seg04.c"
#include "combatsetup.c"
#include "combatupdate-2.c"
#include "compactitems.c"
#include "delay.c"
#include "Display.c"
#include "drawbody.c"
#include "dropitem.c"
