/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 2b (0xA0023316..0xA00269BF, 4 functions).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) Realmz 2.0.4 monster record */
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
	short f62;             /* +0x62 .. +0x63 (iconid) */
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
	char monname[40];      /* +0xAA .. +0xD1 */
} MonsterRec204;

/* Compact belowA5 globals (must stay < 32 KB total in CODE 3) */
CharRecord c[2];
MonsterRec204 monster204[2];
short field[90][90];
WindowPtr bootywindow, look, mainwin, mat;
DialogPtr gCurrent;
RGBColor cyancolor, greycolor;
long moneypool[3];
Str255 tempstr;
short delayspeed, font;
long fieldx, fieldy;
unsigned char f70e_a, f70f_b;
char charselectnew;
char castlevel;
short itemType;
Handle itemHandle;
Rect buttonrect, itemRect, icon, backrect;
short incombat_204, reply_204, inspell_204;
char blankround_204, inbooty_204;
char revertgame, needdungeonupdate, seemless, viewtype, hide;
long floorx, floory, landlevel, dunglevel, templong, menuChoice;
short itemused;
typedef struct {
	Rect randrect[20];
	short percent[20];
	short randdoor[20][3];
	short randdoorpercent[20][3];
} RandLevel204;
RandLevel204 randlevel204;
char scribing;
char charnum;
unsigned char nummon;
Boolean inspell;
char spellinfo[30];
char powerlevel;
short temp;
char track[60];
char select[10];
char killparty;
CCrsrHandle sword;
char castcaste;
char castnum;
short itemHit;
char indung;
short fat;
char lastdir;
char incamp;
Point point;
short key_g;
char deltax, deltay;
long lookx, looky, partyx, partyy;
unsigned char mapstats2[22][2];
short partycondition[20];
ItemRecord item;
char currentlog, logloaded, templeavail, intemple, inshop;
CharRecord characterl, characterr;
char cl, cr;
short numitems_g;
char charselectold;
Rect textrect;
ControlHandle gCurCtrl;
ControlHandle movelook, searchbut, torchbut, barbut, showitembut, showconditionbut;
ControlHandle rest, campbut, overviewbut, shopbut, swapbut, charbut, orderbut, equipbut;
ControlHandle viewspellsbut, castbut;
typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char phase;
	char pad10;
	char pad11;
	char active;
	char pad13;
} SpellField204;
SpellField204 spellfield204[20];
SpellField spellfield[20];
MenuHandle gFile, gSpellMenu, gMenu2216;
Handle copywright;
short treasure_items[20];
short treasure_exp, treasure_gold, treasure_gems, treasure_jew;
long totalexp;
float hardpercent, percent;
char numfoes;
CIconHandle showmagic, iconhand;
short messageafter, thePart;
char forgettreasure;
PicHandle grey, marker;
BitMap **gbuff2;
char needupdate;
EventRecord gTheEvent;

/* Cross-segment function stubs */
void pict(short id, Rect r);
void ploticon3(short id, Rect r);
pascal void stub_NumToString(long theNum, Str255 theString);
unsigned char *stub_CtoPstr(char *s);
char *stub_PtoCstr(unsigned char *s);
short check_43a(short tile, short a, short b);
void upbutton(short flag);
void downbutton(short flag);
void sound(short id);
void resolvespell(void);
void in_func(void);
short cancast(short who);
void warn(short id);
void checkmoneypool(void);
void updatecontrols(void);
void moveparty(short m);
void timeclick(short a, short b);
void updatearrow(short m);
void tickcheck(void);
short checkdelay(short m);
short do_order(void);
void saveland(long lvl);
void UpdateWindow3D(short m);
short seeshop(short m);
short newland(long x, long y, short a, short b);
short checkforitem(short id, short a, short b);
void loadspell2(short id);
void delay(short ticks);
void updatecharshort(short who, short m);
short Rand(short max);
void heal(short who, short amt, short m);
void showcondition(short a, short b, short c);
void updatefat(short a, short b, short c);
short checkfortype(short who, short type, short m);
void makescroll(void);
void seeshop_unused(void);
void temple(void);
void viewchar(short who, short m);
void updatemain(short a, short b);
void do_order_unused(void);
void updatewalls(long a, long b, long c);
void do_equip(void);
short do_scroll(void);
short castspell(void);
void prep_spell(void);
void textbox(short a, short b, ...);
short gettargets(short n, short a, short b);
void loaddark(short n);
short randrange(short lo, short hi);
void loaditem(short id);
void updatechar(short who, short m);
void updatepictbox(short who, short m);
void updatebooty(short who);
void string(short val);
short question(short id);
short levelup(short who, short m);
short checkdead(void);
void killchar(short who);
void getexp(short lvl, short caste, short who);
void Spellselect(short m);
void pool(void);
void share(void);
void flashmessage(char *msg, short x, short y, short a, short b);
void movecalc(short who);
void showiteminfo(short id, short ident, short charge, short mode);

