/*
 * Realmz 1.2.2 -- CODE 15 part 2 (0xA00F0000).
 *
 * Remaining CODE 15 functions: realmz_main, openmain, mainloop2, initbuffers,
 * ToolBoxInit, scrollitems, and shopchoice.
 */

#include <string.h>
#include <Sound.h>
#include "realmz_globals.h"

extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand

extern short soundvol;
extern char showreg;
extern MenuHandle gBeast;
extern PicHandle gMainPic1, gMainPic2;
extern ControlHandle rest, search, movelook, swapbut, campbut;
extern ControlHandle itemsbut, tradebut, barbut, shopbut;
extern ControlHandle viewspellsbut, castspellsbut, overviewbut, charmainbut;
extern ControlHandle attacks, monsterbut, combatitem, showitems;
extern ControlHandle condition, showitembut, torch, turn;
extern ControlHandle showconditionbut, melee;
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2;
extern char indung, suspended, lastdir;
extern Point point;
extern Rect backrect;
extern CCrsrHandle sword;
extern ControlHandle gCurCtrl;
extern short lastkey, thePart;
extern long menuChoice;
extern PixMapHandle gbuff2pm, gbuff3pm;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern short curControlValue, maxControlValue, minControlValue;
extern ControlHandle charitemsvert, shopitemsvert;
extern Rect icon;
extern char shop, identified, shopequip, cr, skip;
extern unsigned char middle;
extern short tempid, shopselection;
extern short theshop_id[1000];
extern CharRecord characterr;
extern FILE *fp;
extern short delayspeed;
extern char numchannel;
extern SndChannelPtr sndchan[8];
extern char curchan, maxchan;
extern short origvol;
extern Str255 regname;
extern CCrsrHandle ask, mouse, stop;
extern short gScenRes;
extern char showreg;
extern PicHandle grey, marker, picLightGreen, picLightRed, picLightYellow, picGen;
extern BitMap bm288;
extern CIconHandle showmagic;
extern Ptr oldCopyBits;
extern Rect tiny[24];
extern FInfo gFInfo;
extern RGBColor greencolor, darkgrey, lightgrey, goldcolor, cyancolor;
extern Rect greybox, bigspellrect, buttons, info, sizestore;
extern Rect spellrect, infosmall, textrect, spell;
extern char up, blank;
extern char didattack, cl, inshop;
extern ControlHandle goitems, moneybut, weapons, helms, armor, magic, supplies;
extern ControlHandle poolshop, shareshop, rightarrow, leftarrow, rightarrowr, leftarrowr;
extern ControlHandle leftcharacter, rightcharacter, departshop;
extern short gshopitem, itemidx;
extern char ischar;
extern char theshop_num[1000];

extern void updatemain();
extern void saveback(void);
extern void sound(short id);
extern short allocbuffers(void);
extern void err_38(void);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void DialogStr(short item, char *s);
extern void threed(long a, long b, long c);
extern void checkcursor(short mode);
extern void stub_65a(void);
extern void checkcaps(short v);
extern void DoMenu(short mode);
extern void buttonchoice(void);
extern void checkkeypad(void);
extern void loaditem(short id);
extern void ploticon(short id);
extern void showcharge2(short chg);
extern void fadeinout(short a, short b);
extern void GetVersStr(char *s);
extern void sound(short id);
extern void delay(short ticks);
extern short doreg(void);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void MenuInit(void);
extern void saveshop(short mode, char *s);
extern short question(short id);
extern void swap_money(void);
extern void items_entry(void);
extern void Showitems(short mode);
extern void ploticon3(short id, Rect r);
extern void pool(void);
extern void share(void);
extern void showgold(void);
extern void movecalc(short who);
extern void compactitems(short who);
extern void change(short a, short b);
extern void viewcharacter(short who, short mode);
extern void Display(void);
extern void moveicon(void);
extern void wear(short who, short slot, short mode, short mode2);
extern void removeitem(short who, short slot, short mode, short mode2);
extern void warn(short id);
extern pascal void stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr

extern void mainloop2();
extern void initbuffers(void);
void ToolBoxInit(void);
void shopchoice(short key);
pascal void scrollitems(ControlHandle dummycontrol, short theCode);

