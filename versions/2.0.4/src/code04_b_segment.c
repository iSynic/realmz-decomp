/*
 * Realmz 2.0.4 - CODE 4 Part B, File 1 (10 functions)
 *
 * Functions:
 *   combatinfo    (0xA0040004,  328 B)
 *   checkdelay    (0xA004014C,   56 B)
 *   combatsetup   (0xA0044458, 3972 B)
 *   combatupdate  (0xA00453DC,  198 B)
 *   combatupdate2 (0xA00454A2, 2092 B)
 *   compactitems  (0xA0045CCE,  306 B)
 *   delay         (0xA0045E00,   48 B)
 *   Display       (0xA0045E30,  518 B)
 *   drawbody      (0xA0046036,  618 B)
 *   dropitem      (0xA00462A0,  234 B)
 */

#include <math.h>
#include "realmz_globals.h"

/* 2.0.4 210-byte (0xD2) MonsterRecord (adds 40-byte monname at +0xAA) */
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
} MonsterRecord204;

extern MonsterRecord204 monster204[];
#define monster monster204
extern short incombat204;
#define incombat incombat204
extern short inspell204;
#define inspell inspell204
extern short reply204;
#define reply reply204
extern short nummon204;
#define nummon nummon204
extern short undead204;
#define undead undead204
extern short lg204;
#define lg lg204
extern char incr204;
#define incr incr204

/* 2.0.4 CharRecord with char toggle at +0xF6 */
typedef struct {
	long age;
	short tohit;
	char dodge;
	char missile;
	char pad0c;
	char traiter;
	char normattacks;
	char pad1a;
	char pad1b;
	char target;
	char numitems;
	char weaponsound;
	char pad2_10;
	char staminadice;
	char attackbonus;
	char magco;
	char position;
	char maglu;
	char pad3_16;
	char magst;
	char pad3[2];
	char st;
	char in;
	char wi;
	char de;
	char co;
	char lu;
	char ch;
	char movebonus;
	char ac;
	char magres;
	char damage;
	char race;
	char pad3c_b;
	char gender;
	char level;
	char pad3d;
	char movementmax;
	char pad3b_odd;
	char pad3b[7];
	char inbattle;
	unsigned short load;
	unsigned short loadmax;
	short stamina;
	short staminamax;
	short portrait;
	short iconid;
	short spellpoints;
	short spellpointsmax;
	char pad5_44[4];
	char name[30];
	unsigned short money[3];
	char caste;
	char pad5c;
	char condition[40];
	char spellbook[7][12];
	char special[12];
	char toggle;
	char pad6a3;
	short nohands;
	short armor[20];
	short weaponnum;
	short missilenum;
	ItemSlot items[30];
	ScrollSlot scrollcase[5];
	char hasturned;
	char f1ef;
	char bleeding;
	char f1f1;
	char spec[14];
	char save[8];
} CharRecord204;

extern CharRecord204 c204[];
#define c c204

/* Extra CODE 4 globals (defined in code04_b_stubs.c) */
extern short infocombat;
extern long oldtime;
extern short oldspeed;
extern short mapshiftx, mapshifty;
extern unsigned char land_solid_max;
extern short battlenum;
extern short messageafter;
extern char numenemy;
extern short numfoes;
extern short howhard;
extern char track[10];
extern MenuHandle gFile;
extern short lastshown;
extern Rect buttons;
extern Rect info;
extern Rect infosmall;
extern ControlHandle melee;
extern ControlHandle combatitem;
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert;
extern ControlHandle shopitemsvert;
extern short curControlValue;
extern char displaytag;
extern short gshopitem;
extern char cl, cr;
extern short shop;
extern short shopselection;
extern short skiptest, skip;
extern Rect bodyrect;
extern BitMap **gthePixels_bm;
extern BitMap **gbuff1;
extern short shopitems[];
extern long freemem;
extern short tyme_yday;
extern char gotword[256];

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
extern short cansee(short x1, short y1, short x2, short y2);
extern void upbutton(short mode);
extern short getselection(short id);
extern void sound(short id);
extern void removeitem(short who, short slot, short a, short b);
extern void updateshop(void);
extern void ploticon(short id, short mode);
extern void showcharge2(short ch);
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);

#define NIL 0L
#define GetIndString stub_GetIndString
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

/* Forward declarations for intra-segment calls */
void combatupdate(short body);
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

