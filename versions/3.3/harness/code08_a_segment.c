/*
 * Realmz 3.3 -- CODE 8 Part A1 (0xA0080004 .. 0xA0081743).
 *
 * movemonster, Name, newcharacter, number.
 */

#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#include "realmz_globals.h"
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

extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *d, char *s, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern char monsterup;
extern char deltay;
extern unsigned char f710_base, f70f_solid, f70d_solid2;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern PixPatHandle gBackPat;
extern short damage;
extern char numenemy;
extern char name_extra_str[40];
extern GrafPtr thePort;

extern void scratch(short err);
extern void sound(short id);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern short yesno(short id);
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
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void setfiletype(char *path, char *type);
extern void getexp(short level, short caste, short who);
extern short Rand(short range);
extern short randrange(short low, short high);
extern void strength(short st);
extern void addspells(short a, short b);
extern void updatespec(short caste, short mode);
extern void levelup(short who, short mode);
extern void ShowStats(void);
extern void downbutton(short mode);
extern void showspecial(void);
extern void DialogStr(short item, Str255 str);
extern void pict(short id, Rect r);
extern void movecalc(short who);
extern void string(short n);

short movemonster(void);
short Name(short mode);
void newcharacter(register short level);

#include "movemonster.c"
#include "name.c"
#include "newcharacter.c"
