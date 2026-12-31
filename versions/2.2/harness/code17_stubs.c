/*
 * Cross-segment stubs, globals, and entry point for Realmz 2.0.4 CODE 17 (7,286 bytes).
 */

#include <QDOffscreen.h>

typedef struct {
	Point loc;
	char pillar[8];
	char hWall[15];
	char vWall[10];
} Player3D;

GrafPtr thePort;
WindowPtr gWindow;
PixPatHandle gHilite, gNeutral, gShadow;
GWorldPtr gBackWorld, gFloorWorld, gHWallsWorld, gVWallsWorld, gPillarsWorld;
PixMapHandle gBackPix, gFloorPix, gHWallsPix, gVWallsPix, gPillarsPix;
Player3D gPlayer;

Rect WALLDEST[14];
Rect WALL1[4], WALL2[4], WALL3[4], WALL4[4];
Rect VERTDEST[10];
Rect VERTSOURCE[3][10];
Rect PILLAR_RECT_SOURCE[4];
Rect LEFT_PILLAR_RECT[4];
Rect RIGHT_PILLAR_RECT[4];

short field[90][90];
short viewdung[14];
short vviewdung[10];
short hm1, hm2, hm3, hm4;
short hp1, hp2, hp3, hp4;
short vm1, vm2, vm3, vm4;
short vp1, vp2, vp3, vp4;
short floorx, floory;
short t, tt;
short incombat;
short partycondition[20];
char head;
char viewtype;
char multiview;
Boolean updatedir;
Boolean needdungeonupdate;

void pict(short id, Rect r);
void updatefat(short show, short num, short erase);

void pict(short id, Rect r) { (void)id; (void)r; }
void updatefat(short show, short num, short erase) { (void)show; (void)num; (void)erase; }

extern void updatecompass(void);
extern void UpdateWindow(short titleonly);
extern void Render(void);
extern void SetViewVariables(void);
extern void GWorldInit(void);

void main(void)
{
	updatecompass();
	UpdateWindow(0);
	Render();
	SetViewVariables();
	GWorldInit();
}
