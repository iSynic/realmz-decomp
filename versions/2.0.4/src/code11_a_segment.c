/*
 * Realmz 2.0.4 - CODE 11 Part A (0xA00B0004..0xA00B0CD7, 13 functions).
 * 8-bit CLUT screen fades, version string reader, menu initialization,
 * bestiary menu builder/sorter, and HUD/party/character-info updaters.
 */

#include "realmz_globals.h"

/* 2.0.4 globals whose type widened from char to short vs 1.2.2 */
#define incombat incombat_204
extern short incombat_204;

/* 2.0.4 CODE 11 additional globals */
typedef struct {
	char hd;               /* +0x00 */
	char pad01[0xA9];      /* +0x01 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210B) */
} MonPickRecord;

extern Handle copywright;
extern Handle myMenuBar;
extern MenuHandle copy_menu;
extern MenuHandle gScenario;
extern MenuHandle gApple;
extern MenuHandle gFile;
extern MenuHandle gOptions;
extern MenuHandle gParty;
extern MenuHandle gBeast;
extern MenuHandle prefer;
extern MenuHandle gSound;
extern MenuHandle gSpeed;
extern short oldspeed;
extern short volume;
extern char seenit;
extern short count;
extern short menupos[251];
extern char gotword[256];
extern MonPickRecord monpick;

extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, unsigned char *s);
extern void pict(short id, Rect r);
extern void movecalc(short mon);
extern void string(short val);
extern short doreg(void);
extern void aboutrealmz(void);
extern short testscenario(char *name, short mode);
extern void getfilename(char *name);
extern void scratch(short id);
extern void flashmessage(unsigned char *msg, short x, short y, short a, short b);
extern void setfileinfo(char *type, char *path);

void SetupFade(GDHandle dev);
void CalcFadeStep(short steps, FadeSteps *fs);
void FadeOut(short steps, FadeSteps fs);
void FadeIn(short steps, FadeSteps fs);
void FadeBlack(void);
void CleanupFade(void);
void FadeScreen(short steps, short mode);
void getversion(unsigned char *dst, short id);
void MenuInit(void);
void updatemonstermenu(short currentload);
void updatemoney();
void updatearrow(short mode);
void updatebooty(short mon);

/****************************** SetupFade (CODE 11 + 0x0004, 80B) ****************************/
/* Snapshots main GDevice CLUT into gOrigClut and locks both handles for palette fade */
void SetupFade(GDHandle dev)
{
	CTabHandle ct;

	ct = (**(**dev).gdPMap).pmTable;
	gClut = ct;
	gTempHandle = (Handle)ct;
	HandToHand(&gTempHandle);
	gOrigClut = (CTabHandle)gTempHandle;
	HLock((Handle)gClut);
	HLock((Handle)gOrigClut);
}

/****************************** CalcFadeStep (CODE 11 + 0x0054, 114B) ************************/
/* Computes per-step RGB decrements across 255 palette entries */
void CalcFadeStep(short steps, FadeSteps *fs)
{
	short i;

	for (i = 0; i < 255; i++) {
		fs->r[i] = (**gClut).ctTable[i].rgb.red / steps;
		fs->g[i] = (**gClut).ctTable[i].rgb.green / steps;
		fs->b[i] = (**gClut).ctTable[i].rgb.blue / steps;
	}
}

/****************************** FadeOut (CODE 11 + 0x00C6, 184B) *****************************/
/* Steps CLUT entries down to black over N steps (entries 0..126, then FadeBlack) */
void FadeOut(short steps, FadeSteps fs)
{
	short i, s;

	for (s = steps; s >= 0; s--) {
		for (i = 0; i < 127; i++) {
			if ((**gClut).ctTable[i].rgb.red > fs.r[i])
				(**gClut).ctTable[i].rgb.red -= fs.r[i];
			if ((**gClut).ctTable[i].rgb.green > fs.g[i])
				(**gClut).ctTable[i].rgb.green -= fs.g[i];
			if ((**gClut).ctTable[i].rgb.blue > fs.b[i])
				(**gClut).ctTable[i].rgb.blue -= fs.b[i];
		}
		SetEntries(0, 254, (**gClut).ctTable);
	}
	FadeBlack();
}

