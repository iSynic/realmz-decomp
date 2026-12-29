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

		if ((temp < 61) && (temp != tempold))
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

/********************************* combatmap ***********************/
void combatmap(void)
{
	char unused_b, rowtoggle, count;
	FILE *fp;
	short x, tttt, ttt, t, tt, loop, y, temp2;

	unused_b = 0;
	rowtoggle = 0;
	count = 0;
	mapshiftx = mapshifty = 0;

	if (!indung)
	{
		x = lookx - 15 + partyx;
		y = looky - 15 + partyy;
	}
	else
	{
		x = floorx - 15;
		y = floory - 15;
	}

	if (x < 0) { mapshiftx = x * 3; x = 0; }
	if (y < 0) { mapshifty = y * 3; y = 0; }
	if (x > 60) { mapshiftx = (x - 60) * 3; x = 60; }
	if (y > 60) { mapshifty = (y - 60) * 3; y = 60; }

	if (indung)
	{
		for (t = 0; t < 30; t++)
		{
			count = 0;
			if (rowtoggle == 1) rowtoggle = 0;
			else rowtoggle = 1;
			for (tt = 0; tt < 30; tt++)
			{
				temp = field[tt + y][t + x];
				temp2 = 52 + rowtoggle + count++;
				if (count == 2) count = 0;
				if (temp2 == 54) temp2 = 52;
				if (BitTst(&temp, 15)) temp2 = 51;
				if (BitAnd(temp, 20238)) temp2 = 52;
				for (ttt = 0; ttt < 3; ttt++)
				{
					for (tttt = 0; tttt < 3; tttt++)
					{
						tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_base[temp2][tttt][ttt];
					}
				}
			}
		}
	}
	else
	{
		for (tt = 0; tt < 30; tt++)
		{
			for (t = 0; t < 30; t++)
			{
				for (tttt = 0; tttt < 3; tttt++)
				{
					for (ttt = 0; ttt < 3; ttt++)
					{
						temp = field[t + x][tt + y];
						if (temp > 999)
						{
							temp -= 1000;
							if (temp > 999)
							{
								temp -= 1000;
								if (temp > 999) temp -= 1000;
							}
						}
						else if (temp < -999)
						{
							temp += 1000;
							if (temp < -999)
							{
								temp += 1000;
								if (temp < -999) temp += 1000;
							}
						}
retry_tile:
						if (twixt(temp, 61, 114))
						{
							if (twixt(temp, 61, 93)) temp = (temp - 58) / 4;
							else temp -= 85;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_road[temp][tttt][ttt];
						}
						else if (twixt(temp, 169, 183))
						{
							temp -= 169;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_spec1[temp][tttt][ttt];
						}
						else if (twixt(temp, land_min_wall, land_max_wall))
						{
							tempfield[t * 3 + ttt][tt * 3 + tttt] = -1;
						}
						else if (twixt(temp, 1, 60))
						{
							temp -= 1;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_base[temp][tttt][ttt];
						}
						else if (twixt(temp, 130, 146))
						{
							temp -= 130;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_spec2[temp][tttt][ttt];
						}
						else if (temp > 0)
						{
							tempfield[t * 3 + ttt][tt * 3 + tttt] = randrange(land_base_lo, land_base_hi);
							for (loop = 4; loop < 8; loop++)
							{
								if (Rand(100) <= land_chance[loop])
								{
									tempfield[t * 3 + ttt][tt * 3 + tttt] = randrange(land_pair[loop][0], land_pair[loop][1]);
								}
							}
							if (Rand(100) <= land_tree_chance)
							{
								if (twixt(tempfield[t * 3 + ttt][tt * 3 + tttt], land_base_lo, land_spec_hi))
								{
									if (twixt(tempfield[t * 3 + ttt][tt * 3 + tttt - 1], land_base_lo, land_spec_hi))
									{
										tempfield[t * 3 + ttt][tt * 3 + tttt] = randrange(land_tree_lo, land_tree_hi);
										tempfield[t * 3 + ttt][tt * 3 + tttt - 1] = tempfield[t * 3 + ttt][tt * 3 + tttt] + land_tree_delta;
									}
								}
							}
						}
						else
						{
							getfilename("Data SID");
							if ((fp = fopen(filename, "rb")) == NULL) scratch(8);
							fseek(fp, (long)abs(temp) * 2, SEEK_SET);
							fread(&temp, 2, 1, fp);
							fclose(fp);
							goto retry_tile;
						}
					}
				}
			}
		}
	}

	/* Copy tempfield into field and resolve negative forest/rubble sentinels */
	for (x = 0; x < 90; x++)
	{
		for (tt = 0; tt < 90; tt++)
		{
			field[tt][x] = tempfield[tt][x];
			if (field[tt][x] < 0)
			{
				switch (field[tt][x])
				{
				case -1:
					if ((twixt(field[tt][x], land_base_lo, land_spec_hi) || field[tt][x] < 0 || twixt(field[tt][x], land_tree_lo, land_tree_hi)) &&
						(twixt(field[tt][x - 1], land_base_lo, land_spec_hi) || field[tt][x - 1] < 0 || twixt(field[tt][x - 1], land_tree_lo, land_tree_hi)))
					{
						if (Rand(100) < 20)
						{
							field[tt][x] = randrange(land_tree_lo, land_tree_hi);
							if (twixt(field[tt][x - 1], land_tree_lo, land_tree_hi))
								field[tt][x - 1] = 110;
							else
								field[tt][x - 1] = field[tt][x] + land_tree_delta;
							break;
						}
					}
					field[tt][x] = randrange(land_base_lo, land_base_hi);
					break;

				case -2:
					if (Rand(100) < 41)
						field[tt][x] = randrange(land_rubble_lo, land_rubble_hi);
					else if (Rand(100) < 21)
						field[tt][x] = randrange(land_spec_lo, land_spec_hi);
					else
						field[tt][x] = randrange(land_base_lo, land_base_hi);
					break;

				case -3:
					if (Rand(100) < 11)
						field[tt][x] = randrange(land_rubble_lo, land_rubble_hi);
					else if (Rand(100) < 11)
						field[tt][x] = randrange(land_spec_lo, land_spec_hi);
					else
						field[tt][x] = randrange(land_base_lo, land_base_hi);
					break;

				case -4:
					if (Rand(100) < 11)
						field[tt][x] = randrange(land_rubble_lo, land_rubble_hi);
					else if (Rand(100) < 41)
						field[tt][x] = randrange(land_spec_lo, land_spec_hi);
					else
						field[tt][x] = randrange(land_base_lo, land_base_hi);
					break;
				}
			}
		}
	}
}

