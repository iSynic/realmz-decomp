/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 15 (0xA00F0000, 14,366 bytes).
 */

#include <Sound.h>
#include "realmz_globals.h"

WindowPtr gshop, mainwin, look;
RGBColor greycolor, shopcolor;
CharRecord characterl;
long moneypool[3];
Str255 tempstr;
Rect backrect;
BitMap **gbuff1;
char partyflag, charnum, charup;
short t, temp;
char select[10];
FInfo gFInfo;
char monpos_flag, linex, liney;
char pos[10][2];
char monpos[40][2];
CharRecord c[2];
MonsterRecord monster[2];
char spell_e18, spell_e1b, spell_e1c, caster_d58;
short moncount, lastmonmenu, origvol;
MenuHandle gMonMenu;
unsigned char monrec[0xAA];
char quitbuf[16];
BitMap linebm;
Rect liner1, liner2;
char filename[256];
char basepath[64];
short soundvol;
char curchan, maxchan;
SndChannelPtr sndchan[8];
Handle gMenuBar;
MenuHandle gMenu1, gMenu2;
EventRecord gTheEvent;
short thePart, font;
long menuChoice;
char commandkey, suspended, needupdate, incombat, charselectnew;
DialogPtr background;
PicHandle gMainPic;
PixMapHandle gthePixels, gbuff2pm, gbuff3pm;
DialogPtr gGeneration, gCurrent;
char gStop, flag_2239, flag_e700;
short itemType, itemHit, tt, gScenRes;
Handle itemHandle;
Rect buttonrect;
ItemRecord item;
long templong;
char scenarioname[50];
char showreg;
MenuHandle gBeast;
PicHandle gMainPic1, gMainPic2;
ControlHandle rest, search, movelook, swapbut, campbut;
ControlHandle itemsbut, tradebut, barbut, shopbut;
ControlHandle viewspellsbut, castspellsbut, overviewbut, charmainbut;
ControlHandle attacks, monsterbut, combatitem, showitems;
ControlHandle condition, showitembut, torch, turn;
ControlHandle showconditionbut, melee;
char indung, lastdir;
Point point;
CCrsrHandle sword;
ControlHandle gCurCtrl;
short lastkey;
GDHandle gMainDevice;
CTabHandle gColorTable;
short curControlValue, maxControlValue, minControlValue;
ControlHandle charitemsvert, shopitemsvert;
Rect icon;
char shop, identified, shopequip, cr, skip;
unsigned char middle;
short tempid, shopselection;
short theshop_id[2];
CharRecord characterr;
FILE *fp;
short delayspeed;
char numchannel;
Str255 regname;
CCrsrHandle ask, mouse, stop;
PicHandle grey, marker, picLightGreen, picLightRed, picLightYellow, picGen;
BitMap bm288;
CIconHandle showmagic;
Ptr oldCopyBits;
Rect tiny[24];
RGBColor greencolor, darkgrey, lightgrey, goldcolor, cyancolor;
Rect greybox, bigspellrect, buttons, info, sizestore;
Rect spellrect, infosmall, textrect, spell;
char currentlog, campavail, canshop, up, blank;
GrafPtr thePort;
long randSeed;
char didattack, cl, inshop;
ControlHandle goitems, moneybut, weapons, helms, armor, magic, supplies;
ControlHandle poolshop, shareshop, rightarrow, leftarrow, rightarrowr, leftarrowr;
ControlHandle leftcharacter, rightcharacter, departshop;
short gshopitem, itemidx;
char ischar;
char theshop_num[2];

pascal void stub_PtoCstr(unsigned char *s);
pascal void stub_PtoCstr(unsigned char *s) { (void)s; }

pascal OSErr stub_HandToHand(Handle *theHndl);
pascal OSErr stub_HandToHand(Handle *theHndl) { (void)theHndl; return 0; }

pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo) { (void)fileName; (void)vRefNum; (void)fndrInfo; return 0; }
pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo) { (void)fileName; (void)vRefNum; (void)fndrInfo; return 0; }
pascal void stub_GetIndString(Str255 s, short id, short idx);
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }
pascal void stub_SetSoundVol(short level);
pascal void stub_SetSoundVol(short level) { (void)level; }

