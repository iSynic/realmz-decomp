/*
 * Realmz 1.2.2 — CODE 15 (0xA00F0000, 14,366 bytes) decompilation target.
 *
 * Main event loop, character creation/saving, offscreen PixMap buffer
 * allocation, party/viewport helpers, saving throws, Mac Finder file types,
 * scenario opening, quit cleanup, and multi-channel sound playback.
 */

#include <string.h>
#include <Sound.h>
#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define SetFInfo stub_SetFInfo
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand

extern RGBColor shopcolor;
extern Rect backrect;
extern BitMap **gbuff1;
extern char partyflag;
extern FInfo gFInfo;
extern char monpos_flag;
extern char linex, liney;
extern BitMap linebm;
extern Rect liner1, liner2;
extern char basepath[64];
extern short soundvol;
extern char curchan, maxchan;
extern SndChannelPtr sndchan[8];
extern char spell_e18, spell_e1b, spell_e1c, caster_d58;
extern short moncount, lastmonmenu, origvol;
extern MenuHandle gMonMenu;
extern unsigned char monrec[0xAA];
extern char quitbuf[16];
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2;
extern short thePart;
extern long menuChoice;
extern char commandkey, suspended;
extern PicHandle gMainPic;
extern PixMapHandle gbuff2pm, gbuff3pm;
extern char flag_2239, flag_e700;
extern short gScenRes;

extern void string(short val);
extern void helper_44a(void);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void warn(short id);
extern short inview(short coord, short a, short b);
extern void centermap(short x, short y);
extern short Rand(short max);
extern void drawtext(char *s, short a, short b, char *buf);
extern void delay(short ticks);
extern short checkdemo(void);
extern void savechar(short who);
extern void stub_65a(void);
extern void DoMenu(short mode);
extern void stub_28a(short mode);
extern void updatechar3(short a, short b, short c);
extern void stub_662(void);
extern void stub_0aa(short who);
extern void stub_642(long v);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void ploticon3(short id, Rect r);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);
extern short stub_48a(short mode);
extern void stub_332(void);
extern void stub_252(void);
extern void stub_4fa(void);
extern void stub_502(void);
extern void stub_4e2(void);
extern void stub_34a(void);
extern void stub_492(short v);
extern void stub_602(short v);
extern void stub_6a2(void);
extern short stub_4ea(short v);
extern void loaditem(short id);
extern void dropitem(short who, short id, short slot, short mode);
extern void DialogStr(short item, char *s);
extern void stub_582(void);

extern void ToolBoxInit(void);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern char showreg;
extern MenuHandle gBeast;
extern PicHandle gMainPic1, gMainPic2;
extern ControlHandle rest, search, movelook, swapbut, campbut;
extern ControlHandle itemsbut, tradebut, barbut, shopbut;
extern ControlHandle viewspellsbut, castspellsbut, overviewbut, charmainbut;
extern ControlHandle attacks, monsterbut, combatitem, showitems;
extern ControlHandle condition, showitembut, torch, turn;
extern ControlHandle showconditionbut, melee;
extern char indung, lastdir;
extern Point point;
extern CCrsrHandle sword;
extern ControlHandle gCurCtrl;
extern short lastkey;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern void threed(long a, long b, long c);
extern void checkcursor(short mode);
extern void checkcaps(short v);
extern void buttonchoice(void);
extern void checkkeypad(void);

void realmz_main(void);
void openmain(void);
void mainloop2();
void initbuffers(void);
void MainLoop(void);
void HandleEvent(void);
void showgold(void);
short selectportrait(void);
void newcharacter(void);
void updatemain();
short allocbuffers(void);
void saveback(void);
void restoreback(void);
void drawparty();
void updatepartyselect(void);
void centeronwho();
void err_2e(void);
void err_38(void);
short checksave(short kind, short who);
void savechar_1a44();
void setfiletype(char *name, char *type);
void setfilekind();
void drawline(void);
void loadmonstermenu(short id);
void quitgame(void);
void makepath(char *sub);
short openscenario();
void sound(short id);

/****************************** main (CODE 15 + 0x0836, 106B) ********************************/
/* Program entry point: initializes Toolbox, volume, registration flash, and enters MainLoop */
void realmz_main(void)
{
	ToolBoxInit();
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
	MainLoop();
}

