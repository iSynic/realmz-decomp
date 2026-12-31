/* Realmz 8.0.7 Beta -- clearshoptext.c */

/****************************** clearshoptext (0xA004A568, 192B) ***************************/
/* Updated in 8.0.7 Beta: centered for 800x600 via extrax / 2 */
void clearshoptext(short side)
{
	Rect r;

	TextFace(0);
	BackPixPat(greypat);
	r.top = 437;
	r.bottom = r.top + 18;
	if (!side)
	{
		r.left = extrax / 2 + 68;
		r.right = r.left + 188;
		EraseRect(&r);
		MoveTo(extrax / 2 + 71, 449);
	}
	else
	{
		r.left = extrax / 2 + 420;
		r.right = r.left + 195;
		EraseRect(&r);
		MoveTo(extrax / 2 + 423, 449);
	}
}
