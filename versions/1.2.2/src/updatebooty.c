/* Realmz 1.2.2 -- updatebooty.c */

/****************************** updatebooty (CODE 11 + 0x0C08, 300B) *************************/
/* Refreshes movement, load/max load, and item count in the booty distribution window */
void updatebooty(short mon)
{
	Rect box;

	TextSize(14);
	TextMode(0);
	TextFace(bold);
	RGBForeColor(&cyancolor);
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
	box.right += 92;
	box.top -= 22;
	box.bottom -= 22;
	MoveTo(box.left, box.top + 10);
	EraseRect(&box);
	string(c[mon].numitems);
}
