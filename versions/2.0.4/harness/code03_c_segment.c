/*
 * Realmz 2.0.4 — CODE 3 Unit C (5 functions: shopchoice, chooseclass, collide, combaterror, combatmap).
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

extern MonsterRecord204 monster204[];
#define monster monster204
extern QueRecord204 que204[20];
#define que que204

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
#define NIL 0L

extern short thePart, curControlValue, shopselection, gshopitem, itemidx;
extern short mapshiftx, mapshifty, winx_a4c8, winy_a4c6, inspell_s, gStop_s;
extern char cl, cr, shop, didattack, skip, ischar, rotate, spellinfo_queicon;
extern unsigned char land_min_wall, land_max_wall, land_solid_max;
extern unsigned char land_base_lo, land_base_hi, land_rubble_lo, land_rubble_hi;
extern unsigned char land_tree_lo, land_tree_hi, land_spec_lo, land_spec_hi;
extern unsigned char land_pair[8][2];
extern char land_chance[8];
extern char land_tree_chance, land_tree_delta;
extern long floorx, floory;
extern char target[40][2];
extern short theshop_num[1000];
extern short tile_road[40][3][3];
extern short tile_base[60][3][3];
extern short tile_spec1[20][3][3];
extern short tile_spec2[20][3][3];
extern short tile_spec3[5][3][3];
extern short tempfield[90][90];
extern Rect errrect;
extern PicHandle picButton;
extern ControlHandle gCurCtrl, shopitemsvert, charitemsvert, goitems, moneybut;
extern ControlHandle weapons, helms, armor, magic, supplies, poolshop, shareshop;
extern ControlHandle rightarrow, leftarrow, rightarrowr, leftarrowr;
extern ControlHandle leftcharacter, rightcharacter, departshop, shopctl_f17e;
extern char shop_flag_a9f0;

extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void helper_113_seg08(short portrait, Rect r, short caste);
extern void saveshop(short mode, char *name);
extern short question(short id);
extern void swap_money(void);
extern void items_entry(void);
extern void Showitems(short mode);
extern void pool(void);
extern void share(void);
extern void showgold(void);
extern void movecalc(short who);
extern void compactitems(short who);
extern void change(short play, short mode);
extern void viewcharacter(short who, short mode);
extern void Display(short mode);
extern void updatemain(short a, short b);
extern void threed(long a, long b, long c);
extern void mainloop2(short mode);
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode);
extern void removeitem(short who, short slot, short a, short b);
extern void wear(short who, short slot, short a, short b);
extern void moveicon(void);
extern void warn(short id);
extern void downbutton(short mode);
extern void upbutton_1(short mode);
extern void loadspell2(short id);
extern void cleartarget(void);
extern void spelltargets(short a, short who, short b);
extern void updatecontrols(void);
extern void pict(short id, Rect r);
extern void updatespell(short force);
extern void helper_4a2(void);
extern void upbutton(void);
extern short twixt(short val, short lo, short hi);
extern short randrange(short lo, short hi);
extern short Rand(short max);
extern void getfilename(char *name);
extern void scratch(short code);

short shopchoice(short key);
void chooseclass(void);
void collide();
void combaterror();
void combatmap(void);

#include "main.c"
#include "class.c"
#include "collide.c"
#include "combaterrors.c"
#include "combatmap.c"
