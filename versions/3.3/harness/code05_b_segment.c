/*
 * Realmz 2.0.4 — CODE 5 Unit A (0xA0050004..0xA0052294, 13 functions).
 *
 * Tile blitting, save-slot picker, range display, door/encounter I/O,
 * flash banner, initiative ordering, character choice picker, spell tables,
 * combat range scan, scroll-case dialog, and item-page selector.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

typedef struct {
	long doorid;
	char landid;
	char landx, landy;
	char percent;
	short code[8];
	short id[8];
} DoorRecord;

/* 210-byte (0xD2) 2.0.4 monster record */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;           /* +0x02 agility/dexterity */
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
	char pad6[46];         /* +0xA4 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

extern MonsterRecord204 monster204[];
#define monster monster204

extern DoorRecord infodoor;
extern BitMap **gbuff;
extern BitMap screenBits;
extern Rect infosmall;
extern char lastgame;
extern char needdungeonupdate;
extern char reducesound;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern char pref[40];
extern char numchannel;
extern long freemem;
extern short gStop204;
extern short inspell204;
extern short incombat204;
extern short nummon204;
#define nummon nummon204
extern PicHandle on, non;
extern PixPatHandle greyPat;
extern PixMapHandle gthePixels2;
extern char putup;
extern DialogPtr flashwindow;
extern char up;
extern char aimindex;
extern char track[8];
extern char nspells[7];
extern char range[112];
extern char q33[110];
#define q q33
extern char usescroll;
extern char encountflag;

extern void scratch(short code);
extern void sound(short id);
extern void quiet(short chan);
extern void delay(short ticks);
extern void pict(short id, Rect r);
extern void string(short val);
extern void getfilename(char *name);
extern short checkrange(short who, short x, short y);
extern short cansee(short fx, short fy, short tx, short ty);
extern short Rand(short max);
extern void warn(short id);
extern void ploticon2(short id);
extern void ploticon3(short id, Rect r);
extern void updatepictbox(short who, short flag);
extern void updatecontrols(void);
extern void updatemain(short a, short b);
extern void centerstage(short a);
extern void combatupdate2(short who);
extern void viewcharacter(short who);
extern void cleartarget(void);
extern void in_func(void);
extern void DialogStr(short item, Str255 str);
extern void plotportrait(short id, Rect r, short caste);
extern void loadspell(short caste, short level, short num);
extern short checkfortype(short who, short type, short mode);
extern short question(short id);
extern void setfiletype(char *name, char *type);
extern void saveprefs(void);

#include "fastplot.c"
#include "fileprep.c"
#include "flashrange-loaddoor.c"
#include "flashmessage.c"
#include "getbattleorder.c"
#include "getchoice.c"
#include "getnumspells.c"
#include "getrange.c"
#include "getscroll.c"
#include "getselection.c"
