/*
 * Realmz 1.2.2 — CODE 8 (0xA0080000, 14,638 bytes) decompilation target.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern unsigned char identified;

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

void placemonster();
void addcharlist(char *name, short race);
void deletechar();
void poolmoney(void);
void pickportrait(void);
short yesno(short id);
short choice2(short id1, short id2);
void ploticon(short id);
void ploticon3(short id, Rect r);
void plotitem(short id);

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

/****************************** ploticon (CODE 8 + 0x3758, 86B) ******************************/
/* Draw 32x32 cicn `id` at global `icon` rect (top, left). */
void ploticon(short id)
{
	icon.right = icon.left + 32;
	icon.bottom = icon.top + 32;
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if (iconhand) {
		PlotCIcon(&icon, iconhand);
		DisposCIcon(iconhand);
	}
}

/****************************** ploticon3 (CODE 8 + 0x37AE, 56B) *****************************/
/* Draw cicn `id` scaled to `r` and immediately dispose the handle. */
void ploticon3(short id, Rect r)
{
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if (iconhand) {
		PlotCIcon(&r, iconhand);
		DisposCIcon(iconhand);
	}
}

/****************************** plotitem (CODE 8 + 0x37E6, 328B) *****************************/
/* Draw item icon and name in the shop/swap list (unidentified items use outline TextFace). */
void plotitem(short id)
{
	loaditem(id);
	if (gCurCtrl == gRightCtrl) {
		icon.left = 390;
		if (!id && cr != -1) item.icon = 0;
	} else {
		icon.left = 10;
		if (!id) item.icon = 0;
	}
	icon.bottom = icon.top + 32;
	icon.right = icon.left + 250;
	MoveTo(icon.left + 34, icon.bottom - 15);
	EraseRect(&icon);
	icon.right = icon.left + 32;
	if (item.icon) {
		if (inshop) ploticon3(176, icon);
		iconhand = 0L;
		iconhand = GetCIcon(item.icon);
		if (iconhand) {
			PlotCIcon(&icon, iconhand);
			DisposCIcon(iconhand);
		}
		ForeColor(blackColor);
		GetIndString(tempstr, getitemstr(item.itemid) + identified, item.type);
		if (!identified) TextFace(outline);
		DrawString(tempstr);
	}
	TextFace(0);
	identified = 0;
}
