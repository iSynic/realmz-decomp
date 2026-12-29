/* Realmz 1.2.2 -- upbutton.c */

/****************************** upbutton (CODE 10 + 0x4AA4, 134B) ****************************/
/* Draws a raised 3D bevel around buttonrect and restores grey/yellow colors */
void upbutton(newport)
char newport;
{
	GrafPtr oldport;

	GetPort(&oldport);
	if (newport) SetPort(mainwin);

	RGBForeColor(&lightgrey);
	MoveTo(buttonrect.left, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.top);
	LineTo(buttonrect.right, buttonrect.top);

	RGBForeColor(&darkgrey);
	LineTo(buttonrect.right, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.bottom);

	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	SetPort(oldport);
}
