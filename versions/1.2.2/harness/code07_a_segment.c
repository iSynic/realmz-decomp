/*
 * Realmz 1.2.2 -- CODE 7 Part A (0xA0070004 .. 0xA007117F, functions 1-18).
 *
 * Menu bar initialization, lock-picking minigame, experience table lookup,
 * targeting/drawing/math utilities, party portrait strip prep, movement
 * calculation, strength bonus table, dialog/coordinate helpers, character
 * portrait/icon modification, spellcasting check, and shop item cost scaling.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

/* Additional globals specific to CODE 7 Part A */
extern Handle copywright;
extern Handle myMenuBar;
extern MenuHandle gApple;
extern MenuHandle gFile;
extern MenuHandle gOptions;
extern MenuHandle gParty;
extern MenuHandle gBeast;
extern MenuHandle prefer;
extern MenuHandle gSound;
extern MenuHandle gSpeed;
extern short oldspeed;
extern short soundvol;
extern char pref_a2, pref_a3, pref_a4, pref_a5;
extern char pref_9a, pref_9b, pref_9c, pref_9f, pref_a0, pref_a1;
extern short thief_tumblers;
extern char thief_mod[8];
extern char pick;
extern char target[7][2];
extern char track[60];
extern short extracode[5];
extern short damage;
extern long tempvalue;
extern long floorx, floory;
extern short shop_inflation;

extern char numenemy, killmon;

/* Cross-segment helpers */
extern short checkscen(char *name, short mode);
extern void delay(short ticks);
extern void sound(short id);
extern void DialogNum(short item, short val);
extern short Rand(short max);
extern void getfilename(char *name);
extern void scratch(void);
extern void updatepictbox(short who, short mode);
extern void in(void);
extern void portrait(void);
extern void iconpicture(void);
extern void warn(short id);
extern void updatemain(short a, short b);

void number(void);
void MenuInit(void);
short picklock(short who, short type);
void getexp();
void cleartarget(void);
void pict(short id, Rect frame);
void string(short number);
void loadextracode(short id);
short tween(short val, short left, short right);
short twixt(short val, short left, short right);
short randrange(short low, short high);
void updateprep(void);
void movecalc();
void strength(short unused, short st);
short GetDialogNum(short number);
void xy(short mode);
void modify(short mode);
short cancast(short who);

#include "number.c"
#include "menuinit.c"
#include "portrait-picklock.c"
#include "misc.c"
#include "modify-cancast.c"
