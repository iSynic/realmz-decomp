/* Realmz 2.0.4 -- updatebooty.c */

/****************************** updatebooty (CODE 11 + 0x0B96, 322B) *************************/
/* Refreshes movement, load/max load, and item count in the booty distribution window */
void updatebooty(short mon)
{
	Rect box;

	SetPort(bootywindow);
	TextSize(14);
	TextMode(0);
	TextFace(bold);
	TextFont(1602);
	RGBForeColor(&cyancolor);
	RGBBackColor(&greycolor);
	box.left = 449;
	box.right = box.left + 20;
	box.top = 50 * mon + 30;
	box.bottom = box.top + 15;
	movecalc(mon);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].movementmax + c[mon].movebonus);
	box.left += 74;
	box.right += 95;
	NumToString(c[mon].load, tempstr);
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	DrawString(tempstr);
	NumToString(c[mon].loadmax, tempstr);
	MoveTo(box.left + 53, box.top + 10);
	DrawString(tempstr);
	box.left += 92;
	box.right = 633;
	box.top -= 22;
	box.bottom -= 22;
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].numitems);
}
