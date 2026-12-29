/* Realmz 3.3 - CODE 4 Unit B (combatchoice, 0xA00428D2, 18,290 B) */
#include "realmz_globals.h"
#define NIL 0L
#define B buttonrect
#define TR targetrect
#define SP spellinfo
#define G gCurCtrl
typedef struct {
long age;
short tohit;
char dodge, missile, pad0c, traiter, normattacks, pad1a, pad1b, target;
char numitems, weaponsound, pad2_10, staminadice, attackbonus, magco;
char position, maglu, pad3_16, magst, pad3[2];
char st, in, wi, de, co, lu, ch, movebonus, ac, magres, damage, race;
char pad3c_b,gender,level,pad3d,movementmax,pad3b_odd,pad3b[7];
char inbattle;
unsigned short load,loadmax;
short stamina,staminamax,portrait,iconid,spellpoints,spellpointsmax;
long exp;
char name[30];
unsigned short money[3];
char caste,pad5c,condition[40],spellbook[7][12],special[12];
char toggle,pad_f7;
short nohands,armor[20],weaponnum,missilenum;
ItemSlot items[30];
ScrollSlot scrollcase[5];
char hasturned,f1ef,bleeding,f1f1,spec[14],save[8];
} CharRec33;
typedef struct {
MonsterRecord m;
char pad_33[40];
} MonRec33;
extern CharRec33 c33[];
extern MonRec33 mon33[];
extern MonRec33 monpick33;
extern char q33[112];
extern char monpos33[100][2];
#define C c33
#define M mon33
#define MP monpick33
#define Q q33
#define MN monpos33
extern ControlHandle gCurCtrl,melee,monsterbut,showitems,turn;
extern ControlHandle condition,attacks,campbut,combatitem,itemsbut;
extern ControlHandle castspellsbut,charmainbut,movelook;
extern short lastshown,infocombat,poss,key,itemused;
extern char rotate,numenemy,target[7][2],range[112],track[112],enemy[10];
extern char deltay,aimindex,oldspellx,oldspelly;
extern Rect showspell,spell,backrect,buttons,bigspellrect;
extern BitMap gmaps_bm;
extern Handle myMenuBar;
extern MenuHandle gSound,gSpeed;
extern unsigned char land_solid_min,land_solid_max;
extern char behind,manualbandage,usescroll,summonid,suspended;
extern char noattackfriend,autoswitchmelee;
extern char quickcast_flag,scenario_md_num;
extern short poisoned,regenerate,incombat33,gQuit33,undead33,inspell33;
extern short nummon33,scribing33,reply33;
extern void pre_combatchoice(void);
extern void pan_before(void);
extern void combatinfo(short tempold);
extern void combatupdate(short body);
extern void combatupdate2(short body);
extern void drawbody(short body,short force,short where);
extern void drawbody1(short body);
extern void dropitem(short who,short id,short num,short snd);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void sound(short id);
extern void loaditem(short id);
extern void loadspell2(short id);
extern void in(void);
extern void out(void);
extern void viewcharacter(short who,short mode);
extern void beast(short who,short mode);
extern void centerstage(short dir);
extern void updatecontrols(void);
extern void showcondition(short a,short b,short mode);
extern void showcondition2(short who,short mode);
extern void ploticon3(short id,Rect r);
extern short inwindow(short who);
extern void centerfield(short x,short y);
extern short getscroll(void);
extern void flashmessage(char *msg,short x,short y,short a,short b);
extern void updatepictbox(short who,short mode);
extern short Rand(short max);
extern void killbody(short who);
extern void showresults(short who,short a,short b);
extern void spelleffect(short who);
extern short tomissle(short who);
extern void toweap(short who);
extern short checkforenemy(short mode);
extern void warn(short code);
extern short getrange(short who,short tr,short mode);
extern short randrange(short lo,short hi);
extern short twixt(short val,short lo,short hi);
extern void showspellinfo(void);
extern void finddxdy(short a,short b);
extern void cast(short n,short who);
extern void items(void);
extern short cancast(short who);
extern void cleartarget(void);
extern void castspell(void);
extern void updatemain(short a,short b);
extern void updatecharshort(short who);
extern void updatecharshort2(short who,short mode);
extern void getfilename(char *name);
extern void drawspell(void);
extern void resolvespell(void);
extern void updatespell(short mode);
extern short direction(double dx,double dy);
extern void showtargets(short mode);
extern void showrange(void);
extern short checkrange(short who,short x,short y);
extern void combaterrors(short code);
extern short cansee(short x1,short y1,short x2,short y2);
extern void missileset(double dx,double dy);
extern void bodyground(short who,short mode);
extern void fastplot(short tile,Rect r,short a,short b);
extern void checkkeypad(short mode);
extern void updatearrow(short mode);
extern short question(short a,short b);
extern void bodyfield(short who);
extern void updatelight(short who,short mode);
extern void flee_helper(short mode);
extern void getup(short mode);
extern void getup0(void);
extern short getmovecost(short tile);
extern void collide(short who,short mode);
extern void attack(short a,short b);
extern void pict(short id,Rect r);
extern void delay(short ticks);
extern pascal void stub_NumToString(long n,Str255 s);
extern char *stub_PtoCstr(unsigned char *s);
#define NumToString stub_NumToString
#define PtoCstr stub_PtoCstr
#include "combatinfo-combatchoice.c"
