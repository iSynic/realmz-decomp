/* Realmz 6.1.2 -- misc_seg11.c */

/****************************** getexp (0xA005648E, 104B) ******************************/
/* Changed in 6.1.2: loads caste profile, caps level at 30, reads caste victory table. */
void getexp(level, casteid, who)
char level;
char casteid;
char who;
{
	long val = 0;

	load_race_caste_515(0, casteid);
	if (level > 30) level = 30;
	val = -(*(rmz_s32 *)(caste_rec_515 + 0x108 + (level - 1) * 4));
	if (who == -1)
		characterl.exp = val;
	else
		c[who].exp += val;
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
	if (picturehandle) DrawPicture(picturehandle, &frame);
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
#ifdef REALMZ_SDL_BUILD
	BE_SwapShorts(&extracode, 5);
#endif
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
	short left, right;

	/* Changed in 8r1: shift right by gHOffset when not in partyselect */
	left = 380 + gHOffset - ((unsigned char)inpartyselect_8r1 * gHOffset);
	right = 640 + gHOffset - ((unsigned char)inpartyselect_8r1 * gHOffset);
	SetRect(&itemRect, left, 0, right, 50);
	for (t = 0; t <= charnum; t++) {
		if (c[t].spellpointsmax == 0) temp = 189;
		else temp = 192;
		pict(temp, itemRect);
		updatepictbox(t, 0, 1);
		itemRect.top += 50;
		itemRect.bottom += 50;
		if (charactive[t]) {
			box3 = (**autoone[t]).contrlRect;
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
	if (ch.loadmax < 500) ch.loadmax = 500;
	top = ch.load;
	bottom = ch.loadmax;
	ftemp = 1 + (((bottom - top) / bottom) * movement);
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

/****************************** strength (0xA005679E, 364B) ****************************/
/* Changed in 6.1.2: computes tohit (temp) & damage bonuses for strength stat (up to 25),
 * capping damage bonus at caste_rec_515 + 0xDE. */
short strength(register short st)
{
	short maxbonus;

	temp = 0;
	damage = 0;
	if (st < 4) { temp = -20; damage = 0; }
	else switch (st) {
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
		/* Realmz 7.1.2: extended strength table up to 30 */
		case 26: temp = 30;  damage = 6;  break;
		case 27: temp = 30;  damage = 7;  break;
		case 28: temp = 35;  damage = 7;  break;
		case 29: temp = 35;  damage = 8;  break;
		case 30: temp = 40;  damage = 8;  break;
	}
	maxbonus = *(short *)(caste_rec_515 + 0xDE);
	if (damage > maxbonus) damage = maxbonus;
	return 0;
}

/****************************** getcharrange (alias -> strength) ***********************/
void getcharrange(short stat)
{
	strength(stat);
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
	r.top = 302 + gVOffset;
	r.bottom = r.top + 16;
	r.left = 350 + gHOffset;
	r.right = r.left + 25;
	ForeColor(yellowColor);
	TextFont(font);
	TextSize(16);
	TextMode(1);
	EraseRect(&r);
	r.left = 400 + gHOffset;
	r.right = 425 + gHOffset;
	EraseRect(&r);
	MoveTo(352 + gHOffset, 314 + gVOffset);
	if (mode) {
		ForeColor(whiteColor);
		NumToString(themap.startx, tempstr);
		DrawString(tempstr);
		MoveTo(406 + gHOffset, 314 + gVOffset);
		NumToString(themap.starty, tempstr);
		DrawString(tempstr);
	} else {
		if (indung) {
			NumToString(floorx, tempstr);
			if (!hidexy_515) DrawString(tempstr);
			else DrawString("\p?");
			MoveTo(406 + gHOffset, 314 + gVOffset);
			NumToString(floory, tempstr);
			if (!hidexy_515) DrawString(tempstr);
			else DrawString("\p?");
		} else {
			NumToString(lookx + partyx, tempstr);
			if (!hidexy_515) DrawString(tempstr);
			else DrawString("\p?");
			MoveTo(406 + gHOffset, 314 + gVOffset);
			NumToString(looky + partyy, tempstr);
			if (!hidexy_515) DrawString(tempstr);
			else DrawString("\p?");
		}
	}
}

/****************************** scratch (0xA0056B1C, 794B) ****************************/
/* Changed in 6.1.2: gamma restore, Character Editor 6.0 check, currentscenario - 9, GetVersStr(0). */
void scratch(short location)
{
	register DialogPtr dlg;
	char loc[256];
	char numbuf[256];

	if (!nofade && !no_gamma) fadeinout(0, 25);
	strcpy(loc, "");
	if (!BitTst(&regflags, 8)) strcat(loc, "G");
	if (isbeta == 'B') strcat(loc, "S");

	if ((errfp = fopen(":Character Editor", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Character Editor copy", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Character Editor 6.0", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	}

	strcat(loc, " EL");
	NumToString(abs(location), (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);

	strcat(loc, " CS");
	NumToString(currentscenario - 9, (StringPtr)numbuf);
	PtoCstr((StringPtr)numbuf);
	strcat(loc, numbuf);
	strcat(loc, " ");

	GetVersStr(0);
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
	ExitToShell();
}

/****************************** scratch2 (0xA0056E40, 662B) ****************************/
/* Changed in 6.1.2: gamma restore, Character Editor Copy check, GetVersStr(1). */
void scratch2(short location)
{
	register DialogPtr dlg;
	register short errcode;
	char loc[256];
	char numbuf[256];

	if (!nofade && !no_gamma) fadeinout(0, 25);
	strcpy(loc, "");
	errcode = abs(location);
	if (!BitTst(&regflags, 8)) strcat(loc, "G");
	if (isbeta == 'B') strcat(loc, "S");

	if ((errfp = fopen(":Character Editor", "rb")) != NULL) {
		fclose(errfp);
		strcat(loc, "P");
	} else if ((errfp = fopen(":Character Editor Copy", "rb")) != NULL) {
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

	GetVersStr(1);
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
	ExitToShell();
}