/****************************** FadeIn (CODE 11 + 0x017E, 216B) ******************************/
/* Steps CLUT entries up from black toward gOrigClut over N steps */
void FadeIn(short steps, FadeSteps fs)
{
	short i, s;

	FadeBlack();
	for (s = 0; s < steps; s++) {
		for (i = 0; i < 255; i++) {
			if ((**gClut).ctTable[i].rgb.red < (**gOrigClut).ctTable[i].rgb.red)
				(**gClut).ctTable[i].rgb.red += fs.r[i];
			if ((**gClut).ctTable[i].rgb.green < (**gOrigClut).ctTable[i].rgb.green)
				(**gClut).ctTable[i].rgb.green += fs.g[i];
			if ((**gClut).ctTable[i].rgb.blue < (**gOrigClut).ctTable[i].rgb.blue)
				(**gClut).ctTable[i].rgb.blue += fs.b[i];
		}
		SetEntries(0, 254, (**gClut).ctTable);
	}
}

/****************************** FadeBlack (CODE 11 + 0x0256, 82B) ****************************/
/* Zeroes all 255 palette entries on the main display */
void FadeBlack(void)
{
	short i;

	for (i = 0; i < 255; i++) {
		(**gClut).ctTable[i].rgb.red = 0;
		(**gClut).ctTable[i].rgb.green = 0;
		(**gClut).ctTable[i].rgb.blue = 0;
	}
	SetEntries(0, 254, (**gClut).ctTable);
}

/****************************** CleanupFade (CODE 11 + 0x02A8, 130B) *************************/
/* Restores original CLUT, refreshes inverse color table, and unlocks handles */
void CleanupFade(void)
{
	short i;

	for (i = 0; i < 255; i++) {
		(**gClut).ctTable[i].rgb.red = (**gOrigClut).ctTable[i].rgb.red;
		(**gClut).ctTable[i].rgb.green = (**gOrigClut).ctTable[i].rgb.green;
		(**gClut).ctTable[i].rgb.blue = (**gOrigClut).ctTable[i].rgb.blue;
	}
	(**gClut).ctSeed = GetCTSeed();
	MakeITable(0L, 0L, 0);
	HUnlock((Handle)gClut);
	HUnlock((Handle)gOrigClut);
}

/****************************** FadeScreen (CODE 11 + 0x032A, 128B) **************************/
/* Full screen fade out (mode 0) or fade in (mode != 0) on the main display */
void FadeScreen(short steps, short mode)
{
	FadeSteps fs;
	GDHandle oldDev, mainDev;

	oldDev = GetGDevice();
	mainDev = GetMainDevice();
	SetGDevice(mainDev);
	SetupFade(mainDev);
	CalcFadeStep(steps, &fs);
	if (mode == 0) FadeOut(steps, fs);
	else FadeIn(steps, fs);
	CleanupFade();
	SetGDevice(oldDev);
	DisposHandle((Handle)gOrigClut);
}

/****************************** getversion (CODE 11 + 0x03AA, 68B) ***************************/
/* Copies the short version Pascal string from the app's 'vers' resource ID */
void getversion(unsigned char *dst, short id)
{
	Handle h;
	short len;

	h = Get1Resource('vers', id);
	HLockHi(h);
	len = ((unsigned char *)*h)[6];
	BlockMove(*h + 6, dst, len + 1);
	HUnlock(h);
	ReleaseResource(h);
}

