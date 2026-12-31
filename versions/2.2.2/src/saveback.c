/* Realmz 2.0.4 -- saveback.c */

/****************************** saveback (CODE 12 + 0x23B2, 106B) ****************************/
/* Snapshots the right-hand party panel of mainwin into offscreen buffer gbuff1 */
void saveback(void)
{
	Rect r;

	if (look)
	{
		r = backrect;
		r.right += 320;
		r.left += 320;
		SetPort(mainwin);
		ForeColor(blackColor);
		BackColor(whiteColor);
		CopyBits(&look->portBits, *gbuff1, &r, &backrect, 0, 0L);
		RGBBackColor(&greycolor);
	}
}

/****************************** restoreback (CODE 12 + 0x241C, 106B) *************************/
/* Blits the cached party panel backdrop from gbuff1 back onto mainwin */
void restoreback(void)
{
	Rect r;

	if (look)
	{
		r = backrect;
		r.right += 320;
		r.left += 320;
		SetPort(mainwin);
		ForeColor(blackColor);
		BackColor(whiteColor);
		CopyBits(*gbuff1, &look->portBits, &backrect, &r, 0, 0L);
		RGBBackColor(&greycolor);
	}
}
