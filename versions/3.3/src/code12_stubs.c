/*
 * Cross-segment stubs, globals, and entry point for Realmz 3.3 CODE 12 (11,548 bytes, 18 funcs).
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

typedef struct {
	short ac;
	short pad02;
	short damage;
	short pad06[24];
	short vssmall;
	short pad38;
	short heat;
	short cold;
	short electric;
	short vsundead;
	short vsdd;
	short vsevil;
} Item33;

typedef struct {
	char pad[1056];
} MADSpec33;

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
short gStop33;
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

/* ---- CODE 12 specific & 3.3 globals ---- */
short incombat33;
short applResRef;
char revertgame;
char gHasWaitNextEvent;
char colormenus;
char auto256;
char hidedesktop;
char reducesound;
char currentDepth;
char showreg;
short flag_4010;
char flag_50e9;
char monsterset;
char fullcolor;
char development;
char nofade;
char nomusic;
char Stopmusic;
char nodispose;
char musicplaying;
char hasStereo, has16Bit, hasSndMgr3, hasASC;
char landtype33;
char incombat_flag;
char iteminfo33;
char macro;
char numchannel;
char curchan, maxchan;
char commandkey, suspended;
char lastdir, up, blank;
char pref_buf[40];
char pref_c75;
char regname33[40];
char spellarea33[882];
char spelldata33[64];
char allweapons33[64];
char allarmor33[64];
char allhelms33[64];
char allmagic33[64];
short soundvol;
short origvol;
short gScenRes;
short thePart;
short lastkey;
short width, depth, GlobalTop, GlobalLeft;
short currentplay;
short musictoggle[20];
unsigned short musictracks;
short snderr33;
long menuChoice;
long serial33, appnum33;
long compactResult;
OSType musicFileType;
Handle gMenuBar;
MenuHandle gMenu1, gMenu2, gBeast, musicmenu;
MCEntryPtr oldmcinfo, newmcinfo;
WindowPtr mat, gWindow;
PicHandle gMainPic, gMainPic1, gMainPic2, picGen;
PixMapHandle gbuff1pm, gbuff2pm, gbuff3pm;
PixPatHandle base, light, dark, whitepat;
BitMap bm288;
Rect backrect, greybox, bigspellrect, buttons, info, sizestore;
Rect spellrect, infosmall, spell, tiny[24];
Rect iconrect33;
RGBColor greencolor, lightgrey, goldcolor;
CCrsrHandle ask, stop, notecursor;
CIconHandle showmagic;
Ptr oldCopyBits;
FInfo gFInfo;
GDHandle gMainDevice;
CTabHandle gColorTable;
SndChannelPtr sndchan[8];
Handle sndhandle33[4];
Str255 verstr33;
FILE *fp, *fp2;
ControlHandle search, movelook, swapbut, campbut;
ControlHandle itemsbut, tradebut, barbut;
ControlHandle castspellsbut, charmainbut;
ControlHandle attacks, monsterbut, combatitem, showitems;
ControlHandle condition, showitembut, torch, turn;
ControlHandle showconditionbut, melee, gCurCtrl;
ControlHandle autoone[6];
DialogPtr dummyDialog;
GrafPtr thePort;
GrafPtr savedPortGlobal;
long randSeed;
char *madHeaderPtr;
Item33 item33;

