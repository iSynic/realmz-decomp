/* Realmz 4.1.2 -- updatecharshort.c */

/****************************** updatecharshort (CODE 11 + 0x5120, 590B) *********************/
/* Fast partial redraw of a character's AC, stamina, and spell points in mainwin */
void updatecharshort(short who, short forcebox)
{
	GrafPtr oldport;
	Rect unused_r;
	short ydist;

	if ((who < 0) || (who > charnum)) return;
	GetPort(&oldport);
	SetPort(mainwin);
	RGBBackColor(&greycolor);
	/* Added in 3.3: set background PixPat */
	BackPixPat(greypat);
	TextFont(font);
	TextFace(bold);
	TextMode(1);
	TextSize(17);
	if (forcebox) {
		updatepictbox(who, 0, 0);
		if (incombat) updatelight(who, 0);
	}
	box.top = who * 50 + 8;
	box.bottom = box.top + 15;
	/* Changed in 4.1.2: widened AC rect (600..635), x=605, unsigned char AC */
	box.left = 600 + gHOffset;
	box.right = 635 + gHOffset;
	ForeColor(yellowColor);
	if (c[who].ac < 0) MoveTo(600 + gHOffset, box.top + 11);
	else MoveTo(605 + gHOffset, box.top + 11);
	NumToString(c[who].ac, tempstr);
	EraseRect(&box);
	DrawString(tempstr);
	box.top = who * 50 + 29;
	box.bottom = box.top + 15;
	box.left = 416 + gHOffset;
	box.right = box.left + 29;
	ydist = box.top + 30;
	if (c[who].staminamax > 999) TextSize(12);
	NumToString(c[who].stamina, tempstr);
	MoveTo(444 - StringWidth(tempstr) + gHOffset, box.top + 12);
	EraseRect(&box);
	/* Changed in 3.3: whiteColor instead of redColor, smaller font for >999 SP, x=593 */
	if (c[who].stamina < c[who].staminamax) ForeColor(whiteColor);
	DrawString(tempstr);
	TextSize(17);
	if (c[who].spellpointsmax) {
		if (c[who].spellpointsmax > 999) TextSize(12);
		RGBForeColor(&cyancolor);
		box.left += 150;
		box.right += 151;
		if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(whiteColor);
		NumToString(c[who].spellpoints, tempstr);
		MoveTo(593 - StringWidth(tempstr) + gHOffset, box.top + 12);
		EraseRect(&box);
		DrawString(tempstr);
	}
	SetPort(oldport);
}
