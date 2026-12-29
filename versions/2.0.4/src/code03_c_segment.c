/*
 * Realmz 2.0.4 — CODE 3 Unit C (5 functions: shopchoice, chooseclass, collide, combaterror, combatmap).
 */

#include "realmz_globals.h"

typedef struct {
	Rect bounds;           /* +0x00 .. +0x07 */
	short spellnum;        /* +0x08 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	char powerlevel;       /* +0x10 */
	char rotate;           /* +0x11 */
	short pad12;           /* +0x12 .. +0x13 (20 bytes in 2.0.4) */
} QueRecord204;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6[45];
} MonsterRecord204;

extern MonsterRecord204 monster204[];
#define monster monster204
extern QueRecord204 que204[20];
#define que que204

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
#define NIL 0L

extern short thePart, curControlValue, shopselection, gshopitem, itemidx;
extern short mapshiftx, mapshifty, winx_a4c8, winy_a4c6, inspell_s, gStop_s;
extern char cl, cr, shop, didattack, skip, ischar, rotate, spellinfo_queicon;
extern unsigned char land_min_wall, land_max_wall, land_solid_max;
extern unsigned char land_base_lo, land_base_hi, land_rubble_lo, land_rubble_hi;
extern unsigned char land_tree_lo, land_tree_hi, land_spec_lo, land_spec_hi;
extern unsigned char land_pair[8][2];
extern char land_chance[8];
extern char land_tree_chance, land_tree_delta;
extern long floorx, floory;
extern char target[40][2];
extern short theshop_num[1000];
extern short tile_road[40][3][3];
extern short tile_base[60][3][3];
extern short tile_spec1[20][3][3];
extern short tile_spec2[20][3][3];
extern short tile_spec3[5][3][3];
extern short tempfield[90][90];
extern Rect errrect;
extern PicHandle picButton;
extern ControlHandle gCurCtrl, shopitemsvert, charitemsvert, goitems, moneybut;
extern ControlHandle weapons, helms, armor, magic, supplies, poolshop, shareshop;
extern ControlHandle rightarrow, leftarrow, rightarrowr, leftarrowr;
extern ControlHandle leftcharacter, rightcharacter, departshop, shopctl_f17e;
extern char shop_flag_a9f0;

extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void helper_113_seg08(short portrait, Rect r, short caste);
extern void saveshop(short mode, char *name);
extern short question(short id);
extern void swap_money(void);
extern void items_entry(void);
extern void Showitems(short mode);
extern void pool(void);
extern void share(void);
extern void showgold(void);
extern void movecalc(short who);
extern void compactitems(short who);
extern void change(short play, short mode);
extern void viewcharacter(short who, short mode);
extern void Display(short mode);
extern void updatemain(short a, short b);
extern void threed(long a, long b, long c);
extern void mainloop2(short mode);
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode);
extern void removeitem(short who, short slot, short a, short b);
extern void wear(short who, short slot, short a, short b);
extern void moveicon(void);
extern void warn(short id);
extern void downbutton(short mode);
extern void upbutton_1(short mode);
extern void loadspell2(short id);
extern void cleartarget(void);
extern void spelltargets(short a, short who, short b);
extern void updatecontrols(void);
extern void pict(short id, Rect r);
extern void updatespell(short force);
extern void helper_4a2(void);
extern void upbutton(void);
extern short twixt(short val, short lo, short hi);
extern short randrange(short lo, short hi);
extern short Rand(short max);
extern void getfilename(char *name);
extern void scratch(short code);

short shopchoice(short key);
void chooseclass(void);
void collide();
void combaterror();
void combatmap(void);

