/*
 * Realmz 1.2.2 — CODE 5 Unit A, Part 1 (0xA0050004..0xA005199A, 10 functions).
 *
 * Thief/simple/complex encounters, tile fast-blitting, save-game file prep,
 * range flash, door record I/O, and floating flashmessage banner.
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

typedef struct {
	Boolean type[10];
	char modifer[8], codes[8], codef[8];
	short texts[8], textf[8], sounds[8], soundf[8];
	short spell, lowdamage, highdamage, tumblers;
	short prompt[3], sound[3];
} ThiefRecord;

typedef struct {
	char code[4][8];
	short id[4][8];
	char choiceresult[4];
	Boolean canbackout;
	char maxtimes;
	char castesuccess;
	short prompt;
} EncRecord;

typedef struct {
	char code[4][8];
	short id[4][8];
	char choiceresult;
	char wordresult;
	char group[8];
	short spellid[10];
	char spellresult[10];
	short itemid[5];
	char itemresult[5];
	Boolean canbackout;
	Boolean hasthief;
	char maxtimes, castesuccess, thiefsuccess, thieffail;
	short prompt;
} Enc2Record;

#define thief (*(ThiefRecord *)treasure_buf)
#define enc   (*(EncRecord *)enc_buf)
#define enc2  (*(Enc2Record *)enc2_buf)

extern DoorRecord infodoor;
extern BitMap **gbuff;
extern Rect infosmall;
extern char lastgame;
extern PicHandle on, non, gen;
extern char putup;
extern DialogPtr flashwindow;
extern char track[8];
extern char encountflag;
extern char gotword[256];

extern void scratch(void);
extern void sound(short id);
extern void delay(short ticks);
extern void pict(short id, Rect r);
extern void string(short val);
extern void getfilename(char *name);
extern short checkrange(short who, short x, short y);
extern short Rand(short max);
extern short randrange(short lo, short hi);
extern void ploticon3(short id, Rect r);
extern void updatemain(short a, short b);
extern void centerpict(void);
extern void viewcharacter(short who, short mode);
extern void in_func(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void textbox(short a, short b, short c, short d, short e);
extern void plotportrait(short id, Rect r, short caste, short mode);
extern short picklock(short who, short type);
extern void loadspell2(short id);
extern void resolvespell(void);
extern short checkfortype(short who, short type, short mode);
extern short spelllist(short mode);
extern short items_func(short mode);
extern void heal(short who, short amt, short mode);
extern short getscroll(void);
extern void getword(void);

/******************* thiefenc (CODE 05 + 0x0004, 2224B) **********************/
/* Interactive thief skill / trap encounter dialog (DLOG 162). */
short thiefenc(void)
{
	FILE *fp;
	char type;
	Boolean first;
	Boolean beenthere;
	DialogPtr win;

	first = 0;
	beenthere = 0;
	SetCCursor(sword);
	SetRect(&buttonrect, 0, 0, 0, 0);

	if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch();
	fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
	fread(&thief, sizeof(ThiefRecord), 1, fp);
	fclose(fp);

	win = GetNewDialog(162, 0L, (WindowPtr)-1L);
	SetPort(win);
	gCurrent = win;
	sound(6001);
	in_func();

	if (thief.sound[0]) sound(thief.sound[0]);
	textbox(-1, -(abs(thief.prompt[0])), 0, 0, 0);
	charselectnew--;
	goto tryover;

update:
	beenthere = TRUE;
	SelectWindow(win);
	SetPort(win);
	gCurrent = win;
	TextFont(font);
	TextSize(14);
	TextFace(bold);
	ForeColor(yellowColor);
	DialogStr(2, "\p");
	DrawDialog(win);

update2:
	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	pict(0, itemRect);
	GetDItem(win, 7, &itemType, &itemHandle, &itemRect);
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste, -1);
	ForeColor(yellowColor);
	CtoPstr(c[charselectnew].name);
	DialogStr(41, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	for (t = 24; t < 32; t++) {
		GetDItem(win, t, &itemType, &itemHandle, &itemRect);
		GetDItem(win, t - 16, &itemType, &itemHandle, &buttonrect);
		GetIndString(tempstr, 1201, t - 18);
		if ((c[charselectnew].spec[t - 19] + thief.modifer[t - 24] > 0) &&
		    thief.type[t - 24] && c[charselectnew].spec[t - 19]) {
			upbutton(FALSE);
			if (!first) ForeColor(yellowColor);
		} else {
			downbutton(FALSE);
		}
		DialogStr(t, tempstr);
		if (c[charselectnew].spec[t - 19])
			DialogNum(t + 8, c[charselectnew].spec[t - 19] + thief.modifer[t - 24]);
		else
			DialogNum(t + 8, 0);
		GetDItem(win, t - 8, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
	}

	first = TRUE;
	ForeColor(yellowColor);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit > 7 && itemHit < 16 &&
		    c[charselectnew].spec[itemHit - 3] > 0 && thief.type[itemHit - 8]) {
			downbutton(FALSE);
			sound(10129);
			type = itemHit - 8;
			thief.type[type] = FALSE;
			if (type == 4 && thief.type[9]) thief.type[4] = TRUE;

			if (type != 2 && type != 6 && type != 7 && type != 4) {
				if (Rand(100) <= (c[charselectnew].spec[itemHit - 3] + thief.modifer[itemHit - 8])) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, 0);
					if (type == 1 && thief.type[9]) {
						thief.type[2] = TRUE;
						first = FALSE;
					}
					if (thief.codes[type]) {
						reply = thief.codes[type];
						goto out;
					} else goto update;
				} else if (type == 1) {
					textbox(-1, thief.textf[type], 0, 0, 0);
				} else {
					goto dotrap;
				}
				if (thief.codef[type]) {
					reply = thief.codef[type];
					goto out;
				} else goto update;
			} else {
				if (thief.type[9] && type != 2) goto sprungtrap;
				if (picklock(charselectnew, type)) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, 0);
					if (type == 2) thief.type[9] = 0;
					if (thief.codes[type]) {
						reply = thief.codes[type];
						goto out;
					}
				} else {
				dotrap:
					sound(thief.soundf[type]);
					textbox(-1, thief.textf[type], 0, 0, 0);
					if (thief.type[9]) {
					sprungtrap:
						textbox(3, 55, TRUE, 0, 0);
						thief.type[9] = thief.type[1] = 0;
						if (thief.lowdamage) {
							if (thief.type[8]) {
								sound(thief.prompt[1]);
								temp = randrange(thief.lowdamage, thief.highdamage);
								heal(charselectnew, -temp, TRUE);
								SetPort(win);
								gCurrent = win;
							} else {
								for (t = 0; t <= charnum; t++) {
									sound(thief.prompt[1]);
									temp = randrange(thief.lowdamage, thief.highdamage);
									heal(t, -temp, TRUE);
									SetPort(win);
									gCurrent = win;
								}
							}
						}
						if (thief.spell) {
							if (thief.type[8]) track[charselectnew] = 1;
							else for (t = 0; t <= charnum; t++) track[t] = 1;
							loadspell2(thief.spell);
							powerlevel = thief.prompt[2];
							resolvespell();
						}
						thief.type[6] = TRUE;
						if (c[charselectnew].stamina < 1) {
							itemHit = 4;
							goto tryover;
						}
						goto update;
					}
				}
				if (thief.codef[type]) {
					reply = thief.codef[type];
					goto out;
				} else goto update;
			}
		}

		if (itemHit == 5 || itemHit == 1) {
			GetDItem(win, 5, &itemType, &itemHandle, &buttonrect);
			sound(141);
			ploticon3(129, buttonrect);
			reply = 0;
		out:
			if (enc2.thiefsuccess) {
				if ((fp = fopen(":Data Files:CT", "r+b")) == NULL) scratch();
				fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
				fwrite(&thief, sizeof(ThiefRecord), 1, fp);
				fclose(fp);
			}
			DisposDialog(win);
			centerpict();
			return (reply);
		}

		if (itemHit == 3 || itemHit == 4) {
			ploticon3(135, buttonrect);
			sound(141);
		tryover:
			GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
			charselectnew++;
			if (itemHit == 3) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			if (c[charselectnew].stamina < 1 || c[charselectnew].condition[25]) goto tryover;
			ploticon3(136, buttonrect);
			if (beenthere) goto update2;
			goto update;
		}

		if (itemHit == 2) {
			ploticon3(129, buttonrect);
			viewcharacter(charselectnew, 0);
			updatemain(FALSE, -1);
			DrawDialog(win);
			in_func();
			goto update;
		}
	}
}

