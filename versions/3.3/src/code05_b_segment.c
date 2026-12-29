/*
 * Realmz 2.0.4 — CODE 5 Unit A (0xA0050004..0xA0052294, 13 functions).
 *
 * Tile blitting, save-slot picker, range display, door/encounter I/O,
 * flash banner, initiative ordering, character choice picker, spell tables,
 * combat range scan, scroll-case dialog, and item-page selector.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

typedef struct {
	long doorid;
	char landid;
	char landx, landy;
	char percent;
	short code[8];
	short id[8];
} DoorRecord;

/* 210-byte (0xD2) 2.0.4 monster record */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;           /* +0x02 agility/dexterity */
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
	char pad6[46];         /* +0xA4 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

extern MonsterRecord204 monster204[];
#define monster monster204

extern DoorRecord infodoor;
extern BitMap **gbuff;
extern BitMap screenBits;
extern Rect infosmall;
extern char lastgame;
extern char needdungeonupdate;
extern char reducesound;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern char pref[40];
extern char numchannel;
extern long freemem;
extern short gStop204;
extern short inspell204;
extern short incombat204;
extern short nummon204;
#define nummon nummon204
extern PicHandle on, non;
extern PixPatHandle greyPat;
extern PixMapHandle gthePixels2;
extern char putup;
extern DialogPtr flashwindow;
extern char up;
extern char aimindex;
extern char track[8];
extern char nspells[7];
extern char range[112];
extern char q33[110];
#define q q33
extern char usescroll;
extern char encountflag;

extern void scratch(short code);
extern void sound(short id);
extern void quiet(short chan);
extern void delay(short ticks);
extern void pict(short id, Rect r);
extern void string(short val);
extern void getfilename(char *name);
extern short checkrange(short who, short x, short y);
extern short cansee(short fx, short fy, short tx, short ty);
extern short Rand(short max);
extern void warn(short id);
extern void ploticon2(short id);
extern void ploticon3(short id, Rect r);
extern void updatepictbox(short who, short flag);
extern void updatecontrols(void);
extern void updatemain(short a, short b);
extern void centerstage(short a);
extern void combatupdate2(short who);
extern void viewcharacter(short who);
extern void cleartarget(void);
extern void in_func(void);
extern void DialogStr(short item, Str255 str);
extern void plotportrait(short id, Rect r, short caste);
extern void loadspell(short caste, short level, short num);
extern short checkfortype(short who, short type, short mode);
extern short question(short id);
extern void setfiletype(char *name, char *type);
extern void saveprefs(void);

/********************************* fastplot (CODE 05 + 0x17C4, 344B) *********/
/* Changed in 3.3: added 5th param (set) for second tile sheet and >999 wrap. */
short fastplot(id, destrect, mode, where, set)
short id;
Rect destrect;
char mode;
char where;
char set;
{
	if (id < 0) return (0);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (id > 999) id -= 1000;
	tempid = (id - 1) / 20;
	temp = id - (tempid * 20) - 1;
	itemRect.top = 32 * tempid;
	itemRect.left = 32 * temp;
	itemRect.right = itemRect.left + 32;
	itemRect.bottom = itemRect.top + 32;

	switch (set) {
	case 0:
		if (!where) {
			CopyBits((BitMap *)*gthePixels, &look->portBits, &itemRect, &destrect, mode, 0L);
		} else if (where == 1) {
			CopyBits((BitMap *)*gthePixels, *gbuff, &itemRect, &destrect, mode, 0L);
		}
		break;
	case 1:
		if (!where) {
			CopyBits((BitMap *)*gthePixels2, &look->portBits, &itemRect, &destrect, mode, 0L);
		} else if (where == 1) {
			CopyBits((BitMap *)*gthePixels2, *gbuff, &itemRect, &destrect, mode, 0L);
		}
		break;
	}
}

