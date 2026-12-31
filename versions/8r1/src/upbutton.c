/* Realmz 3.3 -- upbutton.c */

/****************************** upbutton (CODE 10 + 0x7228, 136B) ****************************/
/* Draws a raised 3D bevel around buttonrect and restores grey/yellow colors */
short upbutton(newport)
char newport;
{
	GrafPtr oldport;

	GetPort(&oldport);
	if (newport) SetPort(mainwin);

	/* Changed in 3.3: PenPixPat instead of RGBForeColor */
	PenPixPat(lightgrey_ppat);
	MoveTo(buttonrect.left, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.top);
	LineTo(buttonrect.right, buttonrect.top);

	PenPixPat(darkgrey_ppat);
	LineTo(buttonrect.right, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.bottom);

	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	SetPort(oldport);
	return (0);
}