/************************* combatupdate ***********************/
void combatupdate(short body)
{
	char temp, tempmax;

	SetPort(mainwin);
	TextSize(15);
	TextMode(1);

	if (body < 10)
	{
		temp = c[body].pad3d;
		tempmax = c[body].movementmax;
	}
	else
	{
		temp = monster[body - 10].movement;
		tempmax = monster[body - 10].pad0_4[0];
	}

	box.top = 354;
	box.left = 167;
	box.right = box.left + 25;
	box.bottom = box.top + 15;
	EraseRect(&box);

	if (temp < tempmax) ForeColor(redColor);
	else ForeColor(yellowColor);
	MoveTo(170, 365);
	string(temp);
}

/************************ combatupdate2 ***********************/
void combatupdate2(body)
char body;
{
	Rect iconrect;

	SetPort(mainwin);
	TextFont(font);
	RGBBackColor(&greycolor);
	lastshown = body;

	if (!infocombat)
	{
		pict(153 - (8 * inspell), buttons);
		pict(156 + 18 * inspell, infosmall);
		number();
	}
	else if (!inspell)
	{
		flashrange(body, charup);
	}

	pict(166, info);
	TextSize(15);

	iconrect.top = 344;
	iconrect.left = 23;
	iconrect.right = iconrect.left + 32;
	iconrect.bottom = iconrect.top + 32;

	iconhand = NIL;

	if (body < 10)
	{
		iconhand = GetCIcon(c[body].iconid);
		if (body == q[lightthresh])
		{
			if (c[body].armor[15])
			{
				buttonrect = (*melee)->contrlRect;
				upbutton(TRUE);
			}
			if (!c[body].pad6a2) loaditem(c[body].armor[2]);
			else loaditem(c[body].armor[15]);

			if ((item.sp2 > 1100) && (!inspell))
			{
				buttonrect = (*combatitem)->contrlRect;
				upbutton(TRUE);
			}
		}
	}
	else
	{
		size = monster[body - 10].size;
		temp = monster[body - 10].f62;
		if (monster[body - 10].lr == 1) temp += 308;
		iconhand = GetCIcon(temp);

		if ((size == 1) || (size == 3))
		{
			iconrect.top -= 16;
			iconrect.bottom += 16;
		}
		if (size > 1)
		{
			iconrect.left -= 16;
			iconrect.right += 16;
		}
	}

	if (iconhand)
	{
		PlotCIcon(&iconrect, iconhand);
		DisposeCIcon(iconhand);
	}

	ForeColor(yellowColor);
	MoveTo(170, 365);

	if (body < 10)
	{
		string(c[body].pad3d);
		MoveTo(265, 341);
		string(c[body].ac);
		MoveTo(169, 341);
		string(c[body].stamina);
		MoveTo(173, 390);
		string(c[body].spellpoints);
	}
	else
	{
		string(monster[body - 10].movement);
		MoveTo(265, 341);
		string(monster[body - 10].pad0_4[1]);
		MoveTo(169, 341);
		string(monster[body - 10].stamina);
		MoveTo(173, 390);
		string(monster[body - 10].pad64[0]);
	}

	iconrect.top = 397;
	iconrect.left = 7;
	iconrect.right = iconrect.left + 32;
	iconrect.bottom = iconrect.top + 32;

	MoveTo(115, 408);
	TextSize(13);
	iconhand = NIL;

	if (body < 10)
	{
		if (c[body].pad6a2)
		{
			if (c[body].armor[15])
			{
				loaditem(c[body].armor[15]);
				reply = 0;
				if (c[body].missilenum) reply = 1;
				GetIndString(tempstr, getselection(item.itemid) + reply, item.pad08);
				iconhand = GetCIcon(item.icon);
			}
			else
			{
				iconhand = GetCIcon(7002);
				GetIndString(tempstr, 3, 4);
				c[body].pad6a2 = 0;
			}
		}
		else
		{
			if (c[body].armor[2])
			{
				loaditem(c[body].armor[2]);
				reply = 0;
				if (c[body].weaponnum) reply = 1;
				GetIndString(tempstr, getselection(item.itemid) + reply, item.pad08);
				iconhand = GetCIcon(item.icon);
			}
			else
			{
				iconhand = GetCIcon(7002);
				GetIndString(tempstr, 3, 4);
			}
		}
		DrawString(tempstr);
		if (iconhand)
		{
			PlotCIcon(&iconrect, iconhand);
			DisposeCIcon(iconhand);
		}
		MoveTo(120, 428);
		CtoPstr(c[body].name);
		DrawString((StringPtr)c[body].name);
		PtoCstr((StringPtr)c[body].name);
	}
	else
	{
		if (monster[body - 10].weapon)
		{
			loaditem(monster[body - 10].weapon);
			GetIndString(tempstr, getselection(item.itemid), item.pad08);
			iconhand = GetCIcon(item.icon);
		}
		else
		{
			iconhand = GetCIcon(7002);
			GetIndString(tempstr, 3, 4);
		}
		DrawString(tempstr);
		if (iconhand)
		{
			PlotCIcon(&iconrect, iconhand);
			DisposeCIcon(iconhand);
		}
		GetIndString(tempstr, 5000, monster[body - 10].pict + 1);
		MoveTo(120, 428);
		DrawString(tempstr);
	}

	MoveTo(73, 449);
	if (body < 10)
	{
		if (c[body].weaponsound != 38)
		{
			if (c[body].pad6a2) temp = c[body].armor[15];

			for (t = 0; t < c[body].numitems; t++)
			{
				if (c[body].items[t].id == temp) break;
			}
			if (c[body].items[t].charge < 0) DrawString("\p--");
			else string(c[body].items[t].charge);
		}
		else DrawString("\p--");
	}
	else
	{
		if (monster[body - 10].weapon) DrawString("\p??");
		else DrawString("\p--");
	}

	for (t = 0; t < 40; t++)
	{
		if (((body < 10) && (c[body].condition[t])) ||
			((body > 9) && (monster[body - 10].condition[t])))
		{
			GetIndString(tempstr, 133, t + 1);
			MoveTo(120, 449);
			DrawString(tempstr);
			return;
		}
	}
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
}

