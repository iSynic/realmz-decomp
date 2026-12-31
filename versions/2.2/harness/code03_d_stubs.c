/*
 * Cross-segment stubs and globals for Realmz 2.0.4 CODE 3 Unit D (combat).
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
} MonsterRecord204;

char charnum, indung, powerlevel, spellrange, charup, lightthresh, targetnum;
char monsterup, tarindex, blankround, encountflag, combatround, numenemy;
char suspended, monstercasting, monstercastblock, combat_flag_2242;
char delaywho, lastdir, killmon, combat_abort_98c9;
unsigned char nummon;
short incombat_s, inspell_s, monsterturn_s, has_action_99b8;
short t, ttt, key, battlenum, thePart;
long fieldx, fieldy, landlevel, dunglevel, menuChoice, templong;
char q[60];
char pos[10][2];
char monpos[40][2];
char target[40][2];
char track[60];
char range[62];
char spellinfo[30];
char filename[256];
WindowPtr mainwin, look;
Rect lookrect, buttonrect, combatbtnrect;
Point point;
RGBColor greycolor;
CCrsrHandle sword;
MenuHandle gSpellMenu, gPartyMenu;
EventRecord gTheEvent;
ControlHandle theControl, castspellsbut, btn_a3cc, btn_a3e4, btn_a3e8;
RandLevelRecord randlevel;
struct { char data[0x154]; short messagebefore; short pad156; short pad158; } battle;
CharRecord c[2];
MonsterRecord204 monster204[2];
ItemRecord item;

void getfilename(char *name) { (void)name; }
void scratch(void) {}
void textbox(short a, short b, short c, short d, short e) { (void)a; (void)b; (void)c; (void)d; (void)e; }
void updatepictbox(short who, short flag) { (void)who; (void)flag; }
void flashmessage5(char *msg, short x, short y, short flag, short delay) { (void)msg; (void)x; (void)y; (void)flag; (void)delay; }
void saveland(long level) { (void)level; }
void loadpixmap(short id) { (void)id; }
void sound(short id) { (void)id; }
void updatefat(short a, short b, short c) { (void)a; (void)b; (void)c; }
void combatmap(void) {}
void combatsetup(short a, short suprise, short mode) { (void)a; (void)suprise; (void)mode; }
void loadland(long level, short mode) { (void)level; (void)mode; }
void updatearrow(short mode) { (void)mode; }
short Rand(short max) { (void)max; return 1; }
short checkforenemy(short code) { (void)code; return 0; }
void loaditem(short id) { (void)id; }
void loadspell2(short id) { (void)id; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
void combatupdate2(short who) { (void)who; }
void showspellinfo(void) {}
void resolvespell(void) {}
void cleartarget(void) {}
short getrange(short who, short traiter, short cannot) { (void)who; (void)traiter; (void)cannot; return 0; }
void tomissle(short who, short tar) { (void)who; (void)tar; }
void showtargets(short mode) { (void)mode; }
void castspell_anim(short num, short who) { (void)num; (void)who; }
short movemonster(void) { return 0; }
void combatinfo(short who) { (void)who; }
void getup(short flag) { (void)flag; }
void warn(short id) { (void)id; }
void updatemain(short a, short b) { (void)a; (void)b; }
void centerfield(short x, short y) { (void)x; (void)y; }
void updatecontrols(void) {}
void downbutton(short mode) { (void)mode; }
void upbutton1(short mode) { (void)mode; }
void viewcharacter(short who) { (void)who; }
void HandleMenuChoice(short mode) { (void)mode; }
void combataction(void) {}
short checkcombatend(short who) { (void)who; return 0; }
void checkkeypad(void) {}
void nexttarget(short dir) { (void)dir; }
void getchoice(short a, short b, short c) { (void)a; (void)b; (void)c; }
void showrange(void) {}
void usecombatitem(short who) { (void)who; }

extern void combat(short suprise, short mode);

void main(void)
{
	combat(0, 0);
}
