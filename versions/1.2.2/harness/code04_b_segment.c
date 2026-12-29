/*
 * Realmz 1.2.2 - CODE 4 unit B (11 functions, 10,964 bytes)
 *
 * Functions:
 *   combatinfo    (0xA0040004,  328 B)
 *   checkdelay    (0xA004014C,   56 B)
 *   combatmap     (0xA00438A0, 2850 B)
 *   combatsetup   (0xA00443C2, 3692 B)
 *   combatupdate  (0xA0045232,  184 B)
 *   combatupdate2 (0xA00452EA, 1834 B)
 *   compactitems  (0xA0045A14,  240 B)
 *   delay         (0xA0045B04,   48 B)
 *   Display       (0xA0045B34,  858 B)
 *   drawbody      (0xA0045E8E,  618 B)
 *   dropitem      (0xA00460F8,  234 B)
 */

#include <math.h>
#include "realmz_globals.h"

/* Extra CODE 4 globals (defined in code04_b_stubs.c) */
extern char infocombat;
extern long oldtime;
extern short oldspeed;
extern long floorx, floory;
extern short mapshiftx, mapshifty;
extern short tempfield[90][90];
extern short tile_road[40][3][3];
extern short tile_base[60][3][3];
extern short tile_spec1[20][3][3];
extern short tile_spec2[20][3][3];
extern unsigned char land_min_wall, land_max_wall;
extern unsigned char land_solid_max;
extern unsigned char land_base_lo, land_base_hi;
extern unsigned char land_rubble_lo, land_rubble_hi;
extern unsigned char land_tree_lo, land_tree_hi;
extern unsigned char land_spec_lo, land_spec_hi;
extern unsigned char land_pair[8][2];
extern char land_chance[8];
extern char land_tree_chance;
extern char land_tree_delta;
extern short battlenum;
extern short messageafter;
extern char numenemy;
extern char numfoes;
extern short howhard;
extern float hardscale;
extern char track[10];
extern MenuHandle gFile;
extern char lastshown;
extern Rect buttons;
extern Rect info;
extern Rect infosmall;
extern ControlHandle melee;
extern ControlHandle combatitem;
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert;
extern ControlHandle shopitemsvert;
extern ControlHandle shopbtn1;
extern ControlHandle shopbtn2;
extern short curControlValue;
extern char displaytag;
extern short gshopitem;
extern char cl, cr;
extern char shop;
extern short shopselection;
extern char skiptest, skip;
extern char shopflag;
extern char suspended;
extern Rect bodyrect;
extern BitMap **gthePixels_bm;
extern BitMap **gbuff1;
extern short shopitems[];

/* Cross-segment prototypes */
extern void bodyground(short who, short mode);
extern short twixt(short val, short lo, short hi);
extern short randrange(short lo, short hi);
extern short Rand(short max);
extern void getfilename(char *name);
extern void scratch(short code);
extern void placemonster(short x, short y, short num);
extern void bodyfield(short who);
extern void loaditem(short id);
extern void movecalc(short who);
extern void getbattleorder(short suprise);
extern void updatelight(short who, short mode);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void centercombat(short x, short y);
extern void getup(short mode);
extern void string(short val);
extern void pict(short id, Rect r);
extern void number(void);
extern void flashrange(short a, short b);
extern void upbutton(short mode);
extern short getselection(short id);
extern void sound(short id);
extern void removeitem(short who, short slot, short a, short b);
extern void compactheap(void);
extern void ploticon(short id);
extern void showcharge2(short ch);
extern void ploticon3(short id, Rect r);
extern void handleshopevent(short key);
extern void updatemain(short mode);
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);

#define NIL 0L
#define GetIndString stub_GetIndString
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

/* Forward declarations for intra-segment calls */
void combatupdate2();
void compactitems();
void drawbody();

typedef struct {
	short battle[13][13]; /* +0x000 */
	char dist;            /* +0x152 */
	char pad153;          /* +0x153 */
	short pad154;         /* +0x154 */
	short messageafter;   /* +0x156 */
	short pad158;         /* +0x158 */
} BattleRecord;

#include "combatinfo-combatchoice_seg04.c"
#include "combatmap.c"
#include "combatupdate-2.c"
#include "compactitems.c"
#include "delay.c"
#include "Display.c"
#include "drawbody.c"
#include "dropitem.c"
#include "combatsetup.c"

