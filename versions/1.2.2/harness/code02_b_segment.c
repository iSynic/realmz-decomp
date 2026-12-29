/*
 * Realmz 1.2.2 -- CODE 2b part 1 (0xA002304C..0xA0025DD9).
 *
 * Booty distribution screen, booty money display, and main map/dungeon
 * button/movement handler.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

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
extern char blankround;
extern MenuHandle gFile, gMenu2216;
extern Handle copywright;
extern short treasure_items[20];
extern short treasure_exp, treasure_gold, treasure_gems, treasure_jew;
extern long totalexp;
extern float hardpercent;
extern char numfoes;
extern CIconHandle showmagic;
extern short messageafter, thePart;
extern char forgettreasure;

extern void pict(short id, Rect r);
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
extern void newland(long x, long y, short a, short b);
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
extern void seeshop(short m);
extern void temple(void);
extern void viewchar(short who, short m);
extern void updatemain(short a, short b);
extern void do_order(void);
extern void updatewalls(long a, long b, long c);
extern void do_equip(void);
extern short do_scroll(void);
extern short castspell(void);
extern void prep_spell(void);
extern void textbox(short a, short b, ...);
extern short gettargets(short n, short a, short b);
extern void loaddark(short n);
extern short randrange(short lo, short hi);
extern void loaditem(short id);
extern void updatechar(short who, short m);
extern void updatepictbox(short who, short m);
extern void updatebooty(short who);
extern void string(short val);
extern short question(short id);
extern short levelup(short who, short m);
extern short checkdead(void);
extern void killchar(short who);
extern void getexp(short lvl, short caste, short who);
extern void Spellselect(short m);
extern void pool(void);
extern void share(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void movecalc(short who);
extern void showiteminfo(short id, short ident, short charge);

void booty();
void updatebootymoney(Rect r1, Rect r2);
void buttonchoice(void);

#include "booty.c"
#include "buttonchoice.c"
