/*
 * Cross-segment stubs, globals, and entry point for Realmz 3.3 CODE 8 Part B
 * (number, partyloss, placemonster, ploticon, ploticon3, plotitem, plotportrait,
 *  updateport, addcharlist, deletechar, poolmoney, pickportrait, picklock,
 *  yesno, choice2).
 */

#define initems _old_initems
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define canshop _old_canshop
#define field _unused_field_decl
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#define SpellField _old_SpellField
#define spellfield _old_spellfield
#include "realmz_globals.h"
#undef initems
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef canshop
#undef field
#undef MonsterRecord
#undef monster
#undef SpellField
#undef spellfield

/* 210-byte (0xD2) monster record in Realmz 3.3 */
typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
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
	short underneath[2][2];
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[46];
} MonsterRecord;

/* 20-byte (0x14) active spell field record in Realmz 3.3 */
typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	short pad10;
	char active2;
	char pad13;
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
short itemstr_offset;
Str255 tempstr;
short font, font2, itemHit;
Handle itemHandle;
Rect itemRect, buttonrect;
short gStop, incombat, inspell, reply;
CCrsrHandle mouse, sword;
WindowPtr look, mainwin, gshop, itemswindow;
EventRecord gTheEvent;
DialogPtr background, gGeneration, gCurrent;
SpellField spellfield[60];
MenuHandle gSpellMenu, gGame, gParty, gBeast, gFile, gMapMenu;
short t, fat;
unsigned char initems;
char charselectnew, intemple, inbooty, inscroll, inswap, indung, editon, incamp;
char killparty, killmon, logloaded, campavail, extra_loss_flag;
short canshop;
short partycondition[20];
RGBColor greycolor;
PixPatHandle gBackPat, gBackPat2;
GrafPtr thePort;
short GlobalLeft, GlobalTop;
long templong;
char showcaste;
char numenemy;
char demo;
char needdungeonupdate;
short thief_tumblers;
char thief_mod[6];
char maxsnd;

pascal void stub_GetIndString(Str255 s, short id, short idx);
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }
unsigned char *stub_CtoPstr(char *s);
char *stub_PtoCstr(unsigned char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void scratch(short err);
void movecalc(short who);
void sound(short id);
void loaditem(short id);
short getitemstr(short id);
short getitemicon(short iconid, short ident);
void saveback(void);
void restoreback(void);
void stopsound(short id);
void string(short n);
void delay(short ticks);
void getfilename(char *name);
void downbutton(short mode);
void upbutton(short mode);
void updatechar3(short a, short b, short d);
void cleartarget(void);
void MainLoop(void);
void pict(short id, Rect r);
void DialogNum(short item, short num);
void DialogStr(short item, Str255 str);
short Rand(short range);

void scratch(short err) { (void)err; }
void movecalc(short who) { (void)who; }
void sound(short id) { (void)id; }
void loaditem(short id) { (void)id; }
short getitemstr(short id) { return id; }
short getitemicon(short iconid, short ident) { (void)ident; return iconid; }
void saveback(void) {}
void restoreback(void) {}
void stopsound(short id) { (void)id; }
void string(short n) { (void)n; }
void delay(short ticks) { (void)ticks; }
void getfilename(char *name) { (void)name; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void updatechar3(short a, short b, short d) { (void)a; (void)b; (void)d; }
void cleartarget(void) {}
void MainLoop(void) {}
void pict(short id, Rect r) { (void)id; (void)r; }
void DialogNum(short item, short num) { (void)item; (void)num; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
short Rand(short range) { return range; }

extern void number(void);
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

void main(void)
{
	Rect r;
	number();
	partyloss(0);
	placemonster(0, 0, 0);
	ploticon(1);
	ploticon3(1, r);
	plotitem(1, 0);
	plotportrait(1, r, 1);
	updateport();
	addcharlist("a", 1);
	deletechar("a", 1);
	poolmoney();
	pickportrait(0);
	picklock(0, 0);
	yesno(1);
	choice2(0, 0);
}
