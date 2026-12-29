/*
 * Realmz 3.3 -- CODE 8 Part B2 (0xA0083912 .. 0xA008472F).
 *
 * pickportrait, picklock, yesno, choice2.
 */

#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#include "realmz_globals.h"
#undef gStop
#undef incombat
#undef inspell
#undef reply
#include <ctype.h>

extern short gStop, incombat, inspell, reply;

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern RGBColor greycolor;
extern PixPatHandle gBackPat;
extern GrafPtr thePort;
extern short font2;
extern short GlobalLeft, GlobalTop;
extern char needdungeonupdate;
extern short thief_tumblers;
extern char thief_mod[6];
extern char maxsnd;

extern void scratch(short err);
extern void sound(short id);
extern void saveback(void);
extern void restoreback(void);
extern void stopsound(short id);
extern void delay(short ticks);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void updatechar3(short a, short b, short d);
extern void pict(short id, Rect r);
extern void DialogNum(short item, short num);
extern void DialogStr(short item, Str255 str);
extern short Rand(short range);
extern void ploticon3(short id, Rect r);
extern void plotportrait();

void pickportrait(short mode);
short picklock(short who, short type);
short yesno(short id);
short choice2(short id1, short id2);

#include "portrait-picklock.c"
#include "question.c"
