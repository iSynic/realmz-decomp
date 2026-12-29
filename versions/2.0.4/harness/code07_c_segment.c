/*
 * Realmz 2.0.4 -- CODE 7 Part C1 (newcharacter @ 0xA0074222).
 */

#include "realmz_globals.h"

extern Rect gScreenRect;
extern short damage;

extern void getexp();
extern short Rand(short max);
extern short randrange(short low, short high);
extern void strength(short caste, short st);
extern void addspells(short a, short b);
extern void updatespec(short caste, short mode);
extern void levelup(short who, short mode);
extern void ShowStats(void);
extern void downbutton(short mode);
extern void showspecial(void);
extern void DialogStr(short item, Str255 str);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void movecalc();

void newcharacter(register short level);

#include "newcharacter.c"
