/*
 * Realmz 1.2.2 — CODE 10 Part B (part 2: 0x460A..0x4EC5, 10 functions).
 *
 * Dungeon map/wall rendering (updatewalls, plotwall), flame/condition tick
 * animations (tickcheck, updatetorch), 3D button bevels (downbutton, upbutton),
 * and missile/weapon helpers (finddxdy, toweap, tomissle, missileset).
 */

#include "realmz_globals.h"

extern Rect tiny[20];
extern Rect box, backrect, spell, icon;
extern char head;
extern ControlHandle torch;
extern RGBColor darkgrey, lightgrey;
extern char pos[10][2];
extern char monpos[40][2];
extern char spelllook1;
extern unsigned long oldflametick;
extern char flamestage;

extern void xy(short mode);
extern short checkforitem(short id, short a, short b);
extern void ploticon3(short id, Rect r);
extern void ploticon2(short id);
extern short twixt(short val, short lo, short hi);
extern void loaditem(short id);
extern short wear(short who, short slot, short mode);
extern short checkforenemy(short mode);
extern short direction();

void updatewalls(long x, long y);
void plotwall(short id);
void tickcheck(void);
void updatetorch(void);
void downbutton();
void upbutton();
void finddxdy();
void toweap();
short tomissle();
void missileset();

#include "threed.c"
#include "tickcheck.c-updatetorch_seg10.c"
#include "downbutton.c"
#include "upbutton.c"
#include "tomissle-weap.c"
#include "temple.c"

