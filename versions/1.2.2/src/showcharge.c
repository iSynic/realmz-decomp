/* Realmz 1.2.2 -- showcharge.c */

/****************************** showcharge (CODE 9 + 0x1D02, 110B) ***************************/
/* Draws remaining item charge count in red if item is identified and charged */
void showcharge(n)
char n;
{
	if ((c[charselectnew].items[n].charge > 0) && (c[charselectnew].items[n].ident)) {
		ForeColor(redColor);
		DrawString("\p - ");
		string(c[charselectnew].items[n].charge);
		ForeColor(blackColor);
	}
}

/****************************** showcharge2 (CODE 9 + 0x1D70, 44B) ***************************/
/* Draws a red charge suffix (" - N") when charge count >= 1 */
void showcharge2(short ch)
{
	if (ch < 1) return;
	ForeColor(redColor);
	DrawString("\p - ");
	string(ch);
	ForeColor(blackColor);
}
