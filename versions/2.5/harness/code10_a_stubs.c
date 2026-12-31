/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 10 Part A (Functions 0-10: 0x0004..0x4296).
 */

#include "realmz_globals.h"

/* 2.0.4 210-byte (0xD2) MonsterRecord */
typedef struct {
	char pad0_0;           /* +0x00 (hd) */
	char pad0_1;           /* +0x01 (bonus) */
	char pad0_2;           /* +0x02 (dx) */
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char type0;            /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[8];       /* +0x0C .. +0x13 */
	char attacks[6][4];    /* +0x14 .. +0x2B */
	char pad2a_post;       /* +0x2C */
	char cansum;           /* +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	short money[3];        /* +0x3A .. +0x3F */
	char pad2b[20];        /* +0x40 .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 (iconid) */
	short pad64[2];        /* +0x64 .. +0x67 (spellpoints, maxspellpoints) */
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
	char attacknum;        /* +0xA4 */
	char pad6_a5[3];       /* +0xA5 .. +0xA7 */
	short maxsp_33;        /* +0xA8 .. +0xA9 (Added in 3.3) */
	char pad6[40];         /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

/* 2.0.4 20-byte (0x14) SpellField */
typedef struct {
	char pad[10];          /* +0x00 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	char powerlevel;       /* +0x10 */
	char rotate;           /* +0x11 */
	char phase;            /* +0x12 */
	char castlevel;        /* +0x13 (Added in 3.3) */
} SpellField204;

/* Core shared globals (compact c[2]/monster204[2] to stay under 32 KB A5 limit) */
short font;
short defaultfont;
char killparty;
char charnum;
char charselectnew;
char initems;
char inswap;
char logloaded;
char templeavail;
long moneypool[3];
long fieldx, fieldy;
SpellField204 spellfield204[60]; /* Expanded to 60 in 3.3 */
char area_data[20][7][7];        /* Added in 3.3: preloaded Data AD */
PixPatHandle greyppat;           /* Added in 3.3: BackPixPat pattern */
char swap_pending_flag;          /* Added in 3.3 */
long swap_pending[3];            /* Added in 3.3 */
char fumble_disabled;            /* Added in 3.3 (DAT_7fff4c76) */
char alt_md_num;                 /* Added in 3.3 (DAT_7fff5197) */
short fumble_loop;               /* Added in 3.3 (DAT_7fff3b3c) */
short dropped_count;             /* Added in 3.3 (DAT_7fff3b3a) */
short dropped_items[20];         /* Added in 3.3 (DAT_7fff3b12) */
char filename[256];
long templong;
char needupdate;
Rect buttonrect;
WindowPtr itemswindow;
BitMap **gbuff2;
RGBColor greycolor;
RGBColor cyancolor;
PicHandle grey;
CCrsrHandle mouse;
short temp, t, tt, itemType, itemHit;
Rect itemRect;
Handle itemHandle;
char powerlevel;
char gQuit;
char castcaste, castlevel, castnum;
char size;
char targetnum;
char charup;
PicHandle picLightGreen, picLightYellow, picLightRed, marker;
Rect spellrect;
char spellinfo[30];
char monpos[40][2];
char pos[10][2];
MonsterRecord204 monster204[2];
short delayspeed;
char q[60];
char lightthresh;
CIconHandle iconhand;
DialogPtr gCurrent, gGeneration, gswap;
short inspell204;
short incombat204;
Rect icon;
Rect textrect;
WindowPtr mainwin, look;
CharRecord characterl;
CharRecord c[2];
ItemRecord item;
short nummon204;
Str255 tempstr;
short field[90][90];
char tyme[18];

/* CODE 10 Part A specific globals (not in realmz_globals.h) */
GrafPtr thePort;
Rect spellrect2;
Rect bigspellrect;
Rect bodyrect;
Rect charselectrect;
Rect infosmall;
Rect lookrect;
short whichchar;
short damage;
short adjdam;
short specdamage;
short duration;
short howhard;
short oldspeed;
short itemused;
short loop;
short winx, winy;
short canundo;
short poisoned, regenerate;
char behind, attackloop;
char monsterup;
char target[20][2];
char track[110]; /* Expanded to 110 in 3.3 */
char numenemy;
char rotate;
char numsound;
char nosound;
char soundchan[4];
BitMap gmaps;
float diffmult;
MonsterRecord204 monpick204;

/* Toolbox / Pascal / C string glue stubs */
char *stub_strncat(char *dst, char *src, short n);
char *stub_strncat(char *dst, char *src, short n) { (void)src; (void)n; return dst; }
pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

/* Cross-segment function stubs */
void string(short val);
void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, Str255 str);
void fastplot(short tile, Rect r, short a, short b, short c);
void sound(short id);
void ploticon3(short id, Rect r);
void pict(short id, Rect r);
void delay(short ticks);
void updatechar(short who, short mode);
void updatecharshort(short who, short mode);
void updatecontrols(void);
void bodyground(short who, short mode);
void drawbody(short who, short a, short b);
void centeronwho(short who);
void showresult(short target, short iconid, short val);
void loaditem(short id);
void getfilename(char *name);
void scratch(short id);
short Rand(short max);
void killchar(short who, short mode);
void warn(short id);
short removeitem(short who, short slot, short a, short b);
short randrange(short a, short b);
short combatsetup(short a, short b);
void placemonster(short x, short y, short idx);
void centerfield(short x, short y);
void resolvespell(void);
void updatemoney(short mode);
void pool(void);
void share(void);
void movecalc(short who);
void plotportrait(short id, Rect r, short caste);
void stopsound(short ch);
short checksave(short who);
void dropitem(short id, short mode);
void savechar(short who, short mode);

