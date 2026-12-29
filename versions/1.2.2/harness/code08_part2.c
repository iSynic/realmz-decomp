/*
 * Realmz 1.2.2 — CODE 8 part 2 (0xA0081C86..0xA008392E).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern unsigned char identified;
extern PicHandle picButton;
extern short damage;
extern char regenerate, poisoned;
extern short ttt;
extern char monsterup;
extern short duration;
extern ControlHandle torch;
extern RGBColor greycolor;
extern char track[60];
extern char target[20][2];
extern char pos[10][2];
extern unsigned char nummon;
extern short loop;
extern short curControlValue;
extern Rect textrect;

extern void sound(short id);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void loaddark(short level);
extern void centerpict(short mode);
extern void updatetorch(void);
extern void heal(short who, short howmuch, short show);
extern void showresults(short tar, short special, short from);
extern void showresults2(short tar, short special);
extern void updatecharshort(short who, short forcebox);
extern void killbody(short who);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern void loaditem(short id);
extern void movecalc(short who);
extern short Rand(short range);
extern void delay(short t);
extern short getitemstr(short id);
extern short randrange(short low, short high);
extern short checkforitem(short id, short usecharge, short who);
extern void spelleffect(short who);
extern void bodyground(short body, short where);
extern void bodyfield(short body);
extern void centerfield(short x, short y);
extern void cleartarget(void);
extern void combatupdate2(short body);
extern short savevs(short which, short who);
extern short spelllist(short who, short special);

void pickrace(void);
void reduce(void);
void pickclass(void);
short removeitem();
short resist();
void resolvespell(void);
void ploticon(short id);
void ploticon3(short id, Rect r);
void plotitem(short id);

#include "race.c"
#include "reduce.c"
#include "class_seg08.c"
#include "removeitem.c"
#include "resist.c"
#include "resolvespell.c"
#include "ploticon.c"
