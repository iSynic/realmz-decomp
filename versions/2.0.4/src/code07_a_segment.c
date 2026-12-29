/*
 * Realmz 2.0.4 -- CODE 7 Part A (0xA0070004 .. 0xA00714C5, functions 0-18).
 *
 * Experience table lookup, targeting/drawing/math utilities, party portrait
 * strip prep, movement calculation, strength bonus table, character range
 * scan, dialog/coordinate helpers, preferences dialog, character saving,
 * Mac Finder file type helpers, and character encumbrance calculation.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern pascal OSErr stub_GetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal OSErr stub_SetFInfo(unsigned char *fileName, short vRefNum, FInfo *fndrInfo);
#define SetFInfo stub_SetFInfo

/* Additional globals specific to CODE 7 Part A */
extern short reply_w;
extern char pick;
extern char target[7][2];
extern char track[60];
extern short extracode[5];
extern short damage;
extern char range[7];
extern long tempvalue;
extern long floorx, floory;
extern FInfo gFInfo;

/* Preferences dialog globals */
extern WindowPtr shopwindow;
extern WindowPtr mat;
extern short defaultfont;
extern short leftshift, downshift;
extern short width, depth;
extern char pref_active;
extern char prefdata[40];
extern char pref_defaultspell;
extern char pref_showcast;
extern char pref_usehashmarks;
extern char pref_a49d;
extern char pref_dropitemprotection;
extern char pref_forgettreasure;
extern char pref_fasttrade;
extern char pref_autocash;
extern char pref_autojoin;
extern char pref_autoid;
extern char pref_usedefaultfont;
extern char pref_colormenus;
extern char pref_showcaste;
extern char pref_reducesound;
extern char pref_showdescript;
extern char pref_quickshow;
extern char pref_hidedesktop;
extern char pref_manualbandage;
extern char pref_showbleedmessage;
extern char pref_shownextroundmessage;
extern char pref_auto256;
extern char pref_autoweapswitch;

/* Cross-segment helpers */
extern void getfilename(char *name);
extern void scratch(short code);
extern short Rand(short max);
extern void updatepictbox(short who, short mode);
extern void checkrange(short body, short x, short y);
extern void saveback(void);
extern void ploticon3(short id, Rect r);
extern void sound(short id);
extern void updatemain(short a, short b);
extern void DialogStr(short item, char *s);
extern void loaditem(short id);
extern void dropitem(short who, short id, short slot, short mode);
extern void deletechar(char *name, short mode);
extern void addcharlist(char *name, short race);
extern short doreg(void);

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
void strength(short unused, short st);
void getcharrange();
short GetDialogNum(short number);
void xy(short mode);
void preferences(void);
void savechar();
void setfiletype(char *name, char *type);
void setfilekind();
void calcw(short who);

/****************************** getexp (0xA0070004, 116B) ******************************/
/* Sets or adds experience threshold from the 8x12 caste/level table. */
void getexp(level, casteid, who)
char level;
char casteid;
char who;
{
	long table[8][12] = {
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0}
	};
	short unused;
	long val = 0;

	if (level > 12) level = 12;
	val = table[casteid - 1][level - 1];
	if (who == -1)
		*(long *)characterl.pad5_44 = val;
	else
		*(long *)c[who].pad5_44 += val;
}

/****************************** cleartarget (0xA0070078, 68B) **************************/
/* Clears active spell/combat target slots and tracking buffer. */
void cleartarget(void)
{
	char i;

	pick = 0;
	for (i = 0; i < 7; i++) target[i][0] = target[i][1] = -1;
	for (i = 0; i < 60; i++) track[i] = 0;
}

/****************************** pict (0xA00700BC, 30B) *********************************/
/* Loads a PICT resource by ID and draws it into frame. */
void pict(short id, Rect frame)
{
	PicHandle picturehandle;

	picturehandle = GetPicture(id);
	DrawPicture(picturehandle, &frame);
}

/****************************** string (0xA00700DA, 32B) *******************************/
/* Converts a short integer to a Pascal string and draws it at the current pen. */
void string(short number)
{
	NumToString(number, tempstr);
	DrawString(tempstr);
}

/****************************** loadextracode (0xA00700FA, 102B) ***********************/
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

/****************************** tween (0xA0070160, 30B) ********************************/
/* Exclusive range test: returns 1 if left < val < right. */
short tween(short val, short left, short right)
{
	if ((val > left) && (val < right)) return TRUE;
}

