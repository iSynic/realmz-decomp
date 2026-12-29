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
CharRecord c[6];
MonsterRecord monster[10];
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
void helper_44a(void);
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
void stub_65a(void);
void DoMenu(short mode);
void stub_28a(short mode);
void updatechar3(short a, short b, short c);
void stub_662(void);
void stub_0aa(short who);
void stub_642(long v);
void downbutton(short mode);
void upbutton(short mode);
void ploticon3(short id, Rect r);
void deletechar(char *name, short mode);
void addcharlist(char *name, short race);
short stub_48a(short mode);
void stub_332(void);
void stub_252(void);
void stub_4fa(void);
void stub_502(void);
void stub_4e2(void);
void stub_34a(void);
void stub_492(short v);
void stub_602(short v);
void stub_6a2(void);
short stub_4ea(short v);
void loaditem(short id);
void dropitem(short who, short id, short slot, short mode);
void DialogStr(short item, char *s);
void stub_582(void);
void string(short val) { (void)val; }
void helper_44a(void) {}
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
void stub_65a(void) {}
void DoMenu(short mode) { (void)mode; }
void stub_28a(short mode) { (void)mode; }
void updatechar3(short a, short b, short c) { (void)a; (void)b; (void)c; }
void stub_662(void) {}
void stub_0aa(short who) { (void)who; }
void stub_642(long v) { (void)v; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void deletechar(char *name, short mode) { (void)name; (void)mode; }
void addcharlist(char *name, short race) { (void)name; (void)race; }
short stub_48a(short mode) { return mode; }
void stub_332(void) {}
void stub_252(void) {}
void stub_4fa(void) {}
void stub_502(void) {}
void stub_4e2(void) {}
void stub_34a(void) {}
void stub_492(short v) { (void)v; }
void stub_602(short v) { (void)v; }
void stub_6a2(void) {}
short stub_4ea(short v) { return v; }
void loaditem(short id) { (void)id; }
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void DialogStr(short item, char *s) { (void)item; (void)s; }
void stub_582(void) {}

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
}
