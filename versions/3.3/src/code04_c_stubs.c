/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3
 * for Realmz 3.3 CODE 4 Unit C (7 functions).
 */

#include "realmz_globals.h"

/* 3.3 210-byte MonsterRecord */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[6];
	char monname[40];
} MonsterRecord33;

/* Compact global definitions (under THINK C 5.0.1 32 KB data limit) */
char shopequip;
short tempid;
short temp;
short t;
short tt;
Rect itemRect;
char charup;
Boolean inspell;
short inspell33;
char lg;
short lg33;
char incombat;
short incombat33;
Point point;
short delayspeed;
char q[60];
char lightthresh;
char monpos[40][2];
char pos[10][2];
CIconHandle iconhand;
CCrsrHandle sword;
WindowPtr mainwin;
WindowPtr look;
WindowPtr gshop;
CharRecord characterl;
CharRecord characterr;
CharRecord c[2];
MonsterRecord33 monster33[2];
ItemRecord item;
long fieldx, fieldy;
short field[90][90];
short shopitems[10];
Rect icon;

/* CODE 4 Unit C specific globals */
short infocombat;
long oldtime;
short oldspeed;
ControlHandle gCurCtrl;
ControlHandle charitemsvert;
ControlHandle shopitemsvert;
short curControlValue;
char displaytag;
short gshopitem;
char cr;
short shop;
short shopselection;
short skiptest, skip;
Rect bodyrect;
BitMap **gthePixels_bm;
BitMap **gbuff1;
long freemem;

/* Cross-segment stubs */
void bodyground(short who, short mode) { (void)who; (void)mode; }
void combatupdate2(short body) { (void)body; }
void loaditem(short id) { (void)id; }
void movecalc(short who) { (void)who; }
void sound(short id) { (void)id; }
void playmusic(short mode, short track) { (void)mode; (void)track; }
short removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; return 1; }
void updateshop(void) {}
void ploticon(short id, short mode) { (void)id; (void)mode; }
void showcharge2(short ch, short id) { (void)ch; (void)id; }

/* Unit C functions in CODE 2 */
extern void combatinfo(short tempold);
extern short checkdelay();
extern void compactitems();
extern void delay(short timedelay);
extern void Display(short mode);
extern void drawbody();
extern void dropitem();

void main(void)
{
	combatinfo(0);
	checkdelay(1);
	compactitems(0);
	delay(1);
	Display(0);
	drawbody(0, 0, 0);
	dropitem(0, 1, 0, 0);
}
