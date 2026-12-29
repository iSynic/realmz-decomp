/*
 * Realmz 3.3 CODE 12 (part 1: 0x0004..0x1FBD) - Main Initialization & Event Loops
 * (main.c)
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
extern pascal long stub_NGetTrapAddress(short trapNum, char tTyp);
#define NGetTrapAddress stub_NGetTrapAddress
pascal OSErr SetDepth33(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth33
extern pascal OSErr stub_DIBadMount(Point where, long evtMessage);
#define DIBadMount stub_DIBadMount
extern int stub_rename(char *oldname, char *newname);
#define rename stub_rename

extern short defaultfont;
extern short gStop33;
extern short incombat33;
extern short applResRef;
extern char revertgame;
extern char gHasWaitNextEvent;
extern char colormenus;
extern char auto256;
extern char hidedesktop;
extern char reducesound;
extern char currentDepth;
extern char showreg;
extern short flag_4010;
extern char flag_50e9;
extern char monsterset;
extern char fullcolor;
extern char development;
extern char nofade;
extern char nomusic;
extern char nodispose;
extern char numchannel;
extern char maxchan;
extern char macro;
extern char commandkey, suspended;
extern char lastdir, up, blank;
extern char pref_buf[40];
extern char pref_c75;
extern char regname33[40];
extern char spellarea33[882];
extern char spelldata33[12600];
extern char allweapons33[20000];
extern char allarmor33[20000];
extern char allhelms33[20000];
extern char allmagic33[20000];
extern short soundvol, origvol, gScenRes, thePart, lastkey;
extern short width, depth, GlobalTop, GlobalLeft;
extern long menuChoice;
extern long serial33, appnum33;
extern long compactResult;
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2, gBeast, musicmenu;
extern MCEntryPtr oldmcinfo, newmcinfo;
extern WindowPtr mat, gWindow;
extern PicHandle gMainPic, gMainPic1, gMainPic2, picGen;
extern PixMapHandle gbuff1pm, gbuff2pm, gbuff3pm;
extern PixPatHandle base, light, dark, whitepat;
extern BitMap bm288;
extern Rect backrect, greybox, bigspellrect, buttons, info, sizestore;
extern Rect spellrect, infosmall, spell, tiny[24];
extern RGBColor greencolor, lightgrey, goldcolor;
extern CCrsrHandle ask, stop, notecursor;
extern CIconHandle showmagic;
extern Ptr oldCopyBits;
extern FInfo gFInfo;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern SndChannelPtr sndchan[8];
extern Str255 verstr33;
extern FILE *fp, *fp2;
extern ControlHandle search, movelook, swapbut, campbut;
extern ControlHandle itemsbut, tradebut, barbut;
extern ControlHandle castspellsbut, charmainbut;
extern ControlHandle attacks, monsterbut, combatitem, showitems;
extern ControlHandle condition, showitembut, torch, turn;
extern ControlHandle showconditionbut, melee, gCurCtrl;
extern ControlHandle autoone[6];
extern DialogPtr dummyDialog;
extern GrafPtr thePort;
extern GrafPtr savedPortGlobal;
extern long randSeed;

extern void warn(short id);
extern void delay(short ticks);
extern short checkdemo(void);
extern void savechar(short who, short mode);
extern void tickcheck(void);
extern void DoMenu(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void ploticon3(short id, Rect r);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);
extern short stub_083_seg08(short mode);
extern void Gender(void);
extern void chooseclass(void);
extern void pickrace(void);
extern void pickclass(void);
extern void stub_058_seg05(void);
extern void pickportrait(void);
extern void stub_084_seg08(void);
extern void spelllist(void);
extern void ShowStats(void);
extern short yesno(short mode);
extern void DialogStr(short item, char *s);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void setfiletype(char *name, char *type);
extern void GetVersStr(short mode);
extern void MenuInit(void);
extern void GWorldInit(void);
extern void threed(long a, short b, long c);
extern void updatearrow(short mode);
extern void checkkeypad(short mode);
extern char buttonchoice(char mode);
extern short Rand(short max);
extern short twixt(short val, short lo, short hi);
extern void scratch(short id);
extern void scratch2(short id);
extern void saveback(void);
extern short gama_setup(void);
extern void gama_fade(void);
extern void getpref(void);
extern void savepref(void);
extern void loadpref_aux(void);
extern void checkpref_path(void);
extern short checkpref_flag(short mode);
extern void stub_015_seg02(long a, long *b);
extern void showlogo(short id);
extern void fadeinout(short steps, short dir);

extern void initbuffers(void);
extern void updatemain();
extern void music(short a, short b);
extern short sound(short id);

void centercursor(void);
void ToolBoxInit(void);
void realmz_main(void);
void MainLoop(void);
void HandleEvent(void);
short selectportrait(void);
short newcharacter(void);
void openmain(short mode);
void mainloop2();

/*************************** centercursor (CODE 12 + 0x0004, 48B) ****************************/
/* Added in 3.3: warps the mouse cursor to (176, 176) in local coordinates via low-mem globals */
void centercursor(void)
{
	Point newMousePosition;

	newMousePosition.v = newMousePosition.h = 176;
	LocalToGlobal(&newMousePosition);
	*(Point *)0x82c = newMousePosition;
	*(Point *)0x828 = newMousePosition;
	*(short *)0x8ce = 0xffff;
}

