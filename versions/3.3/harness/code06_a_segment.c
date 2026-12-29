/*
 * Realmz 3.3 -- CODE 06 Unit A (0xA0060004..0xA00629DC, items, 10,712B).
 *
 * Full-screen character inventory, equipment, and item-use window (WIND 129).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern pascal short stub_DIBadMount(Point where, long evtMessage);
#define DIBadMount stub_DIBadMount
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern long menuChoice;
extern short thePart;
extern char usescroll, memoryspell;
extern short itemused;
extern char track[8];
extern char encountflag;
extern Handle copywright;
extern ControlHandle theControl;
extern DialogPtr dummy;
extern char hide;
extern RGBColor greencolor;
extern char up;
extern char cl, cr;
extern char numitems_g;
extern char cleanage;
extern char numchannel;
extern char reducesound;
extern short GlobalLeft;
extern short GlobalTop;
extern short incombat_w;
extern short inspell_w;
extern char dropitemprotection;
extern short incr_w;
extern long exp_dummy;
extern PixPatHandle gBackPat;
extern GrafPtr thePort;
extern void stub_seg12_212(short a, short b);
extern void stub_seg12_217(short a);

extern void quiet(short ch);
extern void sound(short id);
extern void delay(short ticks);
extern void pict(short id, Rect r);
extern void ploticon2(short id);
extern void ploticon3(short id, Rect r);
extern void updatecharinfo(void);
extern void updateitems(short a, short b);
extern void updatecanlist(void);
extern void updatemain(short a, short b);
extern void viewcharacter(short who, short mode);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void DialogNumLong(short item, long val);
extern void textbox(short a, short b, short c, short d, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void flashmessage(Str255 strc, short x, short y, short duration, short toplay);
extern void loaditem(short id);
extern void loadspell2(short id);
extern void cleartarget(void);
extern void resolvespell(void);
extern void shortupdate(short mode);
extern short getchoice(short num, short in_items, short candead);
extern short getscroll(void);
extern short canuse(short a, short race, short caste);
extern short cancast(short who, short mode);
extern short checkforenemy(short mode);
extern short takegold(short amt, short mode);
extern short Rand(short max);
extern void warn(short id);
extern short getselection(short tid);
extern void compactitems(short who);
extern void calcw(short who);
extern short showcondition(short a, short b, short c, short d);
extern void dropitem(short who, short id, short slot, short mode);
extern short wear(short who, short slot, short mode);
extern short removeitem(short who, short slot, short a, short b);
extern void threed(long lvl, short fx, short fy);
extern void out_func(void);
extern void iteminfo(short id, short ident, short charge, short flag);

#include "items.c"
