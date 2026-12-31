/* Realmz 3.3 -- updatebooty.c */

/****************************** updatebooty (CODE 11 + 0x319A, 332B) *************************/
/* Refreshes movement, load/max load, and item count in the booty distribution window */
void updatebooty(short mon)
{
	Rect box;

	SetPort(bootywindow);
	/* Added in 3.3: set background PixPat */
	BackPixPat(greypat);
	TextSize(14);
	/* Changed in 3.3: TextMode(1) instead of TextMode(0) */
	TextMode(1);
	TextFace(bold);
	TextFont(1602);
	RGBForeColor(&cyancolor);
	RGBBackColor(&greycolor);
	/* Updated in 8.0.7 Beta: extrax shift, movementmax only */
	box.left = 470 + extrax;
	box.right = box.left + 20;
	box.top = 50 * mon + 30;
	box.bottom = box.top + 15;
	movecalc(mon);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].movementmax);
	box.left += 72;
	box.right += 93;
	NumToString(c[mon].load, tempstr);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	DrawString(tempstr);
	NumToString(c[mon].loadmax, tempstr);
	MoveTo(box.left + 53, box.top + 10);
	DrawString(tempstr);
	box.left += 70;
	box.right = 633 + extrax;
	box.top -= 22;
	box.bottom -= 22;
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].numitems);
}
