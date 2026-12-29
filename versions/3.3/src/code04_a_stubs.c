/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3
 * for Realmz 3.3 CODE 4 Unit A (combat).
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
	char data[0x154];
	short messagebefore;
	short pad156;
	short pad158;
} BattleRecord;

typedef struct {
	char pad0;
	char caste;
	char pad2;
	char level;
	char pad4;
	char num;
	char pad6;
	char power;
} QuickSpellSlot;

/* Compact globals under 32 KB limit */
char charnum;
char charselectnew;
char indung;
char deltax;
char deltay;
long dunglevel;
long landlevel;
long fieldx, fieldy;
char filename[256];
RandLevelRecord randlevel;
Rect buttonrect;
RGBColor greycolor;
CCrsrHandle sword;
short t;
short itemHit;
char powerlevel;
char castcaste;
char castlevel;
char castnum;
char spellrange;
char targetnum;
char charup;
char killmon;
char spellinfo[30];
char pos[10][2];
char lightthresh;
Rect box;
char lastdir;
MenuHandle gSpellMenu;
Point point;
WindowPtr mainwin;
WindowPtr look;
EventRecord gTheEvent;
CharRecord c[2];
MonsterRecord33 monster33[2];
ItemRecord item;
Str255 tempstr;
short field[90][90];

/* CODE 4 Unit A specific globals */
char monsterup;
char tarindex;
char blankround;
char encountflag;
short battlenum;
BattleRecord battle;
char combatround;
char numenemy;
char suspended;
char combat_abort;
short incombat_s, inspell_s, monsterturn_s, has_action;
short nummon_s;
char track[112];
char range[112];
char target[40][2];
short monstercasting;
short monstercastblock;
short combat_flag_auto;
short thePart;
long menuChoice;
short key;
Rect lookrect;
Rect combatbtnrect;
ControlHandle theControl;
ControlHandle castspellsbut, btn_a3cc, btn_a3e4, btn_a3e8;
ControlHandle btn_turn, btn_weapon, btn_items;
MenuHandle gPartyMenu;
short ttt;
char delaywho;
long freemem;
char rotate;
char autocombat[10];
ControlHandle autoctrl[10];
WindowPtr win_3f58, win_4052;
DialogPtr dlg_4bca;
short quickspell;
QuickSpellSlot quickspells[6][10];
char lastspell[10][2];
short lastpower[10];
char quickcast_flag;
char char_casted[10];
char prevx, prevy;
short prevtile[10];
char party_fled;
char fled_flag;
char q33[112];
char monpos33[100][2];

/* Cross-segment stubs */
void getfilename(char *name) { (void)name; }
void scratch(short code) { (void)code; }
void playmusic(short mode, short track) { (void)mode; (void)track; }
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
void loadspell(short caste, short level, short num) { (void)caste; (void)level; (void)num; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
void combatupdate(short who) { (void)who; }
void combatupdate2(short who) { (void)who; }
void showspellinfo(void) {}
void resolvespell(void) {}
void cleartarget(void) {}
short getrange(short who, short traiter, short cannot) { (void)who; (void)traiter; (void)cannot; return 0; }
short countaoe(short a, short b) { (void)a; (void)b; return 0; }
void finddxdy(short who, short tar) { (void)who; (void)tar; }
void showtargets(short mode) { (void)mode; }
void castspell_anim(short num, short who) { (void)num; (void)who; }
short movemonster(void) { return 0; }
void combatinfo(short who) { (void)who; }
void drawbody(short who, short force, short where) { (void)who; (void)force; (void)where; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void bodyfield(short who) { (void)who; }
void updatelight(short who, short mode) { (void)who; (void)mode; }
void getup(short flag) { (void)flag; }
void warn(short id) { (void)id; }
void updatemain(short a, short b) { (void)a; (void)b; }
void centerfield(short x, short y) { (void)x; (void)y; }
void updatecontrols(void) {}
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void HandleMenuChoice(short mode) { (void)mode; }
void combatchoice(void) {}
void post_combatchoice(void) {}
short inwindow(short who) { (void)who; return 1; }
void checkkeypad(short mode) { (void)mode; }
void nexttarget(short dir) { (void)dir; }
void getchoice(short a, short b, short c) { (void)a; (void)b; (void)c; }
void showrange(void) {}
short choice2(short a, short b) { (void)a; (void)b; return 0; }
void checkparty(short mode) { (void)mode; }
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }
pascal void stub_NumToString(long n, Str255 s) { (void)n; (void)s; }

extern void combat(short suprise, short mode);

void main(void)
{
	combat(0, 0);
}
