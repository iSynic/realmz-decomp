/* Realmz 4.1.2 -- updatecharshort.c */

/****************************** updatecharshort (CODE 11 + 0x5120, 590B) *********************/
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
	/* Added in 3.3: set background PixPat */
	BackPixPat(greypat);
	TextFont(font);
	TextFace(bold);
	TextMode(1);
	TextSize(17);
	if (forcebox) {
		updatepictbox(who, 0);
		if (incombat) updatelight(who, 0);
	}
	backrect.top = who * 50 + 8;
	backrect.bottom = backrect.top + 15;
	/* Changed in 4.1.2: widened AC rect (600..635), x=605, unsigned char AC */
	backrect.left = 600;
	backrect.right = 635;
	ForeColor(yellowColor);
	MoveTo(605, backrect.top + 11);
	NumToString((unsigned char)c[who].ac, tempstr);
	EraseRect(&backrect);
	DrawString(tempstr);
	backrect.top = who * 50 + 29;
	backrect.bottom = backrect.top + 15;
	backrect.left = 416;
	backrect.right = 445;
	ydist = backrect.top + 30;
	NumToString(c[who].stamina, tempstr);
	MoveTo(444 - StringWidth(tempstr), backrect.top + 12);
	EraseRect(&backrect);
	/* Changed in 3.3: whiteColor instead of redColor, smaller font for >999 SP, x=593 */
	if (c[who].stamina < c[who].staminamax) ForeColor(whiteColor);
	DrawString(tempstr);
	if (c[who].spellpointsmax) {
		if (c[who].spellpointsmax > 999) TextSize(12);
		RGBForeColor(&cyancolor);
		backrect.left += 150;
		backrect.right += 151;
		if (c[who].spellpoints < c[who].spellpointsmax) ForeColor(whiteColor);
		NumToString(c[who].spellpoints, tempstr);
		MoveTo(593 - StringWidth(tempstr), backrect.top + 12);
		EraseRect(&backrect);
		DrawString(tempstr);
	}
	SetPort(oldport);
}
