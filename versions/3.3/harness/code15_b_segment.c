/*
 * Realmz 3.3 -- CODE 15 Part B1 (0xA00F2090..0xA00F2615).
 *
 * checkcomputer, cansee, cansee2.
 */

#include "realmz_globals.h"

extern short incombat33;
extern ControlHandle gCurCtrl;
extern ControlHandle campbut;
extern ControlHandle compbut[6];
extern char compctrl[6];
extern char up_g;
extern unsigned char mapstats2[22][2];
extern char site_buf[10][10];

extern void sound(short id);
extern void downbutton(short flag);
extern void upbutton(short flag);
extern void warn(short id);
extern short twixt(short val, short lo, short hi);

void checkcomputer(void);
short cansee(short fromx, short fromy, short tox, short toy);
void cansee2(short fromx, short fromy);

#include "checkcomputer.c"
#include "cansee.c"
