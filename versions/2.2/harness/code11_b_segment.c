/*
 * Realmz 2.0.4 - CODE 11 Part B (0xA00B0CD8..0xA00B32EF, 13 functions).
 * Fast HUD updaters, controls/fatigue/items/portrait/spec/spell updaters,
 * character sheet viewer, equipment wearing, and serial blacklist check.
 */

#include "realmz_globals.h"

/* 2.0.4 globals whose type widened from char/unsigned char to short vs 1.2.2 */
#define incombat incombat_204
#define inspell inspell_204
#define undead undead_204
#define lg lg_204
#define incr incr_204
#define reply reply_204
extern short incombat_204;
extern short inspell_204;
extern short undead_204;
extern short lg_204;
extern short incr_204;
extern short reply_204;

/* 2.0.4 CODE 11 additional globals */
extern WindowPtr campwindow;
extern WindowPtr curitemswindow;
extern WindowPtr gitems;
extern char reducesound;
extern short GlobalLeft;
extern short GlobalTop;
extern short holdval;
extern char gotword[256];

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern void DialogNum(short item, short val);
extern void DialogStr(short item, unsigned char *s);
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void pict(short id, Rect r);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void xy(short mode);
extern void ploticon(short id, short mode);
extern void showcharge2(short ch);
extern void movecalc(short mon);
extern void string(short val);
extern void checkrange(short mon, short x, short y);
extern short cancast(short who);
extern short checkfortype(short who, short type, short mode);
extern short checkforitem(short id, short mode, short who);
extern void sound(short id);
extern void ShowStats(void);
extern short showcondition(short a, short b, short mode);
extern void showspecial(void);
extern short Rand(short max);
extern void loaditem(short id);
extern void warn(short id);
extern void calcw(short who);
extern void flashmessage(unsigned char *msg, short x, short y, short a, short b);
extern void getnumber(void);
extern void savecharacter(short who, short mode);
extern void scratch(short id);

void updatechar();
void updatecharinfo(void);
void updatecharshort();
void updatecontrols(void);
void updatefat();
void updateitems();
void updatelight();
void updatepictbox();
void updatespec(short caste, short mode);
void updatespell();
void viewcharacter();
short wear();
void setfree(long serialnum);

#include "updatechar.c"
#include "updatecharinfo.c"
#include "updatecharshort.c"
#include "updatecontrols.c"
#include "updatefat.c"
#include "updateitems.c"
#include "updatelight.c"
#include "updatepictbox.c"
#include "updatespec.c"
#include "updatespell.c"
#include "viewcharacter.c"
#include "wear.c"
#include "setfree.c"
