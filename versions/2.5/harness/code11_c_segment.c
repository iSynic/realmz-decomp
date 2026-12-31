/*
 * Realmz 3.3 - CODE 11 Part C1 (0xA00B2F9A..0xA00B461F, 11 functions).
 * HUD/party/character/controls/fatigue/items/light/portrait updaters.
 */

#include "realmz_globals.h"

/* 2.0.4/3.3 globals whose type widened from char/unsigned char to short vs 1.2.2 */
#define incombat incombat_33
#define inspell inspell_33
#define undead undead_33
#define lg lg_33
#define incr incr_33
#define reply reply_33
extern short incombat_33;
extern short inspell_33;
extern short undead_33;
extern short lg_33;
extern short incr_33;
extern short reply_33;

/* Additional globals */
extern PixPatHandle greypat;
extern PixPatHandle yellowpat;
extern PixPatHandle redpat;
extern char turnundead_avail;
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

extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, unsigned char *s);
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void pict(short id, Rect r);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void xy(short mode);
extern void ploticon(short id, short mode);
extern void showcharge2(short ch, short ident);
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