/**************************** shopchoice (CODE 3 + 0x3D26, 4056B) ****************************/
/* Handles all shop/inventory window button clicks, scrollbar tracking, and item actions     */
short shopchoice(short key)
{
	Rect pickrect;
	register char update = FALSE;
	register short idx;

	didattack = FALSE;
	SetPort(gshop);

	if (!key)
	{
		point = gTheEvent.where;
		GlobalToLocal(&point);
		thePart = FindControl(point, gshop, &gCurCtrl);
	}

	c[cl] = characterl;
	if (cr != -1)
		c[cr] = characterr;

	if ((gCurCtrl != shopitemsvert) && (gCurCtrl != charitemsvert))
	{
		temp = shopselection;
		if ((gCurCtrl == goitems) || (key == 0x2269))
		{
			ploticon3(132, (**goitems).contrlRect);
			if (canshop)
				saveshop(1, "");
			if ((moneypool[0]) || (moneypool[1]) || (moneypool[2]))
			{
				c[cl] = characterl;
				c[cr] = characterr;
				shop_flag_a9f0 = 1;
				if (question(-6))
					swap_money();
			}
			DisposeWindow(gshop);
			charselectnew = cl;
			inshop = FALSE;
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			return -1;
		}

		if ((gCurCtrl == moneybut) || (key == 0x2e6d))
		{
			sound(141);
			ploticon3(132, (**moneybut).contrlRect);
			c[cl] = characterl;
			c[cr] = characterr;
			swap_money();
			characterl = c[cl];
			characterr = c[cr];
			Showitems(1);
		}

		if (canshop)
		{
			if ((gCurCtrl == shopctl_f17e) && (cr != -1))
			{
				gCurCtrl = weapons;
				SetRect(&itemRect, 0, 387, 640, 460);
				pict(148, itemRect);
				itemRect.top = 402;
				itemRect.left = 17;
				itemRect.bottom = 434;
				helper_113_seg08(characterl.portrait, itemRect, characterl.caste);
			}
			if (gCurCtrl == weapons)
			{
				sound(141);
				didattack = 1;
				buttonrect = (**weapons).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 0;
				update = TRUE;
			}
			if (gCurCtrl == helms)
			{
				sound(141);
				didattack = 4;
				buttonrect = (**helms).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 400;
				update = TRUE;
			}
			if (gCurCtrl == armor)
			{
				sound(141);
				didattack = 1;
				buttonrect = (**armor).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 200;
				update = TRUE;
			}
			if (gCurCtrl == magic)
			{
				sound(141);
				didattack = 1;
				buttonrect = (**magic).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 600;
				update = TRUE;
			}
			if (gCurCtrl == supplies)
			{
				sound(141);
				didattack = 1;
				buttonrect = (**supplies).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 800;
				update = TRUE;
			}
		}

		if (shop)
			SetCtlMax(shopitemsvert, 191);

		if ((gCurCtrl == poolshop) || (key == 0x2370))
		{
			ploticon3(133, (**poolshop).contrlRect);
			pool();
			showgold();
			ploticon3(134, (**poolshop).contrlRect);
		}

		if ((gCurCtrl == shareshop) || (key == 0x0173))
		{
			ploticon3(133, (**shareshop).contrlRect);
			share();
			showgold();
			ploticon3(134, (**shareshop).contrlRect);
		}

		if (gCurCtrl == rightarrow)
		{
			GetMouse(&point);
			SetRect(&pickrect, 314, 388, 336, 410);
			for (idx = 0; idx <= charnum; idx++)
			{
				if (idx == 3) OffsetRect(&pickrect, 24, -71);
				if (PtInRect(point, &pickrect))
				{
					if ((cl == idx) || (cr == idx) || (idx > charnum))
					{
						sound(142);
					}
					else
					{
						c[cr] = characterr;
						movecalc(cr);
						compactitems(cr);
						cr = idx;
						change(1, 0);
						SetPort(gshop);
					}
				}
				OffsetRect(&pickrect, 0, 24);
			}
		}

		if (gCurCtrl == leftarrow)
		{
			GetMouse(&point);
			SetRect(&pickrect, 262, 388, 284, 410);
			for (idx = 0; idx <= charnum; idx++)
			{
				if (idx == 3) OffsetRect(&pickrect, 24, -71);
				if (PtInRect(point, &pickrect))
				{
					if ((cl == idx) || (cr == idx) || (idx > charnum))
					{
						sound(142);
					}
					else
					{
						c[cl] = characterl;
						movecalc(cl);
						compactitems(cl);
						cl = idx;
						change(1, 0);
						SetPort(gshop);
					}
				}
				OffsetRect(&pickrect, 0, 24);
			}
		}

		if (gCurCtrl == leftcharacter)
		{
			ploticon3(129, (**leftcharacter).contrlRect);
			sound(141);
			charselectnew = cl;
			movecalc(cl);
			viewcharacter(cl, 0);
			Showitems(1);
		}

		if ((gCurCtrl == rightcharacter) && (shop == FALSE))
		{
			ploticon3(129, (**rightcharacter).contrlRect);
			sound(141);
			charselectnew = cr;
			movecalc(cr);
			viewcharacter(cr, 0);
			charselectnew = cl;
			Showitems(1);
		}

		if ((update) && (cr > -1) && (canshop))
		{
			gCurCtrl = rightarrow;
			SetCtlValue(rightarrow, 0);
			cr = -1;
			change(1, 0);
		}

		if (((temp != shopselection) && (cr == -1)) || (update))
		{
			gCurCtrl = shopitemsvert;
			SetCtlValue(shopitemsvert, 0);
			Display(0);
		}
	}

	if ((gCurCtrl == departshop) || (key == 0x240D) || (key == 0x351B))
	{
		sound(141);
		ploticon3(129, (**departshop).contrlRect);
		if (canshop)
			saveshop(1, "");
		if ((moneypool[0]) || (moneypool[1]) || (moneypool[2]))
		{
			c[cl] = characterl;
			c[cr] = characterr;
			if (question(6))
				swap_money();
		}
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
		DisposeWindow(gshop);
		inshop = FALSE;
		if (indung)
		{
			updatemain(TRUE, -1);
			threed(-1L, 0L, 0L);
		}
		mainloop2(-1);
		return 1;
	}

	if (gCurCtrl == shopitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(shopitemsvert, point, 0L);
			skip = TRUE;
			Display(0);
			skip = FALSE;
		}
		else
			thePart = TrackControl(shopitemsvert, point, (ProcPtr)scrollitems);
	}
	else if (gCurCtrl == charitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(charitemsvert, point, 0L);
			skip = TRUE;
			Display(0);
			skip = FALSE;
		}
		else
			thePart = TrackControl(charitemsvert, point, (ProcPtr)scrollitems);
	}
	else if (((point.h > 389) && (point.h < 423)) || ((point.h > 9) && (point.h < 43)))
	{
		gshopitem = 0;
		curControlValue = GetCtlValue(shopitemsvert);
		ischar = FALSE;
		if (point.h < 320)
		{
			ischar = TRUE;
			curControlValue = GetCtlValue(charitemsvert);
		}

		if ((point.v > 15) && (point.v < 48)) gshopitem = 1;
		if ((point.v > 55) && (point.v < 88)) gshopitem = 2;
		if ((point.v > 95) && (point.v < 128)) gshopitem = 3;
		if ((point.v > 135) && (point.v < 168)) gshopitem = 4;
		if ((point.v > 175) && (point.v < 208)) gshopitem = 5;
		if ((point.v > 215) && (point.v < 248)) gshopitem = 6;
		if ((point.v > 255) && (point.v < 288)) gshopitem = 7;
		if ((point.v > 295) && (point.v < 328)) gshopitem = 8;
		if ((point.v > 335) && (point.v < 368)) gshopitem = 9;

		itemidx = gshopitem + curControlValue;
		if ((gshopitem > characterl.numitems) && (ischar))
			gshopitem = 0;
		if ((gshopitem > characterr.numitems) && (!ischar) && (shop == FALSE))
			gshopitem = 0;
		if ((!theshop_num[shopselection + gshopitem + curControlValue - 1]) && (!ischar) && (cr == -1))
			gshopitem = 0;

		if ((gshopitem) && (!ischar))
		{
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				if (cr != -1)
				{
					if (c[cr].items[itemidx - 1].equip)
						removeitem(cr, itemidx - 1, TRUE, FALSE);
					else
						wear(cr, itemidx - 1, TRUE, FALSE);
					characterr = c[cr];
					gCurCtrl = rightarrow;
					change(FALSE, TRUE);
					select[cr] = TRUE;
				}
			}
			else if ((cr != -1) && (!c[cr].items[itemidx - 1].equip))
			{
				moveicon();
				ischar = FALSE;
			}
			else if ((cr != -1) && (c[cr].items[itemidx - 1].equip))
			{
				if (BitAnd(gTheEvent.modifiers, optionKey))
					moveicon();
				else
					warn(60);
			}
			else
				moveicon();
		}

		if ((gshopitem) && (ischar))
		{
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				if (c[cl].items[itemidx - 1].equip)
				{
					removeitem(cl, itemidx - 1, TRUE, FALSE);
					characterl = c[cl];
					gCurCtrl = leftarrow;
					change(FALSE, TRUE);
				}
				else
				{
					wear(cl, itemidx - 1, TRUE, FALSE);
					characterl = c[cl];
					gCurCtrl = leftarrow;
					change(FALSE, TRUE);
				}
			}
			else if (c[cl].items[itemidx - 1].equip)
			{
				if (BitAnd(gTheEvent.modifiers, optionKey))
					moveicon();
				else
					warn(60);
			}
			else
				moveicon();
		}
	}
	return 0;
}

