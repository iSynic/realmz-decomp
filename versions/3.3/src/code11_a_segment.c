/*
 * Realmz 3.3 -- CODE 11 Slice A (0xA00B0004 .. 0xA00B2559, functions 0-23).
 *
 * Version reader, menu initialization, bestiary menu builder/sorter,
 * experience table lookup, targeting/drawing/math utilities, party portrait
 * strip prep, movement calculation, strength bonus table, character range
 * scan, dialog/coordinate helpers, fatal error handlers (scratch/scratch2),
 * character saving, Mac Finder file type helpers, encumbrance calculation,
 * and shop/inventory scroll callback.
 */

#include "realmz_globals.h"

/* 3.3 MonPickRecord (210B = 0xD2) */
typedef struct {
	char hd;               /* +0x00 */
	char pad01[0x75];      /* +0x01 .. +0x75 */
	char hidden;           /* +0x76 */
	char pad77[0x33];      /* +0x77 .. +0xA9 */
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
extern MenuHandle gMenu145;
extern MenuHandle gMenu146;
extern short oldspeed;
extern short volume;
extern short musicvol;
extern char seenit;
extern short count;
extern short menupos[251];
extern char gotword[256];
extern MonPickRecord monpick;
extern Str255 versionstr;
extern Str255 regname;
extern short pick;
extern char target[7][2];
extern char track[110];
extern short extracode[5];
extern short damage;
extern char range[7];
extern long tempvalue;
extern long floorx, floory;
extern FInfo gFInfo;
extern PixPatHandle gBackPat;
extern char charactive[6];
extern RgnHandle pictbox[6];
extern long regflags;
extern long errflags;
extern char isbeta;
extern char lowdiskspace;
extern FILE *errfp;

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define SetFInfo stub_SetFInfo

extern short doreg(void);
extern void aboutrealmz(void);
extern void regmenu(void);
extern void getfilename(char *name);
extern void flashmessage(unsigned char *msg, short x, short y, short a, short b);
extern short Rand(short max);
extern void updatepictbox(short who, short mode);
extern void highlightbox(short mode);
extern void checkrange(short body, short x, short y);
extern void sound(short id);
extern void myexit(void);
extern void loaditem(short id);
extern void dropitem(short who, short id, short slot, short mode);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);

void getversion(short id);
void MenuInit(void);
void updatemonstermenu(short currentload);
void getexp();
void cleartarget(void);
void pict(short id, Rect frame);
void string(short number);
void loadextracode(short id);
short tween(short val, short left, short right);
short twixt(short val, short left, short right);
short randrange(short low, short high);
void updateprep(void);
void movecalc();
short strength(short st);
void getcharrange();
short GetDialogNum(short number);
void xy(short mode);
void scratch(short location);
void scratch2(short location);
void savechar();
void setfiletype(char *name, char *type);
void setfilekind();
void calcw(short who);

/****************************** getversion (0xA00B0004, 70B) ***************************/
/* Changed in 3.3: writes directly to global versionstr instead of taking a dst pointer. */
void getversion(short id)
{
	register Handle h;
	register short len;

	h = Get1Resource('vers', id);
	HLockHi(h);
	len = ((unsigned char *)*h)[6];
	BlockMove(*h + 6, versionstr, len + 1);
	HUnlock(h);
	ReleaseResource(h);
}

