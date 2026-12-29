/*
 * Realmz 1.2.2 — CODE 3 (0xA0030000, 13,856 bytes) decompilation target (Part 1: 13/14 funcs).
 */

#include "realmz_globals.h"

extern double sqrt(double x);
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

typedef struct {
	Rect bounds;           /* +0x00 .. +0x07 */
	short spellnum;        /* +0x08 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	char powerlevel;       /* +0x10 */
	char rotate;           /* +0x11 */
} QueRecord;

extern char tarindex;
extern char flashflag;
extern Rect errrect;
extern Rect lookrect;
extern Rect chr;
extern BitMap **gbuff1;
extern BitMap maskbits;
extern long floorx;
extern long floory;
extern char inboat;
extern char cl;
extern char cr;
extern char displaytag;
extern char shop;
extern char first;
extern char skip;
extern ControlHandle theControl;
extern ControlHandle rightarrow;
extern ControlHandle leftarrow;
extern ControlHandle shopitemsvert;
extern ControlHandle charitemsvert;
extern ControlHandle rightcharacter;
extern ControlHandle leftcharacter;
extern ControlHandle charmainbut;
extern ControlHandle movelook;
extern char monsterup;
extern char deltay;
extern char behind;
extern char attackloop;
extern short ttt;
extern char trace[3][60];
extern char enemy[12];
extern short key;
extern PicHandle picButton;
extern QueRecord que[20];
extern char spellinfo_queicon;
extern char target[40][2];
extern char rotate;

extern void centermap(short x, short y);
extern void sound(short id);
extern void helper_2c2(short who, short a, short b);
extern void helper_2aa(short who);
extern void helper_15a(void);
extern short confirm(short id);
extern void swapmoney(void);
extern void helper_152(long mask);
extern void loaditem(short id);
extern void removeitem(short who, short id, short slot, short mode);
extern void pict(short id, Rect r);
extern void updatespell(short force);
extern void helper_4a2(void);
extern void upbutton(void);
extern void updatewalls(long x, long y);
extern void xy(short mode);
extern void fastplot(short id, Rect r, short mode, short buf);
extern void ploticon3(short id, Rect r);
extern void Display(void);
extern short attack(short who, short tar);
extern short attack2(short who, short tar, short loop);
extern short Rand(short max);
extern void timeclick(short ticks, short flag);
extern void flashmessage(Str255 msg, short x, short y, short delay);
extern void helper_672(short mode);
extern void helper_66a(short mode);
extern void loadspell2(short id);
extern void cleartarget(void);
extern void spelltargets(short mode, short who);
extern void updatecontrols(void);

void checkkeypad(void);
void centerpict(void);
void nexttarget();
void change(short play, short mode);
short checkforenemy();
short checkforsecret();
Boolean checkfortype();
void checkmoney(void);
Boolean checkrange();
Boolean checkforitem();
void chooseclass(void);
void collide();
void combaterror();

#include "checkkeypad.c"
#include "centerpict_seg03.c"
#include "change.c"
#include "checkforenemy.c"
#include "checkforsecret.c"
#include "checkfortype.c"
#include "checkmoneypool.c"
#include "checkrange-checkforitem.c"
#include "class.c"
#include "collide.c"
#include "combaterrors.c"
