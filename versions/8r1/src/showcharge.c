/* Realmz 4.1.2 -- showcharge.c */

/****************************** showcharge2 (CODE 9 + 0x290A, 58B) ***************************/
/* Changed in 4.1.2: passes ident to showitemstats(ident). */
void showcharge2(short ch, short ident)
{
	if (ident) {
		if (ch > 0) {
			ForeColor(redColor);
			DrawString("\p  X ");
			string(ch);
		}
		ForeColor(blackColor);
		showitemstats(ident);
	}
}