/****************************** MenuInit (CODE 11 + 0x03EE, 510B) ****************************/
/* Builds the menu bar, populates map/scenario menus, checks registration & sound/speed marks */
void MenuInit(void)
{
	short t = 0;
	FILE *fp = NULL;

	copywright = GetNewMBar(129);
	SetMenuBar(copywright);
	copy_menu = GetMHandle(133);
	myMenuBar = GetNewMBar(128);
	SetMenuBar(myMenuBar);
	gScenario = GetMHandle(200);
	gApple = GetMHandle(128);
	gFile = GetMHandle(129);
	gGame = GetMHandle(130);
	gOptions = GetMHandle(139);
	gParty = GetMHandle(136);
	gBeast = GetMHandle(132);
	prefer = GetMHandle(137);
	currentscenario = 0;
	CheckItem(gGame, 5, true);
	gSound = GetMenu(135);
	InsertMenu(gSound, -1);
	gSpeed = GetMenu(134);
	InsertMenu(gSpeed, -1);
	AddResMenu(gApple, 'DRVR');
	for (t = 1; t < 20; t++) {
		AppendMenu(gScenario, "\p------------");
		DisableItem(gScenario, t + 3);
	}
	if (doreg()) {
		for (t = 5; t < 20; t++) {
			GetIndString(tempstr, 3, 1);
			GetItem(gGame, t, tempstr);
			if (StringWidth(tempstr)) {
				PtoCstr(tempstr);
				if (testscenario((char *)tempstr, 0)) EnableItem(gGame, t);
				else DisableItem(gGame, t);
			}
		}
	} else {
		if (!seenit) aboutrealmz();
		seenit = 1;
	}
	DisableItem(gScenario, 0);
	SetItemMark(gSpeed, oldspeed, 19);
	SetItemMark(gSound, volume + 1, 19);
	currentscenario = 5;
}

/****************************** updatemonstermenu (CODE 11 + 0x05EC, 938B) *******************/
/* Loads or rebuilds and alphabetically sorts the scenario bestiary menu (Data MENU / Data MD) */
void updatemonstermenu(short currentload)
{
	static short lastload;
	short filecount;
	short numofitems, t, tt, temp;
	char name1[255], name2[255];
	FILE *fp = NULL;
	Boolean quickload;

updatenewfile:
	filecount = count = quickload = 0;
	numofitems = CountMItems(gBeast);
	getfilename("Data MENU");
	if ((fp = fopen(filename, "rb")) == NULL) goto neednewfile;
	if (!fread(&menupos, sizeof(menupos), 1, fp)) {
		fclose(fp);
		goto neednewfile;
	}
	quickload = true;
	fclose(fp);

neednewfile:
	if (lastload != currentload) {
		getfilename("Data MD");
		if ((fp = fopen(filename, "rb")) == NULL) scratch(116);
		if (quickload) {
			for (t = 0; t < 250; t++) {
				if (menupos[t]) {
					count++;
					fseek(fp, (long)(menupos[t] - 1) * sizeof(monpick), SEEK_SET);
					fread(&monpick, sizeof(monpick), 1, fp);
					if (monpick.hd) {
						if (monpick.hd == -1) goto finish;
						strcpy(gotword, monpick.monname);
						CtoPstr(gotword);
						if (numofitems < count) AppendMenu(gBeast, (StringPtr)gotword);
						else SetItem(gBeast, count, (StringPtr)gotword);
					}
				}
			}
		} else {
			flashmessage("\pLoading and sorting bestiary.", 50, 70, -1, 0);
			while (fread(&monpick, sizeof(monpick), 1, fp)) {
				filecount++;
				strcpy(gotword, "");
				if (count > 200) goto finish;
				if (monpick.hd) {
					if (monpick.hd == -1) goto finish;
					count++;
					menupos[count] = filecount;
					strcpy(gotword, monpick.monname);
					CtoPstr(gotword);
					if (numofitems < count) AppendMenu(gBeast, (StringPtr)gotword);
					else SetItem(gBeast, count, (StringPtr)gotword);
				}
			}
		}
finish:
		fclose(fp);
		lastload = currentload;
		if (!quickload) {
			for (t = 1; t < count; t++) {
				for (tt = 1; tt < count; tt++) {
					GetItem(gBeast, tt, (StringPtr)name1);
					GetItem(gBeast, tt + 1, (StringPtr)name2);
					PtoCstr((StringPtr)name1);
					PtoCstr((StringPtr)name2);
					if (((short)strlen(name1)) && ((short)strlen(name2))) {
						if (strcmp(name1, name2) > 0) {
							temp = menupos[tt];
							menupos[tt] = menupos[tt + 1];
							menupos[tt + 1] = temp;
							CtoPstr(name1);
							CtoPstr(name2);
							SetItem(gBeast, tt + 1, (StringPtr)name1);
							SetItem(gBeast, tt, (StringPtr)name2);
						}
					}
				}
			}
			getfilename("Data MENU");
			if ((fp = fopen(filename, "w+b")) == NULL) scratch(117);
			fwrite(&menupos, sizeof(menupos), 1, fp);
			fclose(fp);
			setfileinfo("scen", filename);
			flashmessage("\p", 50, 70, -1, 0);
			lastload = -1;
			goto updatenewfile;
			lastload = -1;
		}
	}
}

