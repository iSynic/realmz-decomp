/*
 * Realmz 1.2.2 — CODE 11 (0xA00B0000, 10,298 bytes) decompilation target.
 * Equipment wearing, 8-bit CLUT screen fades, HUD/status/party UI updaters,
 * character sheet viewer, shareware registration check, and warning dialog.
 */

#include "realmz_globals.h"

extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern void drawborder(short mode, Rect r);
extern void ploticon3(short id, Rect r);
extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, unsigned char *s);
extern void pict(short id, Rect r);
extern void downbutton(short mode);
extern void xy(short mode);
extern void ploticon(short id);
extern void showcharge2(short ch);
extern void movecalc(short mon);
extern void string(short val);
extern void checkrange(short mon, short x, short y);
extern short cancast(short who);
extern short checkfortype(short who, short type, short mode);
extern void sound(short id);
extern void delay(short ticks);
extern void ShowStats(void);
extern short showcondition(short a, short b, short mode);
extern void upbutton(short mode);
extern void showspecial(void);
extern short Rand(short max);
extern void loaditem(short id);

short wear();
void SetupFade(GDHandle dev);
void CalcFadeStep(short steps, FadeSteps *fs);
void FadeOut(short steps, FadeSteps fs);
void FadeIn(short steps, FadeSteps fs);
void FadeBlack(void);
void CleanupFade(void);
void FadeScreen(short steps, short mode);
void getversion(unsigned char *dst);
void updatemoney();
void updatearrow(short mode);
void updatebooty(short mon);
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
short checkdemo(void);
void warn(short str);

#include "wear.c"
#include "fade.c"
#include "GetVersStr.c"
#include "updatemoney.c"
#include "updatearrow.c"
#include "updatebooty.c"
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
#include "warn.c"
