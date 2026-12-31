/* Realmz 4.1.2 -- warn.c */

/****************************** warn (CODE 9 + 0x3E96, 650B) *********************************/
/* Saves screen rect into gbuff2, shows modal warning DLOG 140 (STR# 3), and restores screen */
void warn(short str)
{
	FILE *fp = NULL;
	RGBColor fore, back;
	GrafPtr oldport;
	Rect blit, itemRect;
	DialogPtr warning;

	GetPort(&oldport);
	GetForeColor(&fore);
	GetBackColor(&back);
	SetCCursor(sword);
	blit.top = 0;
	blit.bottom = 62;
	blit.left = 0;
	blit.right = 261;
	itemRect.top = 40;
	itemRect.left = 30;
	itemRect.right = 291;
	itemRect.bottom = 102;
	OffsetRect(&itemRect, leftshift, topshift);
	if (look) SetPort(mainwin);
	if (inswap) SetPort(gswap);
	else if (inbooty) SetPort(bootywindow);
	else if (initems) SetPort(itemswindow);
	else if (inshop) SetPort(gshop);
	else if (intemple) SetPort(templewindow);
	else if (spellwindow) SetPort(spellwindow);
	else if (inscroll) SetPort(scroll);
	else if (background) SetPort(background);
	else if (about_dlg) SetPort(about_dlg);
	else if (mainwin) SetPort(mainwin);
	else return;
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&screenBits, *gbuff2, &itemRect, &blit, 0, 0L);
	GetIndString(tempstr, 3, abs(str));
	ParamText(tempstr, "\p", "\p", "\p");
	warning = GetNewDialog(140, 0L, (WindowPtr)-1L);
	SetPort(warning);
	BackPixPat(backpat);
	TextFont(font);
	SetCCursor(mouse);
	ForeColor(yellowColor);
	MoveWindow(warning, leftshift + 31, topshift + 41, 0);
	ShowWindow(warning);
	EraseRect(&thePort->portRect);
	DrawDialog(warning);
	sound(6000);
	delay(10);
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if ((gTheEvent.what == mouseDown) || (gTheEvent.what == keyDown)) break;
	}
	DisposDialog(warning);
	SetCCursor(sword);
	/* Changed in 4.1.2: no longer clears inspell204 */
	itemHit = flag_67d2 = 0;
	SetPort(oldport);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(*gbuff2, &screenBits, &blit, &itemRect, 0, 0L);
	RGBBackColor(&back);
	RGBForeColor(&fore);
	FlushEvents(everyEvent, 0);
}