void pict(short id, Rect r) { (void)id; (void)r; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
short check_43a(short tile, short a, short b) { (void)tile; (void)a; (void)b; return 0; }
void upbutton(short flag) { (void)flag; }
void downbutton(short flag) { (void)flag; }
void sound(short id) { (void)id; }
void resolvespell(void) {}
void in_func(void) {}
short cancast(short who) { (void)who; return 0; }
void warn(short id) { (void)id; }
void checkmoneypool(void) {}
void updatecontrols(void) {}
void moveparty(short m) { (void)m; }
void timeclick(short a, short b) { (void)a; (void)b; }
void updatearrow(short m) { (void)m; }
void tickcheck(void) {}
short checkdelay(short m) { (void)m; return 0; }
short newland(long x, long y, short a, short b) { (void)x; (void)y; (void)a; (void)b; return 0; }
short checkforsecret(short m) { (void)m; return 0; }
void saveland(long lvl) { (void)lvl; }
void UpdateWindow3D(short m) { (void)m; }
short checkforitem(short id, short a, short b) { (void)id; (void)a; (void)b; return 0; }
void loadspell2(short id) { (void)id; }
void delay(short ticks) { (void)ticks; }
void updatecharshort(short who, short m) { (void)who; (void)m; }
short Rand(short max) { (void)max; return 0; }
void heal(short who, short amt, short m) { (void)who; (void)amt; (void)m; }
void showcondition(short a, short b, short c) { (void)a; (void)b; (void)c; }
void updatefat(short a, short b, short c) { (void)a; (void)b; (void)c; }
short checkfortype(short who, short type, short m) { (void)who; (void)type; (void)m; return 0; }
void makescroll(void) {}
short seeshop(short m) { (void)m; return 0; }
void temple(void) {}
void viewchar(short who, short m) { (void)who; (void)m; }
void updatemain(short a, short b) { (void)a; (void)b; }
short do_order(void) { return 0; }
void updatewalls(long a, long b, long c) { (void)a; (void)b; (void)c; }
void do_equip(void) {}
short do_scroll(void) { return 0; }
short castspell(void) { return 0; }
void prep_spell(void) {}
void textbox(short a, short b, ...) { (void)a; (void)b; }
short gettargets(short n, short a, short b) { (void)n; (void)a; (void)b; return 0; }
void loaddark(short n) { (void)n; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
void loaditem(short id) { (void)id; }
void updatechar(short who, short m) { (void)who; (void)m; }
void updatepictbox(short who, short m) { (void)who; (void)m; }
void updatebooty(short who) { (void)who; }
void string(short val) { (void)val; }
short question(short id) { (void)id; return 0; }
short levelup(short who, short m) { (void)who; (void)m; return 0; }
short checkdead(void) { return 0; }
void killchar(short who) { (void)who; }
void getexp(short lvl, short caste, short who) { (void)lvl; (void)caste; (void)who; }
void Spellselect(short m) { (void)m; }
void pool(void) {}
void share(void) {}
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void movecalc(short who) { (void)who; }
void showiteminfo(short id, short ident, short charge, short mode) { (void)id; (void)ident; (void)charge; (void)mode; }

extern void booty();
extern void updatebootymoney(Rect r1, Rect r2);
extern short buttonchoice(short skipin);
extern short cansee();

int main(void)
{
	Rect r;
	booty(0);
	updatebootymoney(r, r);
	buttonchoice(0);
	cansee(0, 0, 0, 0);
	return 0;
}
