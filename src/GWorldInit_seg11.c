/* Realmz 3.3 -- GWorldInit_seg11.c */

/****************************** saveback (CODE 11 + 0x2D2A, 118B) ****************************/
/* Changed in 3.3: marks back_saved = 1 */
short saveback(void)
{
	Rect r;

	if (!look) return 0;
	r = backrect;
	r.right += 320;
	r.left += 320 + gHOffset;
	r.right = 640 + gHOffset;
	back_saved = 1;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&look->portBits, *gbuff1, &r, &backrect, 0, 0L);
	RGBBackColor(&greycolor);
}

/****************************** restoreback (CODE 11 + 0x2DA0, 144B) *************************/
/* Changed in 3.3: lazily initializes saved backdrop via drawparty(0) + saveback() if !back_saved */
short restoreback(void)
{
	Rect r;

	if (!look) return 0;
	if (!back_saved)
	{
		partyflag_2 = back_saved = 1;
		drawparty(0);
		saveback();
	}
	r = backrect;
	r.right += 320;
	r.left += 320 + gHOffset;
	r.right = 640 + gHOffset;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(*gbuff1, &look->portBits, &backrect, &r, 0, 0L);
	RGBBackColor(&greycolor);
}
