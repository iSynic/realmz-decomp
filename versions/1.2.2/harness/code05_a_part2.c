/*
 * Realmz 1.2.2 — CODE 5 Unit A, Part 2 (0xA005199A..0xA00531A8, 8 functions).
 *
 * Combat turn ordering, character choice cursor picker, 1.2.2 spell-count
 * tables, combat target range scan, scroll selector, item-page selector,
 * keyword prompt, and character gender picker.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern PicHandle on, non, gen;
extern char up;
extern char aimindex;
extern char track[8];
extern char nspells[7];
extern char range[62];
extern char usescroll;
extern char encountflag;
extern char gotword[256];

extern void sound(short id);
extern void pict(short id, Rect r);
extern short checkrange(short who, short x, short y);
extern short cansee(short fx, short fy, short tx, short ty);
extern short Rand(short max);
extern void warn(short id);
extern void ploticon2(short id);
extern void ploticon3(short id, Rect r);
extern void updatepictbox(short who, short flag, short mode);
extern void updatecontrols(void);
extern void updatemain(short a, short b);
extern void centerstage(short a);
extern void combatupdate2(short who);
extern void viewcharacter(short who, short mode);
extern void cleartarget(void);
extern void in_func(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void DialogStr(short item, Str255 str);
extern void plotportrait(short id, Rect r, short caste, short mode);
extern void loadspell(short caste, short level, short num);
extern short checkfortype(short who, short type, short mode);
extern short question(short id);
extern void castspell(void);

#include "getbattleorder.c"
#include "getchoice.c"
#include "getnumspells.c"
#include "getrange.c"
#include "getscroll.c"
#include "getselection.c"
#include "getword-gender.c"
