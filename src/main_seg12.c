/* Realmz 3.3 -- main_seg12.c */
/****************************** updatemain (CODE 12 + 0x1FBE, 210B) **************************/
/* Changed in 3.3: calls selectmusic() after menu bar restore */
void updatemain(a, b)
char a;
char b;
{
	Rect r;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	selectmusic();
	SetPort(mainwin);
	TextFont(font);
	if (!b || needupdate) drawparty(0);
	else
	{
		restoreback();
		updatepartyselect();
	}
	if (!incombat33)
	{
		if (!a) centerpict_2(0);
		updatefat(1, 0, 0);
		r.top = 320 + gVOffset;
		r.bottom = 459 + gVOffset;
		r.left = 0;
		r.right = 640 + gHOffset;
		EraseRect(&r);
		if (gVOffset) {
			r.top = 300;
			r.bottom = 300 + gVOffset;
			r.left = 320 + gHOffset;
			r.right = 640 + gHOffset;
			EraseRect(&r);
		}
		r.top = 321 + gVOffset;
		r.left = 0;
		r.bottom = 459 + gVOffset;
		r.right = 308 + gHOffset;
		pict(203, r);
		r.top = 321 + gVOffset;
		r.left = 308 + gHOffset;
		r.bottom = 460 + gVOffset;
		r.right = 640 + gHOffset;
		DrawPicture(gMainPic, &r);
		updatetorch();
		tickcheck();
		updatecontrols(charselectnew);
#ifdef REALMZ_UNIFIED_BUILD
		timeclick(0, FALSE);
#else
		timeclick(0L);
#endif
		if (revertgame) return;
	}
	SetPort(mainwin);
}