/* ---- Toolbox / Stdlib stubs ---- */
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
int stub_rename(char *oldname, char *newname);
int stub_rename(char *oldname, char *newname) { (void)oldname; (void)newname; return 0; }
pascal OSErr stub_Gestalt(OSType selector, long *response);
pascal OSErr stub_Gestalt(OSType selector, long *response) { (void)selector; (void)response; return 0; }
pascal OSErr stub_FSOpen(unsigned char *name, short vRefNum, short *refNum);
pascal OSErr stub_FSOpen(unsigned char *name, short vRefNum, short *refNum) { (void)name; (void)vRefNum; (void)refNum; return 0; }
pascal OSErr stub_FSClose(short refNum);
pascal OSErr stub_FSClose(short refNum) { (void)refNum; return 0; }
pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr);
pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr) { (void)refNum; (void)count; (void)buffPtr; return 0; }
pascal OSErr stub_GetEOF(short refNum, long *logEOF);
pascal OSErr stub_GetEOF(short refNum, long *logEOF) { (void)refNum; (void)logEOF; return 0; }
pascal OSErr stub_SetVol(unsigned char *volName, short vRefNum);
pascal OSErr stub_SetVol(unsigned char *volName, short vRefNum) { (void)volName; (void)vRefNum; return 0; }
pascal OSErr stub_GetFInfo(unsigned char *name, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_GetFInfo(unsigned char *name, short vRefNum, FInfo *fndrInfo) { (void)name; (void)vRefNum; (void)fndrInfo; return 0; }
pascal OSErr stub_HGetVol(unsigned char *volName, short *vRefNum, long *dirID);
pascal OSErr stub_HGetVol(unsigned char *volName, short *vRefNum, long *dirID) { (void)volName; (void)vRefNum; (void)dirID; return 0; }

/* ---- Cross-segment game stubs ---- */
void warn(short id);
void delay(short ticks);
void string(short val);
short checkdemo(void);
void savechar(short who, short mode);
void tickcheck(void);
void DoMenu(void);
void centerpict_2(short mode);
void updatefat(short a, short b, short c);
void updatetorch(void);
void drawparty(short mode);
void restoreback(void);
void updatepartyselect(void);
void stub_187_seg11(short who);
void stub_164_seg10(long v);
void downbutton(short mode);
void upbutton(short mode);
void ploticon3(short id, Rect r);
void deletechar(char *name, short mode);
void addcharlist(char *name, short race);
short stub_083_seg08(short mode);
void Gender(void);
void chooseclass(void);
void pickrace(void);
void pickclass(void);
void stub_058_seg05(void);
void pickportrait(void);
void stub_084_seg08(void);
void spelllist(void);
void ShowStats(void);
short yesno(short mode);
void DialogStr(short item, char *s);
void flashmessage(char *s, short x, short y, short a, short b);
void setfiletype(char *name, char *type);
void GetVersStr(short mode);
void MenuInit(void);
void GWorldInit(void);
void threed(long a, short b, long c);
void updatearrow(short mode);
void checkkeypad(short mode);
char buttonchoice(char mode);
short Rand(short max);
short twixt(short val, short lo, short hi);
void scratch(short id);
void scratch2(short id);
void saveback(void);
short gama_setup(void);
void gama_fade(void);
void getpref(void);
void savepref(void);
void loadpref_aux(void);
void checkpref_path(void);
short checkpref_flag(short mode);
void stub_015_seg02(long a, long *b);
void showlogo(short id);
void fadeinout(short steps, short dir);
void MADStop(void);
void MADDisposeMusic(void);
void MADReset(void);
short MADInitDriver(short mode, long rate);
void MADConvertMOD(Ptr data, long len, MADSpec33 *spec);
void MADLoadSpec(MADSpec33 spec);
short MADLoadMADF(unsigned char *name);
void MADSetTracks(short tracks);
void MADStart(void);

void warn(short id) { (void)id; }
void delay(short ticks) { (void)ticks; }
void string(short val) { (void)val; }
short checkdemo(void) { return 0; }
void savechar(short who, short mode) { (void)who; (void)mode; }
void tickcheck(void) {}
void DoMenu(void) {}
void centerpict_2(short mode) { (void)mode; }
void updatefat(short a, short b, short c) { (void)a; (void)b; (void)c; }
void updatetorch(void) {}
void drawparty(short mode) { (void)mode; }
void restoreback(void) {}
void updatepartyselect(void) {}
void stub_187_seg11(short who) { (void)who; }
void stub_164_seg10(long v) { (void)v; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void deletechar(char *name, short mode) { (void)name; (void)mode; }
void addcharlist(char *name, short race) { (void)name; (void)race; }
short stub_083_seg08(short mode) { (void)mode; return 0; }
void Gender(void) {}
void chooseclass(void) {}
void pickrace(void) {}
void pickclass(void) {}
void stub_058_seg05(void) {}
void pickportrait(void) {}
void stub_084_seg08(void) {}
void spelllist(void) {}
void ShowStats(void) {}
short yesno(short mode) { (void)mode; return 0; }
void DialogStr(short item, char *s) { (void)item; (void)s; }
void flashmessage(char *s, short x, short y, short a, short b) { (void)s; (void)x; (void)y; (void)a; (void)b; }
void setfiletype(char *name, char *type) { (void)name; (void)type; }
void GetVersStr(short mode) { (void)mode; }
void MenuInit(void) {}
void GWorldInit(void) {}
void threed(long a, short b, long c) { (void)a; (void)b; (void)c; }
void updatearrow(short mode) { (void)mode; }
void checkkeypad(short mode) { (void)mode; }
char buttonchoice(char mode) { (void)mode; return 0; }
short Rand(short max) { (void)max; return 0; }
short twixt(short val, short lo, short hi) { (void)val; (void)lo; (void)hi; return 0; }
void scratch(short id) { (void)id; }
void scratch2(short id) { (void)id; }
void saveback(void) {}
short gama_setup(void) { return 0; }
void gama_fade(void) {}
void getpref(void) {}
void savepref(void) {}
void loadpref_aux(void) {}
void checkpref_path(void) {}
short checkpref_flag(short mode) { (void)mode; return 0; }
void stub_015_seg02(long a, long *b) { (void)a; (void)b; }
void showlogo(short id) { (void)id; }
void fadeinout(short steps, short dir) { (void)steps; (void)dir; }
void MADStop(void) {}
void MADDisposeMusic(void) {}
void MADReset(void) {}
short MADInitDriver(short mode, long rate) { (void)mode; (void)rate; return 0; }
void MADConvertMOD(Ptr data, long len, MADSpec33 *spec) { (void)data; (void)len; (void)spec; }
void MADLoadSpec(MADSpec33 spec) { (void)spec; }
short MADLoadMADF(unsigned char *name) { (void)name; return 0; }
void MADSetTracks(short tracks) { (void)tracks; }
void MADStart(void) {}

/* ---- CODE 12 entry points ---- */
extern void centercursor(void);
extern void ToolBoxInit(void);
extern void realmz_main(void);
extern void MainLoop(void);
extern void HandleEvent(void);
extern short selectportrait(void);
extern short newcharacter(void);
extern void openmain(short mode);
extern void mainloop2();
extern void updatemain();
extern short allocbuffers(void);
extern void memout(void);
extern void initbuffers(void);
extern void quiet(short id);
extern void music(short mode, short song);
extern void selectmusic(void);
extern short sound(short id);
extern void showitemstats(void);

void main(void)
{
	centercursor();
	ToolBoxInit();
	realmz_main();
	MainLoop();
	HandleEvent();
	selectportrait();
	newcharacter();
	openmain(0);
	mainloop2(0);
	updatemain(0, 0);
	allocbuffers();
	memout();
	initbuffers();
	quiet(0);
	music(0, 0);
	selectmusic();
	sound(0);
	showitemstats();
}
