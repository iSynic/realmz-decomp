/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 3 (0xA0030000, 13,856 bytes).
 */

#include "realmz_globals.h"

typedef struct {
	Rect bounds;
	short spellnum;
	short icon;
	char x;
	char y;
	char shape;
	char active;
	char powerlevel;
	char rotate;
} QueRecord;

short font;
char killparty, charnum, charselectnew, incamp, indung, editon;
char tarindex, flashflag, spellx, spelly, reply, incombat;
char gStop, powerlevel, spellrange, charup, lightthresh, deltax, deltay;
char inboat, cl, cr, displaytag, shop, first, skip;
char monsterup, behind, attackloop, spellinfo_queicon, rotate;
char blankround, encountflag, combatround, numenemy, suspended, monsterturn, killmon;
char monstercasting, monstercastblock, combat_flag_2242, delaywho, lastdir, targetnum;
unsigned char nummon;
Boolean inspell;
short t, temp, itemType, itemHit, ttt, key, battlenum, thePart;
short partycondition[20];
long moneypool[3];
long lookx, looky, partyx, partyy, fieldx, fieldy, templong, floorx, floory;
long landlevel, dunglevel, menuChoice;
double currange;
char q[60];
char pos[10][2];
char monpos[40][2];
char trace[3][60];
char enemy[12];
char target[40][2];
char track[60];
char range[62];
char spellinfo[30];
char filename[256];
WindowPtr mainwin, look;
DialogPtr gGeneration;
Rect errrect, lookrect, chr, icon, itemRect, buttonrect, combatbtnrect;
Point point;
Handle itemHandle;
CIconHandle iconhand;
PixMapHandle gthePixels;
BitMap **gbuff1, **gbuff2;
BitMap maskbits;
RGBColor greycolor;
PicHandle picButton, picLightGreen, picLightYellow;
CCrsrHandle sword;
MenuHandle gSpellMenu, gPartyMenu;
EventRecord gTheEvent;
ControlHandle theControl, rightarrow, leftarrow, shopitemsvert, charitemsvert;
ControlHandle rightcharacter, leftcharacter, charmainbut, movelook, castspellsbut;
MapRecord themap;
RandLevelRecord randlevel;
struct { char data[0x154]; short messagebefore; short pad156; short pad158; } battle;
CharRecord characterl, characterr;
CharRecord c[2];
MonsterRecord monster[2];
ItemRecord item;
QueRecord que[20];
Str255 tempstr;
short field[90][90];

unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
void centermap(short x, short y) { (void)x; (void)y; }
void sound(short id) { (void)id; }
void helper_2c2(short who, short a, short b) { (void)who; (void)a; (void)b; }
void helper_2aa(short who) { (void)who; }
void helper_15a(void) {}
short confirm(short id) { (void)id; return 0; }
void swapmoney(void) {}
void helper_152(long mask) { (void)mask; }
void loaditem(short id) { (void)id; }
void removeitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void pict(short id, Rect r) { (void)id; (void)r; }
void updatespell(short force) { (void)force; }
void helper_4a2(void) {}
void upbutton(void) {}
void upbutton1(short mode) { (void)mode; }
void flashmessage5(char *msg, short x, short y, short flag, short delay) { (void)msg; (void)x; (void)y; (void)flag; (void)delay; }
void updatewalls(long x, long y) { (void)x; (void)y; }
void xy(short mode) { (void)mode; }
void fastplot(short id, Rect r, short mode, short buf) { (void)id; (void)r; (void)mode; (void)buf; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void Display(void) {}
short attack(short who, short tar) { (void)who; (void)tar; return 0; }
short attack2(short who, short tar, short loop) { (void)who; (void)tar; (void)loop; return 0; }
short Rand(short max) { (void)max; return 1; }
void timeclick(short ticks, short flag) { (void)ticks; (void)flag; }
void flashmessage(Str255 msg, short x, short y, short delay) { (void)msg; (void)x; (void)y; (void)delay; }
void helper_672(short mode) { (void)mode; }
void helper_66a(short mode) { (void)mode; }
void loadspell2(short id) { (void)id; }
void cleartarget(void) {}
void spelltargets(short mode, short who) { (void)mode; (void)who; }
void updatecontrols(void) {}
void getfilename(char *name) { (void)name; }
void scratch(void) {}
void textbox(short a, short b, short c, short d, short e) { (void)a; (void)b; (void)c; (void)d; (void)e; }
void updatepictbox(short who, short flag) { (void)who; (void)flag; }
void saveland(long level) { (void)level; }
void loadpixmap(short id) { (void)id; }
void updatefat(short a, short b, short c) { (void)a; (void)b; (void)c; }
void combatmap(void) {}
void combatsetup(short a, short suprise, short mode) { (void)a; (void)suprise; (void)mode; }
void loadland(long level, short mode) { (void)level; (void)mode; }
void updatearrow(short mode) { (void)mode; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
void showspellinfo(void) {}
void resolvespell(void) {}
short getrange(short who, short traiter, short cannot) { (void)who; (void)traiter; (void)cannot; return 0; }
void tomissle(short who, short tar) { (void)who; (void)tar; }
void showtargets(short mode) { (void)mode; }
void castspell(short num, short who) { (void)num; (void)who; }
short movemonster(void) { return 0; }
void combatinfo(short who) { (void)who; }
void getup(short flag) { (void)flag; }
void warn(short id) { (void)id; }
void updatemain(short a, short b) { (void)a; (void)b; }
void downbutton(short mode) { (void)mode; }
void viewcharacter(short who) { (void)who; }
void HandleMenuChoice(short mode) { (void)mode; }
void combataction(void) {}
short checkcombatend(short who) { (void)who; return 0; }
void getchoice(short a, short b, short c) { (void)a; (void)b; (void)c; }
void showrange(void) {}

extern void centerpict(void);
extern void nexttarget();
extern void change(short play, short mode);
extern short checkforenemy();
extern short checkforsecret();
extern Boolean checkfortype();
extern void checkkeypad(void);
extern void checkmoney(void);
extern Boolean checkrange();
extern Boolean checkforitem();
extern void chooseclass(void);
extern void collide();
extern void combaterror();
extern void combat(short suprise, short mode);

void main(void)
{
	centerpict();
	nexttarget(1);
	change(0, 0);
	checkforenemy(0);
	checkforsecret(0);
	checkfortype(0, 1, 1);
	checkkeypad();
	checkmoney();
	checkrange(0, 1, 1);
	checkforitem(1, 1, 0);
	chooseclass();
	collide(0, 0);
	combaterror(1);
	combat(0, 0);
}
