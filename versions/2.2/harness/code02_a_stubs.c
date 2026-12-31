/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 2 part A (actionpicker, attack, attack2, beast, bodyfield, bodyground).
 */

#include "realmz_globals.h"

/* Compact 170-byte monster struct matching CODE 2 field offsets */
typedef struct {
	unsigned char f00;      /* +0x00 (hd/level for attack2) */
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
	char condition[40];     /* +0x7A .. +0xA1 (noofmagattacks at +0x84 = condition[10]) */
	char lr;                /* +0xA2 */
	char pad_a3;            /* +0xA3 */
	char pad_a4[6];         /* +0xA4 .. +0xA9 */
	char monname[40];       /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonRec2;

/* Globals referenced by CODE 2 part A */
short font, t, tt, temp, itemType, itemHit, tyme_yday;
short partycondition[20];
char killparty, killmon, numenemy, attackloop;
Rect itemRect, buttonrect;
Handle itemHandle;
DialogPtr gGeneration, gCurrent, background;
WindowPtr look;
CCrsrHandle sword;
RGBColor greycolor;
PicHandle picLightGreen, picLightYellow;
CIconHandle iconhand;
char reply_pad, gStop;
short reply_204, incombat_204, blankround_204, monsterturn_204, didattack_204;
char canundo_204, reducesound_204, numchannel_204, needdungeonupdate_204, monsterup_204;
Rect backrect;
MenuHandle gBeast;
short menupos[256];
char gotword[40];
long compact_grow, templong;
short actiontaken_204[8];
char nummon_204;
short damage, specdamage;
char behind;
char charup, lightthresh, charnum;
char q[60];
char spellinfo[30];
char str_buf[9][256];
char enc2_group[8];
char filename[256];
Str255 tempstr;
short maxmonsters;
long fieldx, fieldy;
short field[90][90];
char pos[10][2];
char monpos[40][2];
CharRecord c[2];
MonsterRecord monster[2];
MonRec2 monster2[2];
MonRec2 monpick;
ItemRecord item;

/* Cross-segment stubs */
void in(void);
void out(void);
void pict(short id, Rect r);
void DialogStr(short item, Str255 str);
void DialogNum(short item, short val);
void warn(short id);
void ploticon3(short id, Rect r);
void sound(short id);
void getfilename(char *name);
void scratch(void);
void loaditem(short id);
void fastplot(short tile, Rect r, short a, short b);
void loadspell2(short id);
short toweap(short who);
void combatupdate2(short who);
short Rand(short max);
short savevs(short type, short who);
void showresults(short target, short type, short who);
void killbody(short who);
void drawbody(short who, short a, short b);
short randrange(short lo, short hi);
void quiet(short ch);
void scratch2(short code);
unsigned char *stub_CtoPstr(char *s);
pascal void stub_GetIndString(Str255 theString, short strListID, short index);

void in(void) {}
void out(void) {}
void pict(short id, Rect r) { (void)id; (void)r; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void warn(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void sound(short id) { (void)id; }
void getfilename(char *name) { (void)name; }
void scratch(void) {}
void loaditem(short id) { (void)id; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void loadspell2(short id) { (void)id; }
short toweap(short who) { (void)who; return 0; }
void combatupdate2(short who) { (void)who; }
short Rand(short max) { (void)max; return 1; }
short savevs(short type, short who) { (void)type; (void)who; return 0; }
void showresults(short target, short type, short who) { (void)target; (void)type; (void)who; }
void killbody(short who) { (void)who; }
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 1; }
void quiet(short ch) { (void)ch; }
void scratch2(short code) { (void)code; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index) {
	(void)theString; (void)strListID; (void)index;
}

extern short actionpicker(void);
extern short attack(short chare, short mon);
extern short attack2();
extern void beast(short who, short mode);
extern void bodyfield(short mon);
extern void bodyground();

void main(void)
{
	actionpicker();
	attack(0, 10);
	attack2(10, 0, 0);
	beast(1, 1);
	bodyfield(0);
	bodyground(0, 0);
}
