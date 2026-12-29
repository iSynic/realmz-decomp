/*
 * Realmz 2.0.4 -- CODE 7 Part B1 (0xA00714C6 .. 0xA0074222, excluding moveicon).
 *
 * Shop/inventory scroll callback, fatal error handler (scratch), character
 * portrait/icon modification, spellcasting eligibility check, shop item cost
 * scaling, monster combat pathfinding, overland party movement, and character
 * naming dialog.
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
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[46];
} MonsterRecord204;

#define monster monster204
extern MonsterRecord204 monster204[];

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern char *my_strncat(char *dst, char *src, short n);
#define strncat my_strncat
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr

extern short gStop_w;
extern short incombat_w;
extern char monsterup;
extern char deltay;
extern unsigned char f710_base, f70f_solid, f70d_solid2;
extern short shop_inflation;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern char in_scratch;
extern long scratch_flag;
extern char cr;
extern char shop;
extern char skip;
extern unsigned char middle;
extern short curControlValue, maxControlValue, minControlValue;
extern short shopselection;
extern short identified;
extern short theshop_id[1000];
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert, shopitemsvert;

extern void sound(short id);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern short question(short id);
extern void savegame(short mode);
extern void myexit(void);
extern void in(void);
extern void portrait(short mode);
extern void iconpicture(short mode);
extern void updatemain(short a, short b);
extern void warn(short id);
extern void checkforenemy(short mode);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void placemonster(short x, short y, short who);
extern void drawbody(short who, short a, short b);
extern void collide(short who, short mode);
extern void delay(short ticks);
extern void centerfield(short x, short y);
extern char getmovecost(short tile);
extern void shift(short x, short y, short target);
extern void swap(void);
extern void updatecontrols(void);
extern void centerpict(short mode);
extern void ploticon3(short id, Rect r);

void scratch(short location);
void modify(short mode);
short cancast(short who);
void itemcost(short mode);
short movemonster(void);
void moveparty();
short Name(short mode);

#include "scratch.c"
#include "modify-cancast.c"
#include "items_seg07.c"
#include "movemonster.c"
#include "moveparty.c"
#include "name.c"