/**************** encounter (CODE 05 + 0x08B4, 568B) ************************/
/* Simple 4-choice encounter dialog (DLOG 147). */
short encounter(short id, short mode)
{
	FILE *fp;
	DialogPtr win;
	char unused[2];

	SetCCursor(sword);
	if (mode) {
		sound(20005);
		if ((fp = fopen(":Current:Data CE", "rb")) == NULL) scratch();
		fseek(fp, id * (sizeof(EncRecord) + 320), SEEK_SET);
		fread(&enc, sizeof(EncRecord), 1, fp);
		for (t = 0; t < 4; t++) {
			GetIndString((unsigned char *)str_buf[t], 3, 1);
			fread(str_buf[t], 80, 1, fp);
		}
		fclose(fp);
	}

	for (t = 0; t < 4; t++)
		if (!enc.choiceresult[t]) GetIndString((unsigned char *)str_buf[t], 3, 1);

	ParamText((unsigned char *)str_buf[0], (unsigned char *)str_buf[1],
	          (unsigned char *)str_buf[2], (unsigned char *)str_buf[3]);
	textbox(-1, -(abs(enc.prompt)), 0, 0, 0);

	in_func();
	SetCCursor(sword);
	win = GetNewDialog(147, 0L, (WindowPtr)-1L);
	SetPort(win);
	ForeColor(yellowColor);
	if (!enc.canbackout) SizeWindow(win, 259, 267, 0);
	else SizeWindow(win, 259, 320, 0);
	MoveWindow(win, 20, 20, TRUE);

	FlushEvents(everyEvent, 0);
	delay(15);
over:
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);

	if (itemHit == 9) reply = 0;
	else if (enc.choiceresult[itemHit - 1]) reply = itemHit;
	else {
		sound(6000);
		goto over;
	}

	DisposDialog(win);
	SetCCursor(sword);
	centerpict();
	EraseRect(&textrect);
	if (reply) return (enc.choiceresult[reply - 1]);
	else return (0);
}

