/* Realmz 2.0.4 -- downbutton.c */

/****************************** downbutton (CODE 10 + 0x66C6, 120B) ****************************/
/* Draws a depressed 3D bevel around buttonrect */
void downbutton(newport)
char newport;
{
	GrafPtr oldport;

	GetPort(&oldport);
	if (newport) SetPort(mainwin);

	RGBForeColor(&darkgrey);
	MoveTo(buttonrect.left, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.top);
	LineTo(buttonrect.right, buttonrect.top);

	RGBForeColor(&lightgrey);
	LineTo(buttonrect.right, buttonrect.bottom);
	LineTo(buttonrect.left, buttonrect.bottom);

	SetPort(oldport);
}