/****************************** chooseclass (CODE 3 + 0x4CFE, 594B) **************************/
/* Run character creation caste-selection dialog (DLOG 131). */
void chooseclass(void)
{
	short oldhit = 2;

	gGeneration = GetNewDialog(131, 0L, (WindowPtr)-1L);
	gStop_s = false;
	SetPort(gGeneration);
	TextSize(21);
	ForeColor(yellowColor);
	TextFont(font);
	MoveWindow(gGeneration, winx_a4c8 + 240, winy_a4c6 + 72, false);
	ShowWindow(gGeneration);

	for (t = 2; t < 10; t++) {
		GetDItem(gGeneration, t, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		GetIndString(tempstr, 131, t - 1);
		DrawPicture(picButton, &itemRect);
		MoveTo(itemRect.left + 30, itemRect.top + 25);
		DrawString(tempstr);
	}

	while (!gStop_s) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit != 18 && itemHit != 1) {
			GetDItem(gGeneration, itemHit + 17, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			sound(130);
			GetDItem(gGeneration, oldhit + 8, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightYellow, &itemRect);
			characterl.caste = itemHit - 1;
			GetDItem(gGeneration, itemHit + 8, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightGreen, &itemRect);
			oldhit = itemHit;
			upbutton_1(0);
		}
		if (itemHit == 18 || itemHit == 1) {
			if (characterl.caste) {
				GetDItem(gGeneration, 18, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				gStop_s = true;
				sound(6001);
			} else {
				sound(6000);
			}
		}
	}

	DisposDialog(gGeneration);
}

/****************************** collide (CODE 3 + 0x4F50, 476B) ******************************/
/* Test combatant `who` against all 20 active spell fields and trigger spell effects on hit. */
void collide(who, checkcontrol)
char who, checkcontrol;
{
	Point tall, wide, hugePoint;
	Rect boxrect;
	char sz;
	short ttt;

	if (who < 9) {
		point.v = pos[who][1] + fieldy;
		point.h = pos[who][0] + fieldx;
		tall = wide = hugePoint = point;
	} else {
		sz = monster[who - 10].size;
		point.v = monpos[who - 10][1] + fieldy;
		point.h = monpos[who - 10][0] + fieldx;
		tall = wide = hugePoint = point;
		if (sz == 1) tall.v--;
		if (sz == 2) wide.h--;
		if (sz == 3) {
			hugePoint.v--;
			hugePoint.h--;
			tall.v--;
			wide.h--;
		}
	}

	for (ttt = 0; ttt < 20; ttt++) {
		if (que[ttt].active) {
			boxrect = que[ttt].bounds;
			if (PtInRect(point, &boxrect) || PtInRect(tall, &boxrect) ||
			    PtInRect(wide, &boxrect) || PtInRect(hugePoint, &boxrect)) {
				loadspell2(que[ttt].spellnum);
				powerlevel = que[ttt].powerlevel;
				cleartarget();
				spellinfo_queicon = 0;
				target[0][0] = que[ttt].x + 3;
				target[0][1] = que[ttt].y + 3;
				rotate = que[ttt].rotate;
				spelltargets(0, who, 0);
				checkcontrol = 1;
			}
		}
	}
	if (checkcontrol && q[lightthresh] == charup) updatecontrols();
}

/****************************** combaterror (CODE 3 + 0x7194, 212B) **************************/
/* Flash a combat error message in the bottom-right panel and restore the control panel. */
void combaterror(err)
char err;
{
	SetPort(mainwin);
	TextSize(18);
	TextMode(1);
	MoveTo(420, 440);
	ForeColor(yellowColor);
	pict(156, errrect);
	switch (err) {
		case 1: DrawString("\pNeed To Select Target"); break;
		case 2: DrawString("\pOut Of Range"); break;
		case 3: DrawString("\pTarget Is Blocked"); break;
		case 4: DrawString("\pNot A Valid Target"); break;
		case 5: DrawString("\pToo Many Targets"); break;
	}
	sound(-143);
	pict(156 + inspell_s * 18, errrect);
	if (inspell_s) updatespell(1);
	else helper_4a2();
	upbutton();
}

/********************************* combatmap (CODE 3 + 0x7268, 3014B) ************************/
/* Expand 30x30 overland/dungeon area around party into 90x90 tactical combat grid. */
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
