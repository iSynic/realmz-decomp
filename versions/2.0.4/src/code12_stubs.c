/*
 * Cross-segment stubs, globals, and entry point for Realmz 2.0.4 CODE 12 (10,194 bytes).
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

/* 2.0.4 MonsterRecord (210B = 0xD2) */
typedef struct {
	char pad0[0x15];
	char undead_flag;       /* +0x15 */
	char attacks[6][4];     /* +0x16 .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad2[0xD2 - 0x3A]; /* total 0xD2 = 210 */
} Monster204;

/* ---- Core globals (compact arrays to stay well under 32 KB data limit) ---- */
short font;
short defaultfont;
char charnum;
char currentlog;
char charselectnew;
char shopavail;
char campavail;
char canshop;
char indung;
short currentscenario;
char scenarioname[50];
long moneypool[3];
char select[10];
char filename[256];
long templong;
char needupdate;
short temp, t, tt;
short itemType, itemHit;
Rect itemRect;
Handle itemHandle;
short gStop204;
char gStop;
char charup;
char pos[10][2];
char monpos[40][2];
Point point;
Rect buttonrect, selectrect, textrect;
RGBColor greycolor, cyancolor;
BitMap **gbuff2;
PicHandle grey, marker, picLightGreen, picLightYellow, picLightRed;
CCrsrHandle sword, mouse;
PixMapHandle gthePixels;
WindowPtr mainwin, look, gshop;
DialogPtr gCurrent, gGeneration, background;
ControlHandle shopbut, overviewbut, viewspellsbut, rest;
EventRecord gTheEvent;
Str255 tempstr;
CharRecord characterl;
CharRecord c[2];
MonsterRecord monster[2];
Monster204 mon204[2];

/* ---- CODE 12 specific & 2.0.4 globals ---- */
short incombat204;
char revertgame;
char gHasWaitNextEvent;
char colormenus;
char auto256;
char hidedesktop;
char reducesound;
char currentDepth;
char showreg;
char flag_2239;
char flag_e700;
char partyflag;
char monpos_flag;
char linex, liney;
char curchan, maxchan;
char numchannel;
char soundchan_cur;
char spell_e18, spell_e1b, spell_e1c, caster_d58;
char commandkey, suspended;
char lastdir, up, blank;
char pref_buf[40];
short delayspeed;
short soundvol;
short origvol;
short gScenRes;
short thePart;
short lastkey;
short width, depth, GlobalTop, GlobalLeft;
long menuChoice;
Handle gMenuBar;
MenuHandle gMenu1, gMenu2, gBeast;
MCEntryPtr oldmcinfo, newmcinfo;
WindowPtr mat, gWindow;
PicHandle gMainPic, gMainPic1, gMainPic2, picGen;
PixMapHandle gbuff2pm, gbuff3pm;
BitMap **gbuff1;
BitMap linebm, bm288;
Rect backrect, liner1, liner2, greybox, bigspellrect, buttons, info, sizestore;
Rect spellrect, infosmall, spell, tiny[24];
RGBColor shopcolor, greencolor, darkgrey, lightgrey, goldcolor;
CCrsrHandle ask, stop, notecursor;
CIconHandle showmagic;
Ptr oldCopyBits;
FInfo gFInfo;
GDHandle gMainDevice;
CTabHandle gColorTable;
SndChannelPtr sndchan[8];
Handle sndhandle;
Str255 regname;
char basepath[64];
char quitbuf[16];
FILE *fp;
ControlHandle search, movelook, swapbut, campbut;
ControlHandle itemsbut, tradebut, barbut;
ControlHandle castspellsbut, charmainbut;
ControlHandle attacks, monsterbut, combatitem, showitems;
ControlHandle condition, showitembut, torch, turn;
ControlHandle showconditionbut, melee, gCurCtrl;
DialogPtr dummyDialog;
GrafPtr thePort;
long randSeed;

/* ---- Toolbox / Stdlib stubs ---- */
pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
pascal void stub_GetIndString(Str255 s, short id, short idx);
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }
pascal void stub_SetSoundVol(short level);
pascal void stub_SetSoundVol(short level) { (void)level; }
pascal OSErr stub_HandToHand(Handle *theHndl);
pascal OSErr stub_HandToHand(Handle *theHndl) { (void)theHndl; return 0; }
pascal long stub_NGetTrapAddress(short trapNum, char tTyp);
pascal long stub_NGetTrapAddress(short trapNum, char tTyp) { (void)trapNum; (void)tTyp; return 0; }
pascal OSErr stub_DIBadMount(Point where, long evtMessage);
pascal OSErr stub_DIBadMount(Point where, long evtMessage) { (void)where; (void)evtMessage; return 0; }

