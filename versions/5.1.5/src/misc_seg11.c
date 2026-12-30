/* Realmz 5.1.5 -- misc_seg11.c */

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

/****************************** tween (0xA0021488, 46B) ********************************/
/* Exclusive range test: returns 1 if left < val < right. */
short tween(register short val, register short left, register short right)
{
	register Boolean reply = FALSE;

	if ((val > left) && (val < right)) return TRUE;
	return reply;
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

/****************************** updateprep (0xA002150E, 242B) **************************/
/* Changed in 5.1.5: picks frame 189/192 by spellpointsmax == 0, draws frame before updatepictbox. */
void updateprep(void)
{
	SetRect(&itemRect, 380, 0, 640, 50);
	for (t = 0; t <= charnum; t++) {
		if (c[t].spellpointsmax == 0) temp = 189;
		else temp = 192;
		pict(temp, itemRect);
		updatepictbox(t, 0, 1);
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

/****************************** getcharrange (0xA0021600, 576B) ************************/
/* Changed in 5.1.5: computes tohit (temp) & damage bonuses for strength stat (up to 25),
 * capping damage bonus at caste_rec_515 + 0xDE. */
void getcharrange(short stat)
{
	short maxbonus;

	temp = 0;
	damage = 0;
	if (stat < 4) { temp = -20; damage = 0; }
	else switch (stat) {
		case 4:  temp = -15; damage = -1; break;
		case 5:  temp = -10; damage = -1; break;
		case 6:  temp = -5;  damage = 0;  break;
		case 16: temp = 5;   damage = 1;  break;
		case 17: temp = 5;   damage = 2;  break;
		case 18: temp = 10;  damage = 2;  break;
		case 19: temp = 10;  damage = 3;  break;
		case 20: temp = 15;  damage = 3;  break;
		case 21: temp = 15;  damage = 4;  break;
		case 22: temp = 20;  damage = 4;  break;
		case 23: temp = 20;  damage = 5;  break;
		case 24: temp = 25;  damage = 5;  break;
		case 25: temp = 25;  damage = 6;  break;
	}
	maxbonus = *(short *)(caste_rec_515 + 0xDE);
	if (damage > maxbonus) damage = maxbonus;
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

/****************************** xy (0xA002188A, 408B) **********************************/
/* Changed in 5.1.5: draws "?" when hidexy_515 is non-zero. */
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
	r.left = 400;
	r.right = 425;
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
			if (!hidexy_515) DrawString(tempstr);
			else DrawString("\p?");
			MoveTo(406, 314);
			NumToString(floory, tempstr);
			if (!hidexy_515) DrawString(tempstr);
			else DrawString("\p?");
		} else {
			NumToString(lookx + partyx, tempstr);
			if (!hidexy_515) DrawString(tempstr);
			else DrawString("\p?");
			MoveTo(406, 314);
			NumToString(looky + partyy, tempstr);
			if (!hidexy_515) DrawString(tempstr);
			else DrawString("\p?");
		}
	}
}

/****************************** scratch (0xA0021A22, 714B) ****************************/
/* Changed in 5.1.5: checks Divinity, Divine Right, PC Editor / 5.0; omits Data I1/I2 & LL/XY. */
void scratch(short location)
{
	register DialogPtr dlg;
	char loc[256];
	char numbuf[256];

	PtoCstr((StringPtr)loc);
	strcpy(loc, "");
	if (!BitTst(&regflags, 8)) strcat(loc, "G");
	if (isbeta == 'B') strcat(loc, "S");

	if ((errfp = fopen("::Divinity:Divinity", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "D");
	}
	if ((errfp = fopen(":Divine Right", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "DR");
	}
	if ((errfp = fopen(":Realmz PC Editor", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 5.0", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	}

	strcat(loc, " EL");
	NumToString(abs(location), (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);

	strcat(loc, " CS");
	NumToString(currentscenario - 5, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, " ");

	PtoCstr(versionstr);
	strcat(loc, (char *)versionstr);
	CtoPstr((char *)versionstr);

	strcat(loc, " - ");
	errflags = regflags;
	BitClr(&errflags, 8);
	NumToString(errflags, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, " - ");

	PtoCstr(regname);
	strcat(loc, (char *)regname);
	CtoPstr((char *)regname);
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

/****************************** scratch2 (0xA0021CEC, 606B) ****************************/
/* Changed in 5.1.5: checks Divinity, PC Editor / 5.0; omits Data I1/I2 & getversion(1). */
void scratch2(short location)
{
	register DialogPtr dlg;
	register short errcode;
	char loc[256];
	char numbuf[256];

	PtoCstr((StringPtr)loc);
	strcpy(loc, "");
	errcode = abs(location);
	if (!BitTst(&regflags, 8)) strcat(loc, "G");
	if (isbeta == 'B') strcat(loc, "S");

	if ((errfp = fopen("::Divinity:Divinity", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "D");
	}
	if ((errfp = fopen(":Realmz PC Editor", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Realmz PC Editor 5.0", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	}

	strcat(loc, " EL");
	NumToString(errcode + 1000, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);

	strcat(loc, " - ");
	errflags = regflags;
	BitClr(&errflags, 8);
	NumToString(errflags, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, " - ");

	PtoCstr(versionstr);
	strcat(loc, (char *)versionstr);
	CtoPstr((char *)versionstr);
	strcat(loc, " ");

	PtoCstr(regname);
	strcat(loc, (char *)regname);
	CtoPstr((char *)regname);
	CtoPstr(loc);

	GetIndString(tempstr, 5, errcode);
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
