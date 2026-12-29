/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 2.0.4 CODE 8 (0xA0080000, 19,158 bytes).
 */

#define nummon _old_nummon
#define initems _old_initems
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define field _unused_field_decl
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#define SpellField _old_SpellField
#define spellfield _old_spellfield
#include "realmz_globals.h"
#undef nummon
#undef initems
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef field
#undef MonsterRecord
#undef monster
#undef SpellField
#undef spellfield

/* 210-byte (0xD2) monster record in Realmz 2.0.4 */
typedef struct {
	unsigned char pad0_0;  /* +0x00 (level) */
	char pad0_1;           /* +0x01 */
	unsigned char pad0_2;  /* +0x02 (dodge) */
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 (pad0_4[2] = +0x06 magres) */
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
	short underneath[2][2];/* +0x6C .. +0x73 */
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
} MonsterRecord;

/* 20-byte (0x14) active spell field record in Realmz 2.0.4 */
typedef struct {
	char pad[10];          /* +0x00 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	short pad10;           /* +0x10 .. +0x11 */
	char active2;          /* +0x12 */
	char pad13;            /* +0x13 */
} SpellField;

long fieldx, fieldy;
char size;
MonsterRecord monster[2];
short field[2][90];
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
short identified;
Str255 tempstr;
short font, font2, itemHit;
Handle itemHandle;
Rect itemRect, buttonrect;
short gStop, incombat;
CCrsrHandle mouse, sword;
WindowPtr look, mainwin, gshop, itemswindow;
EventRecord gTheEvent;

/* Additional globals for CODE 8 part 1 & part 2 */
DialogPtr background, gGeneration;
SpellField spellfield[20];
MenuHandle gSpellMenu, gGame, gParty, gBeast, gFile;
short t, fat;
unsigned char initems;
char charselectnew, intemple, inbooty, inscroll, inswap, indung, editon, incamp;
short inspell;
char killparty, killmon, logloaded, campavail, canshop;
PicHandle picButton, picLightRed, picLightYellow, picLightGreen;
short partycondition[20];
short damage;
short regenerate, poisoned;
char spellinfo[30];
char q[60];
char lightthresh;
char select[10];
short reply;
char charup, monsterup, powerlevel, castlevel;
short ttt;
short duration;
ControlHandle torch;
RGBColor greycolor;
char track[60];
char target[20][2];
char pos[10][2];
short nummon;
short loop;
short curControlValue;
Rect textrect;
char targetnum;
GrafPtr thePort;
DialogPtr party, gCurrent;
short currentscenario, temp, howhard;
long reclevel, maxlevel;
float hardpercent, percent;
PicHandle marker, grey;
char demodata[40];

/* Realmz 2.0.4 newly referenced globals */
short GlobalLeft, GlobalTop;
long templong;
char showcaste;
char numenemy;
char demo;
char needdungeonupdate;
short thief_tumblers;
char thief_mod[6];
char maxsnd;
char levitate_flag;
char levitate_redraw;
char traitorcount;
short adjdam;
short canundo;
FInfo fileinfo;

pascal OSErr stub_GetFInfo(Str255 name, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_GetFInfo(Str255 name, short vRefNum, FInfo *fndrInfo) { (void)name; (void)vRefNum; (void)fndrInfo; return 0; }
pascal void stub_GetIndString(Str255 s, short id, short idx);
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }
unsigned char *stub_CtoPstr(char *s);
char *stub_PtoCstr(unsigned char *s);
char *stub_strncat(char *d, char *s, short n);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
char *stub_strncat(char *d, char *s, short n) { (void)s; (void)n; return d; }