/* ---- Cross-segment game stubs ---- */
void string(short val);
void helper_44a(void);
void updatechar(short who, short mode);
void updatecharshort(short who, short mode);
void warn(short id);
short inview(short coord, short a, short b);
void centermap(short x, short y);
short Rand(short max);
void delay(short ticks);
short checkdemo(void);
void savechar(short who, short mode);
void tickcheck(void);
void DoMenu(void);
void centerpict_2(short mode);
void updatefat(short a, short b, short c);
void updatetorch(void);
void stub_187_seg11(short who);
void stub_164_seg10(long v);
void downbutton(short mode);
void upbutton(short mode);
void ploticon3(short id, Rect r);
void deletechar(char *name, short mode);
void addcharlist(char *name, short race);
short stub_089_seg07(short mode);
void Gender(void);
void stub_030_seg03(void);
void pickrace(void);
void pickclass(void);
void stub_064_seg05(void);
void stub_118_seg08(void);
void stub_090_seg07(void);
void stub_159_seg10(void);
void ShowStats(void);
short stub_120_seg08(short mode);
void DialogStr(short item, char *s);
void flashmessage(char *s, short x, short y, short a, short b);
void stub_140_seg09(void);
void scratch(short id);
void setfiletype(char *name, char *type);
void FadeScreen(short a, short b);
void GetVersStr(char *s, short mode);
void MenuInit(void);
void GWorldInit(void);
void threed(long a, long b, long c);
void updatearrow(short mode);
void checkkeypad(void);
char buttonchoice(char mode);
void stub_197_seg11(long v);

void string(short val) { (void)val; }
void helper_44a(void) {}
void updatechar(short who, short mode) { (void)who; (void)mode; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
void warn(short id) { (void)id; }
short inview(short coord, short a, short b) { (void)coord; (void)a; (void)b; return 0; }
void centermap(short x, short y) { (void)x; (void)y; }
short Rand(short max) { (void)max; return 0; }
void delay(short ticks) { (void)ticks; }
short checkdemo(void) { return 0; }
void savechar(short who, short mode) { (void)who; (void)mode; }
void tickcheck(void) {}
void DoMenu(void) {}
void centerpict_2(short mode) { (void)mode; }
void updatefat(short a, short b, short c) { (void)a; (void)b; (void)c; }
void updatetorch(void) {}
void stub_187_seg11(short who) { (void)who; }
void stub_164_seg10(long v) { (void)v; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void deletechar(char *name, short mode) { (void)name; (void)mode; }
void addcharlist(char *name, short race) { (void)name; (void)race; }
short stub_089_seg07(short mode) { (void)mode; return 0; }
void Gender(void) {}
void stub_030_seg03(void) {}
void pickrace(void) {}
void pickclass(void) {}
void stub_064_seg05(void) {}
void stub_118_seg08(void) {}
void stub_090_seg07(void) {}
void stub_159_seg10(void) {}
void ShowStats(void) {}
short stub_120_seg08(short mode) { (void)mode; return 0; }
void DialogStr(short item, char *s) { (void)item; (void)s; }
void flashmessage(char *s, short x, short y, short a, short b) { (void)s; (void)x; (void)y; (void)a; (void)b; }
void stub_140_seg09(void) {}
void scratch(short id) { (void)id; }
void setfiletype(char *name, char *type) { (void)name; (void)type; }
void FadeScreen(short a, short b) { (void)a; (void)b; }
void GetVersStr(char *s, short mode) { (void)s; (void)mode; }
void MenuInit(void) {}
void GWorldInit(void) {}
void threed(long a, long b, long c) { (void)a; (void)b; (void)c; }
void updatearrow(short mode) { (void)mode; }
void checkkeypad(void) {}
char buttonchoice(char mode) { (void)mode; return 0; }
void stub_197_seg11(long v) { (void)v; }

/* ---- CODE 12 entry points ---- */
extern void ToolBoxInit(void);
extern void realmz_main(void);
extern void MainLoop(void);
extern void HandleEvent(void);
extern void showgold(void);
extern short selectportrait(void);
extern void newcharacter(void);
extern void openmain(short mode);
extern void mainloop2();
extern void updatemain();
extern short allocbuffers(void);
extern void drawparty();
extern void updatepartyselect(void);
extern void centeronwho();
extern void memout(void);
extern short checksave(short kind, short who);
extern short checkstat(short stat, short who);
extern void initbuffers(void);
extern void drawline(void);
extern void quitgame(void);
extern void makepath(char *sub);
extern void saveback(void);
extern void restoreback(void);
extern short openscenario();
extern void quiet(short id);
extern void sound(short id);

void main(void)
{
	ToolBoxInit();
	realmz_main();
	MainLoop();
	HandleEvent();
	showgold();
	selectportrait();
	newcharacter();
	openmain(0);
	mainloop2(0);
	updatemain(0, 0);
	allocbuffers();
	drawparty(0);
	updatepartyselect();
	centeronwho(0);
	memout();
	checksave(0, 0);
	checkstat(0, 0);
	initbuffers();
	drawline();
	quitgame();
	makepath("");
	saveback();
	restoreback();
	openscenario("", 0);
	quiet(0);
	sound(0);
}
