/*
 * Realmz 1.2.2 — CODE 06 (0xA0060000, 10,342 bytes) decompilation target.
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

extern void getfilename(char *name);
extern void scratch(void);
extern void setftype(char *fname, char *ftype);
extern void stub_seg11_017(void);
extern void stub_seg15_030(short val);
extern void fastplot(short tile, Rect r, short a, short b);
extern void ploticon3(short id, Rect r);
extern void in_func(void);
extern void saveland(long lvl);
extern void xy(short mode);
extern void centerpict(void);
extern void showdialogtext(short itemno, char *txt);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatemain(short a, short b);
extern void center(short mon);
extern void updatelight(short mon, short flag);
extern void showresults(short mon, short code);
extern void bodyground(short mon, short flag);
extern void bodyfield(short mon);
extern void sound(short id);
extern void updatecharshort(short mon, short flag);
extern void delay(short t);
extern void updatecontrols(void);
extern void partyloss(void);
extern void spelleffect(short mon);
extern short Rand(short n);
extern short stub_seg07_132(short a, short b);
extern void addspells(short caste, short level);
extern void DialogStr(short item, char *str);
extern void DialogNum(short item, short val);
extern void updatespec(short caste, short mode);
extern void viewcharacter(short who);
extern void warn(short id);
extern void castspell(void);
extern void dropitem(short who, short id, short slot, short mode);
extern short fileprep(short mode);
extern short checkdemo(void);
extern short checksave(char *s, short mode);
extern void stub_seg09_175(short v);
extern void stub_seg15_048(short v);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString

short killbody();
short levelup();
void savelog();
void loadlog(short id);
short loadsavedgame(void);
void loaditem(short id);
void loadland();
void loadpixmap(short id);
void loadspell2(short id);
void loadspell();
void makescroll(void);
void fastplotmap(short id, Rect destrect);
void showmap(short mapnumber);
void setspellsmenu(void);

#include "killbody.c"
#include "levelup.c"
#include "loadsavedgame.c"

