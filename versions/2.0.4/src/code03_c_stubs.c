/*
 * Cross-segment stubs and globals for Realmz 2.0.4 CODE 3 Unit C (5 funcs).
 */

#include "realmz_globals.h"

typedef struct {
	Rect bounds;           /* +0x00 .. +0x07 */
	short spellnum;        /* +0x08 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	char powerlevel;       /* +0x10 */
	char rotate;           /* +0x11 */
	short pad12;           /* +0x12 .. +0x13 (20 bytes in 2.0.4) */
} QueRecord204;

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
	char attacknum;
	char pad6[45];
} MonsterRecord204;

short font, t, temp, itemType, itemHit, thePart, curControlValue;
short shopselection, gshopitem, itemidx, mapshiftx, mapshifty;
short winx_a4c8, winy_a4c6, inspell_s, gStop_s;
char charnum, charselectnew, cl, cr, shop, canshop, inshop, indung;
char didattack, skip, ischar, powerlevel, charup, lightthresh, rotate, spellinfo_queicon;
unsigned char land_min_wall, land_max_wall, land_solid_max;
unsigned char land_base_lo, land_base_hi, land_rubble_lo, land_rubble_hi;
unsigned char land_tree_lo, land_tree_hi, land_spec_lo, land_spec_hi;
unsigned char land_pair[8][2];
char land_chance[8];
char land_tree_chance, land_tree_delta;
long moneypool[3];
long lookx, looky, partyx, partyy, fieldx, fieldy, floorx, floory;
char select[10];
char q[60];
char pos[10][2];
char monpos[40][2];
char target[40][2];
char filename[256];
short theshop_num[10];
short tile_road[1][3][3];
short tile_base[1][3][3];
short tile_spec1[1][3][3];
short tile_spec2[1][3][3];
short tile_spec3[1][3][3];
short field[90][90];
short tempfield[1][90];
WindowPtr mainwin, gshop;
DialogPtr gGeneration;
Rect itemRect, buttonrect, errrect;
Point point;
Handle itemHandle;
PicHandle picButton, picLightGreen, picLightYellow;
EventRecord gTheEvent;
ControlHandle gCurCtrl, shopitemsvert, charitemsvert, goitems, moneybut;
ControlHandle weapons, helms, armor, magic, supplies, poolshop, shareshop;
ControlHandle rightarrow, leftarrow, rightarrowr, leftarrowr;
ControlHandle leftcharacter, rightcharacter, departshop, shopctl_f17e;
char shop_flag_a9f0;
CharRecord characterl, characterr;
CharRecord c[2];
MonsterRecord204 monster204[2];
QueRecord204 que204[20];
Str255 tempstr;

pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
void sound(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void helper_113_seg08(short portrait, Rect r, short caste) { (void)portrait; (void)r; (void)caste; }
void saveshop(short mode, char *name) { (void)mode; (void)name; }
short question(short id) { (void)id; return 0; }
void swap_money(void) {}
void items_entry(void) {}
void Showitems(short mode) { (void)mode; }
void pool(void) {}
void share(void) {}
void showgold(void) {}
void movecalc(short who) { (void)who; }
void compactitems(short who) { (void)who; }
void change(short play, short mode) { (void)play; (void)mode; }
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void Display(short mode) { (void)mode; }
void updatemain(short a, short b) { (void)a; (void)b; }
void threed(long a, long b, long c) { (void)a; (void)b; (void)c; }
void mainloop2(short mode) { (void)mode; }
pascal void scrollitems(ControlHandle dummycontrol, short theCode) { (void)dummycontrol; (void)theCode; }
void removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; }
void wear(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; }
void moveicon(void) {}
void warn(short id) { (void)id; }
void downbutton(short mode) { (void)mode; }
void upbutton_1(short mode) { (void)mode; }
void loadspell2(short id) { (void)id; }
void cleartarget(void) {}
void spelltargets(short a, short who, short b) { (void)a; (void)who; (void)b; }
void updatecontrols(void) {}
void pict(short id, Rect r) { (void)id; (void)r; }
void updatespell(short force) { (void)force; }
void helper_4a2(void) {}
void upbutton(void) {}
short twixt(short val, short lo, short hi) { (void)val; (void)lo; (void)hi; return 0; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
short Rand(short max) { (void)max; return 1; }
void getfilename(char *name) { (void)name; }
void scratch(short code) { (void)code; }

extern short shopchoice(short key);
extern void chooseclass(void);
extern void collide();
extern void combaterror();
extern void combatmap(void);

void main(void)
{
	shopchoice(0);
	chooseclass();
	collide(0, 0);
	combaterror(1);
	combatmap();
}
