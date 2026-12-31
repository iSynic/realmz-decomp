/* Realmz 2.0.4 -- updatecharshort.c */

/****************************** updatecharshort (CODE 11 + 0x14D4, 550B) *********************/
/* Fast partial redraw of a character's AC, stamina, and spell points in mainwin */
void updatecharshort(who, forcebox)
char who, forcebox;
{
	GrafPtr oldport;
	Rect unused_r;
	short ydist;

	if (who > charnum) return;
	GetPort(&oldport);
	SetPort(mainwin);
	RGBBackColor(&greycolor);
	TextFont(font);
	TextFace(bold);
	TextMode(1);
	TextSize(17);
	if (forcebox) {
		updatepictbox(who, 0);
		if (incombat) updatelight(who, 0);
	}
	box.top = who * 50 + 8;
	box.bottom = box.top + 15;
	box.left = 610;
	box.right = 634;
	ForeColor(yellowColor);
	if (c[who].ac > -1) MoveTo(614, box.top + 11);
	else MoveTo(600, box.top + 11);
	NumToString(c[who].ac, tempstr);
	EraseRect(&box);
	DrawString(tempstr);
	box.top = who * 50 + 29;
	box.bottom = box.top + 15;
	box.left = 416;
	box.right = 445;
	ydist = box.top + 30;
	NumToString(c[who].stamina, tempstr);
	MoveTo(444 - StringWidth(tempstr), box.top + 12);
	EraseRect(&box);
	if (c[who].stamina < c[who].staminamax) ForeColor(redColor);
	DrawString(tempstr);
	if (c[who].spellpointsmax) {
		RGBForeColor(&cyancolor);
		box.left += 150;
		box.right += 151;
		if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(redColor);
		NumToString(c[who].spellpoints, tempstr);
		MoveTo(594 - StringWidth(tempstr), box.top + 12);
		EraseRect(&box);
		DrawString(tempstr);
	}
	SetPort(oldport);
}
