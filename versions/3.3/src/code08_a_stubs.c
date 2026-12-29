/*
 * Cross-segment stubs, globals, and entry point for Realmz 3.3 CODE 8 Part A
 * (movemonster, Name, newcharacter, number, partyselect).
 */

#define nummon _old_nummon
#define initems _old_initems
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define field _unused_field_decl
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#define SpellField _old_SpellField
#define spellfield _old_spellfield
#include "realmz_globals.h"
#undef nummon
#undef initems
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef field
#undef MonsterRecord
#undef monster
#undef SpellField
#undef spellfield

/* 210-byte (0xD2) monster record in Realmz 3.3 */
typedef struct {
	unsigned char pad0_0;  /* +0x00 */
	char pad0_1;           /* +0x01 */
	unsigned char pad0_2;  /* +0x02 */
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
	short underneath[2][2];/* +0x6C .. +0x73 */
	char target;           /* +0x74 */
	char pad4_a;           /* +0x75 */
	char pad4_b;           /* +0x76 */
	char pad4_c;           /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char pad6[46];         /* +0xA4 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord;

long fieldx, fieldy;
char size;
MonsterRecord monster[2];
short field[2][90];
char filename[256];
short itemType;
CharRecord c[2];
CharRecord characterl, characterr;
ItemRecord item;
char charnum;
Str255 tempstr;
short font, defaultfont, itemHit;
Handle itemHandle;
Rect itemRect, buttonrect;
short gStop, incombat, inspell, reply;
CCrsrHandle mouse, sword;
WindowPtr look, mainwin;
DialogPtr gGeneration, party, gCurrent;
MenuHandle gGame;
short t, tt, temp, damage, delayspeed;
char charselectnew;
char killparty, killmon, numenemy, demo;
char monsterup, deltax, deltay;
char q[60];
char lightthresh;
char pos[10][2];
char monpos[40][2];
PicHandle picLightGreen, picLightYellow, marker, grey;
RGBColor greycolor;
PixPatHandle gBackPat;
short GlobalLeft, GlobalTop;
short currentscenario, howhard;
char speedmode;
long reclevel, maxlevel;
float hardpercent, percent;
char demodata[40];
char needdungeonupdate;
FInfo fileinfo;
unsigned char f710_base, f70f_solid, f70d_solid2;
char name_extra_str[40];
GrafPtr thePort;

pascal OSErr stub_GetFInfo(Str255 name, short vRefNum, FInfo *fndrInfo);
pascal OSErr stub_GetFInfo(Str255 name, short vRefNum, FInfo *fndrInfo) { (void)name; (void)vRefNum; (void)fndrInfo; return 0; }
unsigned char *stub_CtoPstr(char *s);
char *stub_PtoCstr(unsigned char *s);
char *stub_strncat(char *d, char *s, short n);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
char *stub_strncat(char *d, char *s, short n) { (void)s; (void)n; return d; }

void scratch(short err);
void movecalc(short who);
void sound(short id);
void loaditem(short id);
void string(short n);
void delay(short ticks);
void getfilename(char *name);
void downbutton(short mode);
short doreg(void);
void pict(short id, Rect r);
void shortupdate(short mode);
void DialogNum(short item, short num);
void DialogNumLong(short item, long num);
void DialogStr(short item, Str255 str);
void flashmessage(Str255 msg, short x, short y, short dur, short snd);
void warn(short id);
void viewcharacter(short who, short mode);
void savecharacter(short who, short mode);
short GetDialogNum(short item);
void updatechar(short who, short mode);
short Rand(short range);
short randrange(short low, short high);
short yesno(short id);
void checkforenemy(short mode);
void bodyground(short who, short mode);
void bodyfield(short who);
void placemonster(short x, short y, short who);
void drawbody(short who, short a, short b);
void collide(short who, short mode);
void centerfield(short x, short y);
char getmovecost(short tile);
void shift(short x, short y, short target);
void ploticon3(short id, Rect r);
void plotportrait(short id, Rect r, short caste);
void setfiletype(char *path, char *type);
void getexp(short level, short caste, short who);
void strength(short st);
void addspells(short a, short b);
void updatespec(short caste, short mode);
void levelup(short who, short mode);
void ShowStats(void);
void showspecial(void);
void addcharlist(char *name, short level);
void deletechar(char *name, short mode);
void saveprefs(void);

void scratch(short err) { (void)err; }
void movecalc(short who) { (void)who; }
void sound(short id) { (void)id; }
void loaditem(short id) { (void)id; }
void string(short n) { (void)n; }
void delay(short ticks) { (void)ticks; }
void getfilename(char *name) { (void)name; }
void downbutton(short mode) { (void)mode; }
short doreg(void) { return 0; }
void pict(short id, Rect r) { (void)id; (void)r; }
void shortupdate(short mode) { (void)mode; }
void DialogNum(short item, short num) { (void)item; (void)num; }
void DialogNumLong(short item, long num) { (void)item; (void)num; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void flashmessage(Str255 msg, short x, short y, short dur, short snd) { (void)msg; (void)x; (void)y; (void)dur; (void)snd; }
void warn(short id) { (void)id; }
void viewcharacter(short who, short mode) { (void)who; (void)mode; }
void savecharacter(short who, short mode) { (void)who; (void)mode; }
short GetDialogNum(short item) { return item; }
void updatechar(short who, short mode) { (void)who; (void)mode; }
short Rand(short range) { return range; }
short randrange(short low, short high) { (void)high; return low; }
short yesno(short id) { return id; }
void checkforenemy(short mode) { (void)mode; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void bodyfield(short who) { (void)who; }
void placemonster(short x, short y, short who) { (void)x; (void)y; (void)who; }
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }
void collide(short who, short mode) { (void)who; (void)mode; }
void centerfield(short x, short y) { (void)x; (void)y; }
char getmovecost(short tile) { return (char)tile; }
void shift(short x, short y, short target) { (void)x; (void)y; (void)target; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void setfiletype(char *path, char *type) { (void)path; (void)type; }
void getexp(short level, short caste, short who) { (void)level; (void)caste; (void)who; }
void strength(short st) { (void)st; }
void addspells(short a, short b) { (void)a; (void)b; }
void updatespec(short caste, short mode) { (void)caste; (void)mode; }
void levelup(short who, short mode) { (void)who; (void)mode; }
void ShowStats(void) {}
void showspecial(void) {}
void addcharlist(char *name, short level) { (void)name; (void)level; }
void deletechar(char *name, short mode) { (void)name; (void)mode; }
void saveprefs(void) {}

extern short movemonster(void);
extern short Name(short mode);
extern void newcharacter(register short level);
extern void partyselect(short mode);

void main(void)
{
	movemonster();
	Name(0);
	newcharacter(1);
	partyselect(0);
}
