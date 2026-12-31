/* Realmz 3.3 -- misc_seg10.c */

/****************************** downbutton (CODE 10 + 0x71B0, 120B) ****************************/
/* Draws a depressed 3D bevel around buttonrect */
void downbutton(newport)
char newport;
{
	GrafPtr oldport;

	GetPort(&oldport);
	if (newport) SetPort(mainwin);

	/* Changed in 3.3: PenPixPat instead of RGBForeColor */
	PenPixPat(darkgrey_ppat);
	MoveTo(buttonrect.left, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.top);
	LineTo(buttonrect.right, buttonrect.top);

	PenPixPat(lightgrey_ppat);
	LineTo(buttonrect.right, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.bottom);

	SetPort(oldport);
}
