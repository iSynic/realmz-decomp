/* Realmz 3.3 -- updatespell.c */

/****************************** updatespell (CODE 11 + 0x48FE, 304B) *************************/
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
		/* Changed in 3.3: whiteColor instead of redColor */
		ForeColor(whiteColor);
		box.top = 427 + extray;
		box.bottom = 445 + extray;
		box.left = 479 + extrax;
		box.right = box.left + 25;
		MoveTo(479 + extrax, 443 + extray);
		EraseRect(&box);
		string(range);
		MoveTo(605 + extrax, 443 + extray);
		string(spellrange);
		compassnew = GetCCursor(147 + numoftar - targetnum);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
		SetPort(look);
	}
	oldrange = currange;
}
