/*
 * Realmz 3.3 - CODE 4 Unit C (7 utility/UI functions)
 *
 * Functions:
 *   combatinfo    (0xA0042752, 328 B)
 *   checkdelay    (0xA004289A,  56 B)
 *   compactitems  (0xA0047044, 306 B)
 *   delay         (0xA0047176,  48 B)
 *   Display       (0xA00471A6, 534 B)
 *   drawbody      (0xA00473BC, 618 B)
 *   dropitem      (0xA0047626, 246 B)
 */

#include "realmz_globals.h"

/* 3.3 210-byte (0xD2) MonsterRecord (same layout as 2.0.4) */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[10];      /* +0x0C .. +0x15 */
	char attacks[6][4];    /* +0x16 .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short pad64[2];        /* +0x64 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4_a;           /* +0x75 */
	char pad4_b;           /* +0x76 */
	char pad4_c;           /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char pad6[6];          /* +0xA4 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord33;

extern MonsterRecord33 monster33[];
#define monster monster33
extern short incombat33;
#define incombat incombat33
extern short inspell33;
#define inspell inspell33
extern short lg33;
#define lg lg33

/* Extra CODE 4 globals (defined in code04_c_stubs.c) */
extern short infocombat;
extern long oldtime;
extern short oldspeed;
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert;
extern ControlHandle shopitemsvert;
extern short curControlValue;
extern char displaytag;
extern short gshopitem;
extern char cr;
extern short shop;
extern short shopselection;
extern short skiptest, skip;
extern Rect bodyrect;
extern BitMap **gthePixels_bm;
extern BitMap **gbuff1;
extern short shopitems[];
extern long freemem;

/* Cross-segment prototypes */
extern void bodyground(short who, short mode);
extern void combatupdate2(short body);
extern void loaditem(short id);
extern void movecalc(short who);
extern void sound(short id);
extern void playmusic(short mode, short track);
extern short removeitem(short who, short slot, short a, short b);
extern void updateshop(void);
extern void ploticon(short id, short mode);
extern void showcharge2(short ch, short id);

#define NIL 0L

/* Forward declarations for intra-segment calls */
void drawbody();

/*************************** combatinfo *******************/
void combatinfo(short tempold)
{
	short temp;
	CCrsrHandle shield;

	shield = GetCCursor(132);
	infocombat = TRUE;
	SetCCursor(sword);

	while (Button())
	{
		SetPort(look);
		GetMouse(&point);

		temp = abs(field[fieldx + (point.h) / 32][fieldy + (point.v) / 32]);

		/* Changed in 3.3: max entity index raised from 60 to 110 (100 monsters) */
		if ((temp <= 110) && (temp != tempold))
		{
			bodyground(tempold, 0);
			drawbody(tempold, 0, 0);
			drawbody(temp, 1, 0);

			if (temp < 9)
			{
				if (c[temp].pad1b) SetCCursor(shield);
				else SetCCursor(sword);
			}
			else
			{
				if (monster[temp - 10].pad4_a) SetCCursor(shield);
				else SetCCursor(sword);
			}
			combatupdate2(temp);
			tempold = temp;
		}
	}
	bodyground(tempold, 0);
	drawbody(tempold, 0, 0);
	if (inspell) combatupdate2(charup);
	infocombat = FALSE;
	FlushEvents(everyEvent, 0);
	DisposeCCursor(shield);
}

/************************* checkdelay ****************/
short checkdelay(scale)
char scale;
{
	if (TickCount() > oldtime + 2 * oldspeed * scale)
	{
		oldtime = TickCount();
		return (TRUE);
	}
	return (FALSE);
}

/**************** compactitems *****************/
void compactitems(who)
char who;
{
	ItemSlot tempitem;

	for (tt = 1; tt < c[who].numitems; tt++)
	{
		for (t = 1; t < c[who].numitems; t++)
		{
			if ((c[who].items[t].equip) && (!c[who].items[t - 1].equip))
			{
				tempitem = c[who].items[t - 1];
				c[who].items[t - 1] = c[who].items[t];
				c[who].items[t] = tempitem;
			}
		}
	}
	for (t = c[who].numitems; t < 30; t++)
	{
		c[who].items[t].id = c[who].items[t].ident = c[who].items[t].equip = c[who].items[t].charge = 0;
	}
}

/********************* delay *******************/
void delay(short timedelay)
{
	unsigned long oldtick;

	if (!timedelay) timedelay = delayspeed;
	oldtick = TickCount();
	/* Changed in 3.3: unsigned tick comparison */
	for (;;) if (TickCount() - oldtick > (unsigned long)timedelay) return;
}