/*************************** ToolBoxInit (CODE 15 + 0x0004, 2098B) ***************************/
/* Initializes Mac Toolbox, checks 8-bit display and manual, loads prefs/sound/UI resources  */
void ToolBoxInit(void)
{
	register GDHandle dev;

	MoreMasters();
	MoreMasters();
	MoreMasters();
	InitGraf(&thePort);
	GetDateTime((unsigned long *)&randSeed);
	InitFonts();
	InitWindows();
	InitMenus();
	TEInit();
	InitDialogs(0L);
	MaxApplZone();
	InitCursor();

	charnum = -1;
	dev = GetMainDevice();
	gColorTable = (**(**dev).gdPMap).pmTable;

	if ((**(**dev).gdPMap).pixelSize != 8)
	{
		ParamText("\pSorry, this monitor must be set to 256 colors.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		exit(0);
	}

	if (((**(**dev).gdPMap).bounds.bottom - (**(**dev).gdPMap).bounds.top) < 460)
	{
		ParamText("\pSorry, this monitor is not displaying 640 X 480 pixels or greater.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		exit(0);
	}

	gColorTable = (**(**dev).gdPMap).pmTable;

	if ((fp = fopen(":Realmz Manual", "rb")) == 0L)
	{
		ParamText("\pSorry, The file 'Realmz Manual' is a required file for Realmz to run.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		exit(0);
	}
	fclose(fp);

	if ((fp = fopen(":Data Files:Realmz Preferences", "rb")) != 0L)
	{
		fread(&delayspeed, 20, 1, fp);
		fclose(fp);
	}
	else
	{
		fp = fopen(":Data Files:Realmz Preferences", "wb");
		fclose(fp);
	}

	for (t = 0; t < numchannel + 3; t++)
	{
		SndNewChannel(&sndchan[t], sampledSynth, initMono + initNoDrop, 0L);
		sndchan[t]->qLength = 128;
	}

	GetSoundVol(&origvol);
	if (soundvol == 0)
		soundvol = 4;
	SetSoundVol(soundvol);

	initbuffers();
	fadeinout(1, 0);

	background = GetNewDialog(129, 0L, (WindowPtr)-1L);
	SetPort(background);
	gCurrent = background;
	DrawDialog(background);
	ForeColor(yellowColor);
	BackColor(blackColor);
	GetVersStr((char *)tempstr);
	DialogStr(3, (char *)tempstr);
	PtoCstr(tempstr);
	strcpy((char *)regname, (char *)tempstr);
	CtoPstr((char *)regname);
	TextSize(32);
	TextFont(font);
	DialogStr(2, "Loading......Please wait.");

	sword = GetCCursor(128);
	HLock((Handle)sword);
	ask = GetCCursor(131);
	HLock((Handle)ask);
	mouse = GetCCursor(129);
	HLock((Handle)mouse);
	stop = GetCCursor(130);
	HLock((Handle)stop);
	SetCCursor(sword);

	OpenResFile("\p:Data Files:Data C");
	OpenResFile("\pDevelopment");
	gScenRes = OpenResFile("\p:Scenarios:City of Bywater:Scenario");

	sound(20003);
	delay(60);
	if (doreg())
	{
		showreg = TRUE;
		ParamText("\pFantasoft Inc.", "\p", "\p", "\p");
		flashmessage("This is a registered copy.", 15, 60, -1, 0);
	}

	fadeinout(128, 1);
	delay(200);

	gMainDevice = GetGDevice();
	gColorTable = (**(**gMainDevice).gdPMap).pmTable;
	HandToHand((Handle *)&gColorTable);
	(**gColorTable).ctFlags = 0;
	for (t = 0; t <= (**gColorTable).ctSize; t++)
		(**gColorTable).ctTable[t].value = t;
	(**gthePixels).pmTable = gColorTable;
	(**gbuff2pm).pmTable = gColorTable;
	(**gbuff3pm).pmTable = gColorTable;

	MenuInit();
	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();

	gCurrent = background;
	maxchan = numchannel + 2;

	grey = GetPicture(402);
	marker = GetPicture(403);
	blank = TRUE;
	picLightGreen = GetPicture(147);
	picLightRed = GetPicture(150);
	picLightYellow = GetPicture(146);
	picGen = GetPicture(21);

	bm288.bounds.top = 0;
	bm288.bounds.left = 0;
	bm288.bounds.bottom = 288;
	bm288.bounds.right = 288;
	bm288.rowBytes = 36;
	currentlog = -1;

	showmagic = GetCIcon(2001);
	HLock((Handle)showmagic);
	bm288.baseAddr = NewPtrClear(288 * bm288.rowBytes);
	oldCopyBits = (Ptr)GetTrapAddress(0xA85D);

	for (tt = 0; tt < 6; tt++)
	{
		for (t = 0; t < 4; t++)
		{
			tiny[t + tt * 4].top = tt * 16;
			tiny[t + tt * 4].left = 576 + t * 16;
			tiny[t + tt * 4].right = tiny[t + tt * 4].left + 16;
			tiny[t + tt * 4].bottom = tiny[t + tt * 4].top + 16;
		}
	}

	strcpy((char *)&gFInfo.fdCreator, "RLMZ");

	greencolor.green = 65535;
	darkgrey.green = darkgrey.red = darkgrey.blue = 0x4444;
	lightgrey.green = lightgrey.red = lightgrey.blue = 0xAAAA;
	greencolor.green = 65535;
	goldcolor.red = 65535;
	goldcolor.blue = 8992;
	goldcolor.green = 50514;
	greycolor.green = greycolor.red = greycolor.blue = 30583;
	cyancolor.green = cyancolor.blue = 65535;

	greybox.top = 405;
	greybox.bottom = 406;
	greybox.left = 607;
	greybox.right = 608;

	bigspellrect.top = 0;
	bigspellrect.bottom = 224;
	bigspellrect.left = 0;
	bigspellrect.right = 224;

	buttons.top = 321;
	buttons.left = 308;
	buttons.bottom = 410;
	buttons.right = 640;

	info.top = 321;
	info.left = 0;
	info.right = 308;
	info.bottom = 460;

	sizestore.top = 32;
	sizestore.bottom = 96;
	sizestore.left = 576;
	sizestore.right = 640;

	backrect.top = 0;
	backrect.bottom = 320;
	backrect.left = 0;
	backrect.right = 320;

	spellrect.top = 335;
	spellrect.left = 567;
	spellrect.bottom = spellrect.top + 64;
	spellrect.right = spellrect.left + 64;

	infosmall.top = 410;
	infosmall.left = 408;
	infosmall.right = 640;
	infosmall.bottom = 460;

	textrect.top = 333;
	textrect.left = 12;
	textrect.right = 296;
	textrect.bottom = 451;

	spell.top = 335;
	spell.left = 527;
	spell.right = spell.left + 32;
	spell.bottom = spell.top + 32;

	campavail = TRUE;
	canshop = FALSE;
	up = FALSE;
}

/**************************** shopchoice (CODE 15 + 0x25A8, 4206B) ***************************/
/* Handles all shop/inventory window button clicks, scrollbar tracking, and item actions     */
void shopchoice(short key)
{
	register char update = FALSE;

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
			sound(141);
			ploticon3(129, (**goitems).contrlRect);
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
			charselectnew = cl;
			items_entry();
		}

		if (gCurCtrl == moneybut)
		{
			sound(141);
			ploticon3(129, (**moneybut).contrlRect);
			c[cl] = characterl;
			c[cr] = characterr;
			swap_money();
			characterl = c[cl];
			characterr = c[cr];
			Showitems(1);
		}

		if (canshop)
		{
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

		if ((gCurCtrl == rightarrow) || (key == 0x7B1C))
		{
			ploticon3(135, (**rightarrow).contrlRect);
			c[cl] = characterl;
			movecalc(cl);
			cl++;
			if (cl == cr)
				cl++;
			if (cl > charnum)
				cl = 0;
			if (cl == cr)
				cl++;
			gCurCtrl = leftarrow;
			compactitems(cl);
			change(1, 0);
			SetPort(gshop);
			ploticon3(136, (**rightarrow).contrlRect);
		}

		if (gCurCtrl == leftarrow)
		{
			ploticon3(135, (**leftarrow).contrlRect);
			c[cl] = characterl;
			movecalc(cl);
			cl--;
			if (cl == cr)
				cl--;
			if (cl < 0)
				cl = charnum;
			if (cl == cr)
				cl--;
			gCurCtrl = leftarrow;
			compactitems(cl);
			change(1, 0);
			SetPort(gshop);
			ploticon3(136, (**leftarrow).contrlRect);
		}

		if ((gCurCtrl == rightarrowr) || (key == 0x7C1D))
		{
			ploticon3(135, (**rightarrowr).contrlRect);
			c[cr] = characterr;
			movecalc(cr);
			cr++;
			if (cr == cl)
				cr++;
			if (cr > charnum)
			{
				if (canshop)
					cr = -1;
				else
					cr = 0;
			}
			if (cr == cl)
				cr++;
			gCurCtrl = rightarrow;
			didattack = 3;
			compactitems(cr);
			change(1, 0);
		}

		if (gCurCtrl == leftarrowr)
		{
			ploticon3(135, (**leftarrowr).contrlRect);
			c[cr] = characterr;
			movecalc(cr);
			cr--;
			if (cr == cl)
				cr--;
			if (cr < 0)
			{
				if (canshop)
					cr = -1;
				else
					cr = charnum;
			}
			if (cr == cl)
				cr--;
			didattack = 2;
			gCurCtrl = rightarrow;
			compactitems(cr);
			change(1, 0);
		}

		if (gCurCtrl == leftcharacter)
		{
			ploticon3(129, (**leftcharacter).contrlRect);
			charselectnew = cl;
			movecalc(cl);
			viewcharacter(cl, 0);
			Showitems(1);
		}

		if ((gCurCtrl == rightcharacter) && (shop == FALSE))
		{
			ploticon3(129, (**rightcharacter).contrlRect);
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
			Display();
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
	}

	if (gCurCtrl == shopitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(shopitemsvert, point, 0L);
			skip = TRUE;
			Display();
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
			Display();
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
}

/*************************** scrollitems (CODE 15 + 0x1F28, 1664B) ***************************/
/* Control action callback for scrolling shop and character inventory item lists             */
pascal void scrollitems(ControlHandle dummycontrol, short theCode)
{
	Rect rect;
	register short charge;
	register short scroll;

	curControlValue = GetCtlValue(gCurCtrl);
	maxControlValue = GetCtlMax(gCurCtrl);
	minControlValue = GetCtlMin(gCurCtrl);

	rect.left = 390;
	if (gCurCtrl == charitemsvert)
		rect.left = 10;
	rect.right = rect.left + 250;

	switch (theCode)
	{
	case inPageDown:
		rect.top = 16;
		rect.bottom = 386;
		for (tt = 0; tt < 9; tt++)
		{
			charge = 0;
			if (curControlValue < maxControlValue)
			{
				curControlValue++;
				ScrollRect(&rect, 0, -40, 0L);
				icon.top = 336;
				if (shop == TRUE)
				{
					charge = 0;
					tempid = theshop_id[shopselection + curControlValue + 8];
					if (tempid < 2000)
					{
						loaditem(tempid);
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				if ((shop == FALSE) && (cr > -1))
				{
					tempid = characterr.items[curControlValue + 8].id;
					identified = characterr.items[curControlValue + 8].ident;
					shopequip = characterr.items[curControlValue + 8].equip;
				}
				if (gCurCtrl == charitemsvert)
				{
					tempid = characterl.items[curControlValue + 8].id;
					identified = characterl.items[curControlValue + 8].ident;
					charge = characterl.items[curControlValue + 8].charge;
					shopequip = characterl.items[curControlValue + 8].equip;
				}
				if (skip == TRUE)
				{
					tempid = characterl.items[characterl.numitems - 1].id;
					identified = characterl.items[curControlValue - 1].ident;
					charge = characterl.items[curControlValue - 1].charge;
					shopequip = characterl.items[curControlValue - 1].equip;
				}
				ploticon(tempid);
				showcharge2(charge);
				shopequip = FALSE;
			}
		}
		break;

	case inDownButton:
		rect.top = 16;
		rect.bottom = 386;
		if ((curControlValue < maxControlValue) || (skip == TRUE))
		{
			curControlValue++;
			scroll = TRUE;
			if ((gCurCtrl == charitemsvert) && (characterl.numitems < 10))
				scroll = FALSE;
			if ((gCurCtrl == shopitemsvert) && (characterr.numitems < 9) && (cr != -1))
				scroll = FALSE;
			if (scroll == TRUE)
				for (t = 0; t < 4; t++)
					ScrollRect(&rect, 0, -10, 0L);
			icon.top = 336;
			if (gCurCtrl == shopitemsvert)
			{
				if (cr == -1)
				{
					charge = 0;
					tempid = theshop_id[shopselection + curControlValue + 8];
					if (tempid < 2000)
					{
						loaditem(tempid);
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				else
				{
					icon.top = 16 + 40 * characterr.numitems;
					if (icon.top > 336)
						icon.top = 336;
					tempid = characterr.items[curControlValue + middle + 8].id;
					identified = characterr.items[curControlValue + middle + 8].ident;
					charge = characterr.items[curControlValue + middle + 8].charge;
					shopequip = characterr.items[curControlValue + middle + 8].equip;
				}
			}
			else
			{
				icon.top = 40 * characterl.numitems - 24;
				if (icon.top > 336)
					icon.top = 336;
				tempid = characterl.items[curControlValue + middle + 8].id;
				identified = characterl.items[curControlValue + middle + 8].ident;
				charge = characterl.items[curControlValue + middle + 8].charge;
				shopequip = characterl.items[curControlValue + middle + 8].equip;
				if (skip == TRUE)
				{
					tempid = characterl.items[characterl.numitems - 1].id;
					identified = characterl.items[characterl.numitems - 1].ident;
					charge = characterl.items[characterl.numitems - 1].charge;
				}
			}
			ploticon(tempid);
			showcharge2(charge);
			shopequip = FALSE;
		}
		break;

	case inUpButton:
		rect.top = 6;
		rect.bottom = 368;
		if ((curControlValue > minControlValue) || (skip == TRUE))
		{
			curControlValue--;
			for (t = 0; t < 4; t++)
				ScrollRect(&rect, 0, 10, 0L);
			icon.top = 16;
			if (shop == TRUE)
			{
				charge = 0;
				tempid = theshop_id[shopselection + curControlValue];
				if (tempid < 2000)
				{
					loaditem(tempid);
					charge = item.pad1a[2];
				}
				identified = TRUE;
			}
			if ((shop == FALSE) && (cr > -1))
			{
				tempid = characterr.items[curControlValue].id;
				identified = characterr.items[curControlValue].ident;
				charge = characterr.items[curControlValue].charge;
				shopequip = characterr.items[curControlValue].equip;
			}
			if (gCurCtrl == charitemsvert)
			{
				tempid = characterl.items[curControlValue].id;
				identified = characterl.items[curControlValue].ident;
				charge = characterl.items[curControlValue].charge;
				shopequip = characterl.items[curControlValue].equip;
			}
			ploticon(tempid);
			showcharge2(charge);
			shopequip = FALSE;
		}
		break;

	case inPageUp:
		rect.top = 6;
		rect.bottom = 368;
		for (tt = 0; tt < 9; tt++)
		{
			charge = 0;
			if (curControlValue > minControlValue)
			{
				curControlValue--;
				ScrollRect(&rect, 0, 40, 0L);
				icon.top = 16;
				if (shop == TRUE)
				{
					charge = 0;
					tempid = theshop_id[shopselection + curControlValue];
					if (tempid < 2000)
					{
						loaditem(tempid);
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				if ((shop == FALSE) && (cr > -1))
				{
					tempid = characterr.items[curControlValue].id;
					identified = characterr.items[curControlValue].ident;
					charge = characterr.items[curControlValue].charge;
					shopequip = characterr.items[curControlValue].equip;
				}
				if (gCurCtrl == charitemsvert)
				{
					tempid = characterl.items[curControlValue].id;
					identified = characterl.items[curControlValue].ident;
					charge = characterl.items[curControlValue].charge;
					shopequip = characterl.items[curControlValue].equip;
				}
				ploticon(tempid);
				showcharge2(charge);
				shopequip = FALSE;
			}
		}
		break;
	}

	SetCtlValue(gCurCtrl, curControlValue);
}
