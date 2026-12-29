/*
 * Realmz 1.2.2 -- CODE 15 part 2 (0xA00F0000).
 *
 * Remaining CODE 15 functions: realmz_main, openmain, mainloop2, initbuffers,
 * ToolBoxInit, scrollitems, and shopchoice.
 */

#include <string.h>
#include <Sound.h>
#include "realmz_globals.h"

extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand

extern short soundvol;
extern char showreg;
extern MenuHandle gBeast;
extern PicHandle gMainPic1, gMainPic2;
extern ControlHandle rest, search, movelook, swapbut, campbut;
extern ControlHandle itemsbut, tradebut, barbut, shopbut;
extern ControlHandle viewspellsbut, castspellsbut, overviewbut, charmainbut;
extern ControlHandle attacks, monsterbut, combatitem, showitems;
extern ControlHandle condition, showitembut, torch, turn;
extern ControlHandle showconditionbut, melee;
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2;
extern char indung, suspended, lastdir;
extern Point point;
extern Rect backrect;
extern CCrsrHandle sword;
extern ControlHandle gCurCtrl;
extern short lastkey, thePart;
extern long menuChoice;
extern PixMapHandle gbuff2pm, gbuff3pm;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern short curControlValue, maxControlValue, minControlValue;
extern ControlHandle charitemsvert, shopitemsvert;
extern Rect icon;
extern char shop, identified, shopequip, cr, skip;
extern unsigned char middle;
extern short tempid, shopselection;
extern short theshop_id[1000];
extern CharRecord characterr;
extern FILE *fp;
extern short delayspeed;
extern char numchannel;
extern SndChannelPtr sndchan[8];
extern char curchan, maxchan;
extern short origvol;
extern Str255 regname;
extern CCrsrHandle ask, mouse, stop;
extern short gScenRes;
extern char showreg;
extern PicHandle grey, marker, picLightGreen, picLightRed, picLightYellow, picGen;
extern BitMap bm288;
extern CIconHandle showmagic;
extern Ptr oldCopyBits;
extern Rect tiny[24];
extern FInfo gFInfo;
extern RGBColor greencolor, darkgrey, lightgrey, goldcolor, cyancolor;
extern Rect greybox, bigspellrect, buttons, info, sizestore;
extern Rect spellrect, infosmall, textrect, spell;
extern char up, blank;
extern char didattack, cl, inshop;
extern ControlHandle goitems, moneybut, weapons, helms, armor, magic, supplies;
extern ControlHandle poolshop, shareshop, rightarrow, leftarrow, rightarrowr, leftarrowr;
extern ControlHandle leftcharacter, rightcharacter, departshop;
extern short gshopitem, itemidx;
extern char ischar;
extern char theshop_num[1000];

extern void updatemain();
extern void saveback(void);
extern void sound(short id);
extern short allocbuffers(void);
extern void err_38(void);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void DialogStr(short item, char *s);
extern void threed(long a, long b, long c);
extern void checkcursor(short mode);
extern void tickcheck(void);
extern void checkcaps(short v);
extern void DoMenu(short mode);
extern void buttonchoice(void);
extern void checkkeypad(void);
extern void loaditem(short id);
extern void ploticon(short id);
extern void showcharge2(short chg);
extern void fadeinout(short a, short b);
extern void GetVersStr(char *s);
extern void sound(short id);
extern void delay(short ticks);
extern short doreg(void);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void MenuInit(void);
extern void saveshop(short mode, char *s);
extern short question(short id);
extern void swap_money(void);
extern void items_entry(void);
extern void Showitems(short mode);
extern void ploticon3(short id, Rect r);
extern void pool(void);
extern void share(void);
extern void showgold(void);
extern void movecalc(short who);
extern void compactitems(short who);
extern void change(short a, short b);
extern void viewcharacter(short who, short mode);
extern void Display(void);
extern void moveicon(void);
extern void wear(short who, short slot, short mode, short mode2);
extern void removeitem(short who, short slot, short mode, short mode2);
extern void warn(short id);
extern pascal void stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr

extern void mainloop2();
extern void initbuffers(void);
void ToolBoxInit(void);
void shopchoice(short key);
pascal void scrollitems(ControlHandle dummycontrol, short theCode);

#include "main.c"
