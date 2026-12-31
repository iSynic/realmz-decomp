/*
 * Cross-segment stubs, globals, and entry point for Realmz 3.3 CODE 14 Part A
 * (Functions 0-8: 0x0004..0x28D7, 10,452 bytes).
 */

#include <QDOffscreen.h>
#include "realmz_globals.h"

typedef struct {
	unsigned char hd;
	unsigned char bonus;
	unsigned char dx;
	unsigned char pict;
	unsigned char movementmax;
	char ac;
	char magres;
	char pad07;
	char traiter;
	char size;
	char type[7];
	char pad11[3];
	char attacks[5][4];
	short damplus;
	char pad2a[4];
	char save[6];
	char immune[6];
	short money[3];
	char pad40[20];
	short items[6];
	short weapon;
	short iconid;
	short spellpoints;
	short maxspellpoints;
	short stamina;
	short staminamax;
	char pad6c[14];
	char condition[40];
	char lr;
	char up;
	char attacknum;
	char padA5[3];
	short maxsp2;
	char monname[40];
} MonsterRecord33;

typedef struct {
	short pad[7];
	short tm_yday;
} TymeStruct33;

typedef struct {
	Point loc;
	char pillar[8];
	char hWall[15];
	char vWall[10];
} Player3D;

/* Compact globals (stay under 32 KB A5 limit) */
GrafPtr thePort;
short defaultfont;
char filename[256];
long templong;
Rect buttonrect;
short temp, t, tt, itemType, itemHit;
Rect itemRect;
Handle itemHandle;
PicHandle picLightGreen, picLightYellow;
CIconHandle iconhand;
DialogPtr gCurrent, gGeneration;
Str255 tempstr;
short field[90][90];

MonsterRecord33 monpick;
MonsterRecord33 monster33[2];
TymeStruct33 tyme33;

CCrsrHandle sword;
char numchannel33;
char reducesound33;
MenuHandle gBeast;
short maxmonsters;
Boolean needdungeonupdate;
PixPatHandle base;
Rect backrect;
char monsterset;
short menupos[256];
char gotword[80];
short howhard;
short item_vssmall;
short item_vslarge;

WindowPtr gWindow;
PixPatHandle gHilite, gNeutral, gShadow;
GWorldPtr gBackWorld, gFloorWorld, gHWallsWorld, gVWallsWorld, gPillarsWorld;
PixMapHandle gBackPix, gFloorPix, gHWallsPix, gVWallsPix, gPillarsPix;
CGrafPtr savedPort33;
GDHandle savedDevice33;
Player3D gPlayer;

Rect WALLDEST[14];
Rect WALL1[4], WALL2[4], WALL3[4], WALL4[4];
Rect VERTDEST[10];
Rect VERTSOURCE[3][10];
Rect PILLAR_RECT_SOURCE[4];
Rect LEFT_PILLAR_RECT[4];
Rect RIGHT_PILLAR_RECT[4];

short viewdung[14];
short vviewdung[10];
short hm1, hm2, hm3, hm4;
short hp1, hp2, hp3, hp4;
short vm1, vm2, vm3, vm4;
short vp1, vp2, vp3, vp4;
short floorx, floory;
short incombat33;
short partycondition[20];
char head;
char viewtype;
char multiview;
char updatedir;

short oldMBarHeight;
RgnHandle oldGrayRgn;

/* Cross-segment / MacTraps glue stubs */
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
void quiet(short ch) { (void)ch; }
void sound(short id) { (void)id; }
void in(void) {}
void out(void) {}
void DialogStr(short item, StringPtr str) { (void)item; (void)str; }
void DialogNum(short item, short num) { (void)item; (void)num; }
void pict(short id, Rect r) { (void)id; (void)r; }
void getfilename(char *name) { (void)name; }
void warn(short id) { (void)id; }
void scratch2(short id) { (void)id; }
void loaditem(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
short Rand(short n) { return n; }
short randrange(short lo, short hi) { return lo + hi; }
short combatsetup(short weapon, short a) { return weapon + a; }
void updatefat(short show, short num, short erase) { (void)show; (void)num; (void)erase; }

extern void beast(short who, short mode, short specific);
extern void buildmonster(short traiter);
extern void GWorldInit(void);
extern void HideMenuBar(void);
extern void ShowMenuBar(void);
extern void updatecompass(void);
extern void UpdateWindow(short titleonly);
extern void Render(void);
extern void SetViewVariables(void);

void main(void)
{
	beast(0, 0, 0);
	buildmonster(0);
	GWorldInit();
	HideMenuBar();
	ShowMenuBar();
	updatecompass();
	UpdateWindow(0);
	Render();
	SetViewVariables();
}