/****************************** MainLoop (CODE 15 + 0x08A0, 50B) *****************************/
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

/****************************** HandleEvent (CODE 15 + 0x08D4, 318B) *************************/
/* Processes one WaitNextEvent: Caps Lock warning, suspend/resume, menu bar, and Cmd-keys */
void HandleEvent(void)
{
	WindowPtr whichWindow;

	WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
	stub_65a();
	if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
	switch (gTheEvent.what) {
		case 15: /* osEvt: MultiFinder suspend/resume notification */
			if ((gTheEvent.message >> 24) == 1) {
				if (suspended) {
					sound(20003);
					SetPort(background);
					BackColor(blackColor);
					suspended = 0;
					DrawDialog(background);
					TextFont(font);
					FlushEvents(everyEvent, 0);
				} else {
					suspended = 1;
				}
			}
			break;
		case mouseDown:
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart) {
				case inMenuBar:
					menuChoice = MenuSelect(gTheEvent.where);
					DoMenu(0);
					break;
			}
			break;
		case keyDown:
			if (BitAnd(gTheEvent.modifiers, cmdKey)) {
				commandkey = BitAnd(gTheEvent.message, charCodeMask);
				menuChoice = MenuKey(commandkey);
				DoMenu(0);
			}
			break;
	}
}

/****************************** showgold (CODE 15 + 0x0A12, 122B) ****************************/
/* Redraws active character's gold and the party gold pool in the shop window */
void showgold(void)
{
	SetPort(gshop);
	TextSize(16);
	RGBForeColor(&shopcolor);
	RGBBackColor(&greycolor);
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

/****************************** selectportrait (CODE 15 + 0x0A8C, 352B) **********************/
/* Modal race/portrait picker (DLOG 161, items 3..14) during character creation */
short selectportrait(void)
{
	short sel = 0;
	Boolean first = 1;

	gGeneration = GetNewDialog(161, 0L, (WindowPtr)-1L);
	gStop = 0;
	SetPort(gGeneration);
	ForeColor(yellowColor);
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit > 2 && itemHit < 15) {
			sound(130);
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			if (sel != itemHit && !first) {
				GetDItem(gGeneration, sel, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
			}
			first = 0;
			sel = itemHit;
		}
		if (itemHit == 1 || itemHit == 29) {
			if (sel) {
				GetDItem(gGeneration, 29, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				sound(6001);
				DisposDialog(gGeneration);
				deletechar(characterl.name, 1);
				addcharlist(characterl.name, sel - 2);
				return sel - 3;
			} else {
				sound(6000);
			}
		}
	}
}

/****************************** newcharacter (CODE 15 + 0x0BEC, 384B) ************************/
/* Drives the full character creation wizard (name, race, caste, stats, spells, save) */
void newcharacter(void)
{
	short race;

	HiliteMenu(0);
	if (!stub_48a(0)) {
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
		return;
	}
	/* Non-registered demo builds restrict new characters to race 0 (Human) */
	if (checkdemo()) {
		race = selectportrait();
	} else {
		race = 0;
		deletechar(characterl.name, 1);
		addcharlist(characterl.name, 1);
	}
	stub_332();
	stub_252();
	stub_4fa();
	stub_502();
	flag_2239 = 1;
	characterl.portrait = 263;
	if (characterl.gender == 2) characterl.portrait = 257;
	stub_4e2();
	characterl.iconid = 9000;
	if (characterl.caste > 5) characterl.iconid = 9050;
	stub_34a();
	stub_492(race);
	if (characterl.spellpoints && characterl.caste != 3 && characterl.caste != 7) {
		for (t = 0; t < 7; t++) {
			for (tt = 0; tt < 12; tt++) {
				characterl.spellbook[t][tt] = 0;
			}
		}
		stub_602(0);
		gCurrent = gGeneration;
		stub_6a2();
	}
	if (stub_4ea(2)) savechar_1a44(-1);
	else deletechar(characterl.name, 0);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	DrawDialog(background);
}

/****************************** updatemain (CODE 15 + 0x1264, 194B) **************************/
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
	else {
		restoreback();
		updatepartyselect();
	}
	if (!incombat) {
		if (!a) stub_28a(0);
		updatechar3(1, 0, 0);
		r.top = 321;
		r.left = 0;
		r.bottom = 460;
		r.right = 640;
		DrawPicture(gMainPic, &r);
		stub_662();
		stub_65a();
		stub_0aa(charselectnew);
		stub_642(0L);
	}
	SetPort(mainwin);
}