/****************************** MenuInit (0xA00B004A, 1488B) ***************************/
/* Changed in 3.3: populates version info for app, scenarios, Data S, and PC Editor. */
void MenuInit(void)
{
	register short t = 0;
	register short refnum;
	FILE *fp = NULL;
	char savedver[256];
	char unused[4];

	copywright = GetNewMBar(129);
	SetMenuBar(copywright);
	copy_menu = GetMHandle(133);
	strcpy(savedver, (char *)versionstr);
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
	gMenu146 = GetMHandle(146);
	gMenu145 = GetMenu(145);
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
	GetItem(prefer, 7, tempstr);
	PtoCstr(tempstr);
	PtoCstr(versionstr);
	strcat((char *)tempstr, (char *)versionstr);
	CtoPstr((char *)tempstr);
	CtoPstr((char *)versionstr);
	SetItem(prefer, 7, tempstr);

	if (doreg()) {
		regmenu();
	} else {
		if (!seenit) aboutrealmz();
		seenit = 1;
	}

	for (t = 5; t < 20; t++) {
		GetIndString(tempstr, 3, 1);
		GetItem(gGame, t, tempstr);
		if (StringWidth(tempstr)) {
			PtoCstr(tempstr);
			strcpy(filename, ":Scenarios:");
			strcat(filename, (char *)tempstr);
			strcat(filename, ":Scenario");
			CtoPstr(filename);
			refnum = OpenResFile((StringPtr)filename);
			if (refnum != -1) {
				CtoPstr((char *)tempstr);
				getversion(2);
				if (refnum > 0) CloseResFile(refnum);
				refnum = -1;
				PtoCstr(tempstr);
				PtoCstr(versionstr);
				strcat((char *)tempstr, " - ");
				strcat((char *)tempstr, (char *)versionstr);
				CtoPstr((char *)tempstr);
				AppendMenu(prefer, tempstr);
			} else {
				strcat((char *)tempstr, " - ");
				strcat((char *)tempstr, "Not Installed");
				CtoPstr((char *)tempstr);
				AppendMenu(prefer, tempstr);
				DisableItem(prefer, t + 7);
			}
		}
	}

	for (t = 1; t < 100; t++) {
		GetIndString(tempstr, 6003, t);
		if (StringWidth(tempstr)) {
			AppendMenu(gGame, tempstr);
		}
	}

	GetItem(prefer, 8, tempstr);
	PtoCstr(tempstr);
	getversion(5);
	PtoCstr(versionstr);
	strcat((char *)tempstr, (char *)versionstr);
	CtoPstr((char *)tempstr);
	SetItem(prefer, 8, tempstr);

	GetItem(prefer, 9, tempstr);
	PtoCstr(tempstr);
	temp = OpenResFile("\p:Data Files:Data S");
	if (temp != -1) {
		getversion(6);
		if (temp > 0) CloseResFile(temp);
		temp = -1;
		PtoCstr(versionstr);
		strcat((char *)tempstr, (char *)versionstr);
	} else {
		strcat((char *)tempstr, "Unknown ???");
		DisableItem(prefer, 9);
	}
	CtoPstr((char *)tempstr);
	SetItem(prefer, 9, tempstr);

	GetItem(prefer, 10, tempstr);
	PtoCstr(tempstr);
	temp = OpenResFile("\p:Realmz PC Editor");
	if (temp == -1) temp = OpenResFile("\p:Realmz PC Editor 3.2");
	if (temp == -1) temp = OpenResFile("\p:Realmz PC Editor 3.0");
	if (temp != -1) {
		getversion(1);
		if (temp > 0) CloseResFile(temp);
		temp = -1;
		PtoCstr(versionstr);
		strcat((char *)tempstr, (char *)versionstr);
	} else {
		strcat((char *)tempstr, "Not Installed");
	}
	CtoPstr((char *)tempstr);
	SetItem(prefer, 10, tempstr);

	strcpy((char *)versionstr, savedver);
	DisableItem(gScenario, 0);
	SetItemMark(gSpeed, oldspeed, 19);
	SetItemMark(gSound, volume + 2, 19);
	SetItemMark(gSound, musicvol + 12, 19);
	for (t = 0; t < 11; t++) {
		CheckItem(gMenu145, t + 8, true);
	}
	currentscenario = 5;
}