/****************************** updatemoney (CODE 11 + 0x0996, 238B) *************************/
/* Refreshes pooled gold/gems/jewelry (and per-character totals if mode == 0) in gswap */
void updatemoney(mode)
char mode;
{
	SetPort(gswap);
	gCurrent = gswap;
	TextSize(22);
	TextFont(font);
	DialogNumLong(11, moneypool[0]);
	DialogNumLong(12, moneypool[1]);
	DialogNumLong(13, moneypool[2]);
	TextSize(14);
	if (!mode) {
		for (t = 0; t <= charnum; t++) {
			DialogNum(35 + 4 * t, c[t].money[0]);
			DialogNum(36 + 4 * t, c[t].money[1]);
			DialogNum(37 + 4 * t, c[t].money[2]);
			DialogNum(38 + 4 * t, c[t].movementmax);
		}
	}
}

/****************************** updatearrow (CODE 11 + 0x0A84, 274B) *************************/
/* Updates 8-way directional color cursor (crsr 138..146) relative to party/active tile */
void updatearrow(short mode)
{
	CCrsrHandle crsr;

	curdir = 0;
	if (mode) {
		if (point.v > looky * 32) curdir += 3;
		if (point.v > looky * 32 + 32) curdir += 3;
		if (point.h > lookx * 32) curdir += 1;
		if (point.h > lookx * 32 + 32) curdir += 1;
	} else {
		if (point.v > pos[charup][1] * 32) curdir += 3;
		if (point.v > pos[charup][1] * 32 + 32) curdir += 3;
		if (point.h > pos[charup][0] * 32) curdir += 1;
		if (point.h > pos[charup][0] * 32 + 32) curdir += 1;
	}
	if (curdir != lastdir) {
		crsr = GetCCursor(138 + curdir);
		SetCCursor(crsr);
		DisposCCursor(crsr);
		lastdir = curdir;
	}
}

/****************************** updatebooty (CODE 11 + 0x0B96, 322B) *************************/
/* Refreshes movement, load/max load, and item count in the booty distribution window */
void updatebooty(short mon)
{
	Rect box;

	SetPort(bootywindow);
	TextSize(14);
	TextMode(0);
	TextFace(bold);
	TextFont(1602);
	RGBForeColor(&cyancolor);
	RGBBackColor(&greycolor);
	box.left = 449;
	box.right = box.left + 20;
	box.top = 50 * mon + 30;
	box.bottom = box.top + 15;
	movecalc(mon);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].movementmax + c[mon].movebonus);
	box.left += 74;
	box.right += 95;
	NumToString(c[mon].load, tempstr);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	DrawString(tempstr);
	NumToString(c[mon].loadmax, tempstr);
	MoveTo(box.left + 53, box.top + 10);
	DrawString(tempstr);
	box.left += 92;
	box.right = 633;
	box.top -= 22;
	box.bottom -= 22;
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].numitems);
}

