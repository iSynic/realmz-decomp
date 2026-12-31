/* Realmz 3.0 -- showcharge.c */

/****************************** showcharge2 (CODE 9 + 0x2842, 100B) **************************/
/* Realmz 3.0: takes (ch, ident); draws red "  X N" when ch > 0, or blue "  X  !" when ch == -1 && item.number > 1100. */
void showcharge2(short ch, short ident)
{
	if (ident) {
		if (ch > 0) ForeColor(redColor);
		else ForeColor(blueColor);
		if ((ch == -1) && (item.sp1 > 1100)) {
			DrawString("\p  X ");
			DrawString("\p !");
		} else if (ch > 0) {
			DrawString("\p  X ");
			string(ch);
		}
		ForeColor(blackColor);
	}
}
