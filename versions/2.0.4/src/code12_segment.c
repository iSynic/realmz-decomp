/*
 * Realmz 2.0.4 CODE 12 (part 1: 0x0004..0x1A13) - Main Initialization & Event Loops
 * (main.c / misc.c)
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
extern pascal long stub_NGetTrapAddress(short trapNum, char tTyp);
#define NGetTrapAddress stub_NGetTrapAddress
pascal OSErr SetDepth204(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth204
extern pascal OSErr stub_DIBadMount(Point where, long evtMessage);
#define DIBadMount stub_DIBadMount

extern short defaultfont;
extern short gStop204;
extern short incombat204;
extern char revertgame;
extern char gHasWaitNextEvent;
extern char colormenus;
extern char auto256;
extern char hidedesktop;
extern char reducesound;
extern char currentDepth;
extern char showreg;
extern char flag_2239;
extern char numchannel;
extern char maxchan;
extern char commandkey, suspended;
extern char lastdir, up, blank;
extern char pref_buf[40];
extern short soundvol, origvol, gScenRes, thePart, lastkey;
extern short width, depth, GlobalTop, GlobalLeft;
extern long menuChoice;
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2, gBeast;
extern MCEntryPtr oldmcinfo, newmcinfo;
extern WindowPtr mat, gWindow;
extern PicHandle gMainPic, gMainPic1, gMainPic2, picGen;
extern PixMapHandle gbuff2pm, gbuff3pm;
extern BitMap bm288;
extern Rect backrect, greybox, bigspellrect, buttons, info, sizestore;
extern Rect spellrect, infosmall, spell, tiny[24];
extern RGBColor shopcolor, greencolor, darkgrey, lightgrey, goldcolor;
extern CCrsrHandle ask, stop, notecursor;
extern CIconHandle showmagic;
extern Ptr oldCopyBits;
extern FInfo gFInfo;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern SndChannelPtr sndchan[8];
extern Str255 regname;
extern FILE *fp;
extern ControlHandle search, movelook, swapbut, campbut;
extern ControlHandle itemsbut, tradebut, barbut;
extern ControlHandle castspellsbut, charmainbut;
extern ControlHandle attacks, monsterbut, combatitem, showitems;
extern ControlHandle condition, showitembut, torch, turn;
extern ControlHandle showconditionbut, melee, gCurCtrl;
extern DialogPtr dummyDialog;
extern GrafPtr thePort;
extern long randSeed;

extern void string(short val);
extern void warn(short id);
extern void delay(short ticks);
extern short checkdemo(void);
extern void savechar(short who, short mode);
extern void tickcheck(void);
extern void DoMenu(void);
extern void centerpict_2(short mode);
extern void updatefat(short a, short b, short c);
extern void updatetorch(void);
extern void stub_187_seg11(short who);
extern void stub_164_seg10(long v);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void ploticon3(short id, Rect r);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);
extern short stub_089_seg07(short mode);
extern void Gender(void);
extern void stub_030_seg03(void);
extern void pickrace(void);
extern void pickclass(void);
extern void stub_064_seg05(void);
extern void stub_118_seg08(void);
extern void stub_090_seg07(void);
extern void stub_159_seg10(void);
extern void ShowStats(void);
extern short stub_120_seg08(short mode);
extern void DialogStr(short item, char *s);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void setfiletype(char *name, char *type);
extern void FadeScreen(short a, short b);
extern void GetVersStr(char *s, short mode);
extern void MenuInit(void);
extern void GWorldInit(void);
extern void threed(long a, long b, long c);
extern void updatearrow(short mode);
extern void checkkeypad(void);
extern char buttonchoice(char mode);
extern void stub_197_seg11(long v);

extern void initbuffers(void);
extern void drawparty();
extern void restoreback(void);
extern void updatepartyselect(void);
extern void saveback(void);
extern void sound(short id);

void ToolBoxInit(void);
void realmz_main(void);
void MainLoop(void);
void HandleEvent(void);
void showgold(void);
short selectportrait(void);
void newcharacter(void);
void openmain(short mode);
void mainloop2();
void updatemain();

/*************************** ToolBoxInit (CODE 12 + 0x0004, 2908B) ***************************/
/* Initializes Mac Toolbox, prefs, 8-bit display mode, sound channels, UI resources & 3D */
void ToolBoxInit(void)
{
	register GDHandle dev;
	GrafPtr savedPort;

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

	if ((fp = fopen(":Data Files:Data D", "rb")) != 0L)
	{
		fread(&templong, 4, 1, fp);
		BitSet(&templong, 8);
		fclose(fp);
		stub_197_seg11(templong);
	}

	GetPort(&savedPort);
	oldmcinfo = (MCEntryPtr)GetMCInfo();
	HLock((Handle)oldmcinfo);
	charnum = -1;

	if ((fp = fopen(":Data Files:Realmz Preferences", "rb")) != 0L)
	{
		fread(pref_buf, 40, 1, fp);
		fclose(fp);
	}
	else
	{
		fp = fopen(":Data Files:Realmz Preferences", "wb");
		fwrite(pref_buf, 40, 1, fp);
		GetIndString(tempstr, 90, 3);
		for (t = 0; t < 10; t++)
			fwrite(tempstr, 256, 1, fp);
		fclose(fp);
		setfiletype(":Data Files:Realmz Preferences", "data");
	}

	dev = GetMainDevice();
	width = (**dev).gdRect.right - (**dev).gdRect.left;
	depth = (**dev).gdRect.bottom - (**dev).gdRect.top;
	GlobalTop = (depth - 480) / 2 + 20;
	GlobalLeft = (width - 640) / 2;
	gColorTable = (**(**dev).gdPMap).pmTable;

	if ((**(**dev).gdPMap).pixelSize != 8)
	{
		if (!auto256)
		{
			background = GetNewDialog(165, 0L, (WindowPtr)-1L);
			SysBeep(20);
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			DisposDialog(background);
		}
		if ((itemHit == 1) || (auto256))
		{
			currentDepth = (**(**dev).gdPMap).pixelSize;
			if (SetDepth(dev, 8, 4, (**(**dev).gdPMap).pixelSize))
				exit(0);
		}
		else
		{
			exit(0);
		}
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
		SetDepth(dev, currentDepth, 4, 8);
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
		SetDepth(dev, currentDepth, 4, 8);
		exit(0);
	}
	fclose(fp);

	maxchan = -1;
	if ((numchannel < 0) || (numchannel > 1))
		numchannel = 1;

	for (t = 0; t < numchannel + 3; t++)
	{
		if (!SndNewChannel(&sndchan[t], sampledSynth, initMono + initNoDrop, 0L))
		{
			maxchan++;
			sndchan[t]->qLength = 128;
		}
	}

	if (maxchan < numchannel + 2)
	{
		ParamText("\pCould not allocate all the requested sound channels.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
	}

	GetSoundVol(&origvol);
	SetSoundVol(soundvol);

	initbuffers();
	FadeScreen(1, 0);

	if (hidedesktop)
	{
		mat = GetNewCWindow(132, 0L, (WindowPtr)-1L);
		SizeWindow(mat, width, depth, FALSE);
	}

	background = GetNewDialog(129, 0L, (WindowPtr)-1L);
	MoveWindow(background, GlobalLeft + 1, GlobalTop + 1, FALSE);
	ShowWindow(background);
	SetPort(background);
	TextFont(defaultfont);
	gCurrent = background;
	DrawDialog(background);
	ForeColor(yellowColor);
	BackColor(blackColor);
	GetVersStr((char *)tempstr, 1);
	DialogStr(3, (char *)tempstr);
	PtoCstr(tempstr);
	strcpy((char *)regname, (char *)tempstr);
	CtoPstr((char *)regname);
	TextSize(32);
	TextFont(font);
	DialogStr(2, "Loading......Please wait.");

	notecursor = GetCCursor(133);
	HLock((Handle)notecursor);
	sword = GetCCursor(128);
	HLock((Handle)sword);
	ask = GetCCursor(131);
	HLock((Handle)ask);
	mouse = GetCCursor(129);
	HLock((Handle)mouse);
	stop = GetCCursor(130);
	HLock((Handle)stop);
	SetCCursor(sword);

	OpenResFile("\p:Data Files:Data 1");
	OpenResFile("\pDevelopment");
	gScenRes = OpenResFile("\p:Scenarios:City of Bywater:Scenario");
	OpenResFile("\p:Realmz Portraits");
	OpenResFile("\p:Realmz Sounds");

	if (!reducesound) sound(20003);
	if (!reducesound) delay(60);

	if (checkdemo())
	{
		showreg = TRUE;
		ParamText("\pFantasoft, LLC", "\p", "\p", "\p");
		flashmessage("This is a registered copy.", 15, 60, -1, 0);
	}

	FadeScreen(128, 1);
	if (!reducesound) delay(200);

	gMainPic1 = GetPicture(160);
	HLock((Handle)gMainPic1);
	gMainPic2 = GetPicture(176);
	HLock((Handle)gMainPic2);
	grey = GetPicture(402);
	HLock((Handle)grey);
	marker = GetPicture(403);
	HLock((Handle)marker);
	picLightGreen = GetPicture(147);
	HLock((Handle)picLightGreen);
	picLightRed = GetPicture(150);
	HLock((Handle)picLightRed);
	picLightYellow = GetPicture(146);
	HLock((Handle)picLightYellow);
	picGen = GetPicture(21);
	HLock((Handle)picGen);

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
	newmcinfo = (MCEntryPtr)GetMCInfo();
	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();

	gCurrent = background;
	blank = TRUE;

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

	spellrect.top = 328;
	spellrect.left = 570;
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
	GWorldInit();
}

/****************************** realmz_main (CODE 12 + 0x0B60, 190B) *************************/
/* Entry point: initializes Toolbox, WaitNextEvent check, color menus, volume, and MainLoop */
void realmz_main(void)
{
	ToolBoxInit();
	gHasWaitNextEvent = (NGetTrapAddress(0x60, 1) != NGetTrapAddress(0x9F, 1));
	if (!colormenus) SetMCInfo((MCTableHandle)newmcinfo);
	else SetMCInfo((MCTableHandle)oldmcinfo);
	SetSoundVol(soundvol);
	BackColor(blackColor);
	if (showreg)
	{
		flashmessage("", 15, 60, -1, 0);
		showreg = FALSE;
	}
	DialogStr(2, "");
	DialogStr(3, "");
	ForeColor(blackColor);
	BackColor(whiteColor);
	DrawDialog(background);
	MainLoop();
}

/****************************** MainLoop (CODE 12 + 0x0C1E, 52B) *****************************/
/* Installs the main menu bar and runs the top-level event dispatch loop forever */
void MainLoop(void)
{
	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	FlushEvents(everyEvent, 0);
	for (;;) HandleEvent();
}

/****************************** HandleEvent (CODE 12 + 0x0C52, 506B) *************************/
/* Top-level title screen event loop: Caps Lock, dialog events, disk mount, menus & Cmd-keys */
void HandleEvent(void)
{
	WindowPtr whichWindow;

	for (;;)
	{
		if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
		SystemTask();
		GetNextEvent(everyEvent, &gTheEvent);
		if (IsDialogEvent(&gTheEvent))
		{
			DialogSelect(&gTheEvent, &dummyDialog, &itemHit);
			if (gTheEvent.what == keyDown) goto dokey;
			if (gTheEvent.what == mouseDown) goto domouse;
		}
		else
		{
			switch (gTheEvent.what)
			{
				case updateEvt:
					if (mat)
					{
						BeginUpdate(mat);
						EndUpdate(mat);
					}
					break;
				case diskEvt:
					if (HiWord(gTheEvent.message) != noErr)
					{
						SysBeep(0);
						SetPt(&point, 30, 40);
						DIBadMount(point, gTheEvent.message);
					}
					break;
				case 15:
					if ((gTheEvent.message >> 24) == 1)
					{
						if (suspended)
						{
							CompactMem(0);
							SetPort(background);
							BackColor(blackColor);
							suspended = 0;
							DrawDialog(background);
							TextFont(font);
							FlushEvents(everyEvent, 0);
						}
						else
						{
							suspended = 1;
						}
					}
					break;
				case mouseDown:
				domouse:
					thePart = FindWindow(gTheEvent.where, &whichWindow);
					switch (thePart)
					{
						case inMenuBar:
							menuChoice = MenuSelect(gTheEvent.where);
							DoMenu();
							if (revertgame) return;
							break;
					}
					break;
				case keyDown:
				dokey:
					if (BitAnd(gTheEvent.modifiers, cmdKey))
					{
						commandkey = BitAnd(gTheEvent.message, charCodeMask);
						menuChoice = MenuKey(commandkey);
						DoMenu();
					}
					break;
			}
		}
	}
}

/****************************** showgold (CODE 12 + 0x0E4C, 170B) ****************************/
/* Redraws active character's gold and the clamped party gold pool in the shop window */
void showgold(void)
{
	SetPort(gshop);
	TextSize(16);
	RGBForeColor(&shopcolor);
	RGBBackColor(&greycolor);
	if (moneypool[0] < 1) moneypool[0] = 0;
	if (moneypool[1] < 1) moneypool[1] = 0;
	if (moneypool[2] < 1) moneypool[2] = 0;
	MoveTo(462, 405);
	DrawString("\p          ");
	MoveTo(462, 426);
	DrawString("\p          ");
	MoveTo(462, 405);
	string(characterl.money[0]);
	MoveTo(462, 426);
	NumToString(moneypool[0], tempstr);
	DrawString(tempstr);
	BackColor(whiteColor);
}

/****************************** selectportrait (CODE 12 + 0x0EF6, 402B) **********************/
/* Modal race/portrait picker (DLOG 161, items 3..14) during character creation */
short selectportrait(void)
{
	short sel = 0;
	Boolean first = 1;

	gGeneration = GetNewDialog(161, 0L, (WindowPtr)-1L);
	gStop204 = 0;
	SetPort(gGeneration);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	MoveWindow(gGeneration, GlobalLeft + 206, GlobalTop + 134, FALSE);
	ShowWindow(gGeneration);
	while (!gStop204)
	{
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit > 2 && itemHit < 15)
		{
			sound(130);
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			if (sel != itemHit && !first)
			{
				GetDItem(gGeneration, sel, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
			}
			first = 0;
			sel = itemHit;
		}
		if (itemHit == 1 || itemHit == 29)
		{
			if (sel)
			{
				GetDItem(gGeneration, 29, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				sound(6001);
				DisposDialog(gGeneration);
				deletechar(characterl.name, 1);
				addcharlist(characterl.name, sel - 2);
				return sel - 3;
			}
			else
			{
				sound(6000);
			}
		}
	}
}

/****************************** newcharacter (CODE 12 + 0x1088, 382B) ************************/
/* Drives the full character creation wizard (name, race, caste, stats, spells, save) */
void newcharacter(void)
{
	short race;

	HiliteMenu(0);
	if (!stub_089_seg07(0))
	{
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
		return;
	}
	if (checkdemo())
	{
		race = selectportrait();
	}
	else
	{
		race = 0;
		deletechar(characterl.name, 1);
		addcharlist(characterl.name, 1);
	}
	Gender();
	stub_030_seg03();
	pickrace();
	pickclass();
	flag_2239 = 1;
	characterl.iconid = 9000;
	if (characterl.caste > 5) characterl.iconid = 9050;
	stub_064_seg05();
	characterl.portrait = 257;
	stub_118_seg08();
	stub_090_seg07();
	if (characterl.spellpoints && characterl.caste != 3 && characterl.caste != 7)
	{
		for (t = 0; t < 7; t++)
		{
			for (tt = 0; tt < 12; tt++)
			{
				characterl.spellbook[t][tt] = 0;
			}
		}
		stub_159_seg10();
		gCurrent = gGeneration;
		ShowStats();
	}
	if (stub_120_seg08(2)) savechar(-1, 0);
	else deletechar(characterl.name, 0);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	DrawDialog(background);
}

/**************************** openmain (CODE 12 + 0x1206, 762B) ******************************/
/* Opens main gameplay windows (screen, 3D gWindow, 2D look) and controls, starts mainloop2 */
void openmain(short mode)
{
	EnableItem(gBeast, 0);
	if (!mode)
	{
		mainwin = GetNewCWindow(128, 0L, 0L);
		MoveWindow(mainwin, GlobalLeft, GlobalTop, FALSE);
		SetPort(mainwin);
		TextMode(1);
		TextFace(bold);
		TextSize(18);
		TextFont(font);

		rest = GetNewControl(160, mainwin);
		search = GetNewControl(142, mainwin);
		movelook = GetNewControl(1000, mainwin);
		swapbut = GetNewControl(157, mainwin);
		campbut = GetNewControl(154, mainwin);
		itemsbut = GetNewControl(155, mainwin);
		tradebut = GetNewControl(156, mainwin);
		barbut = GetNewControl(172, mainwin);
		shopbut = GetNewControl(158, mainwin);
		viewspellsbut = GetNewControl(451, mainwin);
		castspellsbut = GetNewControl(450, mainwin);
		overviewbut = GetNewControl(159, mainwin);
		charmainbut = GetNewControl(500, mainwin);
		attacks = GetNewControl(166, mainwin);
		monsterbut = GetNewControl(167, mainwin);
		combatitem = GetNewControl(149, mainwin);
		showitems = GetNewControl(164, mainwin);
		condition = GetNewControl(165, mainwin);
		showitembut = GetNewControl(168, mainwin);
		torch = GetNewControl(175, mainwin);
		turn = GetNewControl(147, mainwin);
		showconditionbut = GetNewControl(169, mainwin);
		melee = GetNewControl(177, mainwin);

		gWindow = GetNewCWindow(131, 0L, 0L);
		MoveWindow(gWindow, GlobalLeft, GlobalTop, FALSE);
		look = GetNewCWindow(131, 0L, 0L);
		MoveWindow(look, GlobalLeft, GlobalTop, FALSE);
		ShowWindow(mainwin);
		ShowWindow(gWindow);
		ShowWindow(look);
		BringToFront(mainwin);
		BringToFront(gWindow);
		BringToFront(look);
	}

	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	PenMode(2);
	PenSize(2, 2);
	TextFace(bold);
	TextSize(12);
	if (!mode)
	{
		DisposDialog(background);
		background = 0L;
	}
	DrawMenuBar();
	mainloop2(FALSE);
}

/**************************** mainloop2 (CODE 12 + 0x1500, 1098B) ****************************/
/* Active gameplay event loop: dungeon handoff, cursor tracking, menus, controls, and keys */
void mainloop2(mode)
char mode;
{
	WindowPtr whichWindow;
	char reply;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();

	for (;;)
	{
	restart:
		if (indung)
		{
			updatemain(1, 0);
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			threed(-1L, 0L, 0L);
			saveback();
			mode = -1;
			if (revertgame)
			{
				revertgame = FALSE;
				goto restart;
			}
		}

		updatemain(0, mode);
		FlushEvents(everyEvent, 0);

		for (;;)
		{
		nextev:
			if (!suspended)
			{
				GetMouse(&point);
				if (!PtInRect(point, &backrect))
				{
					SetCCursor(sword);
					lastdir = 20;
				}
				else
				{
					updatearrow(1);
				}
			}

			lastkey = 0;
			if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
			tickcheck();
			SystemTask();
			GetNextEvent(everyEvent, &gTheEvent);

			if (IsDialogEvent(&gTheEvent))
			{
				DialogSelect(&gTheEvent, &dummyDialog, &itemHit);
				if (gTheEvent.what == keyDown) goto dokey2;
				goto nextev;
			}

			switch (gTheEvent.what)
			{
				case updateEvt:
					BeginUpdate(look);
					EndUpdate(look);
					BeginUpdate(gWindow);
					EndUpdate(gWindow);
					BeginUpdate(mainwin);
					EndUpdate(mainwin);
					if (mat)
					{
						BeginUpdate(mat);
						EndUpdate(mat);
					}
					break;
				case diskEvt:
					if (HiWord(gTheEvent.message) != noErr)
					{
						SysBeep(0);
						SetPt(&point, 30, 40);
						DIBadMount(point, gTheEvent.message);
					}
					break;
				case 15:
					if ((gTheEvent.message >> 24) == 1)
					{
						if (suspended)
						{
							CompactMem(0);
							suspended = 0;
							updatemain(0, 0);
							FlushEvents(everyEvent, 0);
						}
						else
						{
							suspended = 1;
						}
					}
					break;
				case mouseDown:
					thePart = FindWindow(gTheEvent.where, &whichWindow);
					switch (thePart)
					{
						case inMenuBar:
							CompactMem(0);
							menuChoice = MenuSelect(gTheEvent.where);
							DoMenu();
							gCurCtrl = 0L;
							if (revertgame)
							{
								revertgame = FALSE;
								goto restart;
							}
							break;
						case inContent:
							point = gTheEvent.where;
							GlobalToLocal(&point);
							thePart = FindControl(gTheEvent.where, mainwin, &gCurCtrl);
							FlushEvents(everyEvent, 0);
							reply = 0;
							for (;;)
							{
								reply = buttonchoice(reply);
								if (revertgame)
								{
									revertgame = FALSE;
									goto restart;
								}
								if (reply >= 0) break;
								if (reply == -2)
								{
									if (canshop) gCurCtrl = shopbut;
									else gCurCtrl = tradebut;
								}
								else if (reply == -1)
								{
									gCurCtrl = itemsbut;
								}
								else if (reply == -3)
								{
									updatemain(0, -1);
									break;
								}
							}
							break;
					}
					break;
				case keyDown:
				case autoKey:
				dokey2:
					if (BitAnd(gTheEvent.modifiers, cmdKey))
					{
						commandkey = BitAnd(gTheEvent.message, charCodeMask);
						menuChoice = MenuKey(commandkey);
						DoMenu();
						gCurCtrl = 0L;
						if (revertgame)
						{
							revertgame = FALSE;
							goto restart;
						}
					}
					else
					{
						lastkey = (short)gTheEvent.message;
						gCurCtrl = 0L;
						checkkeypad();
					}
					reply = 0;
					for (;;)
					{
						reply = buttonchoice(reply);
						if (revertgame)
						{
							revertgame = FALSE;
							goto restart;
						}
						if (reply >= 0) break;
						if (reply == -2)
						{
							if (canshop) gCurCtrl = shopbut;
							else gCurCtrl = tradebut;
						}
						else if (reply == -1)
						{
							gCurCtrl = itemsbut;
						}
						else if (reply == -3)
						{
							updatemain(0, -1);
							break;
						}
					}
					break;
			}
		}
	}
}

/****************************** updatemain (CODE 12 + 0x194A, 202B) **************************/
/* Restores main menu bar, redraws party panel or cached backdrop, and bottom HUD */
void updatemain(a, b)
char a;
char b;
{
	Rect r;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	SetPort(mainwin);
	TextFont(font);
	if (!b || needupdate) drawparty(0);
	else
	{
		restoreback();
		updatepartyselect();
	}
	if (!incombat204)
	{
		if (!a) centerpict_2(0);
		updatefat(1, 0, 0);
		r.top = 321;
		r.left = 0;
		r.bottom = 460;
		r.right = 640;
		DrawPicture(gMainPic, &r);
		updatetorch();
		tickcheck();
		stub_187_seg11(charselectnew);
		stub_164_seg10(0L);
		if (revertgame) return;
	}
	SetPort(mainwin);
}
