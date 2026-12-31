/*
 * Realmz 3.3 CODE 14 Part A (Segment 2):
 *   updatecompass, UpdateWindow, Render, SetViewVariables
 *   (0x1340..0x28D7, 5,528 bytes)
 */

#include <QDOffscreen.h>

typedef struct {
	Point loc;
	char pillar[8];
	char hWall[15];
	char vWall[10];
} Player3D;

extern WindowPtr gWindow;
extern PixPatHandle gHilite, gNeutral, gShadow;
extern GWorldPtr gBackWorld, gFloorWorld, gHWallsWorld, gVWallsWorld, gPillarsWorld;
extern PixMapHandle gBackPix, gFloorPix, gHWallsPix, gVWallsPix, gPillarsPix;
extern Player3D gPlayer;

extern Rect WALLDEST[14];
extern Rect WALL1[4], WALL2[4], WALL3[4], WALL4[4];
extern Rect VERTDEST[10];
extern Rect VERTSOURCE[3][10];
extern Rect PILLAR_RECT_SOURCE[4];
extern Rect LEFT_PILLAR_RECT[4];
extern Rect RIGHT_PILLAR_RECT[4];

extern short field[90][90];
extern short viewdung[14];
extern short vviewdung[10];
extern short hm1, hm2, hm3, hm4;
extern short hp1, hp2, hp3, hp4;
extern short vm1, vm2, vm3, vm4;
extern short vp1, vp2, vp3, vp4;
extern short floorx, floory;
extern short t, tt;
extern short incombat33;
extern short partycondition[20];
extern char head;
extern char viewtype;
extern char multiview;
extern char updatedir;
extern Boolean needdungeonupdate;

extern void pict(short id, Rect r);
extern void updatefat(short show, short num, short erase);

void updatecompass(void);
void UpdateWindow(short titleonly);
void Render(void);
void SetViewVariables(void);

#include "MacrocosmMain.c"
#include "GWorldInit_seg14.c"
#include "MacrocosmMain_seg14.c"
