/* Realmz 3.3 -- showcharge.c */

/****************************** showcharge2 (CODE 9 + 0x28E4, 54B) ***************************/
/* Changed in 3.3: takes (ch, ident); draws red "  X N" when ident && ch > 0. */
void showcharge2(short ch, short ident)
{
	if (ident) {
		if (ch > 0) {
			ForeColor(redColor);
			DrawString("\p  X ");
			string(ch);
		}
		ForeColor(blackColor);
		stub_seg12_219();
	}
}