/***************************** Display ****************************/
void Display(short mode)
{
	short t, charge;
	short start, stop;
	long grow;

	freemem = MaxMem(&grow);
	/* Added in 3.3: update/play shop music track 8 */
	playmusic(-2, 8);
	SetPort(gshop);
	updateshop();

	if (gCurCtrl != charitemsvert) gCurCtrl = shopitemsvert;
	curControlValue = GetCtlValue(gCurCtrl);

	icon.left = 390;
	start = 0;
	stop = 9;

	if ((displaytag) && (!mode))
	{
		start = gshopitem - 1;
		if (displaytag == 1) stop = gshopitem;
	}
	displaytag = 0;

	for (t = start; t < stop; t++)
	{
		charge = 0;
		if (gCurCtrl == shopitemsvert)
		{
			if (shop)
			{
				tempid = shopitems[shopselection + t + curControlValue];
				if (tempid < 0) return;
				if (tempid < 2000)
				{
					loaditem(tempid);
					charge = item.pad1a[2];
				}
				lg = TRUE;
			}
			else
			{
				tempid = characterr.items[curControlValue + t].id;
				if (t > characterr.numitems - 1) tempid = 0;
				lg = characterr.items[curControlValue + t].ident;
				charge = characterr.items[curControlValue + t].charge;
				shopequip = characterr.items[curControlValue + t].equip;
			}
		}
		else
		{
			icon.left = 10;
			tempid = characterl.items[curControlValue + t].id;
			if (t > characterl.numitems - 1) tempid = 0;
			lg = characterl.items[curControlValue + t].ident;
			charge = characterl.items[curControlValue + t].charge;
			shopequip = characterl.items[curControlValue + t].equip;
		}

		icon.top = 16 + t * 40;
		if ((cr == -1) && (gCurCtrl == shopitemsvert)) ploticon(tempid, TRUE);
		else ploticon(tempid, FALSE);
		if (tempid) showcharge2(charge, lg);
		shopequip = FALSE;
	}
	if ((skiptest) || (skip)) return;
}

/**************************** drawbody *************************/
void drawbody(body, force, where)
char body;
char force;
char where;
{
	char size = 0;
	Rect bound;

	bound.top = 64;
	bound.left = 480;
	bound.right = 512;
	bound.bottom = 96;

	if (!incombat) return;

	iconhand = NIL;

	if (body > 9)
	{
		if (monster[body - 10].stamina < 1) return;
		size = monster[body - 10].size;
		temp = monster[body - 10].f62;
		if (monster[body - 10].lr == 1) temp += 308;
		iconhand = GetCIcon(temp);
		bodyrect.top = 32 * monpos[body - 10][1];
		bodyrect.left = 32 * monpos[body - 10][0];
		if (monster[body - 10].traiter)
		{
			bound.left += 64;
			bound.right += 64;
		}
	}
	else
	{
		if (c[body].stamina < 1) return;
		iconhand = GetCIcon(c[body].iconid);
		bodyrect.top = 32 * pos[body][1];
		bodyrect.left = 32 * pos[body][0];
		if (c[body].traiter)
		{
			bound.left += 64;
			bound.right += 64;
		}
	}

	bodyrect.bottom = bodyrect.top + 32;
	bodyrect.right = bodyrect.left + 32;

	if ((size == 1) || (size == 3))
	{
		bodyrect.top -= 32;
		bound.top -= 32;
	}
	if (size > 1)
	{
		bodyrect.left -= 32;
		bound.left -= 32;
	}

	SetPort(look);
	if ((body == q[lightthresh]) || (force))
	{
		if (!where)
			CopyBits(*gthePixels_bm, &look->portBits, &bound, &bodyrect, 0, NIL);
		else
			CopyBits(*gthePixels_bm, *gbuff1, &bound, &bodyrect, 0, NIL);
	}

	if ((!where) && (iconhand))
		PlotCIcon(&bodyrect, iconhand);
	else if (iconhand)
	{
		SetPort(mainwin);
		PlotCIcon(&itemRect, iconhand);
		SetPort(look);
		CopyMask((BitMap *)&((*iconhand)->iconPMap), &((*iconhand)->iconMask), *gbuff1,
			&((*iconhand)->iconPMap.bounds), &((*iconhand)->iconPMap.bounds), &bodyrect);
	}
	if (iconhand) DisposeCIcon(iconhand);
}

/************************* dropitem **********************/
void dropitem(who, itemid, itemnum, dropsound)
char who;
short itemid;
char itemnum;
Boolean dropsound;
{
	short t;
	Boolean ok = TRUE;

	loaditem(itemid);
	if (dropsound) sound(655);

	/* Changed in 3.3: abort drop if removeitem fails (e.g. cursed item) */
	if (c[who].items[itemnum].equip)
	{
		if (!removeitem(who, itemnum, FALSE, FALSE))
			ok = FALSE;
	}

	if (ok)
	{
		c[who].load -= (item.pad1a[0] + c[who].items[itemnum].charge * item.pad60[0]);
		for (t = itemnum; t < 29; t++) c[who].items[t] = c[who].items[t + 1];
		c[who].numitems--;
		c[who].items[29].id = c[who].items[29].ident = c[who].items[29].equip = c[who].items[29].charge = 0;
		movecalc(who);
	}
}
