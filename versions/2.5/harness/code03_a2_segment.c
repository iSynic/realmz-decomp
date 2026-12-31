/*
 * Realmz 3.3 -- CODE 3 Unit A2 (0x1D00..0x29AF, 2 functions: spellanim, centerfield).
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

extern MonsterRecord33 monster33[];
#define monster monster33

extern unsigned char f70e_a, f70f_b;
extern Rect backrect;
extern BitMap **gbuff1;
extern BitMap **gstorePixels;
extern char blankround, showcast, monsterup;
extern char fastcombat_flag, combat_drawn_flag;
extern short inspell_s, loop_g, curControlValue;
extern char target_g[20][2];
extern char track[110];

extern short check_43a(short tile, short a, short b);
extern void bodyground(short who, ...);
extern void showque(void);
extern void drawbody(short who, short a, short b);
extern void showtargets(short mode);
extern void ploticon3(short id, Rect r);
extern void center_who(short who);
extern void sound(short id);
extern void fastplot(short tile, Rect r, short a, short b, short c);
extern void resolvespell(void);
extern void spelltargets(short lp, short m, short a, short b);
extern short inwindow(short who);

void spellanim();
void centerfield();

#include "spellanim.c"
#include "centerfield.c"
