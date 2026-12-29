/*
 * Realmz 1.2.2 - CODE 10 Part A (Functions 7-10: 0x1406..0x2D8E).
 *
 * Special spell effect handlers (Spellselect / spelllist.c), spell area
 * target gathering (spelltargets), money/gem swapping dialog (swap),
 * and gold deduction helper (takegold).
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern Rect charselectrect;
extern short whichchar;
extern short damage;
extern short duration;
extern short howhard;
extern char monsterup;
extern short loop;
extern float diffmult;
extern char target[20][2];
extern char track[60];
extern char numenemy;
extern char rotate;
extern MonsterRecord monpick;

extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void updatechar(short who, short mode);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);
extern void loaditem(short id);
extern void getfilename(char *name);
extern void scratch(void);
extern short Rand(short max);
extern void killchar(short who);
extern void warn(short id);
extern short removeitem(short who, short slot, short a, short b);
extern short randrange(short a, short b);
extern short combatsetup(short a, short b);
extern void placemonster(short x, short y, short idx);
extern void showresults(short who, short iconid);
extern void centerfield(short x, short y);
extern void resolvespell(void);
extern void updatemoney(short mode);
extern void pool(void);
extern void share(void);
extern void movecalc(short who);
extern void spelleffect(short who);

short Spellselect(short who, short special);
void spelltargets(short tnum, short who);
void swap(void);
short takegold(unsigned short gold);
void downbutton();
void upbutton();

#include "spellselect.c"
#include "spelltargets.c"
#include "swap.c"
#include "takegold.c"
#include "misc_seg10.c"
#include "tickcheck.c-updatetorch.c"
