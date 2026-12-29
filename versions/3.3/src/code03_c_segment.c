/*
 * Realmz 3.3 -- CODE 3 Unit C (4 functions: shopchoice, chooseclass, collide, combaterror).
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
	char pad12;            /* +0x12 */
	char caster;           /* +0x13 (20 bytes) */
} QueRecord33;

/* 210-byte (0xD2) monster record in Realmz 3.3 */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;             /* +0x09 */
	char pad1[200];        /* total 0xD2 (210) bytes */
} MonsterRecord33;

extern MonsterRecord33 monster33[];
#define monster monster33
extern QueRecord33 que33[60];
#define que que33

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
#define NIL 0L

extern short thePart, curControlValue, shopselection, gshopitem, itemidx;
extern short winx_a4c8, winy_a4c6, inspell_s, gStop_s;
extern short shop_s, didattack_s, skip_s, ischar_s;
extern char cl, cr, rotate, spellinfo_queicon, inbank, caster_flag;
extern char spell_f45, spell_f44;
extern long bankmoney[3];
extern char target[40][2];
extern char theshop_num[1000];
extern Rect errrect;
extern PicHandle picButton;
extern PixPatHandle gBackPixPat;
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
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode);
extern void removeitem(short who, short slot, short a, short b);
extern void wear(short who, short slot, short a, short b);
extern void moveicon(void);
extern void warn(short id);
extern void downbutton(short mode);
extern void upbutton_1(short mode);
extern void loadspell2(short id);
extern void cleartarget(void);
extern void spelltargets(short a, short who, short b, short c);
extern void updatecontrols(void);
extern void pict(short id, Rect r);
extern void updatespell(short force);
extern void helper_4a2(void);
extern void upbutton(void);
extern void show_shop_name_pos(short mode);
extern void CtoPstr_s(char *s);
extern void PtoCstr_s(char *s);

short shopchoice(short key);
void chooseclass(void);
short collide();
void combaterror();

