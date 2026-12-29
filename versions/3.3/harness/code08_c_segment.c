/*
 * Realmz 3.3 -- CODE 8 Part C1 (0xA0084730 .. 0xA008589F).
 *
 * pickrace, reduce, pickclass, removeitem, resist.
 */

#define nummon _old_nummon
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#include "realmz_globals.h"
#undef nummon
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef MonsterRecord
#undef monster

extern short gStop, incombat, inspell, reply;

typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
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
	short underneath[2][2];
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
} MonsterRecord;

extern MonsterRecord monster[];
extern MonsterRecord char_extra[];

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString

extern PicHandle picButton;
extern short damage, regenerate, poisoned, ttt;
extern char monsterup;
extern PixPatHandle gBackPat;
extern GrafPtr thePort;
extern short GlobalLeft, GlobalTop;
extern char levitate_flag, levitate_redraw, traitorcount;

extern void sound(short id);
extern void drawmap(short mode);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void loaddark(short level);
extern void centerpict(short mode);
extern void updatetorch(void);
extern void heal(short who, short howmuch, short show);
extern void showresults2(short tar, short special);
extern void updatecharshort(short who, short forcebox);
extern void killbody(short who, short mode);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern void loaditem(short id);
extern void movecalc(short who);
extern short Rand(short range);
extern void delay(short ticks);
extern void ploticon3(short id, Rect r);

void pickrace(void);
void reduce(void);
void pickclass(void);
short removeitem();
short resist();

#include "race.c"
#include "reduce.c"
#include "class_seg08.c"
#include "removeitem.c"
#include "resist.c"