/*************************** ToolBoxInit (CODE 12 + 0x0034, 4232B) ***************************/
/* Changed in 3.3: PixPats, gamma fade, pref migration, Data ID/AD/S/Combat Data preload, music */
void ToolBoxInit(void)
{
	register GDHandle dev;
	register short hasGamma;

	hasGamma = 0;
	MoreMasters();
	MoreMasters();
	MoreMasters();
	InitGraf(&thePort);
	randSeed = *(long *)0x20C;
	InitFonts();
	InitWindows();
	InitMenus();
	TEInit();
	InitDialogs(0L);
	MaxApplZone();
	InitCursor();

	gScenRes = OpenResFile("\p:Alternate Realmz Interface");
	base = GetPixPat(131);
	light = GetPixPat(132);
	dark = GetPixPat(133);
	whitepat = GetPixPat(134);
	applResRef = CurResFile();

	dev = GetMainDevice();
	width = (**dev).gdRect.right - (**dev).gdRect.left;
	depth = (**dev).gdRect.bottom - (**dev).gdRect.top;
	GlobalTop = (depth - 480) / 2 + 20;
	GlobalLeft = (width - 640) / 2;

	hasGamma = gama_setup();
	if (hasGamma)
		gama_fade();

	if ((fp = fopen(":Data Files:Data D", "rb")) != 0L)
	{
		fclose(fp);
		getpref();
		fp = fopen(":Data Files:Data D", "rb");
		fread(&serial33, 4, 1, fp);
		fread(regname33, 40, 1, fp);
		fclose(fp);
		BitSet(&serial33, 8);
		stub_015_seg02(appnum33, &appnum33);
		savepref();
		remove(":Data Files:Data D");
		checkpref_path();
		if ((fp = fopen((char *)tempstr, "r+b")) != 0L)
		{
			fwrite(&appnum33, 4, 1, fp);
			fclose(fp);
		}
	}

	GetPort(&savedPortGlobal);
	oldmcinfo = (MCEntryPtr)GetMCInfo();
	HLock((Handle)oldmcinfo);
	monsterset = 1;
	charnum = -1;

	if ((fp = fopen(":Data Files:Realmz Preferences", "rb")) != 0L)
	{
		fread(pref_buf, 40, 1, fp);
		if ((fp2 = fopen(":Save:Game Descriptions", "wb")) == 0L)
			scratch(-302);
		for (t = 0; t < 10; t++)
		{
			fread(tempstr, 256, 1, fp);
			fwrite(tempstr, 256, 1, fp2);
		}
		fclose(fp);
		fclose(fp2);
		setfiletype(":Save:Game Descriptions", "save");
		pref_c75 = 0;
		savepref();
		remove(":Data Files:Realmz Preferences");
	}

	getpref();
	loadpref_aux();
	if (checkpref_flag(1))
		BitSet(&serial33, 8);

	FlushEvents(everyEvent, 0);
	SystemTask();
	t = GetNextEvent(everyEvent, &gTheEvent);

	gColorTable = (**(**dev).gdPMap).pmTable;
	if ((**(**dev).gdPMap).pixelSize != 8 && !BitAnd(gTheEvent.modifiers, shiftKey))
	{
		if (!auto256)
		{
			background = GetNewDialog(165, 0L, (WindowPtr)-1L);
			SysBeep(20);
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			DisposDialog(background);
		}
		if (itemHit == 4)
		{
			fullcolor = FALSE;
		}
		else if ((itemHit == 1) || (auto256))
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

	if (((**(**dev).gdPMap).bounds.bottom - (**(**dev).gdPMap).bounds.top) < 460 &&
		!BitAnd(gTheEvent.modifiers, shiftKey))
	{
		ParamText("\pSorry, this monitor is not displaying 640 X 480 pixels or greater.  This will not do.", "\p", "\p", "\p");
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
		ParamText("\pSorry, The file 'Realmz Manual' is a required file for Realmz to run.  Please make sure the file 'Realmz Manual' is in the same folder as Realmz.", "\p", "\p", "\p");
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

	if ((fp = fopen(":Data Files:Data CD", "rb")) != 0L)
	{
		ParamText("\pWe made a change!  Please move the file named DATA CD, from the DATA FILES folder to the CHARACTER FILES folder and restart.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		SetDepth(dev, currentDepth, 4, 8);
		exit(0);
	}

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
		ParamText("\pCould not allocate all the requested sound channels.  Sounds may backlog or play out of sequence.  This is not fatal however.", "\p", "\p", "\p");
		background = GetNewDialog(151, 0L, (WindowPtr)-1L);
		SetPort(background);
		ForeColor(yellowColor);
		SysBeep(20);
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
	}

	GetSoundVol(&origvol);
	SetSoundVol(soundvol);
	sound(20);

	if (!development && !BitAnd(gTheEvent.modifiers, shiftKey))
		showlogo(180);
	else
		nofade = TRUE;

	sword = GetCCursor(128);
	HLock((Handle)sword);
	ask = GetCCursor(131);
	HLock((Handle)ask);
	mouse = GetCCursor(129);
	HLock((Handle)mouse);
	stop = GetCCursor(130);
	HLock((Handle)stop);
	notecursor = GetCCursor(133);
	HLock((Handle)notecursor);

	initbuffers();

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
	GetVersStr(1);
	DialogStr(3, (char *)verstr33);
	TextSize(32);
	TextFont(font);
	DialogStr(2, (char *)"\pLoading......Please wait.");

	OpenResFile("\p:Realmz Portraits");
	OpenResFile("\p:Realmz Sounds");
	if (development)
		OpenResFile("\p:Scenario Development Kit:Bag of Holding");
	OpenResFile("\p:Data Files:Data 1");
	OpenResFile("\p:Data Files:Data ID");
	OpenResFile("\p:Realmz Aux A");
	OpenResFile("\p:Realmz Aux B");
	gScenRes = OpenResFile("\p:Scenarios:City of Bywater:Scenario");

	if ((fp = fopen(":Data Files:Data ID", "rb")) == 0L)
		scratch2(1);
	fread(allweapons33, 20000, 1, fp);
	fread(allarmor33, 20000, 1, fp);
	fread(allhelms33, 20000, 1, fp);
	fread(allmagic33, 20000, 1, fp);
	fclose(fp);

	if (!reducesound) sound(20003);
	if (!reducesound) delay(60);

	if (checkdemo())
	{
		showreg = TRUE;
		PtoCstr((unsigned char *)regname33);
		strcpy((char *)tempstr, "This copy is registered to                 ");
		strcat((char *)tempstr, regname33);
		CtoPstr((char *)tempstr);
		CtoPstr(regname33);
		flashmessage((char *)tempstr, 15, 60, -1, 0);
	}

	if (hasGamma && !nofade)
		fadeinout(1, 1);

	SetCCursor(sword);
	if (!reducesound) delay(200);

	FlushEvents(everyEvent, 0);
	SystemTask();
	t = GetNextEvent(everyEvent, &gTheEvent);
	if (BitAnd(gTheEvent.modifiers, alphaLock))
		warn(21);
	if (BitAnd(gTheEvent.modifiers, controlKey))
	{
		rename(":Data Files: Data I1", ":Data Files:Data I1");
		rename(":Data Files: Data  I2", ":Data Files:Data I2");
	}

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
	(**gbuff1pm).pmTable = gColorTable;
	(**gbuff2pm).pmTable = gColorTable;
	(**gbuff3pm).pmTable = gColorTable;

	MenuInit();
	if (nomusic)
	{
		SetItem(musicmenu, 5, "\pMusic Disabled In Preferences");
		nodispose = TRUE;
		for (t = 1; t < 19; t++)
			DisableItem(musicmenu, t);
		EnableItem(musicmenu, 2);
		EnableItem(musicmenu, 5);
	}
	else
	{
		music(0, 0);
	}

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

	greencolor.green = 65535;
	lightgrey.green = lightgrey.red = lightgrey.blue = 0xAAAA;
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

	if ((fp = fopen(":Data Files:Data AD", "rb")) == 0L)
		scratch(197);
	fread(spellarea33, 882, 1, fp);
	fclose(fp);

	if ((fp = fopen(":Data Files:Data S", "rb")) == 0L)
		scratch2(4);
	fread(spelldata33, 12600, 1, fp);
	fclose(fp);

	if ((fp = fopen(":Data Files:Combat Data", "rb")) == 0L)
		scratch2(9);
	fread((**gbuff1pm).baseAddr, 0xF000, 1, fp);
	fclose(fp);

	GWorldInit();
}

/****************************** realmz_main (CODE 12 + 0x10BC, 206B) *************************/
/* Entry point: initializes Toolbox, WaitNextEvent check, color menus, volume, and MainLoop */
void realmz_main(void)
{
	ToolBoxInit();
	gHasWaitNextEvent = (NGetTrapAddress(0x60, 1) != NGetTrapAddress(0x9F, 1));
	SetPort(background);
	if (!colormenus) SetMCInfo((MCTableHandle)newmcinfo);
	else SetMCInfo((MCTableHandle)oldmcinfo);
	SetSoundVol(soundvol);
	BackColor(blackColor);
	if (showreg)
	{
		flashmessage("", 15, 60, -1, 0);
		showreg = FALSE;
	}
	SetPort(background);
	ForeColor(blackColor);
	BackColor(blackColor);
	DialogStr(2, "");
	DialogStr(3, "");
	DrawDialog(background);
	MainLoop();
}

/****************************** MainLoop (CODE 12 + 0x118A, 284B) ****************************/
/* Changed in 3.3: animates title flame icon every 20 ticks and plays random ambient sounds */
void MainLoop(void)
{
	register long oldtick;
	register short flamestage2 = 0;
	Rect flamerect;

	flamerect.top = 122;
	flamerect.left = 474;
	flamerect.bottom = 154;
	flamerect.right = 506;

	oldtick = TickCount();
	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	FlushEvents(everyEvent, 0);
	for (;;)
	{
		if (TickCount() > oldtick + 20)
		{
			SetPort(background);
			oldtick = TickCount();
			ploticon3(26178 + flamestage2, flamerect);
			flamestage2++;
			if (flamestage2 > 7) flamestage2 = 0;
			if (!reducesound)
			{
				t = Rand(100);
				if (t < 5) sound(615);
				if (t > 95) sound(645);
				if (twixt(t, 10, 15)) sound(642);
				if (twixt(t, 30, 45)) sound(10090);
			}
		}
		HandleEvent();
	}
}

/****************************** HandleEvent (CODE 12 + 0x12A6, 502B) *************************/
/* Changed in 3.3: single-iteration event dispatch (loop moved into MainLoop) */
void HandleEvent(void)
{
	WindowPtr whichWindow;
	long unused;
	register Boolean gotEvent;

	if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
	SystemTask();
	gotEvent = GetNextEvent(everyEvent, &gTheEvent);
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
						compactResult = CompactMem(0);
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

/****************************** selectportrait (CODE 12 + 0x149C, 466B) **********************/
/* Changed in 3.3: BackPixPat(base), EraseRect, and demo gate for portraits > 3 */
short selectportrait(void)
{
	register short sel = 0;
	register Boolean first = 1;

	gGeneration = GetNewDialog(161, 0L, (WindowPtr)-1L);
	gStop33 = 0;
	SetPort(gGeneration);
	BackPixPat(base);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	MoveWindow(gGeneration, GlobalLeft + 206, GlobalTop + 134, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
	while (!gStop33)
	{
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit > 2 && itemHit < 15)
		{
			sound(130);
			if (itemHit > 3 && !checkdemo())
			{
				warn(103);
				warn(104);
				goto checkok;
			}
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
	checkok:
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

/****************************** newcharacter (CODE 12 + 0x166E, 350B) ************************/
/* Changed in 3.3: starts character-creation music(5) and always calls selectportrait() */
short newcharacter(void)
{
	register short race;

	HiliteMenu(0);
	if (!stub_083_seg08(0))
	{
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
		return 0;
	}
	music(-2, 5);
	race = selectportrait();
	Gender();
	chooseclass();
	pickrace();
	pickclass();
	flag_4010 = 1;
	flag_50e9 = 0;
	characterl.iconid = 9000;
	if (characterl.caste > 5) characterl.iconid = 9050;
	stub_058_seg05();
	characterl.portrait = 257;
	pickportrait();
	stub_084_seg08();
	if (characterl.spellpoints && characterl.caste != 3 && characterl.caste != 7)
	{
		for (t = 0; t < 7; t++)
		{
			for (tt = 0; tt < 12; tt++)
			{
				characterl.spellbook[t][tt] = 0;
			}
		}
		spelllist();
		gCurrent = gGeneration;
		ShowStats();
	}
	if (yesno(2)) savechar(-1, 0);
	else deletechar(characterl.name, 0);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	DrawDialog(background);
}

/**************************** openmain (CODE 12 + 0x17CC, 888B) ******************************/
/* Changed in 3.3: BackPixPat(base), autoone[0..5] controls (190..195), EraseRect on windows */
void openmain(short mode)
{
	EnableItem(gBeast, 0);
	if (!mode)
	{
		mainwin = GetNewCWindow(128, 0L, 0L);
		MoveWindow(mainwin, GlobalLeft, GlobalTop, FALSE);
		SetPort(mainwin);
		BackPixPat(base);
		EraseRect(&thePort->portRect);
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
		for (t = 0; t < 6; t++)
			autoone[t] = GetNewControl(190 + t, mainwin);

		gWindow = GetNewCWindow(131, 0L, 0L);
		MoveWindow(gWindow, GlobalLeft, GlobalTop, FALSE);
		look = GetNewCWindow(131, 0L, 0L);
		MoveWindow(look, GlobalLeft, GlobalTop, FALSE);
		ShowWindow(mainwin);
		EraseRect(&mainwin->portRect);
		ShowWindow(gWindow);
		EraseRect(&gWindow->portRect);
		ShowWindow(look);
		EraseRect(&look->portRect);
		BringToFront(mainwin);
		BringToFront(look);
		BringToFront(gWindow);
	}

	SetPort(look);
	BackPixPat(base);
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

/**************************** mainloop2 (CODE 12 + 0x1B44, 1146B) ****************************/
/* Changed in 3.3: BackPixPat(base) before threed, checkkeypad(0/1) with cmdKey guard */
void mainloop2(mode)
char mode;
{
	WindowPtr whichWindow;
	long unused;
	register char reply = 0;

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
			BackPixPat(base);
			ForeColor(blackColor);
			BackColor(whiteColor);
			threed(-1L, 0, 0L);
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
							compactResult = CompactMem(0);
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
							compactResult = CompactMem(0);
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
						lastkey = (short)gTheEvent.message;
						checkkeypad(1);
						if (!macro)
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
					}
					else
					{
						lastkey = (short)gTheEvent.message;
						gCurCtrl = 0L;
						checkkeypad(0);
						checkkeypad(1);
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
