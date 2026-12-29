/*
 * Realmz 1.2.2 - CODE 10 Part A (Functions 1-6: 0x0004..0x1406).
 *
 * Spell info HUD & dialog display, character stats sheet, combat target
 * markers, spell selection dialog, and spell visual effects.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *dst, char *src, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern Rect spellrect2;
extern Rect bigspellrect;
extern Rect bodyrect;
extern BitMap gmaps;
extern short itemused;
extern char target[20][2];
extern MonsterRecord monpick;

extern void string(short val);
extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern void fastplot(short tile, Rect r, short a, short b);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void delay(short ticks);
extern void updatechar(short who, short mode);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);
extern void downbutton();
extern void upbutton();

void showspellinfo(void);
void ShowStats(void);
void showtargets_10();
void spelllist();
void spelleffect(short who);
void spellinfoupdate(void);

#include "showspellinfo.c"
#include "showstats.c"
#include "showtargets_seg10.c"
#include "spelllist.c"
#include "spelleffect.c"
#include "showspellinfo_seg10.c"
