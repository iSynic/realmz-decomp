/*
 * Realmz 3.3 CODE 14 Part A (Segment 1):
 *   beast, buildmonster, GWorldInit, HideMenuBar, ShowMenuBar
 *   (0x0004..0x133F, 4,924 bytes)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <QDOffscreen.h>
#include "realmz_globals.h"

/* 3.3 210-byte (0xD2) MonsterRecord */
typedef struct {
	unsigned char hd;      /* +0x00 */
	unsigned char bonus;   /* +0x01 */
	unsigned char dx;      /* +0x02 */
	unsigned char pict;    /* +0x03 */
	unsigned char movementmax; /* +0x04 */
	char ac;               /* +0x05 */
	char magres;           /* +0x06 */
	char pad07;            /* +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char type[7];          /* +0x0A .. +0x10 */
	char pad11[3];         /* +0x11 .. +0x13 */
	char attacks[5][4];    /* +0x14 .. +0x27 */
	short damplus;         /* +0x28 .. +0x29 */
	char pad2a[4];         /* +0x2A .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	short money[3];        /* +0x3A .. +0x3F */
	char pad40[20];        /* +0x40 .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short iconid;          /* +0x62 .. +0x63 */
	short spellpoints;     /* +0x64 .. +0x65 */
	short maxspellpoints;  /* +0x66 .. +0x67 */
	short stamina;         /* +0x68 .. +0x69 */
	short staminamax;      /* +0x6A .. +0x6B */
	char pad6c[14];        /* +0x6C .. +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char up;               /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char padA5[3];         /* +0xA5 .. +0xA7 */
	short maxsp2;          /* +0xA8 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord33;

/* 3.3 time struct (tm_yday at offset +14) */
typedef struct {
	short pad[7];
	short tm_yday;
} TymeStruct33;

extern MonsterRecord33 monpick;
extern MonsterRecord33 monster33[2];
extern TymeStruct33 tyme33;

extern short defaultfont;
extern CCrsrHandle sword;
extern char numchannel33;
extern char reducesound33;
extern MenuHandle gBeast;
extern short maxmonsters;
extern Boolean needdungeonupdate;
extern PixPatHandle base;
extern Rect backrect;
extern char monsterset;
extern short menupos[256];
extern char gotword[80];
extern short howhard;
extern short item_vssmall;
extern short item_vslarge;

extern PixPatHandle gHilite, gNeutral, gShadow;
extern GWorldPtr gBackWorld, gFloorWorld, gHWallsWorld, gVWallsWorld, gPillarsWorld;
extern PixMapHandle gBackPix, gFloorPix, gHWallsPix, gVWallsPix, gPillarsPix;
extern CGrafPtr savedPort33;
extern GDHandle savedDevice33;
extern Rect WALLDEST[14];
extern Rect WALL1[4], WALL2[4], WALL3[4], WALL4[4];
extern Rect VERTDEST[10];
extern Rect VERTSOURCE[3][10];
extern Rect PILLAR_RECT_SOURCE[4];
extern Rect LEFT_PILLAR_RECT[4];
extern Rect RIGHT_PILLAR_RECT[4];

extern short oldMBarHeight;
extern RgnHandle oldGrayRgn;

extern char *stub_PtoCstr(unsigned char *s);
extern unsigned char *stub_CtoPstr(char *s);
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
extern pascal void stub_NumToString(long theNum, Str255 theString);
#define PtoCstr stub_PtoCstr
#define CtoPstr stub_CtoPstr
#define GetIndString stub_GetIndString
#define NumToString stub_NumToString

extern void quiet(short ch);
extern void sound(short id);
extern void in(void);
extern void out(void);
extern void DialogStr(short item, StringPtr str);
extern void DialogNum(short item, short num);
extern void pict(short id, Rect r);
extern void getfilename(char *name);
extern void warn(short id);
extern void scratch2(short id);
extern void loaditem(short id);
extern void ploticon3(short id, Rect r);
extern short Rand(short n);
extern short randrange(short lo, short hi);
extern short combatsetup(short weapon, short a);

void beast(short who, short mode, short specific);
void buildmonster(short traiter);
void GWorldInit(void);
void HideMenuBar(void);
void ShowMenuBar(void);

#include "beast.c"
#include "buildmonster.c"
#include "GWorldInit_seg14_2.c"
#include "showlogo.c"