/****************************** allocbuffers (CODE 15 + 0x1326, 308B) ************************/
/* Allocates pixel storage for the 3 offscreen Color QuickDraw PixMaps (gthePixels, gbuff2/3) */
short allocbuffers(void)
{
	Rect r;
	long w, h, sz;
	short rb, err;
	Ptr p;

	r = (*gthePixels)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gthePixels)->pixelSize * ((w + 15) / 16)) * 2);
	p = NewPtrClear((long)rb * h);
	err = MemError();
	if (!err) {
		(*gthePixels)->rowBytes = rb | 0x8000;
		(*gthePixels)->baseAddr = p;
	} else {
		err_38();
	}

	r = (*gbuff2pm)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gbuff2pm)->pixelSize * ((w + 15) / 16)) * 2);
	sz = (long)rb * h;
	p = NewPtrClear(sz);
	err = MemError();
	if (!err) {
		(*gbuff2pm)->rowBytes = rb | 0x8000;
		(*gbuff2pm)->baseAddr = p;
	} else {
		err_38();
	}

	p = NewPtrClear(sz);
	err = MemError();
	if (!err) {
		(*gbuff3pm)->rowBytes = rb | 0x8000;
		(*gbuff3pm)->baseAddr = p;
	} else {
		err_38();
	}
	return err;
}

/****************************** saveback (CODE 15 + 0x145A, 98B) *****************************/
/* Snapshots the right-hand party panel of mainwin into offscreen buffer gbuff1 */
void saveback(void)
{
	Rect r;

	r = backrect;
	r.right += 320;
	r.left += 320;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&look->portBits, *gbuff1, &r, &backrect, 0, 0L);
	RGBBackColor(&greycolor);
}

/****************************** restoreback (CODE 15 + 0x14BC, 98B) **************************/
/* Blits the cached party panel backdrop from gbuff1 back onto mainwin */
void restoreback(void)
{
	Rect r;

	r = backrect;
	r.right += 320;
	r.left += 320;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(*gbuff1, &look->portBits, &backrect, &r, 0, 0L);
	RGBBackColor(&greycolor);
}

/****************************** drawparty (CODE 15 + 0x151E, 72B) ****************************/
/* Redraws all active party members (0..charnum) in the right-hand roster panel */
void drawparty(mode)
char mode;
{
	short m;

	partyflag = 0;
	helper_44a();
	for (t = 0, m = mode; t <= charnum; t++) updatechar(t, m);
}

/****************************** updatepartyselect (CODE 15 + 0x1566, 104B) *******************/
/* Flushes dirty per-character select[] flags via fast partial updatecharshort() redraws */
void updatepartyselect(void)
{
	for (t = 0; t <= charnum; t++) {
		if (select[t]) {
			if (select[t] > 0) updatecharshort(t, 0);
			else updatecharshort(t, 1);
			select[t] = 0;
		}
	}
}

/****************************** centeronwho (CODE 15 + 0x15CE, 222B) *************************/
/* Centers the 9x9 combat viewport on party member (<10) or monster (>=10) if near edge */
void centeronwho(who)
char who;
{
	short unused;

	if (who > 9) {
		who -= 10;
		if (!inview(monpos[who][0], 1, 8) || !inview(monpos[who][1], 1, 8)) {
			centermap(monpos[who][0], monpos[who][1]);
		}
	} else {
		if (!inview(pos[who][0], 1, 8) || !inview(pos[who][1], 1, 8)) {
			centermap(pos[who][0], pos[who][1]);
		}
	}
}

/****************************** err_2e (CODE 15 + 0x16AC, 16B) *******************************/
/* Fatal data-file error handler: shows warn(46) and exits via quitgame() */
void err_2e(void)
{
	warn(46);
	quitgame();
}

/****************************** err_38 (CODE 15 + 0x16BC, 18B) *******************************/
/* Fatal memory/IO error handler: shows warn(56) and terminates immediately */
void err_38(void)
{
	warn(56);
	exit(0);
}

