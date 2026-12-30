/* Realmz 4.1.2 -- misc_seg11.c */

/****************************** getexp (0xA00B09D4, 116B) ******************************/
/* Changed in 3.3: expanded table from 8x12 to 8x16 and level cap from 12 to 16. */
void getexp(level, casteid, who)
char level;
char casteid;
char who;
{
#ifdef REALMZ_UNIFIED_BUILD
	long table[8][16] = {
		{-3000L, -4000L, -6000L, -10000L, -17000L, -35000L, -55000L, -125000L, -225000L, -350000L, -450000L, -550000L, -650000L, -750000L, -850000L, -950000L},
		{-3250L, -4500L, -7250L, -12500L, -25000L, -50000L, -100000L, -150000L, -150000L, -200000L, -250000L, -300000L, -350000L, -400000L, -600000L, -900000L},
		{-4750L, -6750L, -9500L, -16000L, -25000L, -50000L, -80000L, -175000L, -350000L, -450000L, -550000L, -650000L, -700000L, -800000L, -900000L, -999999L},
		{-2000L, -3250L, -5500L, -10000L, -20000L, -30000L, -45000L, -85000L, -150000L, -225000L, -325000L, -400000L, -475000L, -575000L, -675000L, -775000L},
		{-1550L, -2750L, -4500L, -8000L, -12000L, -22500L, -35000L, -50000L, -75000L, -100000L, -150000L, -200000L, -250000L, -325000L, -400000L, -650000L},
		{-3500L, -6500L, -12500L, -25500L, -42000L, -85000L, -150000L, -250000L, -350000L, -450000L, -600000L, -750000L, -900000L, -999999L, -999999L, -999999L},
		{-3500L, -6500L, -10000L, -17000L, -24500L, -37500L, -75000L, -120000L, -200000L, -300000L, -450000L, -600000L, -800000L, -999999L, -999999L, -999999L},
		{-5500L, -9500L, -20000L, -45500L, -100000L, -200000L, -300000L, -400000L, -500000L, -700000L, -900000L, -999999L, -999999L, -999999L, -999999L, -999999L}
	};
#else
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
#endif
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

/****************************** updateprep (0xA00B0C10, 324B) **************************/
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
