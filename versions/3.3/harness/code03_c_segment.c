/*
 * Realmz 3.3 -- CODE 3 Unit C (4 functions: shopchoice, chooseclass, collide, combaterror).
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
	char pad12;            /* +0x12 */
	char caster;           /* +0x13 (20 bytes) */
} QueRecord33;

/* 210-byte (0xD2) monster record in Realmz 3.3 */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;             /* +0x09 */
	char pad1[200];        /* total 0xD2 (210) bytes */
} MonsterRecord33;

extern MonsterRecord33 monster33[];
#define monster monster33
extern QueRecord33 que33[60];
#define que que33

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
#define NIL 0L

extern short thePart, curControlValue, shopselection, gshopitem, itemidx;
extern short winx_a4c8, winy_a4c6, inspell_s, gStop_s;
extern short shop_s, didattack_s, skip_s, ischar_s;
extern char cl, cr, rotate, spellinfo_queicon, inbank, caster_flag;
extern char spell_f45, spell_f44;
extern long bankmoney[3];
extern char target[40][2];
extern char theshop_num[1000];
extern Rect errrect;
extern PicHandle picButton;
extern PixPatHandle gBackPixPat;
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
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode);
extern void removeitem(short who, short slot, short a, short b);
extern void wear(short who, short slot, short a, short b);
extern void moveicon(void);
extern void warn(short id);
extern void downbutton(short mode);
extern void upbutton_1(short mode);
extern void loadspell2(short id);
extern void cleartarget(void);
extern void spelltargets(short a, short who, short b, short c);
extern void updatecontrols(void);
extern void pict(short id, Rect r);
extern void updatespell(short force);
extern void helper_4a2(void);
extern void upbutton(void);
extern void show_shop_name_pos(short mode);
extern void CtoPstr_s(char *s);
extern void PtoCstr_s(char *s);

short shopchoice(short key);
void chooseclass(void);
short collide();
void combaterror();

#include "main.c"
#include "class.c"
#include "collide.c"
#include "combaterrors.c"