/****************************** twixt (0xA007017E, 48B) ********************************/
/* Inclusive range test: sets reply = 1 if left <= val <= right. */
short twixt(short val, short left, short right)
{
	reply_w = FALSE;
	if ((val >= left) && (val <= right)) reply_w = TRUE;
	return reply_w;
}

/****************************** randrange (0xA00701AE, 30B) ****************************/
/* Returns a uniform random short in [low, high]. */
short randrange(short low, short high)
{
	return Rand(high - low + 1) - 1 + low;
}

/****************************** updateprep (0xA00701CC, 236B) **************************/
/* Draws caste-styled portrait frames for all party members along the right strip. */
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
	}
	RGBBackColor(&greycolor);
}

/****************************** movecalc (0xA00702B8, 752B) ****************************/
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

/****************************** strength (0xA00705A8, 308B) ****************************/
/* Computes to-hit (temp) and damage bonus from strength score and characterl.caste. */
void strength(short unused, short st)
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
	if (characterl.caste == 1 || characterl.caste == 3 || characterl.caste == 4) {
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
}

/****************************** getcharrange (0xA00706DC, 210B) ************************/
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

/****************************** GetDialogNum (0xA00707AE, 74B) *************************/
/* Parses a dialog edit-text item as a short via StringToNum. */
short GetDialogNum(short number)
{
	GetDItem(gCurrent, number, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, tempstr);
	StringToNum(tempstr, &tempvalue);
	return (short)tempvalue;
}

/****************************** xy (0xA00707F8, 334B) **********************************/
/* Draws current party or map start X/Y coordinates in the main window status bar. */
void xy(short mode)
{
	SetPort(mainwin);
	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	MoveTo(352, 314);
	TextFont(font);
	TextSize(16);
	TextMode(0);
	DrawString("\p   ");
	MoveTo(352, 314);
	if (mode) {
		ForeColor(redColor);
		NumToString(themap.startx, tempstr);
		DrawString(tempstr);
		MoveTo(406, 314);
		DrawString("\p   ");
		MoveTo(406, 314);
		NumToString(themap.starty, tempstr);
		DrawString(tempstr);
	} else {
		if (indung) {
			NumToString(floorx, tempstr);
			DrawString(tempstr);
			MoveTo(406, 314);
			DrawString("\p   ");
			MoveTo(406, 314);
			NumToString(floory, tempstr);
			DrawString(tempstr);
		} else {
			NumToString(lookx + partyx, tempstr);
			DrawString(tempstr);
			MoveTo(406, 314);
			DrawString("\p   ");
			MoveTo(406, 314);
			NumToString(looky + partyy, tempstr);
			DrawString(tempstr);
		}
	}
}

