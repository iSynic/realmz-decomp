/* Realmz 2.0.4 -- main_seg12.c */

/****************************** drawparty (CODE 12 + 0x1B48, 72B) ****************************/
/* Redraws all active party members (0..charnum) in the right-hand roster panel */
void drawparty(mode)
char mode;
{
	short m;

	partyflag = 0;
	helper_44a();
	for (t = 0, m = mode; t <= charnum; t++) updatechar(t, m);
}
