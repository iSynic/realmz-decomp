/*
 * Realmz 3.3 -- CODE 8 Part C2 (0xA00858A0 .. 0xA0086A73).
 *
 * resolvespell.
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

typedef struct {
	short castcaste;
	short castlevel;
	short castnum;
	short powerlevel;
	char pad[72];
} LastSpellSlot;

extern MonsterRecord monster[];
extern LastSpellSlot lastspell[];
extern short char_ground[];

extern short damage, duration, adjdam, canundo;
extern char numenemy;
extern ControlHandle torch;
extern RGBColor greycolor;
extern char track[110];
extern char target[20][2];
extern char pos[10][2];
extern short nummon, loop, curControlValue;
extern Rect textrect;
extern GrafPtr thePort;

extern void sound(short id);
extern void drawmap(short mode);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void loaddark(short level);
extern void centerpict(short mode);
extern void updatetorch(void);
extern void heal(short who, short howmuch, short show);
extern void showresults(short tar, short special, short from);
extern void killbody(short who, short mode);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern short Rand(short range);
extern void delay(short ticks);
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
extern short checksolid(short tile);
extern short resist();

short resolvespell(void);

#include "resolvespell.c"
