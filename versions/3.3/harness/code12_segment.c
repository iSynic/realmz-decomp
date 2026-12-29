/*
 * Realmz 3.3 CODE 12 (part 1: 0x0004..0x1FBD) - Main Initialization & Event Loops
 * (main.c)
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
extern pascal long stub_NGetTrapAddress(short trapNum, char tTyp);
#define NGetTrapAddress stub_NGetTrapAddress
pascal OSErr SetDepth33(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth33
extern pascal OSErr stub_DIBadMount(Point where, long evtMessage);
#define DIBadMount stub_DIBadMount
extern int stub_rename(char *oldname, char *newname);
#define rename stub_rename

extern short defaultfont;
extern short gStop33;
extern short incombat33;
extern short applResRef;
extern char revertgame;
extern char gHasWaitNextEvent;
extern char colormenus;
extern char auto256;
extern char hidedesktop;
extern char reducesound;
extern char currentDepth;
extern char showreg;
extern short flag_4010;
extern char flag_50e9;
extern char monsterset;
extern char fullcolor;
extern char development;
extern char nofade;
extern char nomusic;
extern char nodispose;
extern char numchannel;
extern char maxchan;
extern char macro;
extern char commandkey, suspended;
extern char lastdir, up, blank;
extern char pref_buf[40];
extern char pref_c75;
extern char regname33[40];
extern char spellarea33[882];
extern char spelldata33[12600];
extern char allweapons33[20000];
extern char allarmor33[20000];
extern char allhelms33[20000];
extern char allmagic33[20000];
extern short soundvol, origvol, gScenRes, thePart, lastkey;
extern short width, depth, GlobalTop, GlobalLeft;
extern long menuChoice;
extern long serial33, appnum33;
extern long compactResult;
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2, gBeast, musicmenu;
extern MCEntryPtr oldmcinfo, newmcinfo;
extern WindowPtr mat, gWindow;
extern PicHandle gMainPic, gMainPic1, gMainPic2, picGen;
extern PixMapHandle gbuff1pm, gbuff2pm, gbuff3pm;
extern PixPatHandle base, light, dark, whitepat;
extern BitMap bm288;
extern Rect backrect, greybox, bigspellrect, buttons, info, sizestore;
extern Rect spellrect, infosmall, spell, tiny[24];
extern RGBColor greencolor, lightgrey, goldcolor;
extern CCrsrHandle ask, stop, notecursor;
extern CIconHandle showmagic;
extern Ptr oldCopyBits;
extern FInfo gFInfo;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern SndChannelPtr sndchan[8];
extern Str255 verstr33;
extern FILE *fp, *fp2;
extern ControlHandle search, movelook, swapbut, campbut;
extern ControlHandle itemsbut, tradebut, barbut;
extern ControlHandle castspellsbut, charmainbut;
extern ControlHandle attacks, monsterbut, combatitem, showitems;
extern ControlHandle condition, showitembut, torch, turn;
extern ControlHandle showconditionbut, melee, gCurCtrl;
extern ControlHandle autoone[6];
extern DialogPtr dummyDialog;
extern GrafPtr thePort;
extern GrafPtr savedPortGlobal;
extern long randSeed;

extern void warn(short id);
extern void delay(short ticks);
extern short checkdemo(void);
extern void savechar(short who, short mode);
extern void tickcheck(void);
extern void DoMenu(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void ploticon3(short id, Rect r);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);
extern short stub_083_seg08(short mode);
extern void Gender(void);
extern void chooseclass(void);
extern void pickrace(void);
extern void pickclass(void);
extern void stub_058_seg05(void);
extern void pickportrait(void);
extern void stub_084_seg08(void);
extern void spelllist(void);
extern void ShowStats(void);
extern short yesno(short mode);
extern void DialogStr(short item, char *s);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void setfiletype(char *name, char *type);
extern void GetVersStr(short mode);
extern void MenuInit(void);
extern void GWorldInit(void);
extern void threed(long a, short b, long c);
extern void updatearrow(short mode);
extern void checkkeypad(short mode);
extern char buttonchoice(char mode);
extern short Rand(short max);
extern short twixt(short val, short lo, short hi);
extern void scratch(short id);
extern void scratch2(short id);
extern void saveback(void);
extern short gama_setup(void);
extern void gama_fade(void);
extern void getpref(void);
extern void savepref(void);
extern void loadpref_aux(void);
extern void checkpref_path(void);
extern short checkpref_flag(short mode);
extern void stub_015_seg02(long a, long *b);
extern void showlogo(short id);
extern void fadeinout(short steps, short dir);

extern void initbuffers(void);
extern void updatemain();
extern void music(short a, short b);
extern short sound(short id);

void centercursor(void);
void ToolBoxInit(void);
void realmz_main(void);
void MainLoop(void);
void HandleEvent(void);
short selectportrait(void);
short newcharacter(void);
void openmain(short mode);
void mainloop2();

#include "centercursor.c"
#include "partyselect_seg12.c"
#include "newcharacter_seg12.c"
#include "openmain.c"