/********************* delay *******************/
void delay(short timedelay)
{
	long oldtick, newtick;

	if (!timedelay) timedelay = delayspeed;
	oldtick = TickCount();
	for (;;) if (TickCount() - oldtick > timedelay) return;
}

/***************************** Display ****************************/
void Display(void)
{
	short t, charge;
	short start, stop;

	compactheap();
	if (gCurCtrl != charitemsvert) gCurCtrl = shopitemsvert;
	curControlValue = GetCtlValue(gCurCtrl);

	icon.left = 390;
	start = 0;
	stop = 9;

	if (displaytag)
	{
		start = gshopitem - 1;
		if (displaytag == 1) stop = gshopitem;
	}
	displaytag = 0;

	compactitems(cl);
	compactitems(cr);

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
		ploticon(tempid);
		if (tempid) showcharge2(charge);
		shopequip = FALSE;
	}

	if ((skiptest) || (skip)) return;

	for (;;)
	{
		switch (shopflag)
		{
		case 1:
			ploticon3(130, buttonrect);
			break;
		case 4:
			itemRect.top = 0;
			itemRect.bottom = 387;
			itemRect.left = 263;
			itemRect.right = itemRect.left + 114;
			pict(170, itemRect);
			HideControl(charitemsvert);
			HideControl(shopitemsvert);
			ShowControl(charitemsvert);
			ShowControl(shopitemsvert);
			break;
		case 2:
			ploticon3(136, (*shopbtn1)->contrlRect);
			break;
		case 3:
			ploticon3(136, (*shopbtn2)->contrlRect);
			break;
		}
		shopflag = 0;

		WaitNextEvent(everyEvent, &gTheEvent, 0, NIL);
		switch (gTheEvent.what)
		{
		case osEvt:
			if ((gTheEvent.message >> 24) == 1)
			{
				if (suspended)
				{
					sound(20003);
					suspended = FALSE;
					updatemain(TRUE);
					FlushEvents(everyEvent, 0);
				}
				else suspended = TRUE;
			}
			break;
		case mouseDown:
			handleshopevent(0);
			break;
		case keyDown:
			t = gTheEvent.message;
			gCurCtrl = NIL;
			handleshopevent(t);
			break;
		}
	}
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

	loaditem(itemid);
	if (dropsound) sound(655);

	if (c[who].items[itemnum].equip)
		removeitem(who, itemnum, FALSE, FALSE);

	c[who].load -= (item.pad1a[0] + c[who].items[itemnum].charge * item.pad60[0]);
	for (t = itemnum; t < 29; t++) c[who].items[t] = c[who].items[t + 1];
	c[who].numitems--;
	c[who].items[29].id = c[who].items[29].ident = c[who].items[29].equip = c[who].items[29].charge = 0;
	movecalc(who);
}

