/*
 * Realmz 3.3 -- CODE 8 Part B1 (0xA00816EE, 0xA0082DD8 .. 0xA0083911).
 *
 * number, partyloss, placemonster, ploticon, ploticon3, plotitem,
 * plotportrait, updateport, addcharlist, deletechar, poolmoney.
 */

#define initems _old_initems
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define canshop _old_canshop
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#define SpellField _old_SpellField
#define spellfield _old_spellfield
#include "realmz_globals.h"
#undef initems
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef canshop
#undef MonsterRecord
#undef monster
#undef SpellField
#undef spellfield

extern short gStop, incombat, inspell, reply, canshop;
extern unsigned char initems;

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
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	short pad10;
	char active2;
	char pad13;
} SpellField;

extern MonsterRecord monster[];
extern SpellField spellfield[];

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern short identified;
extern short itemstr_offset;
extern MenuHandle gParty, gBeast, gFile, gMapMenu;
extern RGBColor greycolor;
extern PixPatHandle gBackPat, gBackPat2;
extern GrafPtr thePort;
extern short GlobalLeft, GlobalTop;
extern char showcaste;
extern char numenemy;
extern char demo;
extern char extra_loss_flag;

extern void scratch(short err);
extern void movecalc(short who);
extern void sound(short id);
extern void loaditem(short id);
extern short getitemstr(short id);
extern short getitemicon(short iconid, short ident);
extern void string(short n);
extern void cleartarget(void);
extern void MainLoop(void);

void number(void);
void partyloss(short mode);
void placemonster();
void ploticon(short id);
void ploticon3(short id, Rect r);
void plotitem(short id, short showcurse);
void plotportrait();
void updateport(void);
void addcharlist(char *name, short race);
void deletechar();
void poolmoney(void);

#include "number.c"
#include "partyloss.c"
#include "placemonster.c"
#include "ploticon.c"
#include "addcharlist.c"
#include "pool.c"
