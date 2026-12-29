/*
 * Realmz 3.3 -- CODE 06 Unit B part 2 (loadlog..showmap, 11 functions).
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_b_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

typedef struct {
	char data[30];
} SpellRec;

extern SpellRec spellinfo_s;
extern SpellRec allspells[][7][15];
extern char landmap[];
extern ItemRecord allweapons[];
extern ItemRecord allarmor[];
extern ItemRecord allhelms[];
extern ItemRecord allmagic[];
extern ItemRecord allsupply[];
extern char numchannel;
extern char reducesound;
extern short GlobalLeft;
extern short GlobalTop;
extern short defaultfont;
extern char viewtype;
extern short scribing_w;
extern short gStop_w;
extern Boolean inscroll_b;
extern short inspell_w;
extern PixPatHandle gBackPat;

extern void getfilename(char *name);
extern void scratch(short err);
extern void setftype(char *fname, char *ftype);
extern void stub_seg11_187(void);
extern void stub_seg11_175(short v);
extern void stub_seg07_079(short a, short b, short c);
extern void sound(short id);
extern void fastplot(short tile, Rect r, short a, long b);
extern void ploticon3(short id, Rect r);
extern void in_func(void);
extern void saveland(long lvl);
extern void xy(short mode);
extern void centerpict(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatemain(short a, short b);
extern void DialogStr(short item, char *str);
extern void viewcharacter(short who);
extern void warn(short id);
extern void castspell(void);
extern void dropitem(short who, short id, short slot, short mode);
extern void quiet(short ch);
extern void pict(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void UpdateWindow(short flag);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString

void loadlog(short id);
void savelog();
void loaditem(short id);
void loadland();
short loadpixmap(short id);
void loadspell2(short id);
void loadspell();
void makescroll(void);
short fastplotmap(short id, Rect destrect);
void setspellsmenu(void);
void showmap(short mapnumber);

#include "loadsavedgame.c"
#include "loaditem.c"
#include "loadland-loadpixmap.c"
#include "loadspell.c"
#include "makescroll.c"
#include "mapstuff.c"
