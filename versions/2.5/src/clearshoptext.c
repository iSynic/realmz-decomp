/* Realmz 3.3 -- clearshoptext.c */

/****************************** clearshoptext (CODE 11 + 0x26B0, 108B) ***********************/
/* Added in 3.3: erases left (0) or right (1) status text strip in shop and positions pen */
void clearshoptext(short side)
{
	Rect r;

	TextFace(0);
	BackPixPat(greypat);
	r.top = 437;
	r.bottom = r.top + 18;
	if (!side)
	{
		r.left = 68;
		r.right = r.left + 183;
		EraseRect(&r);
		MoveTo(71, 449);
	}
	else
	{
		r.left = 420;
		r.right = r.left + 183;
		EraseRect(&r);
		MoveTo(423, 449);
	}
}