/****************************** updatemonstermenu (0xA00B061A, 954B) *******************/
/* Changed in 3.3: filters out monsters with monpick.hidden != 0; max count raised to 250. */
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
					if (monpick.hd && !monpick.hidden) {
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
				if (count > 250) goto finish;
				if (monpick.hd && !monpick.hidden) {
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
			setfiletype(filename, "scen");
			flashmessage("\p", 50, 70, -1, 0);
			lastload = -1;
			goto updatenewfile;
			lastload = -1;
		}
	}
}

/****************************** getexp (0xA00B09D4, 116B) ******************************/
/* Changed in 3.3: expanded table from 8x12 to 8x16 and level cap from 12 to 16. */
void getexp(level, casteid, who)
char level;
char casteid;
char who;
{
	long table[8][16] = {
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
	};
	short unused;
	long val = 0;

	if (level > 16) level = 16;
	val = table[casteid - 1][level - 1];
	if (who == -1)
		*(long *)characterl.pad5_44 = val;
	else
		*(long *)c[who].pad5_44 += val;
}

/****************************** cleartarget (0xA00B0A48, 68B) **************************/
/* Changed in 3.3: track buffer cleared up to 110 entries (was 60). */
void cleartarget(void)
{
	char i;

	pick = 0;
	for (i = 0; i < 7; i++) target[i][0] = target[i][1] = -1;
	for (i = 0; i < 110; i++) track[i] = 0;
}

/****************************** pict (0xA00B0A8C, 30B) *********************************/
/* Loads a PICT resource by ID and draws it into frame. */
void pict(short id, Rect frame)
{
	PicHandle picturehandle;

	picturehandle = GetPicture(id);
	DrawPicture(picturehandle, &frame);
}

/****************************** string (0xA00B0AAA, 32B) *******************************/
/* Converts a short integer to a Pascal string and draws it at the current pen. */
void string(short number)
{
	NumToString(number, tempstr);
	DrawString(tempstr);
}

/****************************** loadextracode (0xA00B0ACA, 102B) ***********************/
/* Reads a 10-byte Data EDCD record by index into extracode[]. */
void loadextracode(short id)
{
	FILE *fp = NULL;

	getfilename("Data EDCD");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(118);
	fseek(fp, (long)id * 10, 0);
	fread(&extracode, 10, 1, fp);
	fclose(fp);
}

/****************************** tween (0xA00B0B30, 40B) ********************************/
/* Exclusive range test: returns 1 if left < val < right. */
short tween(register short val, register short left, register short right)
{
	register Boolean reply = FALSE;

	if ((val > left) && (val < right)) return TRUE;
}

/****************************** twixt (0xA00B0B58, 44B) ********************************/
/* Inclusive range test: returns 1 if left <= val <= right. */
short twixt(register short val, register short left, register short right)
{
	register Boolean reply = FALSE;

	if ((val >= left) && (val <= right)) reply = TRUE;
	return reply;
}

/****************************** randrange (0xA00B0B84, 44B) ****************************/
/* Returns a uniform random short in [low, high]. */
short randrange(register short low, register short high)
{
	return Rand(high - low + 1) - 1 + low;
}

/****************************** updateprep (0xA00B0BB0, 324B) **************************/
/* Changed in 3.3: highlights active portrait boxes and erases unused strip with BackPixPat. */
void updateprep(void)
{
	SetRect(&itemRect, 380, 0, 640, 50);
	for (t = 0; t <= charnum; t++) {
		updatepictbox(t, 0);
		switch (c[t].caste) {
			case 1: temp = 189; break;
			case 2: temp = 190; break;
			case 3:
				if (c[t].level > 6) temp = 192;
				else temp = 189;
				break;
			case 4: temp = 189; break;
			case 5: temp = 191; break;
			default: temp = 192; break;
		}
		pict(temp, itemRect);
		itemRect.top += 50;
		itemRect.bottom += 50;
		if (charactive[t]) {
			box3 = (**pictbox[t]).rgnBBox;
			highlightbox(1);
		}
	}
	BackPixPat(gBackPat);
	itemRect.bottom = 300;
	itemRect.left = 320;
	EraseRect(&itemRect);
	RGBBackColor(&greycolor);
}

