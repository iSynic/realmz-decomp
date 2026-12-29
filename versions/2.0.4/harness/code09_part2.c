/*
 * Realmz 2.0.4 — CODE 9 part 2 (initscenario, shareware, showpartyinfo, warn).
 *
 * Split from code09_segment.c to stay safely under THINK C 5.0.1's 32 KB per-file limit.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern Str255 versionstr;
extern short font2;
extern MenuHandle gMenu2216;
extern char flag_3343;
extern char map_e808[10], map_e812[10];
extern char lastspell[6][2];
extern long reclevel[5];
extern char quest[128];
extern char dotime_buf[0x28];
extern short leftshift, topshift;
extern short inspell204;
extern DialogPtr about_dlg, dummy_dlg;

extern short Rand(short max);
extern void DialogStr(short item, Str255 str);
extern void seg09_2396(short id);
extern void warn(short str);
extern void scratch(short code);
extern void loadpixmap(void);
extern void getfilename(char *name);
extern void stub_seg15_048(short v);
extern void loadland(long lvl, short mode);
extern void sound(short id);
extern void saveback(void);
extern void setfiletype(char *name, char *type);
extern void ploticon3(short id, Rect r);
extern void delay(short ticks);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void reg_helper_seg07(short mode);
extern void updatemain(short a, short b);
extern void loaditem(short id);
extern short getitemstr(short id);
extern short removeitem(short who, short slot, short a, short b);
extern short wear(short who, short slot, short mode);
extern void updatecharshort(short who, short mode);
extern void stub_2aa(short who);
extern void stub_0aa(short who);
extern void stub_seg05_061(void);
extern void stub_seg11_197(long val);

void initscenario(void);
void shareware(void);
short showpartyinfo();
void warn(short str);

#include "setupnewgame.c"
#include "share-movecost-dialog.c"
#include "showresults.c"
#include "warn.c"