/****************************** checksave (CODE 15 + 0x16CE, 234B) ***************************/
/* Rolls a d100 saving throw (kind 0..5, or 6 = average of all 6 for monsters) */
short checksave(short kind, short who)
{
	short avg = 0;
	short mod;

	temp = Rand(100);
	if (spell_e1c > 1) return 0;
	mod = caster_d58 * spell_e1b + spell_e18;
	if (who < 9) {
		if (c[who].save[kind] + mod >= temp) return 1;
	} else if (kind == 6) {
		char *p;
		kind = 0;
		p = monster[who - 10].save;
		for (; kind < 6; kind++) avg += p[kind];
		avg /= 6;
		if (avg + mod >= temp) return 1;
	} else {
		if ((monster[who - 10].save[kind] + mod >= temp) || (monster[who - 10].immune[kind])) return 1;
	}
	return 0;
}

/****************************** savechar (CODE 15 + 0x1A44, 348B) ****************************/
/* Strips scenario-only items (type 25) and writes a character to :Character Files:<name> */
void savechar_1a44(who)
char who;
{
	FILE *fp;
	short t;
	CharRecord tmp;

	if (!checkdemo() && who != -1) {
		warn(65);
		return;
	}
	if (who < 0) {
		tmp = characterl;
	} else {
		for (t = 0; t < c[who].numitems; t++) {
			loaditem(c[who].items[t].id);
			if (item.type == 25) {
				dropitem(who, c[who].items[t].id, t, 0);
				t--;
			}
		}
		tmp = c[who];
	}
	deletechar(tmp.name, 1);
	addcharlist(tmp.name, tmp.race);
	strcpy(filename, ":Character Files:");
	strcat(filename, tmp.name);
	if ((fp = fopen(filename, "w+b")) == NULL) err_38();
	if (!fwrite(&tmp, sizeof(tmp), 1, fp)) err_38();
	fclose(fp);
	setfilekind(filename, tmp.caste);
}

/****************************** setfiletype (CODE 15 + 0x1BA0, 82B) **************************/
/* Sets a file's Mac Finder type and 'RLMZ' creator code */
void setfiletype(char *name, char *type)
{
	CtoPstr(name);
	GetFInfo((unsigned char *)name, 0, &gFInfo);
	strcpy((char *)&gFInfo.fdType, type);
	strcpy((char *)&gFInfo.fdCreator, "RLMZ");
	SetFInfo((unsigned char *)name, 0, &gFInfo);
}

/****************************** setfilekind (CODE 15 + 0x1BF2, 184B) *************************/
/* Maps character caste / file kind (1..8) to its 4-char Mac Finder file type */
void setfilekind(name, kind)
char *name;
char kind;
{
	switch (kind) {
		case 0: break;
		case 1: setfiletype(name, "SAVE"); break;
		case 2: setfiletype(name, "CHAR"); break;
		case 3: setfiletype(name, "PART"); break;
		case 4: setfiletype(name, "MAPD"); break;
		case 5: setfiletype(name, "LOGD"); break;
		case 6: setfiletype(name, "ITEM"); break;
		case 7: setfiletype(name, "MONS"); break;
		case 8: setfiletype(name, "SPEL"); break;
	}
}

/****************************** drawline (CODE 15 + 0x1CAA, 146B) ****************************/
/* Draws a targeting line from active character to (linex, liney) and XOR-blits reticle */
void drawline(void)
{
	if (monpos_flag == 5) return;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(linex * 32 + 16, liney * 32 + 16);
	CopyBits(&linebm, &look->portBits, &liner1, &liner2, 2, 0L);
}

/****************************** loadmonstermenu (CODE 15 + 0x1D3C, 232B) *********************/
/* Populates gMonMenu with monster names (STR# 5000) from scenario Data M */
void loadmonstermenu(short id)
{
	short nitems;
	FILE *fp;

	moncount = 0;
	nitems = CountMItems(gMonMenu);
	if (id == lastmonmenu) return;
	makepath("Data M");
	fp = fopen(filename, "rb");
	if (!fp) err_2e();
	while (fread(monrec, 0xAA, 1, fp)) {
		if (monrec[3] > 250) {
			fclose(fp);
			lastmonmenu = id;
			return;
		}
		moncount++;
		GetIndString(tempstr, 5000, monrec[3] + 1);
		if (moncount > nitems) AppendMenu(gMonMenu, tempstr);
		else SetItem(gMonMenu, moncount, tempstr);
	}
	fclose(fp);
	lastmonmenu = id;
}

