/* Realmz 8.0.7 Beta -- main_seg12.c */
/****************************** updatemain (0xA004BE4E, 386B) ******************************/
/* Updated in 8.0.7 Beta: 800x600 layout with extrax/extray erase rects + PICT 203 */
void updatemain(a, b)
char a;
char b;
{
	Rect r;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	updatemusic();
	if (!mainwin) return;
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
		r.top = 320 + extray;
		r.bottom = 555;
		r.left = 0;
		r.right = 800;
		EraseRect(&r);
		r.top = 300;
		r.bottom = 300 + extray;
		r.left = 320 + extrax;
		r.right = 800;
		EraseRect(&r);
		r.top = 321 + extray;
		r.left = 0;
		r.bottom = 555;
		r.right = 308 + extrax;
		pict(203, r);
		r.top = 321 + extray;
		r.left = 308 + extrax;
		r.bottom = 556;
		r.right = 640 + extrax;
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
