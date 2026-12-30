/* Realmz 1.2.2 -- updatemain.c */

/****************************** updatemain (CODE 15 + 0x1264, 194B) **************************/
/* Restores main menu bar, redraws party panel or cached backdrop, and bottom HUD */
void updatemain(a, b)
char a;
char b;
{
	Rect r;

	SetMenuBar(gMenuBar);
	InsertMenu(gMenu1, -1);
	InsertMenu(gMenu2, -1);
	DrawMenuBar();
	SetPort(mainwin);
	TextFont(font);
	if (!b || needupdate) drawparty(0);
	else {
		restoreback();
		updatepartyselect();
	}
	if (!incombat) {
		if (!a) centerpict(0);
		updatechar3(1, 0, 0);
		r.top = 321;
		r.left = 0;
		r.bottom = 460;
		r.right = 640;
		DrawPicture(gMainPic, &r);
		updatetorch();
		tickcheck();
		updatecontrols(charselectnew);
	#ifdef REALMZ_UNIFIED_BUILD
	timeclick(0L, FALSE);
#else
	timeclick(0L);
#endif
	}
	SetPort(mainwin);
}
