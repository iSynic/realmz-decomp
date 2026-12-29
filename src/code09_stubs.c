/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 9 (0xA0090000, 13,258 bytes).
 */

#include "realmz_globals.h"

char indung;
char charnum;
char charselectnew;
char swapchar;
char door[4000];
short field[90][90];
RandLevelRecord randlevel;
long moneypool[3];
DialogPtr gCurrent;
WindowPtr mainwin, look;
short t, tt, temp, itemType, itemHit, tempselection;
char incombat;
Handle itemHandle;
Rect itemRect, maprect, resultrect;
Str255 tempstr;
CharRecord characterl;
CharRecord c[2];
MonsterRecord monster[2];
ItemRecord item;
long fieldx, fieldy;
SpellField spellfield[20];
unsigned char f70e_a, f70f_b;
unsigned char nummon;
char charup;
RGBColor cyancolor;
RGBColor greycolor;
EventRecord gTheEvent;
char inshop, logloaded, cl, cr, flag_2240;
Handle gShopMenuBar;
WindowPtr gshop;
short font, var_20ee;
long landlevel, dunglevel, x;
short currentscenario;
float percent;
char deltax;
char tyme[18];
char note_buf[0x104];
char treasure_buf[0x76];
char enc_buf[0x6A];
char enc2_buf[0xA0];
char str_buf[9][256];
DialogPtr background;
MenuHandle gSpellMenu, gMenu2216, gGame;
char flag_3343;
short partycondition[20];
char map_e808[10], map_e812[10];
char filename[256];
char logdata[3002];
char lastspell[6][2];
long reclevel[5];
long templong, lookx, looky;
char quest[128];
short fat;
char campavail, editon, killparty, incamp, canshop;
Boolean inspell;
ControlHandle gCurCtrl;
ControlHandle ctrl_2182, ctrl_2186, ctrl_21be, ctrl_21c2, ctrl_217a, ctrl_217e;
ControlHandle ctrl_213a, ctrl_213e, ctrl_2146, ctrl_2142, ctrl_21ba, ctrl_2192, ctrl_21b6;
ControlHandle ctrl_214e, ctrl_2152, ctrl_2156, ctrl_215e, ctrl_215a;
char pos[10][2];
char monpos[40][2];
char orderlist[10];

char rec1_0b38[0x6A];
char rec2_0b38[0xA0];
unsigned char f712_a, f712_b, f714_a, f714_b, f716_a, f716_b, f718_a, f718_b, f71a_a, f71a_b;
char f721_off;
char flag_e74c, flag_e74d;
char *buf_ed1c;
Str255 versionstr;
char demodata[40];
CIconHandle iconhand;
Rect infosmall, spellrect;
char size, targettype, spelllook2, behind, poisoned, regenerate, attackloop;
short damage, specdamage;
char q[60];
char lightthresh;

pascal void stub_StringToNum(Str255 theString, long *theNum);
pascal void stub_StringToNum(Str255 theString, long *theNum) { (void)theString; (void)theNum; }
void delay(short ticks);
void updatemain(short a, short b);
void saveback(void);
void reg_helper_seg07(short mode);
short openscenario(char *name, short mode);
void centeronwho(short who);
void bodyground(short who, short mode);
void drawbody(short who, short a, short b);
void delay(short ticks) { (void)ticks; }
void updatemain(short a, short b) { (void)a; (void)b; }
void saveback(void) {}
void reg_helper_seg07(short mode) { (void)mode; }
short openscenario(char *name, short mode) { (void)name; (void)mode; return 0; }
void centeronwho(short who) { (void)who; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }

pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void scratch(void);
short check_43a(short who, short a, short b);
void string(short val);
void sound(short id);
void textmsg(short a, short b, short c, short d);
void getorder(short a, short b, short c);
void drawparty(short mode);
void updatecontrols(void);
void movecalc(short who);
void ploticon3(short id, Rect r);
void loaditem(short id);
short getitemstr(short id);
void fastplot(short tile, Rect r, short a, short b);
void stub_seg04_084(short who, short a, short b);
void stub_2b2(short who);
void pict(short id, Rect r);
void stub_222(long v);
short removeitem(short who, short slot, short a, short b);
short wear(short who, short slot, short mode);
void updatecharshort(short who, short mode);
void stub_2aa(short who);
void stub_0aa(short who);
void savelog(short mode, char *s);
short fileprep(short mode);
void centerpict(short mode);
void flashmessage(char *msg, short x, short y, short a, short b);
void setfiletype(char *name, char *type);
void loadland(long lvl, short mode);
void loadpixmap(void);
void getfilename(char *name);
void stub_seg15_048(short v);
void scratch(void) {}
short check_43a(short who, short a, short b) { (void)who; (void)a; (void)b; return 0; }
void string(short val) { (void)val; }
void sound(short id) { (void)id; }
void textmsg(short a, short b, short c, short d) { (void)a; (void)b; (void)c; (void)d; }
void getorder(short a, short b, short c) { (void)a; (void)b; (void)c; }
void drawparty(short mode) { (void)mode; }
void updatecontrols(void) {}
void movecalc(short who) { (void)who; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void loaditem(short id) { (void)id; }
short getitemstr(short id) { return id; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void stub_seg04_084(short who, short a, short b) { (void)who; (void)a; (void)b; }
void stub_2b2(short who) { (void)who; }
void pict(short id, Rect r) { (void)id; (void)r; }
void stub_222(long v) { (void)v; }
short removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; return 0; }
short wear(short who, short slot, short mode) { (void)who; (void)slot; (void)mode; return 0; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
void stub_2aa(short who) { (void)who; }
void stub_0aa(short who) { (void)who; }
void savelog(short mode, char *s) { (void)mode; (void)s; }
short fileprep(short mode) { return mode; }
void centerpict(short mode) { (void)mode; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void setfiletype(char *name, char *type) { (void)name; (void)type; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
void loadpixmap(void) {}
void getfilename(char *name) { (void)name; }
void stub_seg15_048(short v) { (void)v; }

extern void savegame(void);
extern void saveland(long num);
extern short direction();
extern void order(void);
extern void save_0b38(short id, short mode);
extern void initscenario(void);
extern void dividemoney(void);
extern short Rand(short max);
extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern short seg09_15ae(short who);
extern void scatter();
extern void showcharge();
extern void showcharge2(short ch);
extern short showpartyinfo();
extern void showmoninfo();
extern void showresult(short target, short iconid, short val);
extern void seg09_2396(short id);
extern void openshop();
extern void showspecial(void);
extern void drawspellfields(void);
extern void showtargets(void);
extern void shareware(void);
extern void showresults();

void main(void)
{
	savegame();
	saveland(0);
	direction(1.0, 1.0);
	order();
	save_0b38(0, 1);
	initscenario();
	dividemoney();
	Rand(6);
	DialogNumLong(1, 0);
	DialogNum(1, 0);
	DialogStr(1, "\p");
	seg09_15ae(0);
	scatter(0, 0, 0);
	showcharge(0);
	showcharge2(1);
	showpartyinfo(0, 0, 0);
	showmoninfo(10, 0);
	showresult(0, 162, 5);
	seg09_2396(0);
	openshop(0);
	showspecial();
	drawspellfields();
	showtargets();
	shareware();
	showresults(0, 0, 0);
}