/*************************** combatsetup **************************/
short combatsetup(short mode, short suprise, short combatmode)
{
	FILE *fp = NULL;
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
	char udchar, shiftlr, unused_c, loop;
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

	goodrect.top = goodrect.left = 7;
	goodrect.right = goodrect.bottom = 83;

	fieldx = 45 + mapshiftx;
	fieldy = 45 + mapshifty;

	getfilename("Data BD");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(8);
	fseek(fp, abs(battlenum) * sizeof(battle), SEEK_SET);
	fread(&battle, sizeof(battle), 1, fp);
	fclose(fp);

	messageafter = battle.messageafter;
	direction = Rand(360);
	battle.dist = randrange(battle.dist / 2, battle.dist);
	monx = cos(direction) * battle.dist - 5;
	mony = sin(direction) * battle.dist - 5;

	nummon = numenemy = undead = 0;

	getfilename("Data MD");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(9);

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
				monster[nummon].pad5 = 0;
				fseek(fp, abs(battle.battle[t][tt]) * sizeof(monster[0]), SEEK_SET);
				fread(&monster[nummon], sizeof(monster[0]), 1, fp);

				if (!monster[nummon].pad0_0) goto skipmonster;

				monster[nummon].target = start = -1;
				monster[incr].pad6[0] = 0;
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
				monster[nummon].pad0_4[2] += (3 * howhard);
				for (loop = 0; loop < 6; loop++) monster[nummon].save[loop] += 7 * howhard;
				monster[nummon].pad0_4[1] -= (2 * howhard);
				monster[nummon].pad0_2 += howhard;

				monster[nummon].pad64[0] *= (1 + (howhard * 0.33L));
				monster[nummon].stamina *= (1 + (howhard * 0.33L));
				if (monster[nummon].stamina < 1) monster[nummon].stamina = 1;
				monster[nummon].stamina += (tyme_yday / (180 - (30 * howhard)));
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
skipmonster:
			swi = FALSE;
		}
	}

	numfoes = numenemy;
	ud = -1;
	shiftlr = 1;

	if (abs(monpos[0][0] - 2) > abs(monpos[0][1])) swi = TRUE;
	if (monpos[0][0] > 1) shiftlr = -1;
	if (monpos[0][1] < 1) ud = 1;

	for (t = 0; t <= charnum; t++)
	{
		start = -1;
		stop = 1;
		c[t].traiter = c[t].bleeding = c[t].toggle = 0;
		if (c[t].armor[2])
		{
			loaditem(c[t].armor[2]);
			c[t].weaponsound = item.sound;
		}
		else if (c[t].armor[15])
		{
			c[t].toggle = 1;
			c[t].weaponsound = (30 + c[t].gender * 8);
		}
		else c[t].weaponsound = (30 + c[t].gender * 8);

tryagain2:
		for (loopud = start; loopud < stop; loopud++)
		{
			for (looplr = start; looplr < stop; looplr++)
			{
				if (!swi)
				{
					pos[t][0] = t - 3 * abs(t / 3) + abs(t / 3) * shiftlr + looplr;
					pos[t][1] = (t / 3) * ud + loopud;
				}
				else
				{
					pos[t][0] = (t / 3) * shiftlr + looplr;
					pos[t][1] = t - 3 * abs(t / 3) + abs(t / 3) * ud + loopud;
				}

				point.h = pos[t][0] + fieldx;
				point.v = pos[t][1] + fieldy;

				if (PtInRect(point, &goodrect))
				{
					temp = field[pos[t][0] + fieldx][pos[t][1] + fieldy];
					if (temp > land_solid_max)
					{
						c[t].pad2_10 = temp;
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
		c[t].inbattle = TRUE;
		c[t].pad1b = 0;
		if ((c[t].stamina < 1) || ((combatmode) && (!track[t])))
		{
			bodyfield(t);
			c[t].inbattle = FALSE;
			q[c[t].position] = -1;
			pos[t][0] = pos[t][1] = c[t].position = -1;
		}
		updatelight(t, FALSE);
	}

	if (suprise) flashmessage("", 30, 100, -1, 0);

	if (q[1] < 10) centercombat(pos[q[1]][0], pos[q[1]][1]);
	else centercombat(monpos[q[1] - 10][0], monpos[q[1] - 10][1]);

	DisableItem(gFile, 3);
	DisableItem(gFile, 4);
	fclose(fp);
	getup(FALSE);
}

/************************* combatupdate ***********************/
void combatupdate(short body)
{
	char temp, tempmax;

	SetPort(mainwin);
	TextFont(font);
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
	if (temp < 0) temp = 0;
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
			if (!c[body].toggle) loaditem(c[body].armor[2]);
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
		string(c[body].stamina);
		MoveTo(173, 390);
		string(c[body].spellpoints);
	}
	else
	{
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
		if (c[body].toggle)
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
				c[body].toggle = 0;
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
			if (c[body].toggle) temp = c[body].armor[15];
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
	long oldtick, newtick;

	if (!timedelay) timedelay = delayspeed;
	oldtick = TickCount();
	for (;;) if (TickCount() - oldtick > timedelay) return;
}

/***************************** Display ****************************/
void Display(short mode)
{
	short t, charge;
	short start, stop;
	long grow;

	freemem = MaxMem(&grow);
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
		if (tempid) showcharge2(charge);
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
