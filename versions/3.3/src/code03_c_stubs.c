/*
 * Cross-segment stubs and globals for Realmz 3.3 CODE 3 Unit C (4 funcs).
 */

#include "realmz_globals.h"

typedef struct {
	Rect bounds;
	short spellnum;
	short icon;
	char x;
	char y;
	char shape;
	char active;
	char powerlevel;
	char rotate;
	char pad12;
	char caster;
} QueRecord33;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1[200];
} MonsterRecord33;

short font, t, temp, itemType, itemHit, thePart, curControlValue;
short shopselection, gshopitem, itemidx;
short winx_a4c8, winy_a4c6, inspell_s, gStop_s;
short shop_s, didattack_s, skip_s, ischar_s;
char charnum, charselectnew, cl, cr, canshop, inshop, indung;
char powerlevel, charup, lightthresh, rotate, spellinfo_queicon, inbank, caster_flag;
char spell_f45, spell_f44;
long moneypool[3];
long bankmoney[3];
long fieldx, fieldy;
char select[10];
char q[60];
char pos[10][2];
char monpos[40][2];
char target[40][2];
char theshop_num[10];
WindowPtr mainwin, gshop;
GrafPtr thePort;
DialogPtr gGeneration;
Rect itemRect, buttonrect, errrect;
Point point;
Handle itemHandle;
PicHandle picButton, picLightGreen, picLightYellow;
PixPatHandle gBackPixPat;
EventRecord gTheEvent;
ControlHandle gCurCtrl, shopitemsvert, charitemsvert, goitems, moneybut;
ControlHandle weapons, helms, armor, magic, supplies, poolshop, shareshop;
ControlHandle rightarrow, leftarrow, rightarrowr, leftarrowr;
ControlHandle leftcharacter, rightcharacter, departshop, shopctl_f17e;
char shop_flag_a9f0;
CharRecord characterl, characterr;
CharRecord c[2];
MonsterRecord33 monster33[2];
QueRecord33 que33[60];
Str255 tempstr;

pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
void sound(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void helper_113_seg08(short portrait, Rect r, short caste) { (void)portrait; (void)r; (void)caste; }
void saveshop(short mode, char *name) { (void)mode; (void)name; }
short question(short id) { (void)id; return 0; }
void swap_money(void) {}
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
pascal void scrollitems(ControlHandle dummycontrol, short theCode) { (void)dummycontrol; (void)theCode; }
void removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; }
void wear(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; }
void moveicon(void) {}
void warn(short id) { (void)id; }
void downbutton(short mode) { (void)mode; }
void upbutton_1(short mode) { (void)mode; }
void loadspell2(short id) { (void)id; }
void cleartarget(void) {}
void spelltargets(short a, short who, short b, short c) { (void)a; (void)who; (void)b; (void)c; }
void updatecontrols(void) {}
void pict(short id, Rect r) { (void)id; (void)r; }
void updatespell(short force) { (void)force; }
void helper_4a2(void) {}
void upbutton(void) {}
void show_shop_name_pos(short mode) { (void)mode; }
void CtoPstr_s(char *s) { (void)s; }
void PtoCstr_s(char *s) { (void)s; }

extern short shopchoice(short key);
extern void chooseclass(void);
extern short collide();
extern void combaterror();

void main(void)
{
	shopchoice(0);
	chooseclass();
	collide(0, 0);
	combaterror(1);
}
