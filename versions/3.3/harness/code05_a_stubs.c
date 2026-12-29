/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 3.3 CODE 5 Unit A (0xA0050004..0xA00517C4, 3 functions:
 * combatmap, combatupdate, combatupdate2).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) 3.3 monster record */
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
	short spellpoints;
	short pad66;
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
	char attacknum;
	char pad6_a5[3];
	short spellpointsmax;
	char monname[40];
} MonsterRecord33;

short font, t, temp, tempselection;
short mapshiftx, mapshifty;
short lastshown;
short inspell33, reply33;
char indung, charup, size, lightthresh;
char infocombat, land_tileset;
unsigned char land_min_wall, land_max_wall;
unsigned char land_base_lo, land_base_hi, land_rubble_lo, land_rubble_hi;
unsigned char land_tree_lo, land_tree_hi, land_spec_lo, land_spec_hi;
unsigned char land_pair[8][2];
char land_chance[8];
char land_tree_chance, land_tree_delta;
long lookx, looky, partyx, partyy, floorx, floory;
char q33[110];
char pos[10][2];
char monpos[40][2];
short tile_road[1][3][3];
short tile_base[1][3][3];
short tile_spec1[1][3][3];
short tile_spec2[1][3][3];
short tile_spec3[1][3][3];
short tile_custom4[1][3][3];
short field[90][90];
short tempfield[1][90];
WindowPtr mainwin;
Rect box, buttonrect, buttons, infosmall, info;
RGBColor greycolor;
CIconHandle iconhand;
ControlHandle melee, combatitem;
CharRecord c[2];
MonsterRecord33 monster33[2];
ItemRecord item;
Str255 tempstr;
char gotword[256];

/* Toolbox / ANSI stubs */
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index)
{
	(void)theString; (void)strListID; (void)index;
}
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

/* Cross-segment game function stubs */
short Rand(short max);
short twixt(short val, short lo, short hi);
short randrange(short lo, short hi);
void string(short val);
void pict(short id, Rect r);
void number(void);
void flashrange(short which, short who);
short cansee(short fx, short fy, short tx, short ty);
void upbutton(short mode);
void loaditem(short id);
short getselection(short tid);

short Rand(short max) { return max; }
short twixt(short val, short lo, short hi) { (void)val; (void)lo; (void)hi; return 0; }
short randrange(short lo, short hi) { (void)hi; return lo; }
void string(short val) { (void)val; }
void pict(short id, Rect r) { (void)id; (void)r; }
void number(void) {}
void flashrange(short which, short who) { (void)which; (void)who; }
short cansee(short fx, short fy, short tx, short ty) { (void)fx; (void)fy; (void)tx; (void)ty; return 1; }
void upbutton(short mode) { (void)mode; }
void loaditem(short id) { (void)id; }
short getselection(short tid) { return tid; }

extern void combatmap(void);
extern void combatupdate(short body);
extern void combatupdate2();

void main(void)
{
	combatmap();
	combatupdate(0);
	combatupdate2(0);
}
