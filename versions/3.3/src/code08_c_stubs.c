/*
 * Cross-segment stubs, globals, and entry point for Realmz 3.3 CODE 8 Part C
 * (pickrace, reduce, pickclass, removeitem, resist, resolvespell).
 */

#define nummon _old_nummon
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define field _unused_field_decl
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#include "realmz_globals.h"
#undef nummon
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef field
#undef MonsterRecord
#undef monster

/* 210-byte (0xD2) monster record in Realmz 3.3 */
typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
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
	short underneath[2][2];
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[46];
} MonsterRecord;

typedef struct {
	short castcaste;
	short castlevel;
	short castnum;
	short powerlevel;
	char pad[72];
} LastSpellSlot;

long fieldx, fieldy;
MonsterRecord monster[2];
MonsterRecord char_extra[2];
short field[2][90];
short char_ground[10];
LastSpellSlot lastspell[2];
short itemType;
CharRecord c[2];
CharRecord characterl;
char charnum;
ItemRecord item;
Str255 tempstr;
short font, itemHit;
Handle itemHandle;
Rect itemRect, buttonrect;
short gStop, incombat, inspell, reply;
WindowPtr look, mainwin;
DialogPtr background, gGeneration;
short t, tt, temp;
char charselectnew, indung, incamp;
char killparty, killmon, numenemy;
short partycondition[20];
short damage, regenerate, poisoned, ttt, duration, adjdam, canundo;
char spellinfo[30];
char q[60];
char lightthresh;
char select[10];
char charup, monsterup, powerlevel, castcaste, castlevel, castnum;
ControlHandle torch;
RGBColor greycolor;
PixPatHandle gBackPat;
char track[110];
char target[20][2];
char pos[10][2];
short nummon, loop, curControlValue;
Rect textrect;
char targetnum;
GrafPtr thePort;
short GlobalLeft, GlobalTop;
PicHandle picButton, picLightRed, picLightYellow, picLightGreen;
char levitate_flag, levitate_redraw, traitorcount;

pascal void stub_GetIndString(Str255 s, short id, short idx);
pascal void stub_GetIndString(Str255 s, short id, short idx) { (void)s; (void)id; (void)idx; }

void sound(short id);
void drawmap(short mode);
void downbutton(short mode);
void upbutton(short mode);
void loaddark(short level);
void centerpict(short mode);
void updatetorch(void);
void heal(short who, short howmuch, short show);
void showresults(short tar, short special, short from);
void showresults2(short tar, short special);
void updatecharshort(short who, short forcebox);
void killbody(short who, short mode);
void flashmessage(Str255 msg, short x, short y, short dur, short snd);
void warn(short id);
void loaditem(short id);
void movecalc(short who);
short Rand(short range);
void delay(short ticks);
short randrange(short low, short high);
short checkforitem(short id, short usecharge, short who);
void spelleffect(short who);
void bodyground(short body, short where);
void bodyfield(short body);
void centerfield(short x, short y);
void cleartarget(void);
void combatupdate2(short body);
short savevs(short which, short who);
short spelllist(short who, short special);
void ploticon3(short id, Rect r);
short checksolid(short tile);

void sound(short id) { (void)id; }
void drawmap(short mode) { (void)mode; }
void downbutton(short mode) { (void)mode; }
void upbutton(short mode) { (void)mode; }
void loaddark(short level) { (void)level; }
void centerpict(short mode) { (void)mode; }
void updatetorch(void) {}
void heal(short who, short howmuch, short show) { (void)who; (void)howmuch; (void)show; }
void showresults(short tar, short special, short from) { (void)tar; (void)special; (void)from; }
void showresults2(short tar, short special) { (void)tar; (void)special; }
void updatecharshort(short who, short forcebox) { (void)who; (void)forcebox; }
void killbody(short who, short mode) { (void)who; (void)mode; }
void flashmessage(Str255 msg, short x, short y, short dur, short snd) { (void)msg; (void)x; (void)y; (void)dur; (void)snd; }
void warn(short id) { (void)id; }
void loaditem(short id) { (void)id; }
void movecalc(short who) { (void)who; }
short Rand(short range) { return range; }
void delay(short ticks) { (void)ticks; }
short randrange(short low, short high) { (void)high; return low; }
short checkforitem(short id, short usecharge, short who) { (void)usecharge; (void)who; return id; }
void spelleffect(short who) { (void)who; }
void bodyground(short body, short where) { (void)body; (void)where; }
void bodyfield(short body) { (void)body; }
void centerfield(short x, short y) { (void)x; (void)y; }
void cleartarget(void) {}
void combatupdate2(short body) { (void)body; }
short savevs(short which, short who) { (void)which; return who; }
short spelllist(short who, short special) { (void)special; return who; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
short checksolid(short tile) { return tile; }

extern void pickrace(void);
extern void reduce(void);
extern void pickclass(void);
extern short removeitem();
extern short resist();
extern short resolvespell(void);

void main(void)
{
	pickrace();
	reduce();
	pickclass();
	removeitem(0, 0, 0, 0);
	resist(0);
	resolvespell();
}