/****************************** movecalc (0xA00B0CF4, 752B) ****************************/
/* Recomputes loadmax and movementmax for characterl (-1), characterr (-2), or c[who]. */
void movecalc(charselect)
char charselect;
{
	float ftemp, top, bottom;
	CharRecord ch;
	short movement;

	switch (charselect) {
		case -1: ch = characterl; break;
		case -2: ch = characterr; break;
		default: ch = c[charselect]; break;
	}

	switch (ch.race) {
		case 2: movement = 13; break;
		case 3: movement = 13; break;
		case 4: movement = 13; break;
		case 5: movement = 14; break;
		case 7: movement = 11; break;
		case 8: movement = 10; break;
		default: movement = 12; break;
	}

	if (ch.load < 0) ch.load = 0;
	ch.loadmax = (ch.st + ch.magst) * (ch.st + ch.magst) * 20;
	top = ch.load;
	bottom = ch.loadmax;
	ftemp = ((bottom - top) / bottom) * movement;
	if (ch.condition[2]) ftemp -= ch.condition[2];
	if (ch.condition[6]) ftemp /= 2;
	if (ch.condition[23]) ftemp *= 2;
	if (ftemp < 2) ftemp = 2;
	ftemp += ch.movebonus;
	ch.movementmax = ftemp;

	switch (charselect) {
		case -1: characterl = ch; break;
		case -2: characterr = ch; break;
		default: c[charselect] = ch; break;
	}
}

/****************************** strength (0xA00B0FE4, 312B) ****************************/
/* Changed in 3.3: takes only st parameter and returns 0 for non-warrior castes. */
short strength(register short st)
{
	temp = 0;
	damage = 0;
	if (st < 4) { damage = -1; temp = -20; }
	if (st == 4) temp = -15;
	if (st == 5) temp = -10;
	if (st == 6) temp = -5;
	if (st > 15) { damage = 1; temp = 5; }
	if (st > 16) { damage = 2; temp = 5; }
	if (st > 17) { damage = 3; temp = 10; }
	if (characterl.caste != 1 && characterl.caste != 3 && characterl.caste != 4)
		return 0;
	if (st > 18) damage = st - 15;
	switch (st) {
		case 19: temp = 10; break;
		case 20: temp = 15; break;
		case 21: temp = 15; break;
		case 22: temp = 20; break;
		case 23: temp = 20; break;
		case 24: temp = 25; break;
		case 25: temp = 25; break;
	}
}

/****************************** getcharrange (0xA00B111C, 210B) ************************/
/* Computes combat distance from body to each living party member and stores min in range[6]. */
void getcharrange(body)
char body;
{
	char i;
	char r;

	range[6] = 127;
	for (i = 0; i <= charnum; i++) {
		range[i] = 127;
		if (c[i].stamina > 0) {
			checkrange(body, pos[i][0], pos[i][1]);
			r = currange;
			range[i] = r;
			if (currange < range[6]) range[6] = r;
		}
	}
}

/****************************** GetDialogNum (0xA00B11EE, 74B) *************************/
/* Parses a dialog edit-text item as a short via StringToNum. */
short GetDialogNum(short number)
{
	GetDItem(gCurrent, number, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, tempstr);
	StringToNum(tempstr, &tempvalue);
	return (short)tempvalue;
}

