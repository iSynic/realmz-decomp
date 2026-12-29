/* Realmz 1.2.2 -- drawparty.c */

/****************************** drawparty (CODE 15 + 0x151E, 72B) ****************************/
/* Redraws all active party members (0..charnum) in the right-hand roster panel */
void drawparty(mode)
char mode;
{
	short m;

	partyflag = 0;
	updateprep();
	for (t = 0, m = mode; t <= charnum; t++) updatechar(t, m);
}
