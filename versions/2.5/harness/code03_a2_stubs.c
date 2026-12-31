/*
 * Cross-segment stubs and globals for Realmz 3.3 CODE 3 Unit A2 (2 funcs).
 */

#include "realmz_globals.h"

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1[200];
} MonsterRecord33;

char charnum, powerlevel, charup, lightthresh;
char blankround, showcast, monsterup;
char fastcombat_flag, combat_drawn_flag;
unsigned char f70e_a, f70f_b;
short inspell_s, temp, delayspeed, curControlValue, loop_g;
long fieldx, fieldy;
GrafPtr thePort;
Point point;
char spellinfo[30];
char pos[10][2];
char monpos[40][2];
char q[60];
char track[110];
char target_g[20][2];
WindowPtr mainwin, look;
Rect itemRect, spellrect, icon, backrect;
PixMapHandle gthePixels;
BitMap **gbuff1, **gstorePixels;
CCrsrHandle sword;
MonsterRecord33 monster33[2];
short field[90][90];

short check_43a(short tile, short a, short b) { (void)tile; (void)a; (void)b; return 0; }
void bodyground(short who, ...) { (void)who; }
void showque(void) {}
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }
void showtargets(short mode) { (void)mode; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void center_who(short who) { (void)who; }
void sound(short id) { (void)id; }
void fastplot(short tile, Rect r, short a, short b, short c) { (void)tile; (void)r; (void)a; (void)b; (void)c; }
void resolvespell(void) {}
void spelltargets(short lp, short m, short a, short b) { (void)lp; (void)m; (void)a; (void)b; }
short inwindow(short who) { (void)who; return 1; }

extern void spellanim();
extern void centerfield();

void main(void)
{
	spellanim(1, 0);
	centerfield(5, 5);
}
