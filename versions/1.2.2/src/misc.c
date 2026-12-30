/* Realmz 1.2.2 -- misc.c */

/****************************** getexp (0xA00705D8, 112B) ******************************/
/* Sets experience threshold from the 8x12 caste/level table onto characterl or c[who]. */
void getexp(level, casteid, who)
char level;
char casteid;
char who;
{
	FILE *fp;
	long table[8][12] = {
		{-2000,-2000,-4000,-10000,-17000,-35000,-55000,-125000,-125000,-250000,-250000,-250000},
		{-2250,-2500,-5250,-12500,-25000,-50000,-100000,-150000,-150000,-200000,-250000,-300000},
		{-2750,-2750,-6500,-12000,-21000,-50000,-80000,-175000,-350000,-350000,-350000,-350000},
		{-2250,-2250,-5500,-10000,-20000,-50000,-75000,-125000,-250000,-325000,-325000,-325000},
		{-1250,-2250,-4500,-8000,-12000,-22500,-35000,-50000,-75000,-100000,-150000,-200000},
		{-2500,-3500,-7500,-15500,-22000,-55000,-80000,-110000,-150000,-250000,-300000,-375000},
		{-1500,-1500,-3000,-7000,-14500,-27500,-55000,-100000,-150000,-200000,-250000,-250000},
		{-2500,-3500,-7500,-15500,-22000,-55000,-80000,-110000,-150000,-250000,-300000,-375000}
	};
	long val;

	if (level > 12) level = 12;
	val = table[casteid - 1][level - 1];
	if (who == -1)
		*(long *)characterl.pad5_44 = val;
	else
		*(long *)c[who].pad5_44 = val;
}

/****************************** cleartarget (0xA0070648, 68B) **************************/
/* Clears active spell/combat target slots and tracking buffer. */
void cleartarget(void)
{
	char i;

	pick = 0;
	for (i = 0; i < 7; i++) target[i][0] = target[i][1] = -1;
	for (i = 0; i < 60; i++) track[i] = 0;
}

/****************************** pict (0xA007068C, 30B) *********************************/
/* Loads a PICT resource by ID and draws it into frame. */
void pict(short id, Rect frame)
{
	PicHandle picturehandle;

	picturehandle = GetPicture(id);
	DrawPicture(picturehandle, &frame);
}

/****************************** string (0xA00706AA, 32B) *******************************/
/* Converts a short integer to a Pascal string and draws it at the current pen. */
void string(short number)
{
	NumToString(number, tempstr);
	DrawString(tempstr);
}

/****************************** loadextracode (0xA00706CA, 94B) ************************/
/* Reads a 10-byte Data EDCD record by index into extracode[]. */
void loadextracode(short id)
{
	FILE *fp;

	getfilename("Data EDCD");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, (long)id * 10, 0);
	fread(&extracode, 10, 1, fp);
	fclose(fp);
}

/****************************** tween (0xA0070728, 30B) ********************************/
/* Exclusive range test: returns 1 if left < val < right. */
short tween(short val, short left, short right)
{
	if ((val > left) && (val < right)) return TRUE;
}

/****************************** twixt (0xA0070746, 50B) ********************************/
/* Inclusive range test: sets reply = 1 if left <= val <= right. */
short twixt(short val, short left, short right)
{
	reply = FALSE;
	if ((val >= left) && (val <= right)) reply = TRUE;
	return reply;
}

/****************************** randrange (0xA0070778, 30B) ****************************/
/* Returns a uniform random short in [low, high]. */
short randrange(short low, short high)
{
	return Rand(high - low + 1) - 1 + low;
}

/****************************** updateprep (0xA0070796, 236B) **************************/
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

/****************************** strength (0xA0070B68, 294B) ****************************/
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
		if (st > 18) damage += st - 15;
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

/****************************** GetDialogNum (0xA0070D6C, 74B) *************************/
/* Parses a dialog edit-text item as a short via StringToNum. */
short GetDialogNum(short number)
{
	GetDItem(gCurrent, number, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, tempstr);
	StringToNum(tempstr, &tempvalue);
	return (short)tempvalue;
}

/****************************** xy (0xA0070DB6, 318B) **********************************/
/* Draws current party or map start X/Y coordinates in the main window status bar. */
void xy(short mode)
{
	SetPort(mainwin);
	ForeColor(yellowColor);
	MoveTo(352, 314);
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
