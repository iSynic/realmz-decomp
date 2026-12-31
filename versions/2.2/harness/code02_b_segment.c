/*
 * Realmz 2.0.4 -- CODE 2b part 1 (0xA0023316..0xA002553B).
 *
 * Booty distribution screen and booty money display.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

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
	char pad6[6];
	char monname[40];
} MonsterRec204;

extern MonsterRec204 monster204[];
#define MON monster204
extern short incombat_204, reply_204;
extern char blankround_204, inbooty_204;
#define incombat incombat_204
#define blankround blankround_204
#define inbooty inbooty_204
#define reply reply_204

extern Rect backrect;
extern ControlHandle gCurCtrl;
extern MenuHandle gFile, gMenu2216;
extern Handle copywright;
extern short treasure_items[20];
extern short treasure_exp, treasure_gold, treasure_gems, treasure_jew;
extern long totalexp;
extern float hardpercent;
extern char numfoes;
extern CIconHandle showmagic;
extern short messageafter, thePart;
extern char forgettreasure;

extern void pict(short id, Rect r);
extern void ploticon3(short id, Rect r);
extern void warn(short id);
extern short check_43a(short tile, short a, short b);
extern void sound(short id);
extern short Rand(short max);
extern void do_equip(void);
extern void textbox(short a, short b, ...);
extern void loaddark(short n);
extern short randrange(short lo, short hi);
extern void loaditem(short id);
extern void updatechar(short who, short m);
extern void updatepictbox(short who, short m);
extern void updatebooty(short who);
extern void string(short val);
extern short question(short id);
extern short levelup(short who, short m);
extern short checkdead(void);
extern void killchar(short who);
extern void getexp(short lvl, short caste, short who);
extern void Spellselect(short m);
extern void pool(void);
extern void share(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void movecalc(short who);
typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char phase;
	char pad10;
	char pad11;
	char active;
	char pad13;
} SpellField204;

extern SpellField204 spellfield204[20];
extern WindowPtr mat;
extern char hide;
extern long menuChoice;
extern short font;
extern short checkforitem(short id, short a, short b);
extern void showiteminfo(short id, short ident, short charge, short mode);

void booty();
void updatebootymoney(Rect r1, Rect r2);

#include "booty.c"
