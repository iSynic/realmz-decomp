/*
 * Cross-segment stubs and globals for Realmz 3.3 CODE 15 Part A
 * (bodycount, monsterupdate, updatenpcmenu, buttonchoice).
 */

#include "realmz_globals.h"

/* Realmz 3.3 210-byte (0xD2) MonsterRecord */
typedef struct {
	unsigned char hd;          /* +0x00 */
	unsigned char bonus;       /* +0x01 */
	unsigned char dx;          /* +0x02 */
	unsigned char pict;        /* +0x03 */
	unsigned char movementmax; /* +0x04 */
	char ac;                   /* +0x05 */
	char magres;               /* +0x06 */
	char dist;                 /* +0x07 */
	char traiter;              /* +0x08 */
	char size;                 /* +0x09 */
	char type[8];              /* +0x0A .. +0x11 */
	char noofattacks;          /* +0x12 */
	char noofmagattacks;       /* +0x13 */
	char attacks[5][4];        /* +0x14 .. +0x27 */
	char damplus;              /* +0x28 */
	char castpercent;          /* +0x29 */
	char runpercent;           /* +0x2A */
	char surrenderpercent;     /* +0x2B */
	char misslepercent;        /* +0x2C */
	char cansum;               /* +0x2D */
	char save[6];              /* +0x2E .. +0x33 */
	char immune[6];            /* +0x34 .. +0x39 */
	short money[3];            /* +0x3A .. +0x3F */
	short spells[10];          /* +0x40 .. +0x53 */
	short items[6];            /* +0x54 .. +0x5F */
	short weapon;              /* +0x60 .. +0x61 */
	short iconid;              /* +0x62 .. +0x63 */
	short spellpoints;         /* +0x64 .. +0x65 */
	short exp;                 /* +0x66 .. +0x67 */
	short stamina;             /* +0x68 .. +0x69 */
	short staminamax;          /* +0x6A .. +0x6B */
	short underneath[2][2];    /* +0x6C .. +0x73 */
	char target;               /* +0x74 */
	char guarding;             /* +0x75 */
	char notonmenu;            /* +0x76 */
	char beenattacked;         /* +0x77 */
	char movement;             /* +0x78 */
	char magtohit;             /* +0x79 */
	char condition[40];        /* +0x7A .. +0xA1 */
	char lr;                   /* +0xA2 */
	char up;                   /* +0xA3 */
	char attacknum;            /* +0xA4 */
	char bonusattack;          /* +0xA5 */
	short todoondeath;         /* +0xA6 .. +0xA7 */
	short maxspellpoints;      /* +0xA8 .. +0xA9 */
	char monname[40];          /* +0xAA .. +0xD1 */
} MonsterRec33;

typedef struct {
	Rect randrect[20];
	short percent[20];
	short randdoor[20][3];
	short randdoorpercent[20][3];
} RandLevel33;

/* Compact core globals (stay under 32 KB A5 limit) */
char lastpix;
char charnum;
char currentlog;
char charselectnew;
char charselectold;
char incamp;
char intemple;
char inshop;
char templeavail;
char logloaded;
short fat;
short partycondition[20];
char indung;
char deltax;
char deltay;
long dunglevel;
long lookx, looky;
long landlevel;
long partyx, partyy;
long fieldx, fieldy;
Rect buttonrect;
RGBColor greycolor;
CCrsrHandle sword;
short temp, t, tt, itemType, itemHit;
Rect itemRect;
Handle itemHandle;
char powerlevel;
char scribing;
char castnum;
char spellinfo[30];
char lastdir;
Rect textrect;
CIconHandle iconhand;
DialogPtr gCurrent;
ControlHandle shopbut, overviewbut, viewspellsbut, rest;
Point point;
Rect icon;
WindowPtr mainwin;
CharRecord characterl, characterr;
CharRecord c[2];
ItemRecord item;
Str255 tempstr;
short field[90][90];

/* Realmz 3.3 CODE 15 Part A additional globals */
MonsterRec33 monster33[2];
MonsterRec33 holdover[2];
short nummon33;
short heldover;
char onlynpcs;
PixPatHandle base;
short leftshift, downshift;
long grow_g;
MenuHandle gNPC;
char indung33;
ControlHandle gCurCtrl;
ControlHandle movelook, searchbut, torchbut, barbut, showitembut, showconditionbut;
ControlHandle campbut, swapbut, charbut, orderbut, equipbut, castbut;
Rect backrect;
short key_g;
char lr_party;
char inboat;
short boatbumps;
unsigned char mapstats2[22][2];
char revertgame;
char needdungeonupdate;
char seemless;
char viewtype;
long floorx, floory;
short itemused;
short inspell33;
char cl, cr;
short numitems_g;
char track[60];
char compcast;
RandLevel33 randlevel33;

/* Stub declarations for cross-segment callees */
void upbutton(short flag) {}
void downbutton(short flag) {}
void sound(short id) {}
short Rand(short max) { return 0; }
void DialogStr(short itemno, StringPtr s) {}
void delay(short ticks) {}
void string(short val) {}
void ploticon2(short id) {}
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }

void checkmoneypool(void) {}
void warn(short id) {}
void updatecontrols(void) {}
void moveparty(short m) {}
void timeclick(short a, short b) {}
void updatearrow(short m) {}
void tickcheck(void) {}
short checkdelay(short m) {}
short twixt(short val, short lo, short hi) { return 0; }
short yesno(short id) { return 0; }
short newland(long x, long y, short a, short b, short c_arg) { return 0; }
short checkforsecret(short m) { return 0; }
void ploticon3(short id, Rect r) {}
short checkforitem(short id, short a, short b) { return 0; }
void loadspell2(short id) {}
void resolvespell(void) {}
short cancast(short who) { return 0; }
void updatecharshort(short who, short m) {}
void heal(short who, short amt, short m) {}
void showcondition(short a, short b, short c_arg) {}
void updatefat(short a, short b, short c_arg) {}
void music(short id, short flag) {}
short checkfortype(short who, short type, short m) { return 0; }
void makescroll(void) {}
void in_func(void) {}
short seeshop(short m) { return 0; }
void temple(void) {}
void saveland(long lvl) {}
void viewchar(short who, short m) {}
void UpdateWindow3D(short m) {}
void updatemain(short a, short b) {}
short do_order(void) { return 0; }
void updatewalls(long a, long b, long c_arg) {}
void swap_func(void) {}
short getscroll(void) { return 0; }
void castspell(void) {}
void prep_spell(void) {}
void textbox(short a, short b, short c_arg, short d, Rect *r) {}
short getchoice(short n, short a, short b) { return 0; }
void checkcomputer(void) {}

extern void bodycount(void);
extern short monsterupdate(short who, Rect where);
extern void updatenpcmenu(void);
extern short buttonchoice(short skipin);

int main(void)
{
	Rect r;
	bodycount();
	monsterupdate(0, r);
	updatenpcmenu();
	buttonchoice(0);
	return 0;
}
