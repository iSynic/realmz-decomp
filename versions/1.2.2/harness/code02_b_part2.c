/*
 * Realmz 1.2.2 -- CODE 2b part 2 (0xA0025DDA..0xA0027DE3).
 *
 * Line-of-sight check, spell casting dialog, spell list rendering,
 * combat field centering, and spell projectile animation.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern unsigned char f70e_a, f70f_b;
extern char encountflag;
extern Rect backrect;
extern BitMap **gbuff1;
extern char blankround;
extern char showcast;
extern short curControlValue;
extern short loop_g;
extern char monsterup;
extern char target_g[20][2];
extern char track[60];
extern char defaultspell;
extern char lastcaste;
extern char lastspell[6][2];

extern short check_43a(short tile, short a, short b);
extern void loadspell(short caste, short lvl, short num);
extern void upbutton(short flag);
extern void downbutton(short flag);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void bodyground(short who, ...);
extern void showque(void);
extern void drawbody(short who, short a, short b);
extern void showtargets(short mode);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void center_who(short who);
extern void sound(short id);
extern void fastplot(short tile, Rect r, short a, short b);
extern void resolvespell(void);
extern void spelltargets(short lp, short m);
extern void in_func(void);
extern void out_func(void);
extern short cancast(short who);
extern void warn(short id);
extern void spellinfoupdate(void);

short cansee();
short castspell(void);
void showspelllist(void);
void centerfield();
void animatespell();

#include "cansee.c"
#include "castspell.c"
#include "showspelllist.c"
#include "centerfield.c"
#include "centerpict.c"
