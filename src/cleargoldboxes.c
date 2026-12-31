/* Realmz 3.3 -- cleargoldboxes.c */

/****************************** cleargoldboxes (CODE 11 + 0x2636, 122B) **********************/
/* Added in 3.3: erases gold/gems/jewelry numeric boxes in shop using greypat */
void cleargoldboxes(short mode)
{
	Rect r;

	TextFace(0);
	BackPixPat(greypat);
	r.top = 414;
	r.bottom = r.top + 15;
	r.left = 106 + gHOffset / 2;
	r.right = r.left + 45;
	if (mode)
	{
		EraseRect(&r);
		OffsetRect(&r, 0, 52);
		EraseRect(&r);
		OffsetRect(&r, 0, 52);
		EraseRect(&r);
	}
	else
	{
		OffsetRect(&r, 0, 104);
		EraseRect(&r);
	}
	BackPixPat(whitepat);
}
