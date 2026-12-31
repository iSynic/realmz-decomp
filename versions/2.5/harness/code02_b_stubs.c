/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 3.3 CODE 2b (updatebootymoney, booty, checkpirate, checkpiratename, registergame).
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
	char pad6[6];
	char monname[40];
} MonsterRec33;

/* Compact belowA5 globals (< 32 KB total) */
CharRecord c[2];
MonsterRec33 monster33[2];
WindowPtr bootywindow, look, mat, splash_win_33;
RGBColor cyancolor, greycolor, yellowcolor_33;
long moneypool[3];
Str255 tempstr;
short font, temp, tt;
char charselectnew;
Rect buttonrect, backrect, splash_rect_33;
short incombat_33, reply_33;
char blankround_33, inbooty_33;
short numdropped_33;
short dropped_items_33[20];
PixPatHandle myPixPat;
char hide;
long templong, menuChoice;
char charnum;
unsigned char nummon;
char select[10];
char killparty;
CCrsrHandle sword;
Point point;
short partycondition[20];
ItemRecord item;
CharRecord characterl;
ControlHandle gCurCtrl;
typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char phase;
	char pad10;
	char pad11;
	char active;
	char pad13;
} SpellField33;
SpellField33 spellfield33[20];
MenuHandle gFile, gSpellMenu, gMenu2216, gScenMenu_33;
Handle copywright;
short treasure_items[20];
short treasure_exp, treasure_gold, treasure_gems, treasure_jew;
long totalexp;
float hardpercent, percent;
char numfoes;
CIconHandle showmagic, iconhand;
short messageafter, thePart;
char forgettreasure;
PicHandle grey, marker;
BitMap **gbuff2;
char needupdate;
EventRecord gTheEvent;

long reg_serial_33, reg_check_33, reg_num_33;
long scen_key1_33, scen_key2_33;
short scen_num_33;
char reg_flag_33, reg_status_33;
char gotword_33[40], regname_33[40];
char filename_33[256];
FILE *fp_global_33;

/* Cross-segment stubs */
void pict(short id, Rect r) { (void)id; (void)r; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_StringToNum(Str255 theString, long *theNum) { (void)theString; (void)theNum; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
short check_43a(short tile, short a, short b) { (void)tile; (void)a; (void)b; return 0; }
void sound(short id) { (void)id; }
void warn(short id) { (void)id; }
short Rand(short max) { (void)max; return 1; }
void do_equip(void) {}
void textbox(short a, short b, ...) { (void)a; (void)b; }
void loaddark(short n) { (void)n; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
void loaditem(short id) { (void)id; }
void updatechar(short who, short m) { (void)who; (void)m; }
void updatepictbox(short who, short m) { (void)who; (void)m; }
void updatebooty(short who) { (void)who; }
void string(short val) { (void)val; }
short question(short id) { (void)id; return 0; }
short levelup(short who, short m) { (void)who; (void)m; return 1; }
short checkdead(void) { return 0; }
void killchar(short who) { (void)who; }
void getexp(short lvl, short caste, short who) { (void)lvl; (void)caste; (void)who; }
void Spellselect(short m) { (void)m; }
void pool(void) {}
void share(void) {}
void flashmessage(char *msg, short x, short y, short a, short b) {
	(void)msg; (void)x; (void)y; (void)a; (void)b;
}
void movecalc(short who) { (void)who; }
short checkforitem(short id, short a, short b) { (void)id; (void)a; (void)b; return 0; }
void showiteminfo(short id, short ident, short charge, short mode) {
	(void)id; (void)ident; (void)charge; (void)mode;
}
void save_prefs_a(void) {}
short save_prefs_b(short mode) { (void)mode; return 0; }
void scratch2(short code) { (void)code; }
void getword(void) {}
void makepath(char *name) { (void)name; }
void save_game_prompt(void) {}
void redraw_splash(short mode) { (void)mode; }

extern void updatebootymoney(Rect r1, Rect r2);
extern void booty();
extern void checkpirate(long serial);
extern void checkpiratename(void);
extern short registergame(short mode);

void main(void)
{
	Rect r;
	updatebootymoney(r, r);
	booty(0);
	checkpirate(0L);
	checkpiratename();
	registergame(0);
}
