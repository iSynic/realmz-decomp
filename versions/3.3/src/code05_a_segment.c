/*
 * Realmz 3.3 -- CODE 5 Unit A (0xA0050004..0xA00517C4, 3 functions).
 *
 * Tactical combat map expansion (combatmap), movement/stamina HUD refresh (combatupdate),
 * and full combatant info panel refresh (combatupdate2).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

/* 210-byte (0xD2) 3.3 monster record */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	unsigned char movementmax; /* +0x04 */
	char pad0_5[3];        /* +0x05 ac */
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
	short spellpoints;     /* +0x64 .. +0x65 */
	short pad66;           /* +0x66 .. +0x67 */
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
	char attacknum;        /* +0xA4 */
	char pad6_a5[3];       /* +0xA5 .. +0xA7 */
	short spellpointsmax;  /* +0xA8 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 */
} MonsterRecord33;

extern MonsterRecord33 monster33[];
#define monster monster33

/* In CharRecord, pad6a2 at +0xF6 has toggle byte at +0xF6 */
#define CHAR_TOGGLE(idx) (*(char *)&c[idx].pad6a2)

extern short mapshiftx, mapshifty;
extern short lastshown;
extern short inspell33, reply33;
#define inspell inspell33
#define reply reply33
extern char infocombat, land_tileset;
extern unsigned char land_min_wall, land_max_wall;
extern unsigned char land_base_lo, land_base_hi, land_rubble_lo, land_rubble_hi;
extern unsigned char land_tree_lo, land_tree_hi, land_spec_lo, land_spec_hi;
extern unsigned char land_pair[8][2];
extern char land_chance[8];
extern char land_tree_chance, land_tree_delta;
extern long floorx, floory;
extern char q33[110];
#define q q33
extern short tile_road[1][3][3];
extern short tile_base[1][3][3];
extern short tile_spec1[1][3][3];
extern short tile_spec2[1][3][3];
extern short tile_spec3[1][3][3];
extern short tile_custom4[1][3][3];
extern short tempfield[1][90];
extern Rect buttons, infosmall, info;
extern ControlHandle melee, combatitem;
extern char gotword[256];

extern short Rand(short max);
extern short twixt(short val, short lo, short hi);
extern short randrange(short lo, short hi);
extern void string(short val);
extern void pict(short id, Rect r);
extern void number(void);
extern void flashrange(short which, short who);
extern short cansee(short fx, short fy, short tx, short ty);
extern void upbutton(short mode);
extern void loaditem(short id);
extern short getselection(short tid);

void combatupdate(short body);

