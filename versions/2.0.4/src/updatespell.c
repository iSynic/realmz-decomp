/* Realmz 2.0.4 -- updatespell.c */

/****************************** updatespell (CODE 11 + 0x21EC, 304B) *************************/
/* Updates spell targeting range readout and remaining-targets cursor (crsr 147+) */
void updatespell(force)
char force;
{
	static short oldrange;
	Rect box;
	CCrsrHandle compassnew;
	short range;

	checkrange(charup, spellx, spelly);
	range = currange;
	if ((oldrange != range) || (force)) {
		SetPort(mainwin);
		TextSize(18);
		TextFace(bold);
		ForeColor(redColor);
		box.top = 427;
		box.bottom = 445;
		box.left = 479;
		box.right = box.left + 25;
		MoveTo(479, 443);
		EraseRect(&box);
		string(range);
		MoveTo(605, 443);
		string(spellrange);
		compassnew = GetCCursor(147 + numoftar - targetnum);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
		SetPort(look);
	}
	oldrange = currange;
}
