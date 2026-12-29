/*
 * Realmz 2.0.4 - CODE 11 Part A (0xA00B0004..0xA00B0CD7, 13 functions).
 * 8-bit CLUT screen fades, version string reader, menu initialization,
 * bestiary menu builder/sorter, and HUD/party/character-info updaters.
 */

#include "realmz_globals.h"

/* 2.0.4 globals whose type widened from char to short vs 1.2.2 */
#define incombat incombat_204
extern short incombat_204;

/* 2.0.4 CODE 11 additional globals */
typedef struct {
	char hd;               /* +0x00 */
	char pad01[0xA9];      /* +0x01 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210B) */
} MonPickRecord;

extern Handle copywright;
extern Handle myMenuBar;
extern MenuHandle copy_menu;
extern MenuHandle gScenario;
extern MenuHandle gApple;
extern MenuHandle gFile;
extern MenuHandle gOptions;
extern MenuHandle gParty;
extern MenuHandle gBeast;
extern MenuHandle prefer;
extern MenuHandle gSound;
extern MenuHandle gSpeed;
extern short oldspeed;
extern short volume;
extern char seenit;
extern short count;
extern short menupos[251];
extern char gotword[256];
extern MonPickRecord monpick;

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

extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, unsigned char *s);
extern void pict(short id, Rect r);
extern void movecalc(short mon);
extern void string(short val);
extern short doreg(void);
extern void aboutrealmz(void);
extern short testscenario(char *name, short mode);
extern void getfilename(char *name);
extern void scratch(short id);
extern void flashmessage(unsigned char *msg, short x, short y, short a, short b);
extern void setfileinfo(char *type, char *path);

void SetupFade(GDHandle dev);
void CalcFadeStep(short steps, FadeSteps *fs);
void FadeOut(short steps, FadeSteps fs);
void FadeIn(short steps, FadeSteps fs);
void FadeBlack(void);
void CleanupFade(void);
void FadeScreen(short steps, short mode);
void getversion(unsigned char *dst, short id);
void MenuInit(void);
void updatemonstermenu(short currentload);
void updatemoney();
void updatearrow(short mode);
void updatebooty(short mon);

#include "fade.c"
#include "GetVersStr.c"
#include "menuinit.c"
#include "updatemoney.c"
#include "updatearrow.c"
#include "updatebooty.c"

