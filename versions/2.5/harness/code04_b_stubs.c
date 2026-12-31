/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3
 * for Realmz 3.3 CODE 4 Unit B (combatchoice, 18,290 bytes).
 */

#include "realmz_globals.h"

typedef struct {
	long age;
	short tohit;
	char dodge;
	char missile;
	char pad0c;
	char traiter;
	char normattacks;
	char pad1a;
	char pad1b;
	char target;
	char numitems;
	char weaponsound;
	char pad2_10;
	char staminadice;
	char attackbonus;
	char magco;
	char position;
	char maglu;
	char pad3_16;
	char magst;
	char pad3[2];
	char st;
	char in;
	char wi;
	char de;
	char co;
	char lu;
	char ch;
	char movebonus;
	char ac;
	char magres;
	char damage;
	char race;
	char pad3c_b;
	char gender;
	char level;
	char pad3d;
	char movementmax;
	char pad3b_odd;
	char pad3b[7];
	char inbattle;
	unsigned short load;
	unsigned short loadmax;
	short stamina;
	short staminamax;
	short portrait;
	short iconid;
	short spellpoints;
	short spellpointsmax;
	long exp;
	char name[30];
	unsigned short money[3];
	char caste;
	char pad5c;
	char condition[40];
	char spellbook[7][12];
	char special[12];
	char toggle;
	char pad_f7;
	short nohands;
	short armor[20];
	short weaponnum;
	short missilenum;
	ItemSlot items[30];
	ScrollSlot scrollcase[5];
	char hasturned;
	char f1ef;
	char bleeding;
	char f1f1;
	char spec[14];
	char save[8];
} CharRec33;

typedef struct {
	MonsterRecord m;
	char pad_33[40];
} MonRec33;

/* Compact global definitions (under THINK C 5.0.1 32 KB data limit) */
char charnum;
char charselectnew;
char charselectold;
char charup;
char powerlevel;
char scribing;
char gQuit;
char castnum;
char size;
char spellrange;
char numoftar;
char targetnum;
char spellx;
char spelly;
char reply;
Boolean inspell;
char undead;
char killmon;
char deltax;
char lastdir;
char lightthresh;
short tempid;
Rect buttonrect;
Rect spellrect;
Rect itemRect;
Point point;
CIconHandle iconhand;
CCrsrHandle sword;
WindowPtr mainwin;
WindowPtr look;
RGBColor greycolor;
EventRecord gTheEvent;
CharRec33 c33[2];
MonRec33 mon33[2];
ItemRecord item;
unsigned char nummon;
char filename[256];
Str255 tempstr;
long fieldx, fieldy, templong;
short field[90][90];
char spellinfo[30];
char monpos33[100][2];
char pos[10][2];
char q33[112];
ControlHandle viewspellsbut;

/* CODE 4 Unit B specific globals */
ControlHandle gCurCtrl;
ControlHandle melee;
ControlHandle monsterbut;
ControlHandle showitems;
ControlHandle turn;
ControlHandle condition;
ControlHandle attacks;
ControlHandle campbut;
ControlHandle combatitem;
ControlHandle itemsbut;
ControlHandle castspellsbut;
ControlHandle charmainbut;
ControlHandle movelook;
short lastshown;
short infocombat;
char rotate;
char numenemy;
short itemused;
char target[7][2];
char range[112];
char track[112];
char enemy[10];
short poss;
char deltay;
short key;
char aimindex;
char oldspellx, oldspelly;
Rect showspell;
Rect spell;
Rect backrect;
Rect buttons;
Rect bigspellrect;
BitMap gmaps_bm;
MonRec33 monpick33;
Handle myMenuBar;
MenuHandle gSound;
MenuHandle gSpeed;
unsigned char land_solid_min, land_solid_max;

