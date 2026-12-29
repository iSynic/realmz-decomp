/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 8 (0xA0080000, 14,638 bytes).
 */

#include "realmz_globals.h"

long fieldx, fieldy;
char size;
MonsterRecord monster[2];
short field[90][90];
char filename[256];
short itemType;
CharRecord c[2];
CharRecord characterl, characterr;
long moneypool[3];
char charnum, cl, cr;
Rect icon;
CIconHandle iconhand;
ControlHandle gCurCtrl, gRightCtrl;
ItemRecord item;
char inshop;
unsigned char identified;
Str255 tempstr;
short font, itemHit;
Handle itemHandle;
Rect itemRect, buttonrect;
char gStop, incombat;
CCrsrHandle mouse, sword;
WindowPtr look;
EventRecord gTheEvent;

pascal void stub_GetIndString(Str255 s, short id, short idx);
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }

void scratch(void);
void movecalc(short who);
void sound(short id);
void loaditem(short id);
short getitemstr(short id);
void stub_15a(void);
void stub_16a(void);
void delay(short t);
void getfilename(char *name);
void downbutton(short mode);
void updatechar3(short a, short b, short c);
void scratch(void) {}
void movecalc(short who) { (void)who; }
void sound(short id) { (void)id; }
void loaditem(short id) { (void)id; }
short getitemstr(short id) { return id; }
void stub_15a(void) {}
void stub_16a(void) {}
void delay(short t) { (void)t; }
void getfilename(char *name) { (void)name; }
void downbutton(short mode) { (void)mode; }
void updatechar3(short a, short b, short c) { (void)a; (void)b; (void)c; }

extern void placemonster();
extern void addcharlist(char *name, short race);
extern void deletechar();
extern void poolmoney(void);
extern void pickportrait(void);
extern short yesno(short id);
extern short choice2(short id1, short id2);
extern void ploticon(short id);
extern void ploticon3(short id, Rect r);
extern void plotitem(short id);

void main(void)
{
	Rect r;
	placemonster(0, 0, 0);
	addcharlist("x", 1);
	deletechar("x", 0);
	poolmoney();
	pickportrait();
	yesno(1);
	choice2(1, 2);
	ploticon(1);
	ploticon3(1, r);
	plotitem(1);
}