/****************************** xy (0xA00B1238, 336B) **********************************/
/* Changed in 3.3: uses BackPixPat + EraseRect and TextMode(1) instead of space padding. */
void xy(short mode)
{
	Rect r;

	SetPort(mainwin);
	BackPixPat(gBackPat);
	RGBBackColor(&greycolor);
	r.top = 302;
	r.bottom = r.top + 16;
	r.left = 350;
	r.right = r.left + 25;
	ForeColor(yellowColor);
	TextFont(font);
	TextSize(16);
	TextMode(1);
	EraseRect(&r);
	r.left += 50;
	r.right += 50;
	EraseRect(&r);
	MoveTo(352, 314);
	if (mode) {
		ForeColor(whiteColor);
		NumToString(themap.startx, tempstr);
		DrawString(tempstr);
		MoveTo(406, 314);
		NumToString(themap.starty, tempstr);
		DrawString(tempstr);
	} else {
		if (indung) {
			NumToString(floorx, tempstr);
			DrawString(tempstr);
			MoveTo(406, 314);
			NumToString(floory, tempstr);
			DrawString(tempstr);
		} else {
			NumToString(lookx + partyx, tempstr);
			DrawString(tempstr);
			MoveTo(406, 314);
			NumToString(looky + partyy, tempstr);
			DrawString(tempstr);
		}
	}
}

