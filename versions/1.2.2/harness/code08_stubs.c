/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 8 (0xA0080000, 14,638 bytes).
 */

#define field _unused_field_decl
#include "realmz_globals.h"
#undef field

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
unsigned char identified;
Str255 tempstr;
short font, itemHit;
Handle itemHandle;
Rect itemRect, buttonrect;
char gStop, incombat;
CCrsrHandle mouse, sword;
WindowPtr look, mainwin;
EventRecord gTheEvent;

/* Additional globals for CODE 8 part 1 & part 2 */
DialogPtr background, gGeneration;
SpellField spellfield[20];
MenuHandle gSpellMenu, gGame, gParty, gBeast, gFile;
short t, fat;
char charselectnew, initems, intemple, inbooty, inscroll, inswap, indung, editon, incamp;
Boolean inspell;
char killparty, killmon, logloaded, campavail, canshop;
PicHandle picButton, picLightRed, picLightYellow, picLightGreen;
short partycondition[20];
short damage;
char regenerate, poisoned;
char spellinfo[30];
char q[60];
char lightthresh;
char select[10];
char reply;
char charup, monsterup, powerlevel, castlevel;
short ttt;
short duration;
ControlHandle torch;
RGBColor greycolor;
char track[60];
char target[20][2];
char pos[10][2];
unsigned char nummon;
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

pascal void stub_GetIndString(Str255 s, short id, short idx);
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }
unsigned char *stub_CtoPstr(char *s);
char *stub_PtoCstr(unsigned char *s);
char *stub_strncat(char *d, char *s, short n);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
char *stub_strncat(char *d, char *s, short n) { (void)s; (void)n; return d; }

void scratch(void);
void movecalc(short who);
void sound(short id);
void loaditem(short id);
short getitemstr(short id);
void saveback(void);
void restoreback(void);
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
void savecharacter(short who);
short GetDialogNum(short item);
void updatechar(short who, short mode);

void scratch(void) {}
void movecalc(short who) { (void)who; }
void sound(short id) { (void)id; }
void loaditem(short id) { (void)id; }
short getitemstr(short id) { return id; }
void saveback(void) {}
void restoreback(void) {}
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
void savecharacter(short who) { (void)who; }
short GetDialogNum(short item) { return item; }
void updatechar(short who, short mode) { (void)who; (void)mode; }

extern void partyselect(short mode);
extern void partyloss(void);
extern void placemonster();
extern void addcharlist(char *name, short race);
extern void deletechar();
extern void poolmoney(void);
extern void pickportrait(void);
extern short yesno(short id);
extern short choice2(short id1, short id2);
extern void pickrace(void);
extern void reduce(void);
extern void pickclass(void);
extern short removeitem();
extern short resist();
extern void resolvespell(void);
extern void ploticon(short id);
extern void ploticon3(short id, Rect r);
extern void plotitem(short id);

void main(void)
{
	Rect r;
	partyselect(0);
	partyloss();
	placemonster(0, 0, 0);
	addcharlist("x", 1);
	deletechar("x", 0);
	poolmoney();
	pickportrait();
	yesno(1);
	choice2(1, 2);
	pickrace();
	reduce();
	pickclass();
	removeitem(0, 0, 0, 0);
	resist(0);
	resolvespell();
	ploticon(1);
	ploticon3(1, r);
	plotitem(1);
}
