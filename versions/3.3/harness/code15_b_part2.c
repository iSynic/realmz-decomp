/*
 * Realmz 3.3 -- CODE 15 Part B2 (0xA00F2616..0xA00F398B).
 *
 * combatsetup (combatsetup.c).
 */

#include <math.h>
#include "realmz_globals.h"

typedef struct {
	unsigned char hd;
	unsigned char bonus;
	unsigned char dx;
	unsigned char pict;
	unsigned char movementmax;
	char ac;
	char magres;
	char dist;
	char traiter;
	char size;
	char type[8];
	char noofattacks;
	char noofmagattacks;
	char attacks[5][4];
	char damplus;
	char castpercent;
	char runpercent;
	char surrenderpercent;
	char misslepercent;
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	short spells[10];
	short items[6];
	short weapon;
	short iconid;
	short spellpoints;
	short exp;
	short stamina;
	short staminamax;
	short underneath[2][2];
	char target;
	char guarding;
	char notonmenu;
	char beenattacked;
	char movement;
	char magtohit;
	char condition[40];
	char lr;
	char up;
	char attacknum;
	char bonusattack;
	short todoondeath;
	short maxspellpoints;
	char monname[40];
} MonsterRec33;

typedef struct {
	short battle[13][13];
	char dist;
	char pad;
	short messagebefore;
	short messageafter;
	short battlemacro;
} BattleRec33;

extern MonsterRec33 monster33[];
extern MonsterRec33 holdover[];
extern short nummon33;
extern short heldover;
extern short incombat33;
extern short undead33;
extern char up_g;
extern unsigned char mapstats2[22][2];
extern short fumque[20];
extern short todoqueindex;
extern short quetodo;
extern short doingque;
extern short fumtotal;
extern short mapshiftx, mapshifty;
extern short battlenum;
extern short messageafter;
extern char numenemy;
extern short numfoes;
extern short coward;
extern short charunder[10];
extern char monsterset;
extern short howhard;
extern short tm_yday;
extern char track[60];
extern MenuHandle gFile;

extern short twixt(short val, short lo, short hi);
extern void makepath(char *name);
extern void scratch(short code);
extern short Rand(short max);
extern void loaditem(short id);
extern void movecalc(short who);
extern void placemonster(short x, short y, short num);
extern void bodyfield(short who);
extern short randrange(short lo, short hi);
extern void warn(short id);
extern void getbattleorder(short suprise);
extern void updatelight(short who, short flag);
extern void center(short x, short y);
extern void getup(short flag);
extern pascal void stub_NumToString(long theNum, Str255 theString);
extern char *stub_PtoCstr(unsigned char *s);
#define NumToString stub_NumToString
#define PtoCstr stub_PtoCstr

short combatsetup(short mode, short suprise, short combatmode);

#include "combatsetup.c"
