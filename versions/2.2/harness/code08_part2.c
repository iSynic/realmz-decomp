/*
 * Realmz 2.0.4 — CODE 8 part 2 (0xA00828FC..0xA0084AD6).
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
#include <ctype.h>

extern short gStop, incombat, inspell, reply;

/* 210-byte (0xD2) monster record in Realmz 2.0.4 */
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

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern short identified;
extern PicHandle picButton;
extern short damage;
extern short regenerate, poisoned;
extern short ttt;
extern char monsterup;
extern short duration;
extern ControlHandle torch;
extern RGBColor greycolor;
extern char track[60];
extern char target[20][2];
extern char pos[10][2];
extern short nummon;
extern short loop;
extern short curControlValue;
extern Rect textrect;
extern short font2;
extern short GlobalLeft, GlobalTop;
extern char maxsnd;
extern char levitate_flag;
extern char levitate_redraw;
extern char traitorcount;
extern char numenemy;
extern short adjdam;
extern short canundo;
extern GrafPtr thePort;

extern void scratch(short err);
extern void sound(short id);
extern void saveback(void);
extern void restoreback(void);
extern void stopsound(short id);
extern void drawmap(short mode);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void updatechar3(short a, short b, short c);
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
extern void ploticon3(short id, Rect r);

short yesno(short id);
short choice2(short id1, short id2);
void pickrace(void);
void reduce(void);
void pickclass(void);
short removeitem();
short resist();
short resolvespell(void);

#include "question.c"
#include "race.c"
#include "reduce.c"
#include "class_seg08.c"
#include "removeitem.c"
#include "resist.c"
#include "resolvespell.c"