/****************************** quitgame (CODE 15 + 0x1E24, 222B) ****************************/
/* Saves party characters (if registered), deletes Temp 1..9, restores sound vol, and exits */
void quitgame(void)
{
	drawtext("Exiting...", 190, 200, quitbuf);
	delay(120);
	if (checkdemo() && charnum > -1) {
		for (t = 0; t <= charnum; t++) savechar(t);
	}
	remove("Temp 1");
	remove("Temp 2");
	remove("Temp 3");
	remove("Temp 4");
	remove("Temp 5");
	remove("Temp 6");
	remove("Temp 7");
	remove("Temp 8");
	remove("Temp 9");
	temp = origvol;
	SetSoundVol(temp);
	delay(60);
	exit(0);
}

/****************************** makepath (CODE 15 + 0x1F02, 38B) *****************************/
/* Concatenates basepath + sub into global filename[] */
void makepath(char *sub)
{
	strcpy(filename, basepath);
	strcat(filename, sub);
}

/****************************** openscenario (CODE 15 + 0x3616, 384B) ************************/
/* Checks demo/registration lock, sets scenarioname path, and opens :Scenarios:<name>:Scenario */
short openscenario(name, mode)
char *name;
char mode;
{
	FILE *fp;
	char path[80];
	char respath[80];

	if (!checkdemo() && !flag_e700) {
		if (FrontWindow() == background) {
			gCurrent = background;
			SetPort(background);
			BackColor(blackColor);
			DialogStr(2, "");
			DialogStr(3, "");
		}
		stub_582();
		flag_e700 = 1;
	}
	fp = fopen(":Data Files:Data D", "rb");
	fread(&templong, 4, 1, fp);
	fclose(fp);
	if (mode && BitTst(&templong, 8)) {
		warn(65);
		return 0;
	}
	strcpy(path, ":Scenarios:");
	strcat(path, name);
	strcpy(scenarioname, path);
	strcpy(respath, path);
	strcat(scenarioname, ":");
	strcat(path, ":");
	strcat(respath, ":Scenario");
	strcat(path, name);
	if ((fp = fopen(path, "rb")) != NULL) {
		CloseResFile(gScenRes);
		CtoPstr(respath);
		gScenRes = OpenResFile((StringPtr)respath);
		return 1;
	} else {
		if (mode) warn(61);
		return 0;
	}
	return 1;
}

/****************************** sound (CODE 15 + 0x3796, 136B) *******************************/
/* Plays 'snd ' resource |id| round-robin across sndchan[] (async if id > 0, sync if id < 0) */
void sound(short id)
{
	Handle h = 0L;

	if (!soundvol) return;
	h = GetResource('snd ', abs(id));
	curchan++;
	if (curchan > maxchan) curchan = 0;
	if (h) {
		if (id > 0) SndPlay(sndchan[curchan], h, true);
		else SndPlay(sndchan[curchan], h, false);
	}
}

/**************************** openmain (CODE 15 + 0x0D6C, 656B) ******************************/
/* Opens the main gameplay screen, loads all 23 action/combat controls, and starts mainloop2 */
void openmain(void)
{
	EnableItem(gBeast, 0);
	mainwin = GetNewCWindow(128, 0L, 0L);
	SetPort(mainwin);
	TextMode(1);
	TextFace(bold);
	TextSize(18);
	TextFont(font);
	gMainPic1 = GetPicture(160);
	gMainPic2 = GetPicture(176);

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

	look = GetNewCWindow(131, 0L, 0L);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	PenMode(2);
	PenSize(2, 2);
	TextFace(bold);
	TextSize(12);
	BringToFront(mainwin);
	BringToFront(look);
	DisposDialog(background);
	background = 0L;
	DrawMenuBar();
	mainloop2(FALSE);
}