/****************************** preferences (0xA0070946, 2118B) ************************/
/* Modal Preferences dialog (DLOG 167): toggles flags, saves Realmz Preferences, updates mat. */
void preferences(void)
{
	DialogPtr preferwindow;
	FILE *fp;
	short itemHit;
	short itemType;
	Rect buttonrect;
	Rect itemRect;
	Handle itemHandle;

	if (background) {
		if ((FrontWindow() == look || FrontWindow() == shopwindow) && look)
			saveback();
	}

	preferwindow = GetNewDialog(167, 0L, (WindowPtr)-1L);
	SetPort(preferwindow);
	TextFont(defaultfont);
	TextFace(1);
	pref_active = 1;
	MoveWindow(preferwindow, 70 + leftshift, 94 + downshift, FALSE);
	ShowWindow(preferwindow);
	ForeColor(yellowColor);
	gCurrent = preferwindow;

	GetDItem(preferwindow, 5, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_defaultspell);
	GetDItem(preferwindow, 6, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_showcast);
	GetDItem(preferwindow, 7, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_usehashmarks);
	GetDItem(preferwindow, 8, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_a49d);
	GetDItem(preferwindow, 9, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_dropitemprotection);
	GetDItem(preferwindow, 10, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_forgettreasure);
	GetDItem(preferwindow, 11, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_fasttrade);
	GetDItem(preferwindow, 12, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_autocash);
	GetDItem(preferwindow, 13, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_autojoin);
	GetDItem(preferwindow, 14, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_autoid);
	GetDItem(preferwindow, 15, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_usedefaultfont);
	GetDItem(preferwindow, 16, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_colormenus);
	GetDItem(preferwindow, 17, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_showcaste);
	GetDItem(preferwindow, 18, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_reducesound);
	GetDItem(preferwindow, 19, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_showdescript);
	GetDItem(preferwindow, 20, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_quickshow);
	GetDItem(preferwindow, 21, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_hidedesktop);
	GetDItem(preferwindow, 22, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_manualbandage);
	GetDItem(preferwindow, 23, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_showbleedmessage);
	GetDItem(preferwindow, 24, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_shownextroundmessage);
	GetDItem(preferwindow, 25, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_auto256);
	GetDItem(preferwindow, 27, &itemType, &itemHandle, &itemRect);
	SetCtlValue((ControlHandle)itemHandle, pref_autoweapswitch);

backup:
	TextFont(defaultfont);
	GetDItem(preferwindow, 5, &itemType, &itemHandle, &itemRect);
	pref_defaultspell = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 6, &itemType, &itemHandle, &itemRect);
	pref_showcast = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 7, &itemType, &itemHandle, &itemRect);
	pref_usehashmarks = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 8, &itemType, &itemHandle, &itemRect);
	pref_a49d = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 9, &itemType, &itemHandle, &itemRect);
	pref_dropitemprotection = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 10, &itemType, &itemHandle, &itemRect);
	pref_forgettreasure = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 11, &itemType, &itemHandle, &itemRect);
	pref_fasttrade = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 12, &itemType, &itemHandle, &itemRect);
	pref_autocash = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 13, &itemType, &itemHandle, &itemRect);
	pref_autojoin = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 14, &itemType, &itemHandle, &itemRect);
	pref_autoid = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 15, &itemType, &itemHandle, &itemRect);
	pref_usedefaultfont = GetCtlValue((ControlHandle)itemHandle);
	if (pref_usedefaultfont) defaultfont = 1601;
	else defaultfont = 3;
	GetDItem(preferwindow, 16, &itemType, &itemHandle, &itemRect);
	pref_colormenus = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 17, &itemType, &itemHandle, &itemRect);
	pref_showcaste = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 18, &itemType, &itemHandle, &itemRect);
	pref_reducesound = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 19, &itemType, &itemHandle, &itemRect);
	pref_showdescript = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 20, &itemType, &itemHandle, &itemRect);
	pref_quickshow = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 21, &itemType, &itemHandle, &itemRect);
	pref_hidedesktop = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 22, &itemType, &itemHandle, &itemRect);
	pref_manualbandage = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 23, &itemType, &itemHandle, &itemRect);
	pref_showbleedmessage = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 24, &itemType, &itemHandle, &itemRect);
	pref_shownextroundmessage = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 25, &itemType, &itemHandle, &itemRect);
	pref_auto256 = GetCtlValue((ControlHandle)itemHandle);
	GetDItem(preferwindow, 27, &itemType, &itemHandle, &itemRect);
	pref_autoweapswitch = GetCtlValue((ControlHandle)itemHandle);

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(preferwindow, itemHit, &itemType, &itemHandle, &itemRect);
		if (itemHit < 3) {
			GetDItem(preferwindow, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(129, buttonrect);
			sound(141);
			if ((fp = fopen(":Data Files:Realmz Preferences", "w+b")) == NULL)
				scratch(3);
			fwrite(prefdata, 40, 1, fp);
			fclose(fp);
			DisposDialog(preferwindow);
			if (FrontWindow() == background) DrawDialog(background);
			else updatemain(0, -1);
			goto out;
		}
		if (GetCtlValue((ControlHandle)itemHandle))
			SetCtlValue((ControlHandle)itemHandle, FALSE);
		else
			SetCtlValue((ControlHandle)itemHandle, TRUE);
		GetIndString(tempstr, 6001, itemHit - 4);
		DialogStr(3, (char *)tempstr);
		goto backup;
	}

out:
	if (pref_hidedesktop) {
		if (mat == 0L) {
			mat = GetNewCWindow(132, 0L, mainwin);
			SizeWindow(mat, width, depth, FALSE);
		}
	} else {
		if (mat) DisposeWindow(mat);
		mat = 0L;
	}
}

/****************************** savechar (0xA007118C, 414B) ****************************/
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

/****************************** setfiletype (0xA007132A, 82B) **************************/
/* Sets a file's Mac Finder type and 'RLMZ' creator code. */
void setfiletype(char *name, char *type)
{
	CtoPstr(name);
	GetFInfo((unsigned char *)name, 0, &gFInfo);
	strcpy((char *)&gFInfo.fdType, type);
	strcpy((char *)&gFInfo.fdCreator, "RLMZ");
	SetFInfo((unsigned char *)name, 0, &gFInfo);
}

/****************************** setfilekind (0xA007137C, 184B) *************************/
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

/****************************** calcw (0xA0071434, 146B) *******************************/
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
