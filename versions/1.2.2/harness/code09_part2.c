/*
 * Realmz 1.2.2 — CODE 9 part 2 (0xA009182A & 0xA0092BCA) decompilation target.
 *
 * Split from src/code09_segment.c to stay safely under THINK C 5.0.1's 32 KB
 * per-file source limit. Contains shareware/registration dialog (DLOG 166)
 * and combat/spell result banner (showresults).
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern Str255 versionstr;
extern Rect infosmall;
extern char targettype, spelllook2, behind, poisoned, regenerate, attackloop;
extern short damage, specdamage;

extern short Rand(short max);
extern void showresult(short target, short iconid, short val);
extern void sound(short id);
extern void scratch(void);
extern void setfiletype(char *name, char *type);
extern void ploticon3(short id, Rect r);
extern void delay(short ticks);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatemain(short a, short b);
extern void saveback(void);
extern void reg_helper_seg07(short mode);
extern short openscenario(char *name, short mode);
extern void pict(short id, Rect r);
extern void centeronwho(short who);
extern void string(short val);
extern void updatecharshort(short who, short mode);
extern void updatecontrols(void);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);

void shareware(void);
void showresults();

#include "share-movecost-dialog.c"
#include "showresults.c"
