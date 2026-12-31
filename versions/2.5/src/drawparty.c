/* Realmz 3.3 -- drawparty.c */

/****************************** drawparty (CODE 11 + 0x271C, 72B) ****************************/
/* Redraws all active party members (0..charnum) in the right-hand roster panel */
void drawparty(mode)
char mode;
{
	short m;

	partyflag = 0;
	updateprep();
	for (t = 0, m = mode; t <= charnum; t++) updatechar(t, m);
}
