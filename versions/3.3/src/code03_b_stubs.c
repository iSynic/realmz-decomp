/*
 * Cross-segment stubs and globals for Realmz 3.3 CODE 3 Unit B (10 funcs).
 */

#include "realmz_globals.h"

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
} MonsterRecord33;

typedef struct {
	short pad0;
	char caste;
	char pad3;
	char level;
	char pad5;
	char num;
	char power;
} QuickSpellSlot;

short font;
char killparty, charnum, charselectnew, incamp, indung, editon;
char tarindex, spellx, spelly;
short flashflag, reply_s, incombat_s, inspell_s, first_s;
short shop_s, skip_s, tile_flag_s;
unsigned char quickslot_b;
char quickcast_flag, inbank, cur_mode, party_pict, in_horse;
char castcaste, castlevel, castnum, spell_allow_camp;
short spell_cost;
char last_spell[10][2];
short last_power[10];
QuickSpellSlot quickspells[2][10];
char select[10];
long bankmoney[3];
char explored[2][90];
char gStop, powerlevel, spellrange, charup, lightthresh, deltax, deltay;
char inboat, cl, cr, displaytag;
char monsterup, behind, attackloop;
char keypad_flag_a947, keypad_flag_a89f;
char dung_flag_95d4, dung_flag_98c8, secret_abort_98c9, party_icon_9927;
char flag_5105;
short t, temp, itemType, itemHit, ttt, key;
short partycondition[20];
long moneypool[3];
long lookx, looky, partyx, partyy, fieldx, fieldy, templong, floorx, floory;
double currange;
char q[60];
char pos[10][2];
char monpos[40][2];
char trace[3][110];
short enemy[12];
short item_weight, item_drop;
WindowPtr mainwin, look, gshop, otherwin_a43c;
Rect lookrect, chr, icon, dark_src_rect;
Point point;
CIconHandle iconhand;
PixMapHandle gthePixels;
BitMap **gbuff1, **gbuff2, **gdarkPixels;
BitMap maskbits;
PixPatHandle gBackPixPat;
RGBColor greycolor;
ControlHandle theControl, rightarrow, leftarrow, shopitemsvert, charitemsvert;
ControlHandle rightcharacter, leftcharacter, charmainbut, movelook, shopctl_f17e;
ControlHandle btn_a3ac, btn_a3bc, btn_a3c0, btn_a3c4, btn_a3cc, btn_a3d0;
ControlHandle btn_a3e4, btn_a3e8, btn_a3ec, btn_a3f0;
MapRecord themap;
RandLevelRecord randlevel;
CharRecord characterl, characterr;
CharRecord c[2];
MonsterRecord33 monster33[2];
ItemRecord item;
Str255 tempstr;
short field[90][90];

unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
void centerfield(short x, short y) { (void)x; (void)y; }
void sound(short id) { (void)id; }
void helper_2c2(short who, short a, short b) { (void)who; (void)a; (void)b; }
void helper_2aa(short who) { (void)who; }
void helper_15a(void) {}
short confirm(short id) { (void)id; return 0; }
void swapmoney(void) {}
void helper_152(long mask) { (void)mask; }
void loaditem(short id) { (void)id; }
void removeitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void pict(short id, Rect r) { (void)id; (void)r; }
void updatewalls(long x, long y) { (void)x; (void)y; }
void helper_220_seg17(short a) { (void)a; }
void helper_114_seg08(short a, short b) { (void)a; (void)b; }
void helper_113_seg08(short portrait, Rect r, short caste) { (void)portrait; (void)r; (void)caste; }
void xy(short mode) { (void)mode; }
void fastplot(short id, Rect r, short mode, short buf, short extra) { (void)id; (void)r; (void)mode; (void)buf; (void)extra; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void Display(short mode) { (void)mode; }
short attack(short who, short tar) { (void)who; (void)tar; return 0; }
short attack2(short who, short tar, short loop) { (void)who; (void)tar; (void)loop; return 0; }
short Rand(short max) { (void)max; return 1; }
void timeclick(short ticks, short flag) { (void)ticks; (void)flag; }
void flashmessage(Str255 msg, short x, short y, short delay) { (void)msg; (void)x; (void)y; (void)delay; }
void helper_217_seg12(void) {}
void helper_273_seg15(long x, long y) { (void)x; (void)y; }
void show_shop_name_pos(short mode, short flag) { (void)mode; (void)flag; }
void loadspell(short id) { (void)id; }
void helper_147_seg10(short a, short b) { (void)a; (void)b; }

extern void centerpict(void);
extern short nexttarget();
extern void change(short play, short mode);
extern short checkforenemy();
extern short checkforsecret();
extern short checkfortype();
extern char checkkeypad(short opt_mode);
extern short checkmoney(void);
extern Boolean checkrange(short body, short targetx, short targety);
extern short checkforitem(short id, short use, short who);

void main(void)
{
	centerpict();
	nexttarget(1);
	change(0, 0);
	checkforenemy(0);
	checkforsecret(0);
	checkfortype(0, 1, 1);
	checkkeypad(0);
	checkmoney();
	checkrange(0, 1, 1);
	checkforitem(1, 1, 0);
}
