/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 2b (0xA002304C..0xA0027DE3, 8 functions).
 */

#include "realmz_globals.h"

/* Compact belowA5 globals (must stay < 32 KB total in CODE 3) */
CharRecord c[2];
MonsterRecord monster[2];
short field[90][90];
WindowPtr bootywindow, look, mainwin;
GrafPtr thePort;
DialogPtr gCurrent, spellwindow;
RGBColor cyancolor, greycolor;
long moneypool[3];
Str255 tempstr;
short delayspeed;
long fieldx, fieldy;
unsigned char f70e_a, f70f_b;
char charselectnew;
char castlevel;
short itemType;
Handle itemHandle;
Rect buttonrect, itemRect, icon, backrect;
char incombat;
char scribing;
char encountflag;
char charnum;
unsigned char nummon;
char pos[10][2];
char monpos[40][2];
PixMapHandle gthePixels;
BitMap **gbuff1;
Boolean inspell;
char spellinfo[30];
char blankround;
char showcast;
short curControlValue;
char powerlevel;
short loop_g;
char charup;
char monsterup;
short temp;
Rect spellrect;
char target_g[20][2];
char track[60];
char q[60];
char lightthresh;
char defaultspell;
char lastcaste;
char lastspell[6][2];
char select[10];
char killparty;
PicHandle picLightGreen, picLightYellow, picLightRed;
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
char needupdate, inbooty, reply;
EventRecord gTheEvent;

/* Cross-segment function stubs */
void pict(short id, Rect r);
void ploticon3(short id, Rect r);
pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
unsigned char *stub_CtoPstr(char *s);
char *stub_PtoCstr(unsigned char *s);
short check_43a(short tile, short a, short b);
void loadspell(short caste, short lvl, short num);
void upbutton(short flag);
void downbutton(short flag);
void DialogStr(short item, Str255 str);
void DialogNum(short item, short val);
void bodyground(short who, short mode);
void showque(void);
void drawbody(short who, short a, short b);
void showtargets(short mode);
void center_who(short who);
void sound(short id);
void fastplot(short tile, Rect r, short a, short b);
void resolvespell(void);
void spelltargets(short lp, short m);
void in_func(void);
void out_func(void);
short cancast(short who);
void warn(short id);
void spellinfoupdate(void);
void checkmoneypool(void);
void updatecontrols(void);
void moveparty(short m);
void timeclick(short a, short b);
void updatearrow(short m);
void tickcheck(void);
short checkdelay(short m);
void newland(long x, long y, short a, short b);
short checkforsecret(short m);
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
void seeshop(short m);
void temple(void);
void viewchar(short who, short m);
void updatemain(short a, short b);
void do_order(void);
void updatewalls(long a, long b, long c);
void do_equip(void);
short do_scroll(void);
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
void showiteminfo(short id, short ident, short charge);

void pict(short id, Rect r) { (void)id; (void)r; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
short check_43a(short tile, short a, short b) { (void)tile; (void)a; (void)b; return 0; }
void loadspell(short caste, short lvl, short num) { (void)caste; (void)lvl; (void)num; }
void upbutton(short flag) { (void)flag; }
void downbutton(short flag) { (void)flag; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void showque(void) {}
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }
void showtargets(short mode) { (void)mode; }
void center_who(short who) { (void)who; }
void sound(short id) { (void)id; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void resolvespell(void) {}
void spelltargets(short lp, short m) { (void)lp; (void)m; }
void in_func(void) {}
void out_func(void) {}
short cancast(short who) { (void)who; return 0; }
void warn(short id) { (void)id; }
void spellinfoupdate(void) {}
void checkmoneypool(void) {}
void updatecontrols(void) {}
void moveparty(short m) { (void)m; }
void timeclick(short a, short b) { (void)a; (void)b; }
void updatearrow(short m) { (void)m; }
void tickcheck(void) {}
short checkdelay(short m) { (void)m; return 0; }
void newland(long x, long y, short a, short b) { (void)x; (void)y; (void)a; (void)b; }
short checkforsecret(short m) { (void)m; return 0; }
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
void seeshop(short m) { (void)m; }
void temple(void) {}
void viewchar(short who, short m) { (void)who; (void)m; }
void updatemain(short a, short b) { (void)a; (void)b; }
void do_order(void) {}
void updatewalls(long a, long b, long c) { (void)a; (void)b; (void)c; }
void do_equip(void) {}
short do_scroll(void) { return 0; }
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
void showiteminfo(short id, short ident, short charge) { (void)id; (void)ident; (void)charge; }

/* Forward declarations of CODE 2b functions so linker retains them */
void booty(char mode);
void updatebootymoney(Rect r1, Rect r2);
void buttonchoice(void);
short cansee(char fromx, char fromy, char tox, char toy);
short castspell(void);
void showspelllist(void);
void centerfield(char x, char y);
void animatespell(short a, short b);

int main(void)
{
	Rect r;
	booty(0);
	updatebootymoney(r, r);
	buttonchoice();
	cansee(0, 0, 0, 0);
	castspell();
	showspelllist();
	centerfield(0, 0);
	animatespell(0, 0);
	return 0;
}
