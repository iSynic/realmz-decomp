/*
 * Realmz 1.2.2 — CODE 15 (0xA00F0000, 14,366 bytes) decompilation target.
 *
 * Main event loop, character creation/saving, offscreen PixMap buffer
 * allocation, party/viewport helpers, saving throws, Mac Finder file types,
 * scenario opening, quit cleanup, and multi-channel sound playback.
 */

#include <string.h>
#include <Sound.h>
#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define SetFInfo stub_SetFInfo
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand

extern RGBColor shopcolor;
extern Rect backrect;
extern BitMap **gbuff1;
extern char partyflag;
extern FInfo gFInfo;
extern char monpos_flag;
extern char linex, liney;
extern BitMap linebm;
extern Rect liner1, liner2;
extern char basepath[64];
extern short soundvol;
extern char curchan, maxchan;
extern SndChannelPtr sndchan[8];
extern char spell_e18, spell_e1b, spell_e1c, caster_d58;
extern short moncount, lastmonmenu, origvol;
extern MenuHandle gMonMenu;
extern unsigned char monrec[0xAA];
extern char quitbuf[16];
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2;
extern short thePart;
extern long menuChoice;
extern char commandkey, suspended;
extern PicHandle gMainPic;
extern PixMapHandle gbuff2pm, gbuff3pm;
extern char flag_2239, flag_e700;
extern short gScenRes;

extern void string(short val);
extern void updateprep(void);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void warn(short id);
extern short inview(short coord, short a, short b);
extern void centermap(short x, short y);
extern short Rand(short max);
extern void drawtext(char *s, short a, short b, char *buf);
extern void delay(short ticks);
extern short checkdemo(void);
extern void savechar(short who);
extern void tickcheck(void);
extern void DoMenu(short mode);
extern void centerpict(short mode);
extern void updatechar3(short a, short b, short c);
extern void updatetorch(void);
extern void updatecontrols(short who);
extern void timeclick(long v);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void ploticon3(short id, Rect r);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);
extern short Name(short mode);
extern void Gender(void);
extern void chooseclass(void);
extern void pickrace(void);
extern void pickclass(void);
extern void pickportrait(void);
extern void iconselect(void);
extern void rollstats(short v);
extern void spelllist(short v);
extern void ShowStats(void);
extern short yesno(short v);
extern void loaditem(short id);
extern void dropitem(short who, short id, short slot, short mode);
extern void DialogStr(short item, char *s);
extern void shareware(void);

extern void ToolBoxInit(void);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern char showreg;
extern MenuHandle gBeast;
extern PicHandle gMainPic1, gMainPic2;
extern ControlHandle rest, search, movelook, swapbut, campbut;
extern ControlHandle itemsbut, tradebut, barbut, shopbut;
extern ControlHandle viewspellsbut, castspellsbut, overviewbut, charmainbut;
extern ControlHandle attacks, monsterbut, combatitem, showitems;
extern ControlHandle condition, showitembut, torch, turn;
extern ControlHandle showconditionbut, melee;
extern char indung, lastdir;
extern Point point;
extern CCrsrHandle sword;
extern ControlHandle gCurCtrl;
extern short lastkey;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern void threed(long a, long b, long c);
extern void checkcursor(short mode);
extern void checkcaps(short v);
extern void buttonchoice(void);
extern void checkkeypad(void);

void realmz_main(void);
void openmain(void);
void mainloop2();
void initbuffers(void);
void MainLoop(void);
void HandleEvent(void);
void showgold(void);
short selectportrait(void);
void newcharacter(void);
void updatemain();
short allocbuffers(void);
void saveback(void);
void restoreback(void);
void drawparty();
void updatepartyselect(void);
void centeronwho();
void err_2e(void);
void err_38(void);
short checksave(short kind, short who);
void savechar_1a44();
void setfiletype(char *name, char *type);
void setfilekind();
void drawline(void);
void loadmonstermenu(short id);
void quitgame(void);
void makepath(char *sub);
short openscenario();
void sound(short id);

#include "main_seg15.c"
#include "partyselect_seg15.c"
#include "newcharacter_seg15.c"
#include "updatemain.c"
#include "GWorldInit.c"
#include "drawparty.c"
#include "updatepartyselect.c"
#include "centeronwho.c"
#include "files.c"
#include "savechar_1a44.c"
#include "files_seg15.c"
#include "GWorldInit_seg15.c"
#include "loadmonstermenu.c"
#include "makepath.c"
#include "misc_seg15.c"
#include "openmain.c"
#include "initbuffers.c"
