/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3
 * for Realmz 1.2.2 CODE 4 unit B (11 functions, 10,964 bytes).
 */

#include "realmz_globals.h"

/* Compact global definitions (under THINK C 5.0.1 32 KB data limit) */
short font;
char charnum;
char indung;
char shopequip;
short tempid;
short temp;
short t;
short tt;
Rect itemRect;
Rect buttonrect;
Rect box;
Rect icon;
Rect infosmall;
char size;
char charup;
char reply;
Boolean inspell;
char lg;
char incombat;
char undead;
Point point;
short delayspeed;
char q[60];
char lightthresh;
char monpos[40][2];
char pos[10][2];
CIconHandle iconhand;
CCrsrHandle sword;
WindowPtr mainwin;
WindowPtr look;
RGBColor greycolor;
EventRecord gTheEvent;
CharRecord characterl;
CharRecord characterr;
CharRecord c[2];
MonsterRecord monster[2];
ItemRecord item;
unsigned char nummon;
Str255 tempstr;
char filename[256];
long lookx, looky, partyx, partyy, fieldx, fieldy;
short field[90][90];
short tempfield[1][90];
short shopitems[10];

/* CODE 4 specific globals */
char infocombat;
long oldtime;
short oldspeed;
long floorx, floory;
short mapshiftx, mapshifty;
short tile_road[1][3][3];
short tile_base[1][3][3];
short tile_spec1[1][3][3];
short tile_spec2[1][3][3];
unsigned char land_min_wall, land_max_wall;
unsigned char land_solid_max;
unsigned char land_base_lo, land_base_hi;
unsigned char land_rubble_lo, land_rubble_hi;
unsigned char land_tree_lo, land_tree_hi;
unsigned char land_spec_lo, land_spec_hi;
unsigned char land_pair[8][2];
char land_chance[8];
char land_tree_chance;
char land_tree_delta;
short battlenum;
short messageafter;
char numenemy;
char numfoes;
short howhard;
float hardscale;
char track[10];
MenuHandle gFile;
char lastshown;
Rect buttons;
Rect info;
ControlHandle melee;
ControlHandle combatitem;
ControlHandle gCurCtrl;
ControlHandle charitemsvert;
ControlHandle shopitemsvert;
ControlHandle shopbtn1;
ControlHandle shopbtn2;
short curControlValue;
char displaytag;
short gshopitem;
char cl, cr;
char shop;
short shopselection;
char skiptest, skip;
char shopflag;
char suspended;
Rect bodyrect;
BitMap **gthePixels_bm;
BitMap **gbuff1;

/* Cross-segment stubs */
void bodyground(short who, short mode) { (void)who; (void)mode; }
short twixt(short val, short lo, short hi) { (void)val; (void)lo; (void)hi; return 0; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
short Rand(short max) { (void)max; return 1; }
void getfilename(char *name) { (void)name; }
void scratch(short code) { (void)code; }
void placemonster(short x, short y, short num) { (void)x; (void)y; (void)num; }
void bodyfield(short who) { (void)who; }
void loaditem(short id) { (void)id; }
void movecalc(short who) { (void)who; }
void getbattleorder(short suprise) { (void)suprise; }
void updatelight(short who, short mode) { (void)who; (void)mode; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void centercombat(short x, short y) { (void)x; (void)y; }
void getup(short mode) { (void)mode; }
void string(short val) { (void)val; }
void pict(short id, Rect r) { (void)id; (void)r; }
void number(void) {}
void flashrange(short a, short b) { (void)a; (void)b; }
void upbutton(short mode) { (void)mode; }
short getselection(short id) { return id; }
void sound(short id) { (void)id; }
void removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; }
void compactheap(void) {}
void ploticon(short id) { (void)id; }
void showcharge2(short ch) { (void)ch; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void handleshopevent(short key) { (void)key; }
void updatemain(short mode) { (void)mode; }
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

/* Unit B functions in CODE 2 */
extern void combatinfo(short tempold);
extern short checkdelay();
extern void combatmap(void);
extern short combatsetup(short mode, short suprise, short combatmode);
extern void combatupdate(short body);
extern void combatupdate2();
extern void compactitems();
extern void delay(short timedelay);
extern void Display(void);
extern void drawbody();
extern void dropitem();

void main(void)
{
	combatinfo(0);
	checkdelay(1);
	combatmap();
	combatsetup(0, 0, 0);
	combatupdate(0);
	combatupdate2(0);
	compactitems(0);
	delay(1);
	Display();
	drawbody(0, 0, 0);
	dropitem(0, 1, 0, 0);
}