/*************************** combatsetup **************************/
short combatsetup(short mode, short suprise, short combatmode)
{
	FILE *fp;
	Boolean swi = FALSE;
	short temp, lr, ud, start, stop, looplr, loopud;
	Rect goodrect;
	short weapons[9][5][3] = {
		0,50,10, 51,60,20, 61,70,71, 71,95,75, 96,100,24,
		0,35,65, 36,70,37, 71,85,125, 85,94,137, 95,100,138,
		0,40,120, 41,60,37, 61,90,125, 91,95,65, 96,100,138,
		0,40,81, 41,80,92, 81,85,81, 86,93,92, 94,100,136,
		0,35,81, 36,70,75, 71,90,81, 91,95,75, 96,100,136,
		0,20,37, 21,40,65, 41,60,75, 61,80,120, 81,100,120,
		0,15,140, 16,30,142, 31,45,120, 46,75,140, 76,100,120,
		0,25,92, 26,50,81, 51,75,120, 76,90,120, 91,100,120,
		0,20,1, 21,40,31, 41,65,75, 66,90,44, 91,100,31
	};
	short direction;
	short monx, mony, weapon, roll;
	char shiftlr, udchar, loop;
	BattleRecord battle;

	if (mode)
	{
		roll = Rand(100);
		weapon = abs(mode) - 1;
		for (temp = 0; temp < 5; temp++)
		{
			if (twixt(roll, weapons[weapon][temp][0], weapons[weapon][temp][1]))
				return (weapons[weapon][temp][2]);
		}
		return (0);
	}

	goodrect.top = goodrect.left = 2;
	goodrect.right = goodrect.bottom = 87;

	fieldx = 45 + mapshiftx;
	fieldy = 45 + mapshifty;

	getfilename("Data BD");
	fp = fopen(filename, "rb");
	fseek(fp, (long)battlenum * sizeof(battle), SEEK_SET);
	fread(&battle, sizeof(battle), 1, fp);
	fclose(fp);

	messageafter = battle.messageafter;
	direction = Rand(360);
	monx = cos(direction) * battle.dist - 5;
	mony = sin(direction) * battle.dist - 5;

	nummon = numenemy = undead = 0;

	getfilename("Data MD");
	fp = fopen(filename, "rb");

	for (t = 0; t < 50; t++)
	{
		monster[t].stamina = monster[t].f6c = monster[t].f70 = monster[t].f6e = monster[t].f72 = 0;
	}

	for (tt = 0; tt < 13; tt++)
	{
		for (t = 0; t < 13; t++)
		{
			if ((battle.battle[t][tt]) && (nummon < 49))
			{
				fseek(fp, (long)abs(battle.battle[t][tt]) * sizeof(monster[0]), SEEK_SET);
				fread(&monster[nummon], sizeof(monster[0]), 1, fp);

				monster[nummon].target = start = -1;
				monster[nummon].pad0_4[3] = -1;
				stop = 1;
				size = monster[nummon].size;

tryagain:
				for (ud = start; ud < stop; ud++)
				{
					for (lr = start; lr < stop; lr++)
					{
						point.h = t + monx + lr + fieldx;
						point.v = tt + mony + ud + fieldy;

						if (PtInRect(point, &goodrect))
						{
							monpos[nummon][0] = t + monx + lr;
							monpos[nummon][1] = tt + mony + ud;

							placemonster(t + monx + lr, tt + mony + ud, nummon);

							if (monster[nummon].f72 <= land_solid_max) goto yep;
							if ((size == 1) || (size == 3))
							{
								if (monster[nummon].f70 <= land_solid_max) goto yep;
							}
							if (size == 3)
							{
								if (monster[nummon].f6c <= land_solid_max) goto yep;
							}
							if (size > 1)
							{
								if (monster[nummon].f6e <= land_solid_max) goto yep;
							}
							goto good;
yep:
							bodyfield(nummon + 10);
						}
					}
				}
				start--;
				stop++;
				goto tryagain;

good:
				monster[nummon].lr = 0;
				monster[nummon].pad6_odd = 0;
				monster[nummon].pad0_4[1] += Rand(3) - 2;
				monster[nummon].pad0_2 += Rand(3) - 2;
				temp = monster[nummon].pad64[0] / 10;
				monster[nummon].pad64[0] += randrange(-temp, temp);

				if (battle.battle[t][tt] < 0) monster[nummon].traiter = 0;

				monster[nummon].stamina = (unsigned char)monster[nummon].pad0_1;
				for (loop = 0; loop < (unsigned char)monster[nummon].pad0_0; loop++)
					monster[nummon].stamina += Rand(8);

				weapon = monster[nummon].weapon;

				/* Update for difficulty level */
				monster[nummon].pad0_4[2] += (2 * howhard);
				for (loop = 0; loop < 6; loop++) monster[nummon].save[loop] += 5 * howhard;
				monster[nummon].pad0_4[1] -= howhard;
				monster[nummon].pad0_2 += howhard;
				monster[nummon].pad0_4[0] += howhard;

				monster[nummon].pad64[0] *= hardscale;
				monster[nummon].stamina *= hardscale;
				if (monster[nummon].stamina < 1) monster[nummon].stamina = 1;
				monster[nummon].staminamax = monster[nummon].stamina;

				if (weapon < 0)
				{
					roll = Rand(100);
					weapon = abs(weapon) - 1;
					for (temp = 0; temp < 5; temp++)
					{
						if (twixt(roll, weapons[weapon][temp][0], weapons[weapon][temp][1]))
							monster[nummon].weapon = monster[nummon].items[0] = weapons[weapon][temp][2];
					}
				}
				if (monster[nummon].traiter)
				{
					numenemy++;
					if (monster[nummon].type1) undead++;
				}
				nummon++;
			}
		}
	}

	numfoes = numenemy;
	udchar = -1;
	shiftlr = 1;

	if (abs(monpos[0][0] - 2) > abs(monpos[0][1])) swi = TRUE;
	if (monpos[0][0] > 1) shiftlr = -1;
	if (monpos[0][1] < 1) udchar = 1;

	for (t = 0; t <= charnum; t++)
	{
		start = -1;
		stop = 1;
		c[t].pad6a2 = 0;
		if (c[t].armor[2])
		{
			loaditem(c[t].armor[2]);
			c[t].weaponsound = item.sound;
		}
		else c[t].weaponsound = 38;

tryagain2:
		for (loopud = start; loopud < stop; loopud++)
		{
			for (looplr = start; looplr < stop; looplr++)
			{
				if (!swi)
				{
					pos[t][0] = t - 3 * abs(t / 3) + abs(t / 3) * shiftlr + looplr;
					pos[t][1] = (t / 3) * udchar + loopud;
				}
				else
				{
					pos[t][0] = (t / 3) * shiftlr + looplr;
					pos[t][1] = t - 3 * abs(t / 3) + abs(t / 3) * udchar + loopud;
				}

				point.h = pos[t][0] + fieldx;
				point.v = pos[t][1] + fieldy;

				if (PtInRect(point, &goodrect))
				{
					if (field[pos[t][0] + fieldx][pos[t][1] + fieldy] > land_solid_max)
					{
						c[t].pad2_10 = field[pos[t][0] + fieldx][pos[t][1] + fieldy];
						field[pos[t][0] + fieldx][pos[t][1] + fieldy] = t;
						goto good2;
					}
				}
			}
		}
		start--;
		stop++;
		goto tryagain2;

good2:
		c[t].target = -1;
		c[t].pad1a = c[t].hasturned = c[t].pad3b_odd = 0;
		if (c[t].stamina > 0)
		{
			movecalc(t);
			c[t].pad3d = c[t].movementmax;
		}
	}

	for (t = 0; t < nummon; t++)
	{
		if (monpos[t][0] < pos[0][0]) monster[t].lr = 1;
		else if (monpos[t][0] > pos[0][0]) monster[t].lr = -1;
	}

	getbattleorder(suprise);
	lightthresh = 0;

	for (t = 0; t <= charnum; t++)
	{
		c[t].pad1b = 0;
		if ((c[t].stamina < 1) || ((combatmode) && (!track[t])))
		{
			bodyfield(t);
			c[t].inbattle = FALSE;
			q[c[t].position] = -1;
			pos[t][0] = pos[t][1] = c[t].position = -1;
		}
		else c[t].inbattle = TRUE;
		updatelight(t, FALSE);
	}

	if (suprise) flashmessage("", 100, 30, 0, -1);

	if (q[1] < 10) centercombat(pos[q[1]][0], pos[q[1]][1]);
	else centercombat(monpos[q[1] - 10][0], monpos[q[1] - 10][1]);

	DisableItem(gFile, 5);
	fclose(fp);
	getup(FALSE);
	return (0);
}

