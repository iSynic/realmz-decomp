/* Realmz 3.3 -- updatechar.c */

/****************************** updatechar (CODE 11 + 0x32E6, 1152B) *************************/
/* Draws a character's 50px status strip (name, AC, stamina, attacks/SP) in mainwin */
void updatechar(who, mode)
char who, mode;
{
	GrafPtr oldport;
	Rect rect;
	short ydist;
	short temp;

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
			rect.left -= 60;
			EraseRect(&rect);
			return;
		case 5:
		case 3:
			switch (c[who].caste) {
				case 1: temp = 189; break;
				case 2: temp = 190; break;
				case 3:
					if (c[who].level > 6) temp = 192;
					else temp = 189;
					break;
				case 4: temp = 189; break;
				case 5: temp = 191; break;
				default: temp = 192; break;
			}
			pict(temp, rect);
			break;
		case 4:
			pict(184, rect);
			return;
	}
	ydist = rect.top + 41;
	if (mode) updatepictbox(who, 1);
	ForeColor(yellowColor);
	TextSize(15);
	MoveTo(420, ydist - 22);
	CtoPstr(c[who].name);
	DrawString((StringPtr)c[who].name);
	PtoCstr((StringPtr)c[who].name);
	TextSize(17);
	if (c[who].ac > -1) MoveTo(614, ydist - 22);
	else MoveTo(600, ydist - 22);
	string(c[who].ac);
	MoveTo(450, ydist);
	string(c[who].staminamax);
	NumToString(c[who].stamina, tempstr);
	MoveTo(444 - StringWidth(tempstr), ydist);
	/* Changed in 3.3: whiteColor instead of redColor for damaged stamina */
	if (c[who].stamina < c[who].staminamax) ForeColor(whiteColor);
	DrawString(tempstr);
	RGBForeColor(&cyancolor);
	switch (c[who].caste) {
		case 1:
		case 4:
		lbl_attacks:
			MoveTo(598, ydist);
			temp = c[who].normattacks + c[who].attackbonus;
			if (c[who].condition[23]) temp *= 2;
			if (c[who].condition[6]) temp /= 2;
			switch (temp) {
				case 0: DrawString("\p0   1"); break;
				case 1: DrawString("\p1   2"); break;
				case 2: DrawString("\p1   1"); break;
				case 3: DrawString("\p3   2"); break;
				case 4: DrawString("\p2   1"); break;
				case 5: DrawString("\p5   2"); break;
				default: DrawString("\p3   1"); break;
			}
			break;
		case 2:
			MoveTo(590, ydist);
			string(c[who].f1ef);
			break;
		case 3:
			if (c[who].level < 7) goto lbl_attacks;
			else goto lbl_sp;
		case 5:
			MoveTo(598, ydist);
			string(c[who].f1f1);
			break;
		default:
		lbl_sp:
			/* Changed in 3.3: x=604/593, smaller font for >999 SP, whiteColor for damaged SP */
			MoveTo(604, ydist);
			if (c[who].spellpointsmax > 999) TextSize(12);
			string(c[who].spellpointsmax);
			if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(whiteColor);
			NumToString(c[who].spellpoints, tempstr);
			MoveTo(593 - StringWidth(tempstr), ydist);
			DrawString(tempstr);
			TextSize(17);
			break;
	}
	if (incombat) updatelight(who, 0);
	SetPort(oldport);
}
