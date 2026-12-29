/*
 * Realmz 3.3 -- CODE 15 Part A2 (0xA00F0A30..0xA00F208F).
 *
 * buttonchoice (buttonchoice.c).
 */

#include "realmz_globals.h"

typedef struct {
	unsigned char hd;
	unsigned char bonus;
	unsigned char dx;
	unsigned char pict;
	unsigned char movementmax;
	char ac;
	char magres;
	char dist;
	char traiter;
	char size;
	char type[8];
	char noofattacks;
	char noofmagattacks;
	char attacks[5][4];
	char damplus;
	char castpercent;
	char runpercent;
	char surrenderpercent;
	char misslepercent;
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	short spells[10];
	short items[6];
	short weapon;
	short iconid;
	short spellpoints;
	short exp;
	short stamina;
	short staminamax;
	short underneath[2][2];
	char target;
	char guarding;
	char notonmenu;
	char beenattacked;
	char movement;
	char magtohit;
	char condition[40];
	char lr;
	char up;
	char attacknum;
	char bonusattack;
	short todoondeath;
	short maxspellpoints;
	char monname[40];
} MonsterRec33;

typedef struct {
	Rect randrect[20];
	short percent[20];
	short randdoor[20][3];
	short randdoorpercent[20][3];
} RandLevel33;

extern MonsterRec33 holdover[];
extern short heldover;
extern char indung33;
extern ControlHandle gCurCtrl;
extern ControlHandle movelook, searchbut, torchbut, barbut, showitembut, showconditionbut;
extern ControlHandle campbut, swapbut, charbut, orderbut, equipbut, castbut;
extern Rect backrect;
extern short key_g;
extern char deltay;
extern char lr_party;
extern char inboat;
extern short boatbumps;
extern unsigned char mapstats2[22][2];
extern char revertgame;
extern char needdungeonupdate;
extern char seemless;
extern char viewtype;
extern long floorx, floory;
extern short itemused;
extern short inspell33;
extern char cl, cr;
extern short numitems_g;
extern char track[60];
extern char compcast;
extern RandLevel33 randlevel33;

extern void checkmoneypool(void);
extern void warn(short id);
extern void updatecontrols(void);
extern void moveparty(short m);
extern void timeclick(short a, short b);
extern void updatearrow(short m);
extern void tickcheck(void);
extern short checkdelay(short m);
extern short twixt(short val, short lo, short hi);
extern void sound(short id);
extern short yesno(short id);
extern short newland(long x, long y, short a, short b, short c_arg);
extern short checkforsecret(short m);
extern void ploticon3(short id, Rect r);
extern short checkforitem(short id, short a, short b);
extern void loadspell2(short id);
extern void resolvespell(void);
extern void delay(short ticks);
extern short cancast(short who);
extern void updatecharshort(short who, short m);
extern short Rand(short max);
extern void heal(short who, short amt, short m);
extern void downbutton(short flag);
extern void upbutton(short flag);
extern void showcondition(short a, short b, short c_arg);
extern void updatefat(short a, short b, short c_arg);
extern void music(short id, short flag);
extern short checkfortype(short who, short type, short m);
extern void makescroll(void);
extern void in_func(void);
extern short seeshop(short m);
extern void temple(void);
extern void saveland(long lvl);
extern void viewchar(short who, short m);
extern void UpdateWindow3D(short m);
extern void updatemain(short a, short b);
extern short do_order(void);
extern void updatewalls(long a, long b, long c_arg);
extern void swap_func(void);
extern short getscroll(void);
extern void castspell(void);
extern void prep_spell(void);
extern void textbox(short a, short b, short c_arg, short d, Rect *r);
extern short getchoice(short n, short a, short b);
extern void checkcomputer(void);

short buttonchoice(short skipin);

#include "buttonchoice.c"