void string(short val);
void updateprep(void);
void updatechar(short who, short mode);
void updatecharshort(short who, short mode);
void warn(short id);
short inview(short coord, short a, short b);
void centermap(short x, short y);
short Rand(short max);
void drawtext(char *s, short a, short b, char *buf);
void delay(short ticks);
short checkdemo(void);
void savechar(short who);
void tickcheck(void);
void DoMenu(short mode);
void centerpict(short mode);
void updatechar3(short a, short b, short c);
void updatetorch(void);
void updatecontrols(short who);
void timeclick(long v);
void downbutton(short mode);
void upbutton(short mode);
void ploticon3(short id, Rect r);
void deletechar(char *name, short mode);
void addcharlist(char *name, short race);
short Name(short mode);
void Gender(void);
void chooseclass(void);
void pickrace(void);
void pickclass(void);
void pickportrait(void);
void iconselect(void);
void rollstats(short v);
void spelllist(short v);
void ShowStats(void);
short yesno(short v);
void loaditem(short id);
void dropitem(short who, short id, short slot, short mode);
void DialogStr(short item, char *s);
void shareware(void);
void string(short val) { (void)val; }
void updateprep(void) {}
void updatechar(short who, short mode) { (void)who; (void)mode; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
void warn(short id) { (void)id; }
short inview(short coord, short a, short b) { (void)coord; (void)a; (void)b; return 0; }
void centermap(short x, short y) { (void)x; (void)y; }
short Rand(short max) { (void)max; return 1; }
void drawtext(char *s, short a, short b, char *buf) { (void)s; (void)a; (void)b; (void)buf; }
void delay(short ticks) { (void)ticks; }
short checkdemo(void) { return 0; }
void savechar(short who) { (void)who; }
void tickcheck(void) {}
void DoMenu(short mode) { (void)mode; }
void centerpict(short mode) { (void)mode; }
void updatechar3(short a, short b, short c) { (void)a; (void)b; (void)c; }
void updatetorch(void) {}
void updatecontrols(short who) { (void)who; }
void timeclick(long v) { (void)v; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void deletechar(char *name, short mode) { (void)name; (void)mode; }
void addcharlist(char *name, short race) { (void)name; (void)race; }
short Name(short mode) { return mode; }
void Gender(void) {}
void chooseclass(void) {}
void pickrace(void) {}
void pickclass(void) {}
void pickportrait(void) {}
void iconselect(void) {}
void rollstats(short v) { (void)v; }
void spelllist(short v) { (void)v; }
void ShowStats(void) {}
short yesno(short v) { return v; }
void loaditem(short id) { (void)id; }
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void DialogStr(short item, char *s) { (void)item; (void)s; }
void shareware(void) {}
void fadeinout(short a, short b) { (void)a; (void)b; }
void GetVersStr(char *s) { (void)s; }
short doreg(void) { return 0; }
void MenuInit(void) {}
void saveshop(short mode, char *s) { (void)mode; (void)s; }
short question(short id) { return id; }
void swap_money(void) {}
void items_entry(void) {}
void Showitems(short mode) { (void)mode; }
void pool(void) {}
void share(void) {}
void movecalc(short who) { (void)who; }
void compactitems(short who) { (void)who; }
void change(short a, short b) { (void)a; (void)b; }
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void Display(void) {}
void moveicon(void) {}
void wear(short who, short slot, short mode, short mode2) { (void)who; (void)slot; (void)mode; (void)mode2; }
void removeitem(short who, short slot, short mode, short mode2) { (void)who; (void)slot; (void)mode; (void)mode2; }
void flashmessage(char *s, short x, short y, short a, short b) { (void)s; (void)x; (void)y; (void)a; (void)b; }
void threed(long a, long b, long c) { (void)a; (void)b; (void)c; }
void checkcursor(short mode) { (void)mode; }
void checkcaps(short v) { (void)v; }
void buttonchoice(void) {}
void checkkeypad(void) {}
void ploticon(short id) { (void)id; }
void showcharge2(short chg) { (void)chg; }

extern void realmz_main(void);
extern void openmain(void);
extern void mainloop2();
extern void initbuffers(void);
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode);
extern void ToolBoxInit(void);
extern void shopchoice(short key);

extern void MainLoop(void);
extern void HandleEvent(void);
extern void showgold(void);
extern short selectportrait(void);
extern void newcharacter(void);
extern void updatemain();
extern short allocbuffers(void);
extern void saveback(void);
extern void restoreback(void);
extern void drawparty();
extern void updatepartyselect(void);
extern void centeronwho();
extern void err_2e(void);
extern void err_38(void);
extern short checksave(short kind, short who);
extern void savechar_1a44();
extern void setfiletype(char *name, char *type);
extern void setfilekind();
extern void drawline(void);
extern void loadmonstermenu(short id);
extern void quitgame(void);
extern void makepath(char *sub);
extern short openscenario();
extern void sound(short id);

void main(void)
{
	char buf[32];
	MainLoop();
	HandleEvent();
	showgold();
	selectportrait();
	newcharacter();
	updatemain(0, 0);
	allocbuffers();
	saveback();
	restoreback();
	drawparty(0);
	updatepartyselect();
	centeronwho(0);
	err_2e();
	err_38();
	checksave(0, 0);
	savechar_1a44(0);
	setfiletype(buf, "DATA");
	setfilekind(buf, 0);
	drawline();
	loadmonstermenu(1);
	quitgame();
	makepath("x");
	openscenario("x", 0);
	sound(1);
	realmz_main();
	openmain();
	mainloop2(0);
	initbuffers();
	scrollitems(0L, 0);
	ToolBoxInit();
	shopchoice(0);
}
