/*
 * Realmz 2.0.4 -- CODE 2b part 2 (0xA002553C..0xA00269BF).
 *
 * Main map/dungeon button/movement handler and combat line-of-sight raycast.
 */

#include "realmz_globals.h"

extern unsigned char f70e_a, f70f_b;
extern Rect backrect;
extern short key_g;
extern char deltay;
extern unsigned char mapstats2[22][2];
extern char cl, cr;
extern short numitems_g;
extern char track[60];
extern ControlHandle gCurCtrl;
extern ControlHandle movelook, searchbut, torchbut, barbut, showitembut, showconditionbut;
extern ControlHandle campbut, swapbut, charbut, orderbut, equipbut, castbut;
extern short inspell_204;
#define inspell inspell_204
extern char revertgame, needdungeonupdate, seemless, viewtype;
extern long floorx, floory, landlevel, dunglevel;
extern short itemused;
typedef struct {
	Rect randrect[20];
	short percent[20];
	short randdoor[20][3];
	short randdoorpercent[20][3];
} RandLevel204;
extern RandLevel204 randlevel204;

extern void ploticon3(short id, Rect r);
extern void checkmoneypool(void);
extern void warn(short id);
extern void updatecontrols(void);
extern void moveparty(short m);
extern void timeclick(short a, short b);
extern void updatearrow(short m);
extern void tickcheck(void);
extern short checkdelay(short m);
extern short check_43a(short tile, short a, short b);
extern void sound(short id);
extern short newland(long x, long y, short a, short b);
extern short checkforsecret(short m);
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
extern void showcondition(short a, short b, short c);
extern void updatefat(short a, short b, short c);
extern short checkfortype(short who, short type, short m);
extern void makescroll(void);
extern void in_func(void);
extern short seeshop(short m);
extern void temple(void);
extern void viewchar(short who, short m);
extern void updatemain(short a, short b);
extern short do_order(void);
extern void updatewalls(long a, long b, long c);
extern void do_equip(void);
extern short do_scroll(void);
extern short castspell(void);
extern void prep_spell(void);
extern void textbox(short a, short b, ...);
extern short gettargets(short n, short a, short b);
extern void saveland(long lvl);
extern void UpdateWindow3D(short m);

short buttonchoice(short skipin);
short cansee();

#include "buttonchoice.c"
#include "cansee.c"
