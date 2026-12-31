/* Realmz 5.1.5 -- updatechar.c */

/****************************** updatechar (CODE 11 + 0x1DD4, 1052B) *************************/
/* Draws a character's 50px status strip (name, AC, stamina, attacks/SP) in mainwin */
void updatechar(who, mode)
char who, mode;
{
	GrafPtr oldport;
	Rect rect;
	short ydist;
	short temp;

	if ((who < 0) || (who > charnum)) return;

	GetPort(&oldport);
	if ((!mode) || (mode == 3)) SetPort(mainwin);
	TextMode(1);
	TextFont(font);
	TextFace(bold);
	rect.left = 380;
	rect.right = 640;
	rect.top = who * 50;
	rect.bottom = rect.top + 50;
	switch (mode) {
		case 2:
			EraseRect(&rect);
			return;
		case 5:
		case 3:
			/* Changed in 5.1.5: background based on spellpointsmax == 0 vs > 0 */
			if (!c[who].spellpointsmax) temp = 189;
			else temp = 192;
			pict(temp, rect);
			break;
		case 4:
			pict(184, rect);
			return;
	}
	ydist = rect.top + 41;
	if (mode) updatepictbox(who, 1, 0);
	ForeColor(yellowColor);
	TextSize(15);
	MoveTo(420, ydist - 22);
	CtoPstr(c[who].name);
	DrawString((StringPtr)c[who].name);
	PtoCstr((StringPtr)c[who].name);
	TextSize(17);
	/* Changed in 5.1.5: signed short AC, shift left if negative */
	if (c[who].ac < 0) MoveTo(600, ydist - 22);
	else MoveTo(605, ydist - 22);
	string(c[who].ac);
	MoveTo(450, ydist);
	if (c[who].staminamax > 999) TextSize(12);
	string(c[who].staminamax);
	NumToString(c[who].stamina, tempstr);
	MoveTo(444 - StringWidth(tempstr), ydist);
	/* Changed in 3.3: whiteColor instead of redColor for damaged stamina */
	if (c[who].stamina < c[who].staminamax) ForeColor(whiteColor);
	DrawString(tempstr);
	TextSize(17);
	RGBForeColor(&cyancolor);
	if (!c[who].spellpointsmax) {
		MoveTo(598, ydist);
		temp = c[who].normattacks + c[who].attackbonus;
		if (c[who].condition[23]) temp *= 2;
		if (c[who].condition[6]) temp /= 2;
		/* Updated in 7.0.4: extended attacks/round display up to 19/2 and ">  10" via MyrDrawCString */
		switch (temp) {
			case 0: MyrDrawCString("0   1"); break;
			case 1: MyrDrawCString("1   2"); break;
			case 2: MyrDrawCString("1   1"); break;
			case 3: MyrDrawCString("3   2"); break;
			case 4: MyrDrawCString("2   1"); break;
			case 5: MyrDrawCString("5   2"); break;
			case 6: MyrDrawCString("3   1"); break;
			case 7: MyrDrawCString("7   2"); break;
			case 8: MyrDrawCString("4   1"); break;
			case 9: MyrDrawCString("9   2"); break;
			case 10: MyrDrawCString("5   1"); break;
			case 11: MoveTo(596, ydist); MyrDrawCString("11  2"); break;
			case 12: MyrDrawCString("6   1"); break;
			case 13: MyrDrawCString("13  2"); break;
			case 14: MyrDrawCString("7   1"); break;
			case 15: MyrDrawCString("15  2"); break;
			case 16: MyrDrawCString("8   1"); break;
			case 17: MyrDrawCString("17  2"); break;
			case 18: MyrDrawCString("9   1"); break;
			case 19: MyrDrawCString("19  2"); break;
			default: MyrDrawCString(">  10"); break;
		}
	} else {
		/* Changed in 3.3: x=604/593, smaller font for >999 SP, whiteColor for damaged SP */
		MoveTo(604, ydist);
		if (c[who].spellpointsmax > 999) TextSize(12);
		string(c[who].spellpointsmax);
		if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(whiteColor);
		NumToString(c[who].spellpoints, tempstr);
		MoveTo(593 - StringWidth(tempstr), ydist);
		DrawString(tempstr);
		TextSize(17);
	}
	if (incombat) updatelight(who, 0);
	SetPort(oldport);
}