/* 3.3 globals */
char behind;
short poisoned;
short regenerate;
short incombat33;
char manualbandage;
char usescroll;
char summonid;
char suspended;
char noattackfriend;
char autoswitchmelee;
char quickcast_flag;
char scenario_md_num;
short gQuit33;
short undead33;
short inspell33;
short nummon33;
short scribing33;
short reply33;

/* Cross-segment and intra-segment stubs */
void pre_combatchoice(void) {}
void pan_before(void) {}
void combatinfo(short tempold) { (void)tempold; }
void combatupdate(short body) { (void)body; }
void combatupdate2(short body) { (void)body; }
void drawbody(short body, short force, short where) { (void)body; (void)force; (void)where; }
void drawbody1(short body) { (void)body; }
void dropitem(short who, short id, short num, short snd) { (void)who; (void)id; (void)num; (void)snd; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void sound(short id) { (void)id; }
void loaditem(short id) { (void)id; }
void loadspell2(short id) { (void)id; }
void in(void) {}
void out(void) {}
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void beast(short who, short mode) { (void)who; (void)mode; }
void centerstage(short dir) { (void)dir; }
void updatecontrols(void) {}
void showcondition(short a, short b, short mode) { (void)a; (void)b; (void)mode; }
void showcondition2(short who, short mode) { (void)who; (void)mode; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
short inwindow(short who) { (void)who; return 1; }
void centerfield(short x, short y) { (void)x; (void)y; }
short getscroll(void) { return 0; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void updatepictbox(short who, short mode) { (void)who; (void)mode; }
short Rand(short max) { (void)max; return 1; }
void killbody(short who) { (void)who; }
void showresults(short who, short a, short b) { (void)who; (void)a; (void)b; }
void spelleffect(short who) { (void)who; }
short tomissle(short who) { (void)who; return 0; }
void toweap(short who) { (void)who; }
short checkforenemy(short mode) { (void)mode; return 0; }
void warn(short code) { (void)code; }
short getrange(short who, short tr, short mode) { (void)who; (void)tr; (void)mode; return 0; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
short twixt(short val, short lo, short hi) { (void)val; (void)lo; (void)hi; return 0; }
void showspellinfo(void) {}
void finddxdy(short a, short b) { (void)a; (void)b; }
void cast(short n, short who) { (void)n; (void)who; }
void items(void) {}
short cancast(short who) { (void)who; return 0; }
void cleartarget(void) {}
void castspell(void) {}
void updatemain(short a, short b) { (void)a; (void)b; }
void updatecharshort(short who) { (void)who; }
void updatecharshort2(short who, short mode) { (void)who; (void)mode; }
void getfilename(char *name) { (void)name; }
void drawspell(void) {}
void resolvespell(void) {}
void updatespell(short mode) { (void)mode; }
short direction(double dx, double dy) { (void)dx; (void)dy; return 0; }
void showtargets(short mode) { (void)mode; }
void showrange(void) {}
short checkrange(short who, short x, short y) { (void)who; (void)x; (void)y; return 0; }
void combaterrors(short code) { (void)code; }
short cansee(short x1, short y1, short x2, short y2) { (void)x1; (void)y1; (void)x2; (void)y2; return 1; }
void missileset(double dx, double dy) { (void)dx; (void)dy; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void checkkeypad(short mode) { (void)mode; }
void updatearrow(short mode) { (void)mode; }
short question(short a, short b) { (void)a; (void)b; return 0; }
void bodyfield(short who) { (void)who; }
void updatelight(short who, short mode) { (void)who; (void)mode; }
void flee_helper(short mode) { (void)mode; }
void getup(short mode) { (void)mode; }
void getup0(void) {}
short getmovecost(short tile) { (void)tile; return 1; }
void collide(short who, short mode) { (void)who; (void)mode; }
void attack(short a, short b) { (void)a; (void)b; }
void pict(short id, Rect r) { (void)id; (void)r; }
void delay(short ticks) { (void)ticks; }
pascal void stub_NumToString(long n, Str255 s) { (void)n; (void)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

extern void combatchoice(void);

void main(void)
{
	combatchoice();
}