void scratch(short err);
void movecalc(short who);
void sound(short id);
void loaditem(short id);
short getitemstr(short id);
void saveback(void);
void restoreback(void);
void stopsound(short id);
void drawmap(short mode);
void string(short n);
void delay(short t);
void getfilename(char *name);
void downbutton(short mode);
void upbutton(short mode);
void updatechar3(short a, short b, short c);
void cleartarget(void);
void MainLoop(void);
void loaddark(short level);
void centerpict(short mode);
void updatetorch(void);
void heal(short who, short howmuch, short show);
void showresults(short tar, short special, short from);
void showresults2(short tar, short special);
void updatecharshort(short who, short forcebox);
void killbody(short who);
void flashmessage(Str255 msg, short x, short y, short dur, short snd);
void warn(short id);
short Rand(short range);
short randrange(short low, short high);
short checkforitem(short id, short usecharge, short who);
void spelleffect(short who);
void bodyground(short body, short where);
void bodyfield(short body);
void centerfield(short x, short y);
void combatupdate2(short body);
short savevs(short which, short who);
short spelllist(short who, short special);
short doreg(void);
void pict(short id, Rect r);
void shortupdate(short mode);
void DialogNum(short item, short num);
void DialogNumLong(short item, long num);
void DialogStr(short item, Str255 str);
void getword(void);
void viewcharacter(short who, short mode);
void savecharacter(short who, short mode);
short GetDialogNum(short item);
void updatechar(short who, short mode);

void scratch(short err) { (void)err; }
void movecalc(short who) { (void)who; }
void sound(short id) { (void)id; }
void loaditem(short id) { (void)id; }
short getitemstr(short id) { return id; }
void saveback(void) {}
void restoreback(void) {}
void stopsound(short id) { (void)id; }
void drawmap(short mode) { (void)mode; }
void string(short n) { (void)n; }
void delay(short t) { (void)t; }
void getfilename(char *name) { (void)name; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void updatechar3(short a, short b, short c) { (void)a; (void)b; (void)c; }
void cleartarget(void) {}
void MainLoop(void) {}
void loaddark(short level) { (void)level; }
void centerpict(short mode) { (void)mode; }
void updatetorch(void) {}
void heal(short who, short howmuch, short show) { (void)who; (void)howmuch; (void)show; }
void showresults(short tar, short special, short from) { (void)tar; (void)special; (void)from; }
void showresults2(short tar, short special) { (void)tar; (void)special; }
void updatecharshort(short who, short forcebox) { (void)who; (void)forcebox; }
void killbody(short who) { (void)who; }
void flashmessage(Str255 msg, short x, short y, short dur, short snd) { (void)msg; (void)x; (void)y; (void)dur; (void)snd; }
void warn(short id) { (void)id; }
short Rand(short range) { return range; }
short randrange(short low, short high) { (void)high; return low; }
short checkforitem(short id, short usecharge, short who) { (void)usecharge; (void)who; return id; }
void spelleffect(short who) { (void)who; }
void bodyground(short body, short where) { (void)body; (void)where; }
void bodyfield(short body) { (void)body; }
void centerfield(short x, short y) { (void)x; (void)y; }
void combatupdate2(short body) { (void)body; }
short savevs(short which, short who) { (void)which; return who; }
short spelllist(short who, short special) { (void)special; return who; }
short doreg(void) { return 0; }
void pict(short id, Rect r) { (void)id; (void)r; }
void shortupdate(short mode) { (void)mode; }
void DialogNum(short item, short num) { (void)item; (void)num; }
void DialogNumLong(short item, long num) { (void)item; (void)num; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void getword(void) {}
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void savecharacter(short who, short mode) { (void)who; (void)mode; }
short GetDialogNum(short item) { return item; }
void updatechar(short who, short mode) { (void)who; (void)mode; }

extern void number(void);
extern void partyselect(short mode);
extern void partyloss(short mode);
extern void placemonster();
extern void ploticon(short id);
extern void ploticon3(short id, Rect r);
extern void plotitem(short id, short showcurse);
extern void plotportrait();
extern void updateport(void);
extern void addcharlist(char *name, short race);
extern void deletechar();
extern void poolmoney(void);
extern void pickportrait(short mode);
extern short picklock(short who, short type);
extern short yesno(short id);
extern short choice2(short id1, short id2);
extern void pickrace(void);
extern void reduce(void);
extern void pickclass(void);
extern short removeitem();
extern short resist();
extern short resolvespell(void);

void main(void)
{
	Rect r;
	number();
	partyselect(0);
	partyloss(0);
	placemonster(0, 0, 0);
	ploticon(1);
	ploticon3(1, r);
	plotitem(1, 0);
	plotportrait(1, r, 1);
	updateport();
	addcharlist("x", 1);
	deletechar("x", 0);
	poolmoney();
	pickportrait(0);
	picklock(0, 0);
	yesno(1);
	choice2(1, 2);
	pickrace();
	reduce();
	pickclass();
	removeitem(0, 0, 0, 0);
	resist(0);
	resolvespell();
}