/********************************* combatmap (CODE 05 + 0x0004, 3514B) *******/
/* Changed in 3.3: added land_tileset == 4 custom 3x3 tile expansion path. */
void combatmap(void)
{
	char unused_b, rowtoggle, count;
	FILE *fp = NULL;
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
	else if (land_tileset == 4)
	{
		/* Added in 3.3: custom tileset 4 direct 3x3 lookup */
		for (t = 0; t < 30; t++)
		{
			for (tt = 0; tt < 30; tt++)
			{
				temp = field[t + x][tt + y] - 1;
				BitClr(&temp, 1L);
				if (temp < 0) temp = 110;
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
				if (temp > 200) temp = 110;
				for (ttt = 0; ttt < 3; ttt++)
				{
					for (tttt = 0; tttt < 3; tttt++)
					{
						tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_custom4[temp][tttt][ttt];
						if (tempfield[t * 3 + ttt][tt * 3 + tttt] == 111)
						{
							if (Rand(1000) < 35)
								tempfield[t * 3 + ttt][tt * 3 + tttt] = Rand(2) + 96;
						}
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
						BitClr(&temp, 1L);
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
						else if (twixt(temp, 184, 185))
						{
							tempfield[t * 3 + ttt][tt * 3 + tttt] = -3;
						}
						else if (twixt(temp, 187, 189))
						{
							temp -= 187;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_spec3[temp][tttt][ttt];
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
							temp = 155;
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

				case -5:
					if (Rand(100) < 86)
						field[tt][x] = Rand(2) + 185;
					else
						field[tt][x] = Rand(2) + 187;
					break;
				}
			}
		}
	}
}

/************************* combatupdate (CODE 05 + 0x0DBE, 290B) *************/
/* Changed in 3.3: added RGBBackColor(&greycolor) and stamina redraw. */
void combatupdate(short body)
{
	short temp, tempmax;
	short stam, stammax;

	SetPort(mainwin);
	TextFont(font);
	TextSize(15);
	TextMode(1);
	RGBBackColor(&greycolor);

	if (body < 10)
	{
		temp = c[body].pad3d;
		tempmax = c[body].movementmax;
		stam = c[body].stamina;
		stammax = c[body].staminamax;
	}
	else
	{
		temp = monster[body - 10].movement;
		tempmax = monster[body - 10].movementmax;
		stam = monster[body - 10].stamina;
		stammax = monster[body - 10].staminamax;
	}

	box.top = 354;
	box.left = 167;
	box.right = box.left + 35;
	box.bottom = box.top + 15;
	EraseRect(&box);

	if (temp < tempmax) ForeColor(whiteColor);
	else ForeColor(yellowColor);
	MoveTo(169, 366);
	if (temp < 0) temp = 0;
	string(temp);

	box.top = 329;
	box.bottom = box.top + 15;
	EraseRect(&box);
	if (stam < stammax) ForeColor(whiteColor);
	else ForeColor(yellowColor);
	MoveTo(169, 341);
	string(stam);
}

/************************ combatupdate2 (CODE 05 + 0x0EE0, 2276B) ************/
/* Changed in 3.3: whiteColor highlights for damaged stamina/SP, item STR# calc. */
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
		if (body < 9)
		{
			if (!cansee(pos[charup][0], pos[charup][1], pos[body][0], pos[body][1]))
				DrawString("\p Blocked");
		}
		else
		{
			if (!cansee(pos[charup][0], pos[charup][1], monpos[body - 10][0], monpos[body - 10][1]))
				DrawString("\p Blocked");
		}
	}

	pict(166, info);
	TextSize(15);

	iconrect.top = 344;
	iconrect.left = 23;
	iconrect.right = iconrect.left + 32;
	iconrect.bottom = iconrect.top + 32;

	iconhand = 0L;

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
			if (!CHAR_TOGGLE(body)) loaditem(c[body].armor[2]);
			else loaditem(c[body].armor[15]);

			if (item.sp2 > 1100)
			{
				for (t = 0; t < c[body].numitems; t++)
				{
					if (c[body].items[t].id == item.itemid) break;
				}
				if ((c[body].items[t].charge) && (!inspell))
				{
					buttonrect = (*combatitem)->contrlRect;
					upbutton(TRUE);
				}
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

	combatupdate(body);

	ForeColor(yellowColor);
	MoveTo(265, 341);

	if (body < 10)
	{
		string(c[body].ac);
		MoveTo(169, 341);
		if (c[body].stamina < c[body].staminamax) ForeColor(whiteColor);
		string(c[body].stamina);
		MoveTo(173, 390);
		if (c[body].spellpoints < c[body].spellpointsmax) ForeColor(whiteColor);
		else ForeColor(yellowColor);
		string(c[body].spellpoints);
	}
	else
	{
		string(monster[body - 10].pad0_5[0]);
		MoveTo(169, 341);
		if (monster[body - 10].stamina < monster[body - 10].staminamax) ForeColor(whiteColor);
		string(monster[body - 10].stamina);
		MoveTo(173, 390);
		if (monster[body - 10].spellpoints < monster[body - 10].spellpointsmax) ForeColor(whiteColor);
		else ForeColor(yellowColor);
		string(monster[body - 10].spellpoints);
	}

	ForeColor(yellowColor);
	iconrect.top = 397;
	iconrect.left = 7;
	iconrect.right = iconrect.left + 32;
	iconrect.bottom = iconrect.top + 32;

	MoveTo(115, 408);
	TextSize(13);
	iconhand = 0L;

	if (body < 10)
	{
		if (CHAR_TOGGLE(body))
		{
			if (c[body].armor[15])
			{
				loaditem(c[body].armor[15]);
				reply = 0;
				if (c[body].missilenum) reply = 1;
				GetIndString(tempstr, getselection(item.itemid) + reply, (item.itemid - tempselection) + 1);
				iconhand = GetCIcon(item.icon);
			}
			else
			{
				iconhand = GetCIcon(7002);
				GetIndString(tempstr, 3, 4);
				CHAR_TOGGLE(body) = 0;
			}
		}
		else
		{
			if (c[body].armor[2])
			{
				loaditem(c[body].armor[2]);
				reply = 0;
				if (c[body].weaponnum) reply = 1;
				GetIndString(tempstr, getselection(item.itemid) + reply, (item.itemid - tempselection) + 1);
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
			GetIndString(tempstr, getselection(item.itemid), (item.itemid - tempselection) + 1);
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
		strcpy(gotword, monster[body - 10].monname);
		CtoPstr(gotword);
		MoveTo(120, 428);
		DrawString((StringPtr)gotword);
	}

	MoveTo(73, 449);
	if (body < 10)
	{
		if (c[body].weaponsound != 38)
		{
			if (CHAR_TOGGLE(body)) temp = c[body].armor[15];
			else temp = c[body].armor[2];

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