/**************************** shopchoice (CODE 3 + 0x4B38, 4270B) ****************************/
/* Handles all shop/inventory window button clicks, scrollbar tracking, and item actions     */
short shopchoice(short key)
{
	Rect pickrect;
	register short update = FALSE;
	register short idx;

	didattack_s = FALSE;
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
			/* Added in 3.3: deposit pooled money into bank if inbank */
			if (inbank)
			{
				bankmoney[0] += moneypool[0];
				bankmoney[1] += moneypool[1];
				bankmoney[2] += moneypool[2];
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
				gCurCtrl = weapons;
			if (gCurCtrl == weapons)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**weapons).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 0;
				update = TRUE;
			}
			if (gCurCtrl == helms)
			{
				sound(141);
				didattack_s = 4;
				buttonrect = (**helms).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 400;
				update = TRUE;
			}
			if (gCurCtrl == armor)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**armor).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 200;
				update = TRUE;
			}
			if (gCurCtrl == magic)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**magic).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 600;
				update = TRUE;
			}
			if (gCurCtrl == supplies)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**supplies).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 800;
				update = TRUE;
			}
		}

		if (shop_s)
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
						sound(143);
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
						sound(143);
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

		if ((gCurCtrl == rightcharacter) && (shop_s == FALSE))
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
			/* Changed in 3.3: redraw bottom bar, left portrait & name here */
			SetRect(&itemRect, 0, 387, 640, 460);
			pict(148, itemRect);
			itemRect.top = 402;
			itemRect.left = 17;
			itemRect.bottom = 434;
			helper_113_seg08(characterl.portrait, itemRect, characterl.caste);
			TextSize(16);
			ForeColor(yellowColor);
			show_shop_name_pos(0);
			CtoPstr_s(c[cl].name);
			DrawString((ConstStr255Param)c[cl].name);
			PtoCstr_s(c[cl].name);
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

	if ((gCurCtrl == departshop) || (key == 0x240D) || (key == 0x0264))
	{
		sound(141);
		ploticon3(132, (**departshop).contrlRect);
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
		if (inbank)
		{
			bankmoney[0] += moneypool[0];
			bankmoney[1] += moneypool[1];
			bankmoney[2] += moneypool[2];
		}
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
		DisposeWindow(gshop);
		inshop = FALSE;
		if (indung)
		{
			updatemain(TRUE, -1);
			threed(-1L, 0L, 0L);
		}
		return -3;
	}

	if (gCurCtrl == shopitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(shopitemsvert, point, 0L);
			skip_s = TRUE;
			Display(0);
			skip_s = FALSE;
		}
		else
			thePart = TrackControl(shopitemsvert, point, (ProcPtr)scrollitems);
	}
	else if (gCurCtrl == charitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(charitemsvert, point, 0L);
			skip_s = TRUE;
			Display(0);
			skip_s = FALSE;
		}
		else
			thePart = TrackControl(charitemsvert, point, (ProcPtr)scrollitems);
	}
	else if (((point.h > 389) && (point.h < 423)) || ((point.h > 9) && (point.h < 43)))
	{
		gshopitem = 0;
		gCurCtrl = shopitemsvert;
		curControlValue = GetCtlValue(shopitemsvert);
		ischar_s = FALSE;
		if (point.h < 320)
		{
			gCurCtrl = charitemsvert;
			curControlValue = GetCtlValue(charitemsvert);
			ischar_s = TRUE;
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
		if ((gshopitem > characterl.numitems) && (ischar_s))
			gshopitem = 0;
		if ((gshopitem > characterr.numitems) && (!ischar_s) && (shop_s == FALSE))
			gshopitem = 0;
		if ((!theshop_num[shopselection + gshopitem + curControlValue - 1]) && (!ischar_s) && (cr == -1))
			gshopitem = 0;

		if ((gshopitem) && (!ischar_s))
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
				ischar_s = FALSE;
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

		if ((gshopitem) && (ischar_s))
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

/****************************** chooseclass (CODE 3 + 0x5BE6, 614B) **************************/
/* Run character creation caste-selection dialog (DLOG 131). */
void chooseclass(void)
{
	short oldhit = 2;

	gGeneration = GetNewDialog(131, 0L, (WindowPtr)-1L);
	gStop_s = false;
	SetPort(gGeneration);
	/* Added in 3.3: background PixPat and EraseRect */
	BackPixPat(gBackPixPat);
	TextSize(21);
	ForeColor(yellowColor);
	TextFont(font);
	MoveWindow(gGeneration, winx_a4c8 + 240, winy_a4c6 + 72, false);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);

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

/****************************** collide (CODE 3 + 0x5E4C, 516B) ******************************/
/* Test combatant `who` against all 60 active spell fields and trigger spell effects on hit. */
short collide(who, checkcontrol)
char who, checkcontrol;
{
	Point tall, wide, hugePoint;
	Rect boxrect;
	char sz;
	register short ttt;

	if (who < 9) {
		/* Added in 3.3: skip characters not in battle */
		if (!c[who].inbattle) return 0;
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

	/* Changed in 3.3: 60 queued spell fields (was 20), caster flag, spell_f45 check */
	for (ttt = 0; ttt < 60; ttt++) {
		if (que[ttt].active) {
			boxrect = que[ttt].bounds;
			if (PtInRect(point, &boxrect) || PtInRect(tall, &boxrect) ||
			    PtInRect(wide, &boxrect) || PtInRect(hugePoint, &boxrect)) {
				loadspell2(que[ttt].spellnum);
				powerlevel = que[ttt].powerlevel;
				caster_flag = que[ttt].caster;
				cleartarget();
				if (spell_f45 == 9) {
					spell_f45 = 1;
					spell_f44 = 1;
				}
				spellinfo_queicon = 0;
				target[0][0] = que[ttt].x + 3;
				target[0][1] = que[ttt].y + 3;
				rotate = que[ttt].rotate;
				spelltargets(0, who, 0, 1);
				checkcontrol = 1;
			}
		}
	}
	if (checkcontrol && q[lightthresh] == charup) updatecontrols();
}

/****************************** combaterror (CODE 3 + 0x6050, 212B) **************************/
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
