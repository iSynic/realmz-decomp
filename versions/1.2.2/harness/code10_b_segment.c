/*
 * Realmz 1.2.2 — CODE 10 Part B (part 1: 0x2D8E..0x4609, 4 functions).
 *
 * Temple healing/resurrection dialog (temple), text message box display
 * (textbox), game clock & random encounter tick (timeclick), and 2D dungeon
 * exploration loop (threed).
 */

#include <time.h>
#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

typedef struct {
	short day;
	short door;
	short pad[4];
} TimeEncRecord;

typedef struct {
	Rect randrect[20];            /* +0x000 .. +0x09F */
	short percent[20];            /* +0x0A0 .. +0x0C7 */
	short battlerange[20][2];     /* +0x0C8 .. +0x117 */
	short randdoor[20][3];        /* +0x118 .. +0x18F */
	short randdoorpercent[20][3]; /* +0x190 .. +0x207 */
	char landlook;                /* +0x208 */
	char pad209[3];               /* +0x209 .. +0x20B */
	char only[20];                /* +0x20C .. +0x21F */
	char option[20];              /* +0x220 .. +0x233 */
	short sound[20];              /* +0x234 .. +0x25B */
	short text[20];               /* +0x25C .. +0x283 */
} RandLevelFull;

extern DialogPtr gCurrent;
extern WindowPtr mainwin, look;
extern Str255 tempstr;
extern CharRecord characterl;
extern CharRecord c[2];
extern EventRecord gTheEvent;
extern short templecost;
extern Rect textrect, backrect;
extern short stringindex;
extern char deltay;
extern long floorx, floory;
extern char head;
extern TimeEncRecord dotime;
extern char reply;
extern short battlenum;
extern char curdir, lastdir;
extern short key;
extern Point point;
extern char suspended;
extern short thePart;
extern long menuChoice;
extern char commandkey;
extern ControlHandle gCurCtrl;
extern char stepdx, stepdy;

extern void in(void);
extern void sound(short id);
extern void DialogNum(short item, short val);
extern void DialogNumLong(short item, long val);
extern void DialogStr(short item, Str255 str);
extern void pict(short id, Rect r);
extern void ploticon3(short id, Rect r);
extern short Rand(short max);
extern short randrange(short lo, short hi);
extern void heal(short who, short amt, short mode);
extern void warn(short id);
extern void updatemain(short a, short b);
extern void viewcharacter(short who, short mode);
extern short question(short id);
extern void pool(void);
extern void share(void);
extern short showcondition(short a, short b, short c);
extern void getfilename(char *name);
extern void scratch(void);
extern void delay(short ticks);
extern void reduce(void);
extern void updatefat(short a, short b, short c);
extern void updatecharshort(short who, short mode);
extern short checkforitem(short id, short a, short b);
extern void string(short val);
extern void saveland(long lvl);
extern void moveparty(short mode);
extern void updatecontrols(void);
extern short newland(long x, long y, short a, short b);
extern short question2(short a, short b);
extern void combat(short surprise, short indoor);
extern void booty(short mode);
extern void loadland(long lvl, short mode);
extern short checkforsecret(short mode);
extern void HandleMenuChoice(short mode);
extern void buttonchoice(void);
extern void check_067_seg03(void);

extern void downbutton();
extern void upbutton();
extern void ShowStats(void);
extern void spelllist(short who, short special);
extern void swap(void);
extern void tickcheck(void);
extern void updatewalls(long x, long y);

void temple(void);
void textbox(short cls, short index, short click, short different, Rect newrect);
void timeclick();
void threed();

#include "textbox-time.c"
#include "threed_seg10.c"