/**************** encounter2 (CODE 05 + 0x0AEC, 1620B) **********************/
/* Complex multi-action encounter toolbar dialog (DLOG 153). */
short encounter2(void)
{
	DialogPtr win;
	short spell;
	char loc_reply, encsuccess, goodword;
	char word[256];

	goodword = TRUE;
	encsuccess = FALSE;
	SetCCursor(sword);
	in_func();

	win = GetNewDialog(153, 0L, (WindowPtr)-1L);
	if (!enc2.canbackout) SizeWindow(win, 300, 50, 0);
	else SizeWindow(win, 350, 50, 0);
	MoveWindow(win, 0, 290, TRUE);
	FlushEvents(everyEvent, 0);

backup:
	SelectWindow(win);
	SetPort(win);
	DrawDialog(win);
	SetCCursor(sword);

	GetDItem(win, 3, &itemType, &itemHandle, &itemRect);
	pict(151, itemRect);
	if (!checkfortype(-1, 13, FALSE) || !enc2.spellid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 6, &itemType, &itemHandle, &itemRect);
	pict(201, itemRect);
	if (!enc2.hasthief) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 7, &itemType, &itemHandle, &itemRect);
	pict(143, itemRect);
	if (!enc2.wordresult) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 5, &itemType, &itemHandle, &itemRect);
	pict(171, itemRect);
	if (!enc2.choiceresult) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	pict(162, itemRect);
	if (!enc2.spellid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 4, &itemType, &itemHandle, &itemRect);
	pict(172, itemRect);
	if (!enc2.itemid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	textbox(-1, -(abs(enc2.prompt)), 0, 0, 0);
	sound(20005);
	delay(15);
	SetPort(win);
	ForeColor(yellowColor);
	encountflag = 2;

tryagain:
	SelectWindow(win);
	SetPort(win);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);

	if (itemHit == 7) {
		if (!enc2.wordresult) goto nochoice;
		getword();
		sound(1101);
		if (!gotword[0]) {
			centerpict();
			goto backup;
		}
		PtoCstr((unsigned char *)gotword);
		PtoCstr((unsigned char *)str_buf[8]);
		strcpy(word, str_buf[8]);
		CtoPstr(str_buf[8]);
		goodword = TRUE;
		for (t = 0; t < 40; t++) {
			if (word[t] != 32 && word[t]) {
				if (gotword[t] >= 'A' && gotword[t] <= 'Z') gotword[t] += 32;
				if (word[t] != gotword[t]) {
					goodword = FALSE;
					break;
				}
			} else break;
		}
		if (goodword) {
			encsuccess = enc2.wordresult;
			goto done;
		}
		goto nochoice;
	}

	if (itemHit == 6) {
		if (!enc2.hasthief) goto nochoice;
		loc_reply = thiefenc();
		if (loc_reply) {
			encsuccess = loc_reply;
			goto done;
		}
		goto backup;
	}

	if (itemHit == 5) {
		if (!enc2.choiceresult) goto nochoice;
		encsuccess = enc2.choiceresult;
		goto done;
	}

	if (itemHit == 3) {
		if (!checkfortype(-1, 13, FALSE) || !enc2.spellid[0]) goto nochoice;
		spell = getscroll();
		for (t = 0; t < 10; t++) {
			if (enc2.spellid[t] == spell && spell) {
				encsuccess = enc2.spellresult[t];
				goto done;
			}
		}
		goto backup;
	}

	if (itemHit == 2) {
		if (!enc2.spellid[0]) goto nochoice;
		spell = spelllist(1);
		for (t = 0; t < 10; t++) {
			if (enc2.spellid[t] == spell && spell) {
				encsuccess = enc2.spellresult[t];
				goto done;
			}
		}
		goto backup;
	}

	if (itemHit == 4) {
		if (!enc2.itemid[0]) goto nochoice;
		spell = items_func(1);
		for (t = 0; t < 5; t++) {
			if (enc2.itemid[t] == spell && spell) {
				encsuccess = enc2.itemresult[t];
				goto done;
			}
		}
		goto backup;
	}

	if (itemHit == 8 || itemHit == 1) {
		encsuccess = 0;
		goto done;
	}

