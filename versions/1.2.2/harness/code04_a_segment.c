/*
* Realmz 1.2.2 - CODE 4 unit A (combatchoice, 0xA0040184, 14,094 bytes)
*
* Main combat action dispatcher: handles melee/missile toggle, character/monster
* info buttons, turning undead, auto-bandage/AI movement, wand/scroll/item use,
* spell targeting loop, portrait selection, fleeing, swapping, and melee attacks.
*/
#include "realmz_globals.h"
#define NIL 0L
/* Extra CODE 4 unit A globals (defined in code04_a_stubs.c) */
extern ControlHandle gCurCtrl;
extern ControlHandle melee;
extern ControlHandle monsterbut;
extern ControlHandle showitems;
extern ControlHandle turn;
extern ControlHandle condition;
extern ControlHandle attacks;
extern ControlHandle campbut;
extern ControlHandle combatitem;
extern ControlHandle itemsbut;
extern ControlHandle castspellsbut;
extern ControlHandle charmainbut;
extern ControlHandle movelook;
extern char lastshown;
extern char infocombat;
extern char rotate;
extern char numenemy;
extern short itemused;
extern char target[7][2];
extern char range[60];
extern char track[60];
extern char enemy[10];
extern char poss;
extern char deltay;
extern short key;
extern char aimindex;
extern char oldspellx, oldspelly;
extern Rect showspell;
extern Rect spell;
extern Rect backrect;
extern Rect buttons;
extern Rect bigspellrect;
extern BitMap gmaps_bm;
extern MonsterRecord monpick;
extern Handle myMenuBar;
extern MenuHandle gSound;
extern MenuHandle gSpeed;
extern unsigned char land_solid_min, land_solid_max;
/* Prototypes */
extern void combatinfo(short tempold);
extern void combatupdate(short body);
extern void combatupdate2(short body);
extern void drawbody(short body, short force, short where);
extern void dropitem(short who, short id, short num, short snd);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void sound(short id);
extern void loaditem(short id);
extern void loadspell2(short id);
extern void in(void);
extern void out(void);
extern void viewcharacter(short who, short mode);
extern void beast(short who, short mode);
extern void centerstage(short dir);
extern void updatecontrols(void);
extern void showcondition(short a, short b, short mode);
extern void showcondition2(short who, short mode);
extern void ploticon3(short id, Rect r);
extern short inwindow(short who);
extern void centerfield(short x, short y);
extern short getscroll(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatepictbox(short who, short mode);
extern short Rand(short max);
extern void killbody(short who);
extern void showresults(short who, short a, short b);
extern void spelleffect(short who);
extern short tomissle(short who);
extern void toweap(short who);
extern short checkforenemy(short mode);
extern void warn(short code);
extern short getrange(short who, short tr, short mode);
extern short randrange(short lo, short hi);
extern short twixt(short val, short lo, short hi);
extern void showspellinfo(void);
extern void finddxdy(short a, short b);
extern void cast(short n, short who);
extern void items(void);
extern short cancast(short who);
extern void cleartarget(void);
extern void castspell(void);
extern void updatemain(short a, short b);
extern void updatecharshort(short who);
extern void getfilename(char *name);
extern void drawspell(void);
extern void resolvespell(void);
extern void updatespell(short mode);
extern short direction(double dx, double dy);
extern void showtargets(short mode);
extern void showrange(void);
extern short checkrange(short who, short x, short y);
extern void combaterrors(short code);
extern short cansee(short x1, short y1, short x2, short y2);
extern void missileset(double dx, double dy);
extern void bodyground(short who, short mode);
extern void fastplot(short tile, Rect r, short a, short b);
extern void checkkeypad(void);
extern void updatearrow(short mode);
extern short question(short a, short b);
extern void bodyfield(short who);
extern void updatelight(short who, short mode);
extern void flee_helper(short mode);
extern void getup(short mode);
extern short getmovecost(short tile);
extern void collide(short who, short mode);
extern void attack(short a, short b);
#include "combatinfo-combatchoice.c"
