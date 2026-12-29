/* Realmz 1.2.2 -- GWorldInit_seg15.c */

/****************************** drawline (CODE 15 + 0x1CAA, 146B) ****************************/
/* Draws a targeting line from active character to (linex, liney) and XOR-blits reticle */
void drawline(void)
{
	if (monpos_flag == 5) return;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(linex * 32 + 16, liney * 32 + 16);
	CopyBits(&linebm, &look->portBits, &liner1, &liner2, 2, 0L);
}