nochoice:
	sound(6000);
	goto tryagain;

done:
	encountflag = 0;
	DisposDialog(win);
	SetCCursor(sword);
	centerpict();
	EraseRect(&textrect);
	return (encsuccess);
}

/********************************* fastplot (CODE 05 + 0x1140, 216B) *********/
/* Blit a 32x32 tile from gthePixels into look (where==0) or gbuff (where==1). */
void fastplot(id, destrect, mode, where)
short id;
Rect destrect;
char mode;
char where;
{
	if (id < 0) return;
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	tempid = (id - 1) / 20;
	temp = id - (tempid * 20) - 1;
	itemRect.top = 32 * tempid;
	itemRect.left = 32 * temp;
	itemRect.right = itemRect.left + 32;
	itemRect.bottom = itemRect.top + 32;

	if (!where) {
		CopyBits((BitMap *)*gthePixels, &look->portBits, &itemRect, &destrect, mode, 0L);
	} else if (where == 1) {
		CopyBits((BitMap *)*gthePixels, *gbuff, &itemRect, &destrect, mode, 0L);
	}
}

/************************************* fileprep (CODE 05 + 0x1218, 886B) *****/
/* Save/Load slot selector dialog (DLOG 139, slots A..E in 1.2.2). */
short fileprep(short mode)
{
	DialogPtr savewindow;
	char oldchoice;
	FILE *fp;
	char hold[80];
	char fname[80];
	short savedscenario;

	SetCCursor(sword);
	savewindow = GetNewDialog(139, 0L, (WindowPtr)-1L);
	sound(10004);
	gStop = FALSE;
	gCurrent = savewindow;
	SetPort(savewindow);
	ForeColor(yellowColor);
	TextFont(font);

	if (!lastgame) lastgame = 1;
	oldchoice = lastgame;

	DialogStr(8, "\p");
	pict(185 + mode, itemRect);
	DialogStr(lastgame, "\p");
	pict(135, itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(on, &itemRect);

update:
	strcpy(hold, ":Save:Game ");
	switch (oldchoice) {
	case 1: strcat(hold, "A:"); break;
	case 2: strcat(hold, "B:"); break;
	case 3: strcat(hold, "C:"); break;
	case 4: strcat(hold, "D:"); break;
	case 5: strcat(hold, "E:"); break;
	}
	strcpy(fname, hold);
	strcat(fname, "Data I1");

	if ((fp = fopen(fname, "rb")) == NULL) {
		strcpy((char *)tempstr, "No saved game here.");
		CtoPstr((char *)tempstr);
	} else {
		fseek(fp, 0L, SEEK_SET);
		fread(&savedscenario, sizeof(savedscenario), 1, fp);
		fclose(fp);
		GetItem(gGame, savedscenario, tempstr);
	}
	DialogStr(9, tempstr);

	while (gStop == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(savewindow, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 7) {
			ploticon3(129, buttonrect);
			sound(141);
			oldchoice = 0;
			gStop = TRUE;
		} else if (itemHit == 6) {
			ploticon3(129, buttonrect);
			sound(141);
			lastgame = oldchoice;
			gStop = TRUE;
		} else if (itemHit >= 1 && itemHit <= 5) {
			sound(141);
			GetDItem(savewindow, oldchoice, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(non, &itemRect);
			oldchoice = itemHit;
			GetDItem(savewindow, oldchoice, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(on, &itemRect);
			goto update;
		}
	}

	DisposDialog(savewindow);
	return (oldchoice);
}

/***************************************** flashrange (CODE 05 + 0x158E, 224B) */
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
	ForeColor(redColor);
	string(range_val);
}

/****************************** loaddoor (CODE 05 + 0x166E, 136B) ************/
/* Load a 40-byte door/encounter record from :Data Files:CD or :Data Files:CL. */
void loaddoor(long id, short index)
{
	FILE *fp;

	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch();
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch();
	}
	fseek(fp, (id * (sizeof(field) + sizeof(door) + sizeof(randlevel))) + (index * sizeof(infodoor)), SEEK_SET);
	fread(&infodoor, sizeof(infodoor), 1, fp);
	fclose(fp);
}

/********************************** loaddoor2 (CODE 05 + 0x16F6, 150B) *******/
/* Load encounter macro record from Data ED3 while preserving door location fields. */
void loaddoor2(short id)
{
	FILE *fp;
	DoorRecord tempdoor;

	getfilename("Data ED3");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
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

/********************************** savedoor2 (CODE 05 + 0x178C, 94B) ********/
/* Write updated infodoor record back to Data ED3. */
void savedoor2(short id)
{
	FILE *fp;

	getfilename("Data ED3");
	if ((fp = fopen(filename, "r+b")) == NULL) scratch();
	fseek(fp, id * sizeof(infodoor), SEEK_SET);
	fwrite(&infodoor, sizeof(infodoor), 1, fp);
	fclose(fp);
}

/************ flashmessage (CODE 05 + 0x17EA, 432B) **************************/
/* Display timed, toggleable (-duration), or click-to-dismiss (0) message banner. */
void flashmessage(Str255 strc, short x, short y, short duration, short toplay)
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

	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (toplay) sound(toplay);

	if (!putup) {
		CopyBits(&screenBits, *gbuff2, &locRect, &blit, 0, 0L);
		ParamText("\p", strc, "\p", "\p");
		flashwindow = GetNewDialog(156, 0L, (WindowPtr)-1L);
		SetPort(flashwindow);
		ForeColor(yellowColor);
		MoveWindow(flashwindow, x, y, FALSE);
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
			return;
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
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(*gbuff2, &screenBits, &blit, &locRect, 0, 0L);
}
