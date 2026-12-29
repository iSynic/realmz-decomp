/*
 * Realmz 1.2.2 — CODE 8 (0xA0080000, 14,638 bytes) decompilation target.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *d, char *s, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern unsigned char identified;
extern MenuHandle gParty, gBeast, gFile;
extern DialogPtr party;
extern long reclevel, maxlevel;
extern short howhard;
extern float hardpercent;
extern PicHandle picLightGreen, picLightYellow;
extern RGBColor greycolor;

extern void scratch(void);
extern void movecalc(short who);
extern void sound(short id);
extern void loaditem(short id);
extern short getitemstr(short id);
extern void stub_15a(void);
extern void stub_16a(void);
extern void delay(short t);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern void updatechar3(short a, short b, short c);
extern void cleartarget(void);
extern void MainLoop(void);
extern short doreg(void);
extern void pict(short id, Rect r);
extern void shortupdate(short mode);
extern void DialogNum(short item, short num);
extern void DialogNumLong(short item, long num);
extern void DialogStr(short item, Str255 str);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void getword(void);
extern void warn(short id);
extern void viewcharacter(short who, short mode);
extern void savecharacter(short who);
extern short GetDialogNum(short item);
extern void updatechar(short who, short mode);

void partyselect(short mode);
void partyloss(void);
void placemonster();
void addcharlist(char *name, short race);
void deletechar();
void poolmoney(void);
void pickportrait(void);
short yesno(short id);
short choice2(short id1, short id2);
extern void ploticon3(short id, Rect r);

/****************************** partyselect (CODE 8 + 0x0004, 4640B) *************************/
/* Party selection and difficulty dialog (DLOG 145): add/drop/import/inspect characters. */
void partyselect(short mode)
{
	short filepick, oldcharpick, newcharpick, i, index, level, totallevel;
	float total, required;
	FILE *fp;
	char name[30];

	oldcharpick = newcharpick = index = filepick = totallevel = required = 0;
	party = GetNewDialog(145, 0L, (WindowPtr)-1L);
	sound(10004);
	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fread(&reclevel, sizeof(long), 1, fp);
	fread(&maxlevel, sizeof(long), 1, fp);
	fclose(fp);
	if (doreg()) maxlevel = 999;
	charselectnew = 0;
	if (mode) {
		maxlevel = 0;
		for (i = 0; i <= charnum; i++) maxlevel += c[i].level;
	}
bigupdate:
	SetPort(party);
	gCurrent = party;
	for (i = 85; i < 88; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
	}
	GetDItem(party, 67, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(party, 69, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	for (i = 80; i < 85; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		pict(179, itemRect);
	}
update:
	SetPort(party);
	shortupdate(1);
shortupdate:
	gCurrent = party;
	SetPort(party);
	TextMode(1);
	TextSize(18);
	TextFont(font);
	GetDItem(party, 86, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(party, 87, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	ForeColor(yellowColor);
	DialogStr(35, "\p");
	pict(160, itemRect);
	if (charnum > 4) {
		ploticon3(2019, itemRect);
		charnum = 5;
	}
	GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(picLightGreen, &itemRect);
	GetDItem(party, newcharpick + 28, &itemType, &itemHandle, &itemRect);
	DrawPicture(marker, &itemRect);
	totallevel = 0;
	for (i = 0; i <= charnum; i++) {
		DialogNum(61 + i, c[i].level);
		totallevel += c[i].level;
		deletechar(c[i].name, 1);
	}
	DialogNum(75, totallevel);
	DialogNumLong(74, reclevel);
	DialogNumLong(77, maxlevel);
	total = totallevel;
	required = reclevel;
	if (!mode) {
		hardpercent = 1 + (howhard * 0.25);
		if (total) {
			percent = (hardpercent * (required / total)) * 100;
			temp = percent;
			DialogNum(72, temp);
		} else {
			DialogStr(72, "\p");
		}
		percent /= 100;
	} else {
		temp = hardpercent * 100;
		DialogNum(72, temp);
	}
	if ((fp = fopen(":Data Files:Data CD", "rb")) == NULL) scratch();
	fseek(fp, index * 32, SEEK_SET);
	for (i = 2; i < 21; i++) {
		if (i == filepick) ForeColor(yellowColor);
		else ForeColor(blackColor);
		fread(name, 30, 1, fp);
		fread(&level, 2, 1, fp);
		CtoPstr(name);
		if (!feof(fp)) {
			DialogStr(i, (StringPtr)name);
			if (StringWidth((StringPtr)name)) DialogNum(i + 40, level);
			else DialogStr(i + 40, "\p");
		} else {
			DialogStr(i, "\p");
			DialogStr(i + 40, "\p");
		}
	}
	fclose(fp);
	ForeColor(yellowColor);
	for (;;) {
		gCurrent = party;
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(party, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit > 79 && itemHit < 85) {
			if (!mode) {
				sound(144);
				GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
				InsetRect(&itemRect, 2, 2);
				DrawPicture(picLightYellow, &itemRect);
				howhard = itemHit - 82;
				goto shortupdate;
			} else {
				sound(6000);
			}
		}
		if (itemHit > 37 && itemHit < 40) {
			ploticon3(129, buttonrect);
			sound(141);
			index -= 5;
			if (itemHit == 39) index += 10;
			if (index < 0) index = 0;
			ploticon3(130, buttonrect);
			goto update;
		}
		if (itemHit == 37 && filepick) {
			ploticon3(129, buttonrect);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			ploticon3(130, buttonrect);
			if (!StringWidth(tempstr)) goto update;
			if (yesno(3)) {
				GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				PtoCstr(tempstr);
				deletechar((char *)tempstr, 0);
				SetPort(party);
			}
			filepick = 0;
			goto update;
		}
		if (itemHit == 88) {
			ploticon3(129, buttonrect);
			flashmessage("\pType the characters name you wish to import.", 200, 190, 662, -1);
			SetPort(party);
			getword();
			flashmessage("\p", 200, 190, 662, -1);
			SetPort(party);
			ploticon3(130, buttonrect);
			PtoCstr((StringPtr)demodata);
			strcpy(filename, ":Character Files:");
			strncat(filename, demodata, 30);
			if ((fp = fopen(filename, "rb")) == NULL) {
				SetPort(party);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(38);
				SetPort(party);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
			} else {
				fread(&characterl, sizeof(characterl), 1, fp);
				fclose(fp);
				addcharlist(characterl.name, characterl.level);
			}
			goto update;
		}
		if (itemHit == 34) {
			ploticon3(129, buttonrect);
			if (charnum > -1) sound(26260);
			for (i = 0; i <= charnum; i++) addcharlist(c[i].name, c[i].level);
			DisposDialog(party);
			return;
		}
		if (itemHit < 21) {
			sound(145);
			if (itemHit == filepick) {
				GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				PtoCstr(tempstr);
				strcpy(filename, ":Character Files:");
				strncat(filename, (char *)tempstr, 30);
				if ((fp = fopen(filename, "rb")) == NULL) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					deletechar((char *)tempstr, 1);
					SetPort(party);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					goto update;
				}
				characterr = c[0];
				fread(&c[0], sizeof(c[0]), 1, fp);
				fclose(fp);
				viewcharacter(0, 1);
				filepick = 0;
				c[0] = characterr;
				goto bigupdate;
			}
			if (!filepick) filepick = itemHit;
			ForeColor(blackColor);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(filepick, tempstr);
			GetDItem(party, filepick + 40, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(filepick + 40, tempstr);
			ForeColor(yellowColor);
			GetDItem(party, itemHit + 40, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(itemHit + 40, tempstr);
			GetDItem(party, itemHit, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(itemHit, tempstr);
			ForeColor(blackColor);
			PtoCstr(tempstr);
			strcpy(name, (char *)tempstr);
			filepick = itemHit;
		}
		if (itemHit > 21 && itemHit < 23 + charnum) {
			ploticon3(129, buttonrect);
			sound(141);
			newcharpick = charselectnew = itemHit - 22;
			GetDItem(party, oldcharpick + 28, &itemType, &itemHandle, &itemRect);
			DrawPicture(grey, &itemRect);
			GetDItem(party, newcharpick + 28, &itemType, &itemHandle, &itemRect);
			DrawPicture(marker, &itemRect);
			if (newcharpick == oldcharpick) {
				ForeColor(yellowColor);
				viewcharacter(newcharpick, 0);
				filepick = 0;
				goto bigupdate;
			}
			oldcharpick = newcharpick;
			ploticon3(130, buttonrect);
		}
		if (itemHit == 36 && charnum > -1) {
			if (mode && !charnum) {
				SetPort(party);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(67);
				SetPort(party);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
			} else {
				ploticon3(129, buttonrect);
				sound(663);
				addcharlist(c[newcharpick].name, c[newcharpick].level);
				ForeColor(yellowColor);
				if (doreg()) savecharacter(newcharpick);
				DialogStr(61 + charnum, "\p");
				if (c[newcharpick].stamina < 1 || c[newcharpick].condition[25]) killparty--;
				for (i = newcharpick; i < charnum; i++) c[i] = c[i + 1];
				GetDItem(party, newcharpick + 22, &itemType, &itemHandle, &itemRect);
				itemRect.top = newcharpick * 50;
				itemRect.bottom = 300;
				itemRect.left -= 10;
				itemRect.right = 640;
				SetPort(party);
				ScrollRect(&itemRect, 0, -50, 0L);
				itemRect.left = 319;
				itemRect.right = 640;
				itemRect.top = 250;
				itemRect.bottom = 300;
				EraseRect(&itemRect);
				charnum--;
				oldcharpick = filepick = 0;
				if (newcharpick > charnum) {
					newcharpick--;
					if (newcharpick < 0) newcharpick++;
				}
				ploticon3(130, buttonrect);
				goto shortupdate;
			}
		}
		if (itemHit == 35 && charnum < 5 && filepick) {
			temp = GetDialogNum(filepick + 40);
			if (total + temp > maxlevel) {
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(64);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
				goto update;
			}
			ploticon3(129, buttonrect);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			if (StringWidth(tempstr)) {
				PtoCstr(tempstr);
				sound(662);
				strcpy(filename, ":Character Files:");
				strcat(filename, (char *)tempstr);
				charnum++;
				if ((fp = fopen(filename, "rb")) == NULL) {
					charnum--;
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					deletechar((char *)tempstr, 1);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					goto update;
				}
				fread(&c[charnum], sizeof(c[0]), 1, fp);
				fclose(fp);
				deletechar(c[charnum].name, 1);
				filepick = 0;
				GetDItem(party, 22 + charnum, &itemType, &itemHandle, &itemRect);
				itemRect.left -= 10;
				pict(1, itemRect);
				updatechar(charnum, 5);
				ploticon3(130, buttonrect);
				if (c[charnum].stamina < 1 || c[charnum].condition[25]) killparty++;
				goto shortupdate;
			}
			ploticon3(130, buttonrect);
		}
	}
}

/****************************** partyloss (CODE 8 + 0x123E, 426B) ****************************/
/* Reset game state, close windows, disable adventure menus, and return to MainLoop. */
void partyloss(void)
{
	WindowPtr tempwindow;

	background = GetNewDialog(129, 0L, (WindowPtr)-1L);
	DrawDialog(background);
	for (t = 0; t < 20; t++) {
		tempwindow = 0L;
		tempwindow = FrontWindow();
		if (tempwindow != background) DisposeWindow(tempwindow);
		spellfield[t].active = 0;
	}
	EnableItem(gSpellMenu, 1);
	DisableItem(gSpellMenu, 0);
	DisableItem(gParty, 1);
	DisableItem(gParty, 2);
	DisableItem(gParty, 3);
	DisableItem(gParty, 7);
	EnableItem(gParty, 5);
	EnableItem(gGame, 1);
	DisableItem(gBeast, 0);
	DisableItem(gGame, 3);
	EnableItem(gFile, 3);
	DisableItem(gFile, 5);
	DrawMenuBar();
	look = 0L;
	SetCCursor(sword);
	sound(26260);
	charselectnew = incombat = initems = intemple = inbooty = inscroll = inswap = indung = editon = incamp = inspell = killparty = killmon = logloaded = campavail = canshop = 0;
	charnum = -1;
	fat = 4;
	cleartarget();
	for (t = 1; t < 20; t++) DisableItem(gSpellMenu, t + 2);
	MainLoop();
}

/****************************** placemonster (CODE 8 + 0x13E8, 302B) *************************/
/* Stamp monster `mon` (1x1, 1x2, 2x1, or 2x2 by size) onto field[][] and save underlying tiles. */
void placemonster(x, y, mon)
char x;
char y;
char mon;
{
	x += fieldx;
	y += fieldy;
	size = monster[mon].size;
	monster[mon].f72 = field[x][y];
	field[x][y] = mon + 10;
	if (size == 3) {
		monster[mon].f6c = field[x - 1][y - 1];
		field[x - 1][y - 1] = -(mon + 10);
	} else {
		monster[mon].f6c = 0;
	}
	if (size == 1 || size == 3) {
		monster[mon].f70 = field[x][y - 1];
		field[x][y - 1] = -(mon + 10);
	} else {
		monster[mon].f70 = 0;
	}
	if (size > 1) {
		monster[mon].f6e = field[x - 1][y];
		field[x - 1][y] = -(mon + 10);
	} else {
		monster[mon].f6e = 0;
	}
}

/****************************** addcharlist (CODE 8 + 0x1516, 198B) **************************/
/* Append (name[30], race) into the first empty 32-byte slot of :Data Files:Data CD (max 500). */
void addcharlist(char *name, short race)
{
	FILE *fp;
	short t;
	char tempname[30];

	if ((fp = fopen(":Data Files:Data CD", "r+b")) == NULL) scratch();
	for (t = 0; t < 500; t++) {
		strcpy(tempname, "");
		fread(tempname, 30, 1, fp);
		fread(&itemType, 2, 1, fp);
		if (!(short)strlen(tempname)) {
			fseek(fp, t * 32, SEEK_SET);
			fwrite(name, 30, 1, fp);
			fwrite(&race, 2, 1, fp);
			fclose(fp);
			return;
		}
	}
	fclose(fp);
}

/****************************** deletechar (CODE 8 + 0x15DC, 290B) ***************************/
/* Remove character from :Data Files:Data CD and (if mode == 0) delete :Character Files:<name>. */
void deletechar(name, mode)
char *name;
char mode;
{
	FILE *fp;
	short t;
	char tempname[30];
	short zero = 0;

	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if (!mode) remove(filename);
	if ((fp = fopen(":Data Files:Data CD", "r+b")) == NULL) scratch();
	for (t = 0; t < 500; t++) {
		strcpy(tempname, "");
		fseek(fp, t * 32, SEEK_SET);
		if (fread(tempname, 30, 1, fp)) {
			fread(&zero, 2, 1, fp);
			if (!strcmp(tempname, name)) {
				strcpy(tempname, "");
				fseek(fp, t * 32, SEEK_SET);
				fwrite(tempname, 30, 1, fp);
				fwrite(&zero, 2, 1, fp);
			}
		} else {
			fclose(fp);
			return;
		}
	}
}

/****************************** poolmoney (CODE 8 + 0x16FE, 206B) ****************************/
/* Pool all party gold/gems/jewelry into moneypool[0..2], adjusting character encumbrance. */
void poolmoney(void)
{
	short t;

	for (t = 0; t <= charnum; t++) {
		moneypool[0] += c[t].money[0];
		moneypool[1] += c[t].money[1];
		moneypool[2] += c[t].money[2];
		c[t].load -= c[t].money[0];
		c[t].load -= c[t].money[1];
		c[t].load -= 15 * c[t].money[2];
		c[t].money[0] = c[t].money[1] = c[t].money[2] = 0;
		movecalc(t);
		characterl = c[cl];
		characterr = c[cr];
	}
	sound(128);
}

/****************************** pickportrait (CODE 8 + 0x17CC, 470B) *************************/
/* Character portrait browser dialog (DLOG 146, cicn IDs 257..291). */
void pickportrait(void)
{
	GrafPtr oldport;
	DialogPtr dlg;
	short id;

	id = characterl.portrait;
	GetPort(&oldport);
	ParamText("\pSelect a character portrait.", "\p", "\p", "\p");
	dlg = GetNewDialog(146, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	GetDItem(dlg, 8, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	ploticon3(characterl.portrait, itemRect);
	gStop = 0;
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit < 3) {
			ploticon3(133, buttonrect);
			gStop = 1;
		}
		if (itemHit > 3) {
			ploticon3(135, buttonrect);
			sound(130);
			if (itemHit == 4) id--;
			if (itemHit == 5) id++;
			if (id > 291) id = 257;
			if (id < 257) id = 291;
			characterl.portrait = id;
			GetDItem(dlg, 8, &itemType, &itemHandle, &itemRect);
			EraseRect(&itemRect);
			ploticon3(characterl.portrait, itemRect);
			ploticon3(136, buttonrect);
		}
	}
	sound(6001);
	DisposDialog(dlg);
	SetPort(oldport);
}

/****************************** yesno (CODE 8 + 0x19A2, 372B) ********************************/
/* Modal Yes/No dialog (DLOG 137, STR# 135) with 'y'/'n' keyboard shortcuts. Returns 0=No, 1=Yes. */
short yesno(short id)
{
	GrafPtr oldport;
	DialogPtr dlg;
	DialogPtr unused;

	GetPort(&oldport);
	SetCCursor(mouse);
	sound(20005);
	if (FrontWindow() == look) stub_15a();
	dlg = GetNewDialog(137, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	ForeColor(yellowColor);
	GetIndString(tempstr, 135, id);
	ParamText(tempstr, "\p", "\p", "\p");
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent) && DialogSelect(&gTheEvent, &dlg, &itemHit)) break;
		if (gTheEvent.what == keyDown) {
			switch (gTheEvent.message) {
				case 0x00021079:
					itemHit = 3;
					goto done;
				case 0x00022D6E:
					itemHit = 2;
					goto done;
			}
		}
	}
done:
	SetCCursor(sword);
	GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	ploticon3(133, buttonrect);
	delay(2);
	ploticon3(134, buttonrect);
	DisposDialog(dlg);
	SetPort(oldport);
	if (FrontWindow() == look) stub_16a();
	return itemHit - 2;
}

/****************************** choice2 (CODE 8 + 0x1B16, 368B) ******************************/
/* Two-option encounter choice dialog (DLOG 136/200) loading 25-byte labels from Data OD. */
short choice2(short id1, short id2)
{
	GrafPtr oldport;
	Str255 s1, s2;
	short dlog = 200;
	FILE *fp;
	DialogPtr dlg;

	sound(20005);
	GetPort(&oldport);
	SetCCursor(mouse);
	if (id1) {
		GetIndString(s1, 3, 1);
		GetIndString(s2, 3, 1);
		getfilename("Data OD");
		if ((fp = fopen(filename, "rb")) == NULL) scratch();
		fseek(fp, abs(id1) * 25, SEEK_SET);
		fread(s1, 25, 1, fp);
		fseek(fp, abs(id2) * 25, SEEK_SET);
		fread(s2, 25, 1, fp);
		fclose(fp);
		ParamText(s1, s2, "\p", "\p");
		dlog = 136;
	}
	dlg = GetNewDialog(dlog, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	ForeColor(yellowColor);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	SetCCursor(sword);
	GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	DisposDialog(dlg);
	SetPort(oldport);
	if (!incombat) updatechar3(1, 0, 0);
	return itemHit - 1;
}
