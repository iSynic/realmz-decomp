/* Realmz 5.1.5 -- clearshoptext.c */

/****************************** clearshoptext (CODE 2 + 0x2AB4, 108B) ***********************/
/* Updated in 5.1.5: wider erase strips (188px left, 195px right) */
void clearshoptext(short side)
{
	Rect r;

	TextFace(0);
	BackPixPat(greypat);
	r.top = 437;
	r.bottom = r.top + 18;
	if (!side)
	{
		r.left = 68 + gHOffset / 2;
		r.right = r.left + 188;
		EraseRect(&r);
		MoveTo(71 + gHOffset / 2, 449);
	}
	else
	{
		r.left = 420 + gHOffset / 2;
		r.right = r.left + 195;
		EraseRect(&r);
		MoveTo(423 + gHOffset / 2, 449);
	}
}
