/*
 * Realmz 3.3 -- CODE 8 Part B2 (0xA0083912 .. 0xA008472F).
 *
 * pickportrait, picklock, yesno, choice2.
 */

#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#include "realmz_globals.h"
#undef gStop
#undef incombat
#undef inspell
#undef reply
#include <ctype.h>

extern short gStop, incombat, inspell, reply;

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern RGBColor greycolor;
extern PixPatHandle gBackPat;
extern GrafPtr thePort;
extern short font2;
extern short GlobalLeft, GlobalTop;
extern char needdungeonupdate;
extern short thief_tumblers;
extern char thief_mod[6];
extern char maxsnd;

extern void scratch(short err);
extern void sound(short id);
extern void saveback(void);
extern void restoreback(void);
extern void stopsound(short id);
extern void delay(short ticks);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void updatechar3(short a, short b, short d);
extern void pict(short id, Rect r);
extern void DialogNum(short item, short num);
extern void DialogStr(short item, Str255 str);
extern short Rand(short range);
extern void ploticon3(short id, Rect r);
extern void plotportrait();

void pickportrait(short mode);
short picklock(short who, short type);
short yesno(short id);
short choice2(short id1, short id2);

/****************************** pickportrait (CODE 8 + 0x3912, 1656B) ************************/
/* Full character portrait gallery dialog (DLOG 170) with party member switcher. */
void pickportrait(short mode)
{
	DialogPtr portrait;
	short id, lastclick;
	GrafPtr oldport;
	long grow;

	templong = MaxMem(&grow);
	id = characterl.portrait;
	GetPort(&oldport);
	ParamText("\pSelect Character Portrait", "\p", "\p", "\p");
	portrait = GetNewDialog(170, 0L, (WindowPtr)-1L);
	gCurrent = portrait;
	SetPort(portrait);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	needdungeonupdate = 1;
	MoveWindow(portrait, GlobalLeft + 15, GlobalTop, FALSE);
	ShowWindow(portrait);
	EraseRect(&gCurrent->portRect);
	DrawDialog(portrait);
	for (t = 3; t < 68; t++) {
		GetDItem(portrait, t, &itemType, &itemHandle, &buttonrect);
		iconhand = GetCIcon(t + 254);
		if (iconhand != 0L) {
			if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, 6, 6);
			PlotCIcon(&buttonrect, iconhand);
			if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, -6, -6);
			DisposCIcon(iconhand);
		}
		upbutton(0);
		if (t + 254 == characterl.portrait) {
			downbutton(0);
			lastclick = t;
		}
	}
	gStop = 0;
	if (!mode) {
		for (t = 0; t <= charnum; t++) {
			GetDItem(portrait, 81 + t, &itemType, &itemHandle, &itemRect);
			plotportrait(c[t].portrait, itemRect, c[t].caste);
			GetDItem(portrait, 87 + t, &itemType, &itemHandle, &itemRect);
			ploticon3(c[t].iconid, itemRect);
			if (t == charselectnew) {
				GetDItem(portrait, 69 + t, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
			}
			CtoPstr(c[t].name);
			ForeColor(yellowColor);
			DialogStr(t + 100, (StringPtr)c[t].name);
			PtoCstr((StringPtr)c[t].name);
			GetDItem(portrait, 93 + t, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
		}
	} else {
		GetDItem(portrait, 69, &itemType, &itemHandle, &itemRect);
		pict(154, itemRect);
		GetDItem(portrait, 81, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.portrait, itemRect, characterl.caste);
		CtoPstr(characterl.name);
		ForeColor(yellowColor);
		DialogStr(100, (StringPtr)characterl.name);
		PtoCstr((StringPtr)characterl.name);
		GetDItem(portrait, 93, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
	}
	BeginUpdate(portrait);
	EndUpdate(portrait);
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(portrait, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit < 3) {
			GetDItem(portrait, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			gStop = 1;
		}
		if (itemHit > 2 && itemHit < 68) {
			GetDItem(portrait, characterl.portrait - 254, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
			GetDItem(portrait, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			sound(130);
			characterl.portrait = itemHit + 254;
			GetDItem(portrait, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			pict(154, itemRect);
			GetDItem(portrait, charselectnew + 81, &itemType, &itemHandle, &itemRect);
			plotportrait(characterl.portrait, itemRect, characterl.caste);
			lastclick = itemHit;
		}
		if (itemHit > 68 && itemHit < 75 && !mode) {
			sound(141);
			GetDItem(portrait, lastclick, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
			GetDItem(portrait, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			GetDItem(portrait, itemHit, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			c[charselectnew] = characterl;
			charselectnew = itemHit - 69;
			characterl = c[charselectnew];
			GetDItem(portrait, characterl.portrait - 254, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			lastclick = characterl.portrait - 254;
		}
	}
	sound(141);
	c[charselectnew] = characterl;
	DisposDialog(portrait);
	SetPort(oldport);
}

/****************************** picklock (CODE 8 + 0x3F8A, 846B) *****************************/
/* Interactive tumbler lock-picking dialog with countdown timer and color progress bars. */
short picklock(short who, short type)
{
	GrafPtr oldPort;
	Rect r1, temprect;
	short delta, jump, temp2, one[6];
	long start, limit;
	register short temp, tumblers, chance, yellow, green;

	tumblers = thief_tumblers;
	chance = c[who].spec[type] + thief_mod[type];
	jump = 20;
	if (chance > 90) chance = 90;
	if (jump < 5) jump = 5;

	GetPort(&oldPort);
	yellow = 200 - 2 * chance;
	green = 200 - chance;
	for (t = 0; t < 6; t++) one[t] = 8 + yellow / 2;

	gGeneration = GetNewDialog(142, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	gCurrent = gGeneration;
	EraseRect(&thePort->portRect);
	ForeColor(yellowColor);
	SizeWindow(gGeneration, 215, 35 + 35 * tumblers, FALSE);
	MoveWindow(gGeneration, GlobalLeft + 35, GlobalTop + 5, FALSE);
	ShowWindow(gGeneration);
	DrawDialog(gGeneration);
	GetDItem(gGeneration, 1, &itemType, &itemHandle, &temprect);

	FlushEvents(everyEvent, 0);
	start = TickCount();
	limit = (start + tumblers * 120) + 180;

	while (!Button()) {
		delay(2);
		temp = (unsigned long)(limit - TickCount()) / 60;
		ForeColor(yellowColor);
		if (temp != temp2) {
			DialogNum(15, temp);
			sound(10129);
		}
		temp2 = temp;
		if (!temp) goto out;

		for (t = 0; t < tumblers; t++) {
			if (one[t] < green) {
				GetDItem(gGeneration, 1 + t, &itemType, &itemHandle, &r1);
				temprect = r1;
				RGBForeColor(&greycolor);
				delta = Rand(jump);
				if (Rand(100) <= 55) {
					one[t] += delta;
					if (one[t] > 208) one[t] = 208;
				} else {
					one[t] -= delta;
					if (one[t] < 10) one[t] = 10;
					temprect.left = one[t];
					EraseRect(&temprect);
				}

				ForeColor(redColor);
				r1.right = 8 + one[t];
				if (r1.right > yellow) r1.right = yellow;
				PaintRect(&r1);

				if (one[t] > yellow) {
					ForeColor(yellowColor);
					r1.right = 8 + one[t];
					if (r1.right > green) r1.right = green;
					r1.left = yellow;
					PaintRect(&r1);
				}

				if (one[t] >= green) {
					ForeColor(greenColor);
					r1.right = 208;
					r1.left = green;
					PaintRect(&r1);
				}
			}
		}
	}

out:
	delay(50);
	reply = TRUE;
	for (t = 0; t < tumblers; t++) {
		if (one[t] < yellow) reply = FALSE;
	}
	DisposDialog(gGeneration);
	SetPort(oldPort);
	return reply;
}

/****************************** yesno (CODE 8 + 0x42D8, 488B) ********************************/
/* Modal Yes/No dialog (DLOG 137, STR# 135) with 'y'/'n' keyboard shortcuts. Returns 0=No, 1=Yes. */
short yesno(short id)
{
	GrafPtr oldport;
	long grow;
	Boolean doin = TRUE;
	DialogPtr dlg, unused;

	GetPort(&oldport);
	SetCCursor(mouse);
	for (t = 0; t <= maxsnd; t++) stopsound(t);
	templong = MaxMem(&grow);
	sound(20005);
	if (id < 0) doin = FALSE;
	if (doin) saveback();
	id = abs(id);
	dlg = GetNewDialog(137, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextFont(font2);
	ForeColor(yellowColor);
	GetIndString(tempstr, 135, id);
	ParamText(tempstr, "\p", "\p", "\p");
	MoveWindow(dlg, GlobalLeft + 384, GlobalTop + 182, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent) && DialogSelect(&gTheEvent, &unused, &itemHit)) goto done;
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
	if (doin) restoreback();
	return itemHit - 2;
}

/****************************** choice2 (CODE 8 + 0x44C0, 624B) ******************************/
/* Two-option encounter choice dialog (DLOG 136/200) loading 25-byte labels from Data OD. */
short choice2(short id1, short id2)
{
	long grow;
	FILE *fp = NULL;
	short dlog = 200;
	GrafPtr oldport;
	char keyhit = 0;
	Str255 s1, s2;
	char key1 = 'y', key2 = 'n';
	DialogPtr dlg, unused;

	templong = MaxMem(&grow);
	sound(20005);
	GetPort(&oldport);
	SetCCursor(mouse);
	if (id1) {
		GetIndString(s1, 3, 1);
		GetIndString(s2, 3, 1);
		getfilename("Data OD");
		if ((fp = fopen(filename, "rb")) == NULL) scratch(134);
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
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextFont(font2);
	ForeColor(yellowColor);
	MoveWindow(dlg, GlobalLeft + 322, GlobalTop + 301, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	if (id1) {
		key1 = tolower(s1[1]);
		key2 = tolower(s2[1]);
	}
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent) && DialogSelect(&gTheEvent, &unused, &itemHit)) goto done;
		if (gTheEvent.what == keyDown) {
			keyhit = BitAnd(gTheEvent.message, charCodeMask);
			if (keyhit == key2) {
				itemHit = 1;
				goto done;
			}
			if (keyhit == key1) {
				itemHit = 2;
				goto done;
			}
		}
	}
done:
	SetCCursor(sword);
	GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	/* Added in 3.3: save dialog portRect and handle combat update */
	itemRect = thePort->portRect;
	DisposDialog(dlg);
	SetPort(oldport);
	if (!incombat) updatechar3(1, 0, 0);
	else updatechar3(0, 0, 1);
	return itemHit - 1;
}
