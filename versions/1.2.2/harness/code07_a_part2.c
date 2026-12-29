/*
 * Realmz 1.2.2 -- CODE 7 Part A2 (movemonster, moveparty, Name, number, itemcost).
 */

#include "realmz_globals.h"

extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern char monsterup;
extern char deltay;
extern char numenemy;
extern unsigned char f710_base, f70f_solid, f70d_solid2;
extern short shop_inflation;

extern void checkforenemy(short mode);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void placemonster(short x, short y, short who);
extern void drawbody(short who, short a, short b);
extern void sound(short id);
extern void collide(short who, short mode);
extern void delay(short ticks);
extern void centerfield(short x, short y);
extern char getmovecost(short tile);
extern void shift(short x, short y, short target);
extern short question(short id);
extern void in(void);
extern void swap(void);
extern void updatemain(short a, short b);
extern void updatecontrols(void);
extern void centerpict(short mode);
extern void ploticon3(short id, Rect r);
extern void warn(short id);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void scratch(void);
extern void string(short number);

short movemonster(void);
void moveparty();
short Name(short mode);
void number(void);
void itemcost(void);

#include "movemonster.c"
#include "moveparty.c"
#include "name.c"
#include "items_seg07.c"
