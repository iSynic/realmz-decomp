/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 3.3 CODE 9 (0xA0090000, 16,624 bytes, 28 functions).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) monster record in Realmz 2.0.4 / 3.3 */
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
	char pad6[6];          /* +0xA4 .. +0xA9 */
	char name[40];         /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

char indung;
char charnum;
char charselectnew;
char swapchar;
char door[4000];
short field[90][90];
RandLevelRecord randlevel;
long moneypool[3];
DialogPtr gCurrent;
WindowPtr mainwin, look;
short t, tt, temp, itemType, itemHit, tempselection;
char incombat;
Handle itemHandle;
Rect itemRect, maprect, resultrect, icon;
Str255 tempstr;
CharRecord characterl;
CharRecord c[2];
MonsterRecord204 monster204[2];
ItemRecord item;
long fieldx, fieldy;
SpellField spellfield[20];
unsigned char f70e_a, f70f_b;
unsigned char nummon;
char charup;
RGBColor cyancolor;
RGBColor greycolor;
RGBColor greencolor;
EventRecord gTheEvent;
char inshop, logloaded, cl, cr, flag_2240;
Handle gShopMenuBar;
WindowPtr gshop;
short font, font2, var_20ee;
long landlevel, dunglevel, x;
short currentscenario;
float percent;
char deltax;
char tyme[18];
char note_buf204[0x10C];
char dotime_buf[0x28];
char extra_save_a9d2[10];
char treasure_buf[0x76];
char enc_buf[0x6A];
char enc2_buf[0xA0];
char str_buf[9][256];
DialogPtr background;
MenuHandle gSpellMenu, gMenu2216, gGame;
char flag_3343;
short partycondition[20];
char map_e808[10], map_e812[10];
char filename[256];
char logdata[3002];
char lastspell[6][2];
long reclevel[5];
long templong, lookx, looky;
char quest[128];
short fat;
char campavail, editon, killparty, incamp, canshop;
Boolean inspell;
ControlHandle gCurCtrl;
ControlHandle ctrl_f17e;
ControlHandle ctrl_2182, ctrl_2186, ctrl_21be, ctrl_21c2, ctrl_217a, ctrl_217e;
ControlHandle ctrl_213a, ctrl_213e, ctrl_2146, ctrl_2142, ctrl_21ba, ctrl_2192, ctrl_21b6;
ControlHandle ctrl_214e, ctrl_2152, ctrl_2156, ctrl_215e, ctrl_215a;
char pos[10][2];
char monpos[40][2];
char orderlist[10];

char rec1_0b38[0x6A];
char rec2_0b38[0xA0];
unsigned char f712_a, f712_b, f714_a, f714_b, f716_a, f716_b, f718_a, f718_b;
char f721_off;
char flag_e74c, flag_e74d;
char *buf_ed1c;
Str255 versionstr;
char demodata[40];

/* 2.0.4 / 3.3 additional globals */
short leftshift, topshift;
short inspell204;
char soundoff;
char numhandles_a49b;
short didattack;
Rect buttonrect;
WindowPtr mat;
DialogPtr dummy_dlg;
DialogPtr about_dlg;
short thePart;
long menuChoice;
char reply;
Point point;
char hide;
char inswap, inbooty, initems, intemple, inscroll;
DialogPtr gswap, templewindow, spellwindow, scroll;
WindowPtr bootywindow, itemswindow;
CCrsrHandle sword, mouse;
BitMap **gbuff2;
BitMap screenBits;
GrafPtr thePort;
PicHandle picLightYellow;

/* Realmz 3.3 additional globals */
char seen[2][90];
Rect charrects[2][10];
char flag_5198;
long pool_add[3];
long regnum, regserial;
char flag_3c71;
char flag_50e5;
char flag_67d2;
char flag_07c1, flag_07cc;
short var_56a6[2];
char var_5196[0x1e];
char var_51ba[4];
char var_07d8[0x28];
char var_3560[6];
char var_081c[4];
char var_41da[0x28];
char spellmask[2][7][7];
PixPatHandle backpat, whitepat;
char regname_buf[40];
FILE *reg_fp;
short spell_caste_idx, spell_lvl_idx, spell_num_idx;
char var_51a8;
short var_3b48;
PicHandle picLightYellow2;

pascal void stub_StringToNum(Str255 theString, long *theNum);
pascal void stub_StringToNum(Str255 theString, long *theNum) { (void)theString; (void)theNum; }
pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void delay(short ticks);
void updatemain(short a, short b);
void saveback(void);
void reg_helper_seg07(short mode);
void scratch(short code);
short check_43a(short who, short a, short b);
void string(short val);
void sound(short id);
void textmsg(short a, short b, short c, short d);
void getorder(short a, short b, short c);
void drawparty(short mode);
void updatecontrols(void);
void movecalc(short who);
void ploticon3(short id, Rect r);
void loaditem(short id);
short getitemstr(short id);
void fastplot(short tile, Rect r, short a, short b);
void stub_seg04_084(short who, short a, short b);
void stub_2b2(short who);
void pict(short id, Rect r);
void stub_222(long v);
short removeitem(short who, short slot, short a, short b);
short wear(short who, short slot, short mode);
void updatecharshort(short who, short mode);
void stub_2aa(short who);
void stub_0aa(short who);
void savelog(short mode, char *s);
short fileprep(short mode);
void centerpict(short mode);
void flashmessage(char *msg, short x, short y, short a, short b);
void setfiletype(char *name, char *type);
void loadland(long lvl, short mode);
void loadpixmap(void);
void getfilename(char *name);
void stub_seg15_048(short v);
void dispose_handle_idx(short idx);
short shop_choice(short key);
void stub_badmount(Point pt, long msg);
void stub_seg05_061(void);
void stub_seg11_197(long val);
short getselection(short id);
void textbox(short a, short b, short c, short d, Rect r);
void ploticon2(short id);
void stub_seg11_175(short code);
short checkscenario_file(char *name, short mode);
void stub_seg12_219(void);
void stub_seg15_286(short vref, char *volname, short *vref2, long *freebytes);
void loadspell(short id);
short item_icon_lookup(short iconid, short ident);
void stub_seg14_262(void);
void stub_seg14_263(void);
void stub_seg14_264(void);
short stub_seg14_265(short mode);
void stub_seg14_266(void);
void stub_seg02_015(long val);