/************************************* fileprep (CODE 05 + 0x00DC, 1996B) ****/
/* Save/Load slot selector dialog (DLOG 139, slots A..K with descriptions). */
short fileprep(short mode)
{
	FILE *fp = NULL;
	DialogPtr savewindow;
	char oldchoice;
	Str255 descript;
	char hold[80];
	short savedscenario;

	if (lastgame < 4) lastgame = 4;
	oldchoice = lastgame;
	needdungeonupdate = TRUE;

	if (mode == -1) return (lastgame);

	SetCCursor(sword);
	savewindow = GetNewDialog(139, 0L, (WindowPtr)-1L);
	SetPort(savewindow);
	BackPixPat(greyPat);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	gCurrent = savewindow;
	MoveWindow(savewindow, GlobalLeft + 43, GlobalTop + 25, FALSE);
	ShowWindow(savewindow);
	EraseRect(&thePort->portRect);
	DrawDialog(savewindow);
	BeginUpdate(savewindow);
	EndUpdate(savewindow);

	if (!reducesound) sound(10004);
	gStop204 = FALSE;

	GetDItem(savewindow, 3, &itemType, &itemHandle, &itemRect);
	pict(185 + mode, itemRect);
	GetDItem(savewindow, lastgame, &itemType, &itemHandle, &itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(on, &itemRect);

update:
	if ((fp = fopen(":Data Files:Save Game Descriptions", "rb")) != NULL) {
		fseek(fp, ((oldchoice - 4) * sizeof(descript)) + 40, SEEK_SET);
		if (fread(&descript, sizeof(descript), 1, fp))
			DialogStr(41, descript);
		else
			DialogStr(41, "\pNo Game Description");
		fclose(fp);
	} else {
		DialogStr(41, "\pNo Game Description");
		if ((fp = fopen(":Data Files:Save Game Descriptions", "wb")) != NULL) {
			fclose(fp);
			setfiletype(":Data Files:Save Game Descriptions", "save");
			goto update;
		}
	}

	strcpy(hold, ":Save:Game ");
	switch (oldchoice) {
	case 4:  strcat(hold, "A:"); break;
	case 5:  strcat(hold, "B:"); break;
	case 6:  strcat(hold, "C:"); break;
	case 7:  strcat(hold, "D:"); break;
	case 8:  strcat(hold, "E:"); break;
	case 9:  strcat(hold, "F:"); break;
	case 10: strcat(hold, "G:"); break;
	case 11: strcat(hold, "H:"); break;
	case 12: strcat(hold, "I:"); break;
	case 13: strcat(hold, "J:"); break;
	case 14: strcat(hold, "K:"); break;
	}
	strcpy(filename, hold);
	strcat(filename, "Data I1");

	fp = NULL;
	if ((fp = fopen(filename, "rb")) == NULL) {
		strcpy((char *)tempstr, "No saved game here.");
		CtoPstr((char *)tempstr);
	} else {
		fread(&savedscenario, sizeof(savedscenario), 1, fp);
		fclose(fp);
		GetItem(gGame, savedscenario, tempstr);
	}
	DialogStr(43, tempstr);

	while (gStop204 == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(savewindow, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 2) {
			ploticon3(129, buttonrect);
			sound(141);
			oldchoice = 0;
			goto cancel;
		}

		if (((itemHit > 2) && (itemHit < 14)) || (itemHit == 1)) {
			GetDItem(savewindow, 41, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, descript);
			if ((fp = fopen(":Data Files:Save Game Descriptions", "r+b")) != NULL) {
				fseek(fp, ((oldchoice - 4) * sizeof(descript)) + 40, SEEK_SET);
				fwrite(&descript, sizeof(descript), 1, fp);
				fclose(fp);
			}
		}

		if (itemHit == 14) {
			ploticon3(129, buttonrect);
			if (question(12)) {
				strcpy(filename, hold); strcat(filename, "Data A1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data B1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data C1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data D1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data E1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data F1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data G1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data H1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data I1"); remove(filename);
				strcpy(filename, hold); strcat(filename, "Data TD3"); remove(filename);
			}
			SetPort(savewindow);
			gCurrent = savewindow;
			GetDItem(savewindow, 14, &itemType, &itemHandle, &buttonrect);
			ploticon3(130, buttonrect);
			goto update;
		} else if ((itemHit > 3) && (itemHit < 14)) {
			GetDItem(savewindow, oldchoice, &itemType, &itemHandle, &itemRect);
			pict(179, itemRect);
			sound(-144);
			GetDItem(savewindow, itemHit, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(on, &itemRect);
			oldchoice = itemHit;
			sound(145);
			goto update;
		} else if ((itemHit == 3) || (itemHit == 1)) {
			GetDItem(savewindow, 3, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			sound(141);
			goto out;
		}
	}

out:
	lastgame = oldchoice;
	saveprefs();

cancel:
	if (!reducesound) sound(3000);
	DisposDialog(savewindow);
	if (FrontWindow() == background) {
		SetPort(background);
		gCurrent = background;
		BackColor(blackColor);
	}
	itemHit = 0;
	return (oldchoice);
}

/***************************************** flashrange (CODE 05 + 0x08A8, 224B) */
/* Compute and display range to a party member or monster in infosmall. */
void flashrange(which, who)
char which;
char who;
{
	short range_val;

	if (which < 9) checkrange(who, pos[which][0], pos[which][1]);
	else checkrange(who, monpos[which - 10][0], monpos[which - 10][1]);

	range_val = currange;
	SetPort(look);
	pict(156, infosmall);
	TextSize(24);
	ForeColor(yellowColor);
	MoveTo(425, 440);
	DrawString("\pRange = ");
	ForeColor(whiteColor);
	string(range_val);
}

/****************************** loaddoor (CODE 05 + 0x0988, 150B) ************/
/* Load a 40-byte door/encounter record from :Data Files:CD or :Data Files:CL. */
void loaddoor(long id, short index)
{
	FILE *fp = NULL;

	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch(56);
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch(57);
	}
	fseek(fp, (id * (sizeof(field) + sizeof(door) + sizeof(randlevel))) + (index * sizeof(infodoor)), SEEK_SET);
	fread(&infodoor, sizeof(infodoor), 1, fp);
	fclose(fp);
}

/********************************** loaddoor2 (CODE 05 + 0x0A1E, 158B) *******/
/* Load encounter macro record from Data ED3 while preserving door location fields. */
void loaddoor2(short id)
{
	FILE *fp = NULL;
	DoorRecord tempdoor;

	getfilename("Data ED3");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(58);
	fseek(fp, id * sizeof(infodoor), SEEK_SET);
	fread(&tempdoor, sizeof(tempdoor), 1, fp);
	fclose(fp);
	tempdoor.landx = infodoor.landx;
	tempdoor.landy = infodoor.landy;
	tempdoor.percent = infodoor.percent;
	tempdoor.landid = infodoor.landid;
	tempdoor.doorid = infodoor.doorid;
	infodoor = tempdoor;
}

/********************************** savedoor2 (CODE 05 + 0x0ABC, 102B) *******/
/* Write updated infodoor record back to Data ED3. */
void savedoor2(short id)
{
	FILE *fp = NULL;

	getfilename("Data ED3");
	if ((fp = fopen(filename, "r+b")) == NULL) scratch(59);
	fseek(fp, id * sizeof(infodoor), SEEK_SET);
	fwrite(&infodoor, sizeof(infodoor), 1, fp);
	fclose(fp);
}

/************ flashmessage (CODE 05 + 0x0B22, 484B) **************************/
/* Display timed, toggleable (-duration), or click-to-dismiss (0) message banner. */
short flashmessage(Str255 strc, short x, short y, short duration, short toplay)
{
	long oldtick;
	char pad[20];
	Rect blit, locRect;

	(void)pad;
	blit.top = 0;
	blit.bottom = 62;
	blit.left = 0;
	blit.right = 260;

	locRect.top = y - 1;
	locRect.left = x - 1;
	locRect.right = x + 260;
	locRect.bottom = y + 61;

	OffsetRect(&locRect, GlobalLeft, GlobalTop);

	if (look) SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (toplay) sound(toplay);

	if (!putup) {
		CopyBits(&screenBits, *gbuff2, &locRect, &blit, 0, 0L);
		ParamText("\p", strc, "\p", "\p");
		flashwindow = GetNewDialog(156, 0L, (WindowPtr)-1L);
		SetPort(flashwindow);
		BackPixPat(greyPat);
		TextFont(defaultfont);
		ForeColor(yellowColor);
		MoveWindow(flashwindow, x + GlobalLeft, y + GlobalTop, FALSE);
		ShowWindow(flashwindow);
		EraseRect(&thePort->portRect);
		DrawDialog(flashwindow);
	}

	if (duration > 0) {
		oldtick = TickCount();
		while (oldtick + duration != TickCount()) ;
	} else if (duration < 0) {
		if (putup) {
			putup = FALSE;
			goto out;
		} else {
			putup = TRUE;
			return (0);
		}
	} else {
		SetCCursor(mouse);
		delay(15);
		FlushEvents(everyEvent, 0);
		for (;;) {
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if (gTheEvent.what == mouseDown || gTheEvent.what == keyDown) break;
		}
		FlushEvents(everyEvent, 0);
		SetCCursor(sword);
	}

out:
	DisposDialog(flashwindow);
	if (look) {
		SetPort(look);
		ForeColor(blackColor);
		BackColor(whiteColor);
	}
	CopyBits(*gbuff2, &screenBits, &blit, &locRect, 0, 0L);
}

/***************** getbattleorder (CODE 05 + 0x0D06, 752B) *******************/
/* Build combat initiative queue q[] with surprise handling and agility sort. */
void getbattleorder(short suprise)
{
	short loc_temp, temp2, loc_t, test;
	char possible[6];
	char possibleindex, left, adjust;

	left = charnum - killparty;
	test = possibleindex = killmon = up = adjust = 0;

	for (loc_t = 0; loc_t <= charnum; loc_t++) {
		if (c[loc_t].stamina > 0) {
			possible[possibleindex++] = loc_t;
			if (c[loc_t].condition[25]) {
				left++;
				adjust++;
			}
		}
	}

	aimindex = 2;
	for (loc_t = 0; loc_t < 110; loc_t++) q[loc_t] = -1;

	switch (suprise) {
	case 1:
		for (loc_t = 0; loc_t < possibleindex; loc_t++) q[loc_t + 1] = possible[loc_t];
		goto pushon;
	case -1:
		for (loc_t = 0; loc_t < possibleindex; loc_t++) q[109 - loc_t] = possible[loc_t];
		goto pushon;
	default:
		while (left + 1) {
			loc_temp = Rand(charnum + nummon - killparty + 1 + adjust);
			if (q[loc_temp] == -1) {
				q[loc_temp] = possible[possibleindex-- - 1];
				left--;
			}
		}
	pushon:
		left = nummon;
		while (left) {
			loc_temp = Rand(charnum + nummon - killparty + 1 + adjust);
			if (q[loc_temp] == -1) q[loc_temp] = 9 + left--;
		}
		if (!suprise) {
			for (loc_t = 1; loc_t <= charnum + nummon; loc_t++) {
				for (tt = loc_t; tt <= charnum + nummon; tt++) {
					if (q[tt] < 10) loc_temp = c[q[tt]].de;
					else loc_temp = (unsigned char)monster[q[tt] - 10].pad0_2;

					if (q[tt + 1] < 10) temp2 = c[q[tt + 1]].de;
					else temp2 = (unsigned char)monster[q[tt + 1] - 10].pad0_2;

					if (temp2 > loc_temp) {
						loc_temp = q[tt];
						q[tt] = q[tt + 1];
						q[tt + 1] = loc_temp;
					}
				}
			}
		}
		break;
	}

	for (loc_t = 1; loc_t < 110; loc_t++) {
		if (q[loc_t] < 6 && q[loc_t] > -1) c[q[loc_t]].position = loc_t;
	}
}

/************************** getchoice (CODE 05 + 0x0FF6, 992B) ***************/
/* Interactive party-member picker using numbered target cursors. */
short getchoice(short number, short in_items, short candead)
{
	long pad_unused;
	char loop, count, testvalue;
	short key, tempkillparty = 0;
	CCrsrHandle compassnew;
	Rect choicerect;

	choicerect.top = 0;
	choicerect.bottom = 50 * (charnum + 1);
	choicerect.left = 332;
	choicerect.right = choicerect.left + 60;

	if (!candead) tempkillparty = killparty;
	if (number > charnum - tempkillparty) number -= (number - (charnum - tempkillparty));

	count = number + 1;
	for (loop = 0; loop < 8; loop++) track[loop] = 0;

	compassnew = GetCCursor(147 + count);
	SetCCursor(compassnew);
	DisposCCursor(compassnew);

	for (;;) {
	loopback:
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);

		switch (gTheEvent.what) {
		case keyDown:
			key = gTheEvent.message;
			if (key == 'a') {
				itemHit = -1;
				for (t = 0; t < 8; t++) track[t] = 0;
				inspell204 = 0;
				goto abort;
			}
			if (key == 0x3120 && inspell204) goto abort;
			break;

		case mouseDown:
			point = gTheEvent.where;
			GlobalToLocal(&point);
			if (PtInRect(point, &choicerect)) {
				itemHit = point.v / 50;
				itemRect.top = itemHit * 50;
				itemRect.left = 330;
				itemRect.right = itemRect.left + 50;
				itemRect.bottom = itemRect.top + 50;
				buttonrect = itemRect;
				goto bustout;
			} else {
				sound(6000);
				goto loopback;
			}
		}
	}

bustout:
	if (!candead && c[itemHit].stamina < 1) {
		sound(6000);
		goto loopback;
	}

	ploticon3(129, buttonrect);
	if (!track[itemHit]) {
		count--;
		sound(141);
		compassnew = GetCCursor(147 + count);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
		track[itemHit] = count + 1;
		icon.top = itemRect.top + 9;
		icon.left = itemRect.left + 9;
		ploticon2(2201 + count);
	} else {
		count++;
		sound(144);
		testvalue = track[itemHit];
		track[itemHit] = FALSE;
		for (t = 0; t <= charnum; t++)
			if (track[t] < testvalue && track[t]) track[t]++;
		compassnew = GetCCursor(147 + count);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
		for (t = 0; t <= charnum; t++) {
			updatepictbox(t, FALSE);
			if (track[t]) ploticon2(2200 + track[t]);
		}
		updatecontrols();
	}
	ploticon3(130, buttonrect);

	if (count != 0) goto loopback;

abort:
	SetCCursor(sword);
	if (!in_items) {
		if (!incombat204) EraseRect(&textrect);
		for (t = 0; t <= charnum; t++) updatepictbox(t, TRUE);
	}
	updatecontrols();
	return (itemHit + 1);
}

/********************************** getnumspells (CODE 05 + 0x13D6, 744B) ****/
/* Populate nspells[0..6] from class spell tables minus already-known spells. */
void getnumspells(short caste, short level)
{
	char sorc[30][7] = {
		{1,0,0,0,0,0,0}, {2,0,0,0,0,0,0}, {3,1,0,0,0,0,0}, {4,2,0,0,0,0,0},
		{5,3,1,0,0,0,0}, {6,4,2,0,0,0,0}, {7,5,3,1,0,0,0}, {8,6,4,1,0,0,0},
		{9,7,5,2,1,0,0}, {10,8,6,3,1,0,0}, {11,9,7,3,2,1,0}, {12,9,8,4,3,2,0},
		{12,10,8,4,3,2,1}, {12,10,9,5,4,3,1}, {12,11,9,5,4,3,2}, {12,11,9,6,5,4,2},
		{12,11,10,6,5,4,3}, {12,12,10,7,6,5,3}, {12,12,11,7,6,5,4}, {12,12,11,8,6,6,4},
		{12,12,11,8,7,6,5}, {12,12,11,9,7,7,5}, {12,12,11,9,8,7,6}, {12,12,12,10,8,8,6},
		{12,12,12,10,9,9,7}, {12,12,12,11,9,9,8}, {12,12,12,11,10,10,9}, {12,12,12,12,10,10,10},
		{12,12,12,12,11,11,11}, {12,12,12,12,12,12,12}
	};
	char priest[19][7] = {
		{12,0,0,0,0,0,0}, {12,0,0,0,0,0,0}, {12,0,0,0,0,0,0},
		{12,12,0,0,0,0,0}, {12,12,0,0,0,0,0}, {12,12,0,0,0,0,0},
		{12,12,12,0,0,0,0}, {12,12,12,0,0,0,0}, {12,12,12,0,0,0,0},
		{12,12,12,12,0,0,0}, {12,12,12,12,0,0,0}, {12,12,12,12,0,0,0},
		{12,12,12,12,12,0,0}, {12,12,12,12,12,0,0}, {12,12,12,12,12,0,0},
		{12,12,12,12,12,12,0}, {12,12,12,12,12,12,0}, {12,12,12,12,12,12,0},
		{12,12,12,12,12,12,12}
	};
	char paladin[10][7] = {
		{12,0,0,0,0,0,0}, {12,0,0,0,0,0,0}, {12,0,0,0,0,0,0},
		{12,12,0,0,0,0,0}, {12,12,0,0,0,0,0}, {12,12,0,0,0,0,0},
		{12,12,12,0,0,0,0}, {12,12,12,0,0,0,0}, {12,12,12,0,0,0,0},
		{12,12,12,12,0,0,0}
	};

	level--;
	switch (caste) {
	case 3:
		if (characterl.wi > 16) level += (characterl.wi - 16);
		if (level < 6) return;
		if (level > 15) level = 15;
		for (t = 0; t < 7; t++) characterl.pad3b[t] = paladin[level - 6][t];
		for (t = 0; t < 7; t++)
			if (characterl.pad3b[t])
				for (tt = 0; tt < 12; tt++) characterl.spellbook[t][tt] = 1;
		break;
	case 6:
		if (characterl.in > 16) level += (characterl.in - 16);
		if (level > 29) level = 29;
		for (t = 0; t < 7; t++) characterl.pad3b[t] = sorc[level][t];
		break;
	case 7:
		if (characterl.wi > 16) level += (characterl.wi - 16);
		if (level > 18) level = 18;
		for (t = 0; t < 7; t++) characterl.pad3b[t] = priest[level][t];
		for (t = 0; t < 7; t++)
			if (characterl.pad3b[t])
				for (tt = 0; tt < 12; tt++) characterl.spellbook[t][tt] = 1;
		break;
	case 8:
		if (characterl.in > 16) level += (characterl.in - 16);
		if (level > 29) level = 29;
		for (t = 0; t < 7; t++) characterl.pad3b[t] = sorc[level][t];
		break;
	}

	for (t = 0; t < 7; t++) {
		for (tt = 0; tt < 12; tt++) {
			if (characterl.spellbook[t][tt]) characterl.pad3b[t]--;
		}
		if (characterl.pad3b[t] < 0) characterl.pad3b[t] = 0;
	}
}

/****************** getrange (CODE 05 + 0x16BE, 804B) ************************/
/* Scan all combatants for targets in spell range and line of sight. */
short getrange(body, side, flip)
register char body;
char side;
char flip;
{
	char loc_t, total = 0;
	short fromx, fromy;
	Boolean bad;

	if (body < 10) {
		fromx = pos[body][0];
		fromy = pos[body][1];
	} else {
		fromx = monpos[body - 10][0];
		fromy = monpos[body - 10][1];
	}

	for (loc_t = 0; loc_t < 112; loc_t++) range[loc_t] = 127;

	for (loc_t = 0; loc_t <= charnum; loc_t++) {
		bad = FALSE;
		if (c[loc_t].inbattle) {
			if (c[loc_t].stamina > 0 &&
			    ((c[loc_t].traiter != side && flip != 4) ||
			     (c[loc_t].traiter == side && flip == 4))) {
				if (checkrange(body, pos[loc_t][0], pos[loc_t][1])) {
					if ((spellinfo[0] + spellinfo[1]) > 0) {
						if (!cansee(fromx, fromy, pos[loc_t][0], pos[loc_t][1])) bad = TRUE;
					}
					if (!bad) {
						range[loc_t] = currange;
						total++;
					}
				}
				if (currange < range[111]) range[111] = currange;
			}
		}
	}

	for (loc_t = 0; loc_t < nummon; loc_t++) {
		bad = FALSE;
		if (monster[loc_t].stamina > 0 &&
		    ((monster[loc_t].traiter != side && flip != 4) ||
		     (monster[loc_t].traiter == side && flip == 4))) {
			checkrange(body, monpos[loc_t][0], monpos[loc_t][1]);
			if ((spellinfo[0] + spellinfo[1]) > 0) {
				if (!cansee(fromx, fromy, monpos[loc_t][0], monpos[loc_t][1])) bad = TRUE;
			}
			if (currange <= spellrange && !bad) {
				range[loc_t + 10] = currange;
				total++;
			}
			if (currange < range[111]) range[111] = currange;
		}
	}
	return (total);
}

/************************ getscroll (CODE 05 + 0x19E2, 2198B) ****************/
/* Scroll-case dialog (DLOG 154) allowing a character to cast from a scroll. */
short getscroll(void)
{
	GrafPtr oldport;
	short loc_hit;
	short loc_t;
	long grow;
	Boolean first;

	first = TRUE;
	GetPort(&oldport);

	for (loc_t = 0; loc_t <= numchannel; loc_t++) quiet(loc_t);
	freemem = MaxMem(&grow);

	if (!reducesound) sound(647);
	inscroll = TRUE;
	if (!initems) in_func();

	scroll = GetNewDialog(154, 0L, (WindowPtr)-1L);
	SetPort(scroll);
	BackPixPat(greyPat);
	gStop204 = FALSE;
	gCurrent = scroll;
	SetCCursor(sword);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	MoveWindow(scroll, GlobalLeft + 358, GlobalTop + 9, FALSE);
	ShowWindow(scroll);
	EraseRect(&thePort->portRect);

	if (incombat204) charselectnew = charup;
	if (!checkfortype(charselectnew, 13, FALSE)) goto more;
	first = FALSE;

over:
	SetPort(scroll);
	RGBBackColor(&greycolor);
	gStop204 = FALSE;
	gCurrent = scroll;
	SetCCursor(sword);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	EraseRect(&thePort->portRect);
	DrawDialog(scroll);
	ForeColor(yellowColor);
	CtoPstr(c[charselectnew].name);
	DialogStr(19, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	DialogStr(13, "\p");
	pict(0, itemRect);
	DialogStr(16, "\p");
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
	cleartarget();

	iconhand = 0L;
	for (loc_t = 0; loc_t < 5; loc_t++) {
		GetDItem(scroll, loc_t + 2, &itemType, &itemHandle, &itemRect);
		if (c[charselectnew].scrollcase[loc_t].powerlevel)
			iconhand = GetCIcon(167 + c[charselectnew].scrollcase[loc_t].powerlevel);
		else
			iconhand = GetCIcon(176);

		if (iconhand) {
			PlotCIcon(&itemRect, iconhand);
			DisposeCIcon(iconhand);
		}

		if (c[charselectnew].scrollcase[loc_t].powerlevel) {
			GetIndString(tempstr,
			             1000 * c[charselectnew].scrollcase[loc_t].castcaste +
			             c[charselectnew].scrollcase[loc_t].castlevel,
			             c[charselectnew].scrollcase[loc_t].castnum);
			DialogStr(loc_t + 20, tempstr);
		} else {
			DialogStr(loc_t + 20, "\p");
		}
	}

backup:
	SetPort(scroll);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &loc_hit);
		GetDItem(scroll, loc_hit, &itemType, &itemHandle, &buttonrect);

		if (loc_hit == 13) {
			ploticon3(129, buttonrect);
			sound(141);
			viewcharacter(charselectnew);
			updatemain(FALSE, 0);
			if (incombat204) {
				centerstage(0);
				combatupdate2(charup);
				updatecontrols();
			}
			needupdate = TRUE;
			SelectWindow(scroll);
			goto over;
		}

		if (loc_hit == 12 || loc_hit == 1) {
			ploticon3(129, buttonrect);
			sound(141);
			inspell204 = 0;
			goto out;
		}

		if (loc_hit == 14 || loc_hit == 15) {
			ploticon3(135, buttonrect);
			sound(141);
		more:
			charselectnew++;
			if (loc_hit == 14) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			if (!checkfortype(charselectnew, 13, FALSE)) goto more;
			if (!first) {
				ploticon3(136, buttonrect);
				first = FALSE;
			}
			goto over;
		}

		if (c[charselectnew].stamina < 1) {
			if (!initems) SetPort(look);
			else SetPort(itemswindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			warn(27);
			goto over;
		}

		if (c[charselectnew].condition[25]) {
			if (!initems) SetPort(look);
			else SetPort(itemswindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			warn(25);
			goto over;
		}

		if (c[charselectnew].scrollcase[loc_hit - 7].powerlevel) {
			if (incombat204 && charselectnew != charup) {
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(10);
				goto over;
			}

			castnum = c[charselectnew].scrollcase[loc_hit - 7].castnum - 1;
			powerlevel = c[charselectnew].scrollcase[loc_hit - 7].powerlevel;
			castcaste = c[charselectnew].scrollcase[loc_hit - 7].castcaste - 1;
			castlevel = c[charselectnew].scrollcase[loc_hit - 7].castlevel;
			loadspell(castcaste, castlevel, castnum);
			usescroll = TRUE;

			if (!incombat204 && !spellinfo[29] && !encountflag) {
				if (question(-5)) c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
				goto over;
			}
			if (incombat204 && !spellinfo[28]) {
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(23);
				goto over;
			}

			c[charselectnew].scrollcase[loc_hit - 7].powerlevel = 0;
			if (!powerlevel) goto backup;
			inspell204 = TRUE;
			goto out;
		}
	}

out:
	if (inspell204) {
		switch (c[charselectnew].caste) {
		case 5:
			if (Rand(100) > c[charselectnew].spec[12]) {
				inspell204 = FALSE;
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(73);
				goto over;
			}
			break;
		case 3:
			if (c[charselectnew].level < 7) {
				inspell204 = FALSE;
				c[charselectnew].scrollcase[loc_hit - 7].powerlevel = powerlevel;
				if (!initems) SetPort(look);
				else SetPort(itemswindow);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(74);
				goto over;
			}
			break;
		}
	}

	DisposDialog(scroll);
	if (!initems) updatemain(TRUE, -1);
	SetPort(oldport);
	inscroll = FALSE;
	scroll = 0L;
	if (incombat204) charselectnew = charup;
	return (inspell204);
}

/****************************** getselection (CODE 05 + 0x2278, 28B) *********/
/* Round item ID down to its 200-entry STR# page base (100% canary match). */
short getselection(short tid)
{
	tempselection = (tid / 200) * 200;
	return (tempselection);
}
