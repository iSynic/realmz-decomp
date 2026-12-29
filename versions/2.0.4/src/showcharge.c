/* Realmz 2.0.4 -- showcharge.c */

/****************************** showcharge (CODE 9 + 0x276E, 140B) ***************************/
/* Draws remaining item charge count ("  X N" in red, or "  X 0" in blue) if identified */
void showcharge(n)
char n;
{
	short ch;

	ch = c[charselectnew].items[n].charge;
	if (c[charselectnew].items[n].ident) {
		if (ch > 0) {
			ForeColor(redColor);
			DrawString("\p  X ");
			string(c[charselectnew].items[n].charge);
		} else if (ch == 0) {
			ForeColor(blueColor);
			DrawString("\p  X 0");
		}
		ForeColor(blackColor);
	}
}

/****************************** showcharge2 (CODE 9 + 0x27FA, 56B) ***************************/
/* Draws a red (>0) or blue (==0) charge suffix ("  X N") when charge count >= 0 */
void showcharge2(short ch)
{
	if (ch < 0) return;
	if (ch) ForeColor(redColor);
	else ForeColor(blueColor);
	DrawString("\p  X ");
	string(ch);
	ForeColor(blackColor);
}