void string(short val) { (void)val; }
void DialogNumLong(short item, long val) { (void)item; (void)val; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void fastplot(short tile, Rect r, short a, short b, short c) { (void)tile; (void)r; (void)a; (void)b; (void)c; }
void sound(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void pict(short id, Rect r) { (void)id; (void)r; }
void delay(short ticks) { (void)ticks; }
void updatechar(short who, short mode) { (void)who; (void)mode; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
void updatecontrols(void) {}
void bodyground(short who, short mode) { (void)who; (void)mode; }
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }
void centeronwho(short who) { (void)who; }
void showresult(short target, short iconid, short val) { (void)target; (void)iconid; (void)val; }
void loaditem(short id) { (void)id; }
void getfilename(char *name) { (void)name; }
void scratch(short id) { (void)id; }
short Rand(short max) { (void)max; return 0; }
void killchar(short who, short mode) { (void)who; (void)mode; }
void warn(short id) { (void)id; }
short removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; return 0; }
short randrange(short a, short b) { (void)a; (void)b; return 0; }
short combatsetup(short a, short b) { (void)a; (void)b; return 0; }
void placemonster(short x, short y, short idx) { (void)x; (void)y; (void)idx; }
void centerfield(short x, short y) { (void)x; (void)y; }
void resolvespell(void) {}
void updatemoney(short mode) { (void)mode; }
void pool(void) {}
void share(void) {}
void movecalc(short who) { (void)who; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void stopsound(short ch) { (void)ch; }
short checksave(short who) { (void)who; return 0; }
void dropitem(short id, short mode) { (void)id; (void)mode; }
void savechar(short who, short mode) { (void)who; (void)mode; }

/* Forward declarations of CODE 10 Part A functions so linker keeps CODE 2 live */
extern void showresults(short tar, short special, short from);
extern void showspellinfo(void);
extern void spellinfoupdate(void);
extern void ShowStats(void);
extern void showtargets_10();
extern void spelllist();
extern short spelleffect(short who);
extern short Spellselect(short who, short special);
extern short spelltargets(short tnum, short who, short mode, short bypass);
extern short swap(void);
extern short takegold(unsigned short gold, short type);

int main(void)
{
	showresults(0, 0, 0);
	showspellinfo();
	spellinfoupdate();
	ShowStats();
	showtargets_10(0);
	spelllist(0);
	spelleffect(0);
	Spellselect(0, 0);
	spelltargets(0, 0, 0, 0);
	swap();
	takegold(0, 0);
	return 0;
}
