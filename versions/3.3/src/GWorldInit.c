/* Realmz 3.3 -- GWorldInit.c */

/****************************** drawline (CODE 11 + 0x2AAC, 158B) ****************************/
/* Changed in 3.3: also skips drawing if drawline_flag == 0 */
short drawline(void)
{
	if (monpos_flag == 5 || !drawline_flag) return 0;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(linex * 32 + 16, liney * 32 + 16);
	CopyBits(&linebm, &look->portBits, &liner1, &liner2, 2, 0L);
}
