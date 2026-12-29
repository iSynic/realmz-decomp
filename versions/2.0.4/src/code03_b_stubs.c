/*
 * Cross-segment stubs and globals for Realmz 2.0.4 CODE 3 Unit B (10 funcs).
 */

#include "realmz_globals.h"

/* Realmz 2.0.4 MonsterRecord is 210 bytes (0xD2), extending 1.2.2's 170-byte struct. */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[10];      /* +0x0C .. +0x15 */
	char attacks[6][4];    /* +0x16 .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short pad64[2];        /* +0x64 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4_a;           /* +0x75 */
	char pad4_b;           /* +0x76 */
	char pad4_c;           /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char pad6[45];         /* +0xA5 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

short font;
char killparty, charnum, charselectnew, incamp, indung, editon;
char tarindex, spellx, spelly;
short flashflag, reply_s, incombat_s, inspell_s, first_s;
char gStop, powerlevel, spellrange, charup, lightthresh, deltax, deltay;
char inboat, cl, cr, displaytag, shop, skip;
char monsterup, behind, attackloop;
char keypad_flag_a947, keypad_flag_a89f;
char dung_flag_95d4, dung_flag_98c8, secret_abort_98c9, party_icon_9927;
short t, temp, itemType, itemHit, ttt, key;
short partycondition[20];
long moneypool[3];
long lookx, looky, partyx, partyy, fieldx, fieldy, templong, floorx, floory;
double currange;
char q[60];
char pos[10][2];
char monpos[40][2];
char trace[3][60];
char enemy[12];
WindowPtr mainwin, look, gshop, otherwin_a43c;
Rect lookrect, chr, icon;
Point point;
CIconHandle iconhand;
PixMapHandle gthePixels;
BitMap **gbuff1, **gbuff2;
BitMap maskbits;
RGBColor greycolor;
ControlHandle theControl, rightarrow, leftarrow, shopitemsvert, charitemsvert;
ControlHandle rightcharacter, leftcharacter, charmainbut, movelook, shopctl_f17e;
ControlHandle btn_a3ac, btn_a3bc, btn_a3c0, btn_a3c4, btn_a3cc, btn_a3d0;
ControlHandle btn_a3e4, btn_a3e8, btn_a3ec, btn_a3f0;
MapRecord themap;
RandLevelRecord randlevel;
CharRecord characterl, characterr;
CharRecord c[2];
MonsterRecord204 monster204[2];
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
void fastplot(short id, Rect r, short mode, short buf) { (void)id; (void)r; (void)mode; (void)buf; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void Display(short mode) { (void)mode; }
short attack(short who, short tar) { (void)who; (void)tar; return 0; }
short attack2(short who, short tar, short loop) { (void)who; (void)tar; (void)loop; return 0; }
short Rand(short max) { (void)max; return 1; }
void timeclick(short ticks, short flag) { (void)ticks; (void)flag; }
void flashmessage(Str255 msg, short x, short y, short delay) { (void)msg; (void)x; (void)y; (void)delay; }

extern void centerpict(void);
extern void nexttarget();
extern void change(short play, short mode);
extern short checkforenemy();
extern short checkforsecret();
extern short checkfortype();
extern void checkkeypad(void);
extern void checkmoney(void);
extern Boolean checkrange();
extern short checkforitem();

void main(void)
{
	centerpict();
	nexttarget(1);
	change(0, 0);
	checkforenemy(0);
	checkforsecret(0);
	checkfortype(0, 1, 1);
	checkkeypad();
	checkmoney();
	checkrange(0, 1, 1);
	checkforitem(1, 1, 0);
}
