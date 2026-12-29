/*
 * Realmz 2.0.4 — CODE 10 Part B (part 2: 0x647C..0x6B6B, 8 functions).
 *
 * Flame/condition tick animations (tickcheck, updatetorch), 3D button bevels
 * (downbutton, upbutton), and missile/weapon helpers (finddxdy, toweap,
 * tomissle, missileset).
 */

#include "realmz_globals.h"

extern Rect box, backrect, spell, icon;
extern ControlHandle torch;
extern RGBColor darkgrey, lightgrey;
extern char pos[10][2];
extern char monpos[40][2];
extern char spelllook1;
extern unsigned long oldflametick;
extern char flamestage;
extern PixPatHandle darkgrey_ppat, lightgrey_ppat;
extern void loadspell(short id);

extern short checkforitem(short id, short a, short b);
extern void ploticon3(short id, Rect r);
extern void ploticon2(short id);
extern short twixt(short val, short lo, short hi);
extern void loaditem(short id);
extern short wear(short who, short slot, short mode);
extern short checkforenemy(short mode);
extern short direction();

void tickcheck(void);
void updatetorch(void);
void downbutton();
short upbutton();
void finddxdy();
short toweap();
short tomissle();
void missileset();

#include "tickcheck.c-updatetorch_seg10.c"
#include "misc_seg10.c"
#include "upbutton.c"
#include "tomissle-weap.c"