/**************************** mainloop2 (CODE 15 + 0x0FFC, 616B) *****************************/
/* Active gameplay event loop: cursor tracking, menu commands, control clicks, and key input */
void mainloop2(mode)
char mode;
{
	WindowPtr whichWindow;
	long ch;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();

	if (indung)
	{
		updatemain(TRUE, FALSE);
		SetPort(look);
		ForeColor(blackColor);
		BackColor(whiteColor);
		threed(-1L, 0L, 0L);
		saveback();
		mode = -1;
	}

	updatemain(FALSE, mode);
	FlushEvents(everyEvent, 0);

	for (;;)
	{
		if (!suspended)
		{
			GetMouse(&point);
			if (!PtInRect(point, &backrect))
			{
				SetCCursor(sword);
				lastdir = 20;
			}
			else
				checkcursor(1);
		}

		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		stub_65a();
		if (BitAnd(gTheEvent.modifiers, alphaLock))
			checkcaps(21);

		lastkey = 0;
		switch (gTheEvent.what)
		{
		case osEvt:
			if ((gTheEvent.message >> 24) == 1)
			{
				if (suspended)
				{
					sound(20003);
					suspended = FALSE;
					updatemain(FALSE, FALSE);
					FlushEvents(everyEvent, 0);
				}
				else
					suspended = TRUE;
			}
			break;

		case mouseDown:
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart)
			{
			case inMenuBar:
				menuChoice = MenuSelect(gTheEvent.where);
				DoMenu(0);
				break;
			case inContent:
				point = gTheEvent.where;
				GlobalToLocal(&point);
				thePart = FindControl(point, mainwin, &gCurCtrl);
				FlushEvents(everyEvent, 0);
				buttonchoice();
				break;
			}
			break;

		case keyDown:
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				ch = BitAnd(gTheEvent.message, charCodeMask);
				menuChoice = MenuKey((char)ch);
				DoMenu(0);
			}
		case autoKey:
			lastkey = (short)gTheEvent.message;
			gCurCtrl = 0L;
			checkkeypad();
			buttonchoice();
			break;
		}
	}
}

/*************************** initbuffers (CODE 15 + 0x17B8, 652B) ****************************/
/* Allocates the three 8-bit offscreen PixMaps and clones the main device's color table      */
void initbuffers(void)
{
	long unused;
	Rect r;
	register short err;

	r.top = 0;
	r.left = 0;
	r.right = 640;
	r.bottom = 320;
	gMainDevice = GetMainDevice();
	gthePixels = NewPixMap();
	gbuff2pm = NewPixMap();
	gbuff3pm = NewPixMap();
	(**gthePixels).bounds = r;
	(**gthePixels).pixelSize = 8;

	r.top = 0;
	r.left = 0;
	r.right = 320;
	r.bottom = 320;
	(**gbuff2pm).bounds = r;
	(**gbuff2pm).pixelSize = 8;
	(**gbuff3pm).bounds = r;
	(**gbuff3pm).pixelSize = 8;

	allocbuffers();

	gColorTable = (**(**gMainDevice).gdPMap).pmTable;
	err = HandToHand((Handle *)&gColorTable);
	if (err == noErr)
	{
		(**gColorTable).ctFlags = 0;
		for (err = 0; err <= (**gColorTable).ctSize; err++)
			(**gColorTable).ctTable[err].value = err;
		DisposHandle((Handle)(**gthePixels).pmTable);
		(**gthePixels).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff2pm).pmTable);
		(**gbuff2pm).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff3pm).pmTable);
		(**gbuff3pm).pmTable = gColorTable;
	}
	else
		err_38();

	(**gthePixels).pixelType = 0;
	(**gthePixels).cmpCount = 1;
	(**gthePixels).cmpSize = 8;
	(**gthePixels).packType = 0;
	(**gthePixels).packSize = 0;
	(**gthePixels).planeBytes = 0;
	(**gthePixels).pmVersion = 0;

	(**gbuff2pm).pixelType = 0;
	(**gbuff2pm).cmpCount = 1;
	(**gbuff2pm).cmpSize = 8;
	(**gbuff2pm).packType = 0;
	(**gbuff2pm).packSize = 0;
	(**gbuff2pm).planeBytes = 0;
	(**gbuff2pm).pmVersion = 0;

	(**gbuff3pm).pixelType = 0;
	(**gbuff3pm).cmpCount = 1;
	(**gbuff3pm).cmpSize = 8;
	(**gbuff3pm).packType = 0;
	(**gbuff3pm).packSize = 0;
	(**gbuff3pm).planeBytes = 0;
	(**gbuff3pm).pmVersion = 0;
}