/****************************** scratch (0xA00B1388, 1088B) ****************************/
/* Changed in 3.3: builds detailed diagnostic string (PC Editor, Data I1/I2, scenario, coords, version). */
void scratch(short location)
{
	register DialogPtr dlg;
	char loc[256];
	char numbuf[256];

	PtoCstr((StringPtr)loc);
	strcpy(loc, "");
	if (!BitTst(&regflags, 8)) strcat(loc, "G");
	if (isbeta == 'B') strcat(loc, "S");

	if ((errfp = fopen(":Realmz PC Editor", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 2.5.2", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 3.2", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 2.3", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 3.0", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	}

	strcat(loc, " EL");
	NumToString(abs(location), (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);

	if ((errfp = fopen(":Data Files: Data I1", "rb")) != NULL) {
		strcat(loc, "B");
		fclose(errfp);
	}
	if ((errfp = fopen(":Data Files: Data  I2", "rb")) != NULL) {
		strcat(loc, "B");
		fclose(errfp);
	}

	strcat(loc, " CS");
	NumToString(currentscenario - 5, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, " ");

	PtoCstr(versionstr);
	strcat(loc, (char *)versionstr);
	CtoPstr((char *)versionstr);

	strcat(loc, " LL");
	NumToString(landlevel, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);

	strcat(loc, " XY");
	NumToString(lookx + partyx, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, "/");
	NumToString(looky + partyy, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, "/");

	BitSet(&errflags, 8);
	NumToString(errflags, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, " ");

	PtoCstr(regname);
	strcat(loc, (char *)regname);
	CtoPstr((char *)regname);
	strcat(loc, " ");

	getversion(1);
	PtoCstr(versionstr);
	strcat(loc, (char *)versionstr);
	CtoPstr((char *)versionstr);
	CtoPstr(loc);

	sound(10141);
	if (lowdiskspace)
		ParamText((StringPtr)loc, "\pNote: You are low on hard drive space and this is likely the cause.  Free up some more space and try again.", "\p", "\p");
	else
		ParamText((StringPtr)loc, "\p", "\p", "\p");

	dlg = GetNewDialog(168, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	BackPixPat(gBackPat);
	ForeColor(yellowColor);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	myexit();
}

/****************************** scratch2 (0xA00B17C8, 862B) ****************************/
/* Added in 3.3: fatal error dialog with STR# 5 error message and diagnostic footer. */
void scratch2(short location)
{
	register DialogPtr dlg;
	register short errcode;
	char loc[256];
	char numbuf[256];

	PtoCstr((StringPtr)loc);
	strcpy(loc, "");
	errcode = abs(location) + 1000;
	if (!BitTst(&regflags, 8)) strcat(loc, "G");
	if (isbeta == 'B') strcat(loc, "S");

	if ((errfp = fopen(":Realmz PC Editor", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 2.5.2", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 3.2", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 2.3", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 3.0", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	}

	strcat(loc, " EL");
	NumToString(errcode, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);

	if ((errfp = fopen(":Data Files: Data I1", "rb")) != NULL) {
		strcat(loc, "B");
		fclose(errfp);
	}
	if ((errfp = fopen(":Data Files: Data  I2", "rb")) != NULL) {
		strcat(loc, "B");
		fclose(errfp);
	}

	strcat(loc, " ");
	BitSet(&errflags, 8);
	NumToString(errflags, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, " ");

	PtoCstr(versionstr);
	strcat(loc, (char *)versionstr);
	CtoPstr((char *)versionstr);
	strcat(loc, " ");

	PtoCstr(regname);
	strcat(loc, (char *)regname);
	CtoPstr((char *)regname);
	strcat(loc, " ");

	getversion(1);
	PtoCstr(versionstr);
	strcat(loc, (char *)versionstr);
	CtoPstr(loc);

	GetIndString(tempstr, 5, errcode - 1000);
	sound(10141);
	ParamText((StringPtr)loc, tempstr, "\p", "\p");
	dlg = GetNewDialog(168, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	BackPixPat(gBackPat);
	ForeColor(yellowColor);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	myexit();
}

/****************************** savechar (0xA00B1B26, 414B) ****************************/
/* Strips scenario-only/cursed items and writes character to :Character Files:<name>. */
void savechar(who)
char who;
{
	FILE *fp = NULL;
	short t;
	CharRecord tempchar, tempsave;

	if (who < 0) {
		tempchar = characterl;
	} else {
		tempsave = c[who];
		for (t = 0; t < c[who].numitems; t++) {
			loaditem(c[who].items[t].id);
			if (item.type == 25 || item.type == 23 || item.type < 0) {
				item.type = abs(item.type);
				dropitem(who, c[who].items[t].id, t, 0);
				t--;
			}
		}
		tempchar = c[who];
		c[who] = tempsave;
	}

	deletechar(tempchar.name, 1);
	addcharlist(tempchar.name, tempchar.race);

	if (doreg() || tempchar.level < 4) {
		strcpy(filename, ":Character Files:");
		strcat(filename, tempchar.name);
		if ((fp = fopen(filename, "w+b")) == NULL) scratch(2);
		fwrite(&tempchar, sizeof(tempchar), 1, fp);
		if (fp) fclose(fp);
		setfilekind(filename, tempchar.caste);
	}
}

/****************************** setfiletype (0xA00B1CC4, 82B) **************************/
/* Sets a file's Mac Finder type and 'RLMZ' creator code. */
void setfiletype(char *name, char *type)
{
	CtoPstr(name);
	GetFInfo((unsigned char *)name, 0, &gFInfo);
	strcpy((char *)&gFInfo.fdType, type);
	strcpy((char *)&gFInfo.fdCreator, "RLMZ");
	SetFInfo((unsigned char *)name, 0, &gFInfo);
}

/****************************** setfilekind (0xA00B1D16, 184B) *************************/
/* Maps character caste (1..8) to its 4-char Mac Finder file type. */
void setfilekind(name, kind)
char *name;
char kind;
{
	switch (kind) {
		case 0: break;
		case 1: setfiletype(name, "Figh"); break;
		case 2: setfiletype(name, "Monk"); break;
		case 3: setfiletype(name, "Pala"); break;
		case 4: setfiletype(name, "Rang"); break;
		case 5: setfiletype(name, "Thie"); break;
		case 6: setfiletype(name, "Magi"); break;
		case 7: setfiletype(name, "Cler"); break;
		case 8: setfiletype(name, "Ench"); break;
	}
}

/****************************** calcw (0xA00B1DCE, 146B) *******************************/
/* Recomputes c[who].load from coins, gems, and all carried items/charges. */
void calcw(short who)
{
	short oldload = c[who].load;
	short i;

	c[who].load = 0;
	c[who].load += c[who].money[0];
	c[who].load += c[who].money[1];
	c[who].load += c[who].money[2] * 15;
	for (i = 0; i < c[who].numitems; i++) {
		loaditem(c[who].items[i].id);
		c[who].load += item.pad1a[0] + c[who].items[i].charge * item.pad60[0];
	}
}