void delay(short ticks) { (void)ticks; }
void updatemain(short a, short b) { (void)a; (void)b; }
void saveback(void) {}
void reg_helper_seg07(short mode) { (void)mode; }
void scratch(short code) { (void)code; }
short check_43a(short who, short a, short b) { (void)who; (void)a; (void)b; return 0; }
void string(short val) { (void)val; }
void sound(short id) { (void)id; }
void textmsg(short a, short b, short c, short d) { (void)a; (void)b; (void)c; (void)d; }
void getorder(short a, short b, short c) { (void)a; (void)b; (void)c; }
void drawparty(short mode) { (void)mode; }
void updatecontrols(void) {}
void movecalc(short who) { (void)who; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void loaditem(short id) { (void)id; }
short getitemstr(short id) { return id; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void stub_seg04_084(short who, short a, short b) { (void)who; (void)a; (void)b; }
void stub_2b2(short who) { (void)who; }
void pict(short id, Rect r) { (void)id; (void)r; }
void stub_222(long v) { (void)v; }
short removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; return 0; }
short wear(short who, short slot, short mode) { (void)who; (void)slot; (void)mode; return 0; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
void stub_2aa(short who) { (void)who; }
void stub_0aa(short who) { (void)who; }
void savelog(short mode, char *s) { (void)mode; (void)s; }
short fileprep(short mode) { return mode; }
void centerpict(short mode) { (void)mode; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void setfiletype(char *name, char *type) { (void)name; (void)type; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
void loadpixmap(void) {}
void getfilename(char *name) { (void)name; }
void stub_seg15_048(short v) { (void)v; }
void dispose_handle_idx(short idx) { (void)idx; }
short shop_choice(short key) { (void)key; return 0; }
void stub_badmount(Point pt, long msg) { (void)pt; (void)msg; }
void stub_seg05_061(void) {}
void stub_seg11_197(long val) { (void)val; }
short getselection(short id) { return id; }
void textbox(short a, short b, short c, short d, Rect r) { (void)a; (void)b; (void)c; (void)d; (void)r; }
void ploticon2(short id) { (void)id; }
void stub_seg11_175(short code) { (void)code; }
short checkscenario_file(char *name, short mode) { (void)name; (void)mode; return 0; }
void stub_seg12_219(void) {}
void stub_seg15_286(short vref, char *volname, short *vref2, long *freebytes) { (void)vref; (void)volname; (void)vref2; (void)freebytes; }
void loadspell(short id) { (void)id; }
short item_icon_lookup(short iconid, short ident) { (void)iconid; (void)ident; return 0; }
void stub_seg14_262(void) {}
void stub_seg14_263(void) {}
void stub_seg14_264(void) {}
short stub_seg14_265(short mode) { (void)mode; return 0; }
void stub_seg14_266(void) {}
void stub_seg02_015(long val) { (void)val; }

extern void savegame(short mode);
extern short saveland(long num);
extern short direction();
extern void order(void);
extern void save_0b38(short id, short mode);
extern short shoploop(short mode);
extern void initscenario(void);
extern void dividemoney(void);
extern short Rand(short max);
extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern short seg09_15ae(short who);
extern void scatter();
extern short checkdemo(void);
extern void shareware(void);
extern short checkscenarios(void);
extern void showcharge2(short ch, short ident);
extern short showpartyinfo();
extern void showmoninfo();
extern void showresult(short target, short iconid, short val);
extern void seg09_2396(short id);
extern void openshop(short mode);
extern void showspecial(void);
extern void iteminfo(short id, short ident, short charge, short flag);
extern void drawspellfields(void);
extern void showtargets(void);
extern void warn(short str);

void main(void)
{
	savegame(0);
	saveland(0);
	direction(1.0, 1.0);
	order();
	save_0b38(0, 1);
	shoploop(0);
	initscenario();
	dividemoney();
	Rand(6);
	DialogNumLong(1, 0);
	DialogNum(1, 0);
	DialogStr(1, "\p");
	seg09_15ae(0);
	scatter(0, 0, 0);
	checkdemo();
	shareware();
	checkscenarios();
	showcharge2(1, 1);
	showpartyinfo(0, 0, 0);
	showmoninfo(10, 0);
	showresult(0, 162, 5);
	seg09_2396(0);
	openshop(0);
	showspecial();
	iteminfo(1, 1, 1, 0);
	drawspellfields();
	showtargets();
	warn(1);
}
