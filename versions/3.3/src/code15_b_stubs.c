/*
 * Cross-segment stubs and globals for Realmz 3.3 CODE 15 Part B
 * (checkcomputer, cansee, cansee2, combatsetup).
 */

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

/* Compact core globals (stay under 32 KB A5 limit) */
char charnum;
short partycondition[20];
long lookx, looky;
long fieldx, fieldy;
char filename[256];
Rect buttonrect;
short temp, t, tt;
char size;
char monpos[40][2];
char pos[10][2];
short delayspeed;
char q[60];
Point point;
CharRecord c[2];
ItemRecord item;
Str255 tempstr;
short field[90][90];
char tyme[18];

/* Realmz 3.3 CODE 15 Part B additional globals */
MonsterRec33 monster33[2];
MonsterRec33 holdover[2];
short nummon33;
short heldover;
short incombat33;
short undead33;
ControlHandle gCurCtrl;
ControlHandle campbut;
ControlHandle compbut[6];
char compctrl[6];
char up_g;
unsigned char mapstats2[22][2];
char site_buf[10][10]; /* compact placeholder to stay under 32 KB A5 */
short fumque[20];
short todoqueindex;
short quetodo;
short doingque;
short fumtotal;
short mapshiftx, mapshifty;
short battlenum;
short messageafter;
char numenemy;
short numfoes;
short coward;
short charunder[10];
char monsterset;
short howhard;
short tm_yday;
char track[60];
MenuHandle gFile;

/* Stub declarations for cross-segment callees */
void sound(short id) {}
void downbutton(short flag) {}
void upbutton(short flag) {}
void warn(short id) {}
short twixt(short val, short lo, short hi) { return 0; }
void makepath(char *name) {}
void scratch(short code) {}
short Rand(short max) { return 0; }
void loaditem(short id) {}
void movecalc(short who) {}
void placemonster(short x, short y, short num) {}
void bodyfield(short who) {}
short randrange(short lo, short hi) { return 0; }
void getbattleorder(short suprise) {}
void updatelight(short who, short flag) {}
void center(short x, short y) {}
void getup(short flag) {}
pascal void stub_NumToString(long theNum, Str255 theString) {}
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

extern void checkcomputer(void);
extern short cansee(short fromx, short fromy, short tox, short toy);
extern void cansee2(short fromx, short fromy);
extern short combatsetup(short mode, short suprise, short combatmode);

int main(void)
{
	checkcomputer();
	cansee(0, 0, 1, 1);
	cansee2(0, 0);
	combatsetup(0, 0, 0);
	return 0;
}
