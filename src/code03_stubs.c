/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 3 (0xA0030000, 13,856 bytes).
 */

#include "realmz_globals.h"

char tarindex, flashflag, charnum, spellx, spelly;
Boolean inspell;
short t;
long moneypool[3];
char q[60];
char pos[10][2];
char monpos[40][2];
WindowPtr mainwin;
Rect errrect;
CharRecord c[6];
ItemRecord item;

void centermap(short x, short y);
void sound(short id);
void helper_2c2(short who, short a, short b);
void helper_2aa(short who);
void helper_15a(void);
short confirm(short id);
void swapmoney(void);
void helper_152(long mask);
void loaditem(short id);
void removeitem(short who, short id, short slot, short mode);
void pict(short id, Rect r);
void updatespell(short force);
void helper_4a2(void);
void upbutton(void);

void centermap(short x, short y) { (void)x; (void)y; }
void sound(short id) { (void)id; }
void helper_2c2(short who, short a, short b) { (void)who; (void)a; (void)b; }
void helper_2aa(short who) { (void)who; }
void helper_15a(void) {}
short confirm(short id) { (void)id; return 0; }
void swapmoney(void) {}
void helper_152(long mask) { (void)mask; }
void loaditem(short id) { (void)id; }
void removeitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void pict(short id, Rect r) { (void)id; (void)r; }
void updatespell(short force) { (void)force; }
void helper_4a2(void) {}
void upbutton(void) {}

extern void nexttarget();
extern Boolean checkfortype();
extern void checkmoney(void);
extern Boolean checkforitem();
extern void combaterror();

void main(void)
{
	nexttarget(1);
	checkfortype(0, 1, 1);
	checkmoney();
	checkforitem(1, 1, 0);
	combaterror(1);
}
