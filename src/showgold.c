/* Realmz 3.3 -- showgold.c */
/****************************** showgold (CODE 11 + 0x255A, 220B) ****************************/
/* Changed in 3.3: uses BackPixPat + EraseRect instead of DrawString spaces */
void showgold(void)
{
	Rect r;

	SetPort(gshop);
	TextSize(16);
	TextMode(1);
	TextFace(0);
	BackPixPat(greypat);
	RGBForeColor(&shopcolor);
	r.left = 460 + gHOffset / 2;
	r.right = r.left + 45;
	if (moneypool[0] < 1) moneypool[0] = 0;
	if (moneypool[1] < 1) moneypool[1] = 0;
	if (moneypool[2] < 1) moneypool[2] = 0;
	r.top = 395;
	r.bottom = r.top + 15;
	EraseRect(&r);
	MoveTo(462 + gHOffset / 2, 405);
	string(characterl.money[0]);
	r.top = 414;
	r.bottom = r.top + 15;
	EraseRect(&r);
	MoveTo(462 + gHOffset / 2, 426);
	NumToString(moneypool[0], tempstr);
	DrawString(tempstr);
	BackPixPat(whitepat);
	BackColor(whiteColor);
}
