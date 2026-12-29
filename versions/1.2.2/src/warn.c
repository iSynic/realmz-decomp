/* Realmz 1.2.2 -- warn.c */

/****************************** checkdemo (CODE 11 + 0x25B0, 104B) ***************************/
/* Returns 1 if :Data Files:Data D contains the 40-byte registered user block, else 0 (demo) */
short checkdemo(void)
{
	FILE *fp;

	if ((fp = fopen(":Data Files:Data D", "rb")) == NULL) return 0;
	fread(&templong, 4, 1, fp);
	if (!fread(&demodata, 40, 1, fp)) {
		fclose(fp);
		return 0;
	}
	fclose(fp);
	return 1;
}

/****************************** warn (CODE 11 + 0x2618, 546B) ********************************/
/* Saves screen rect into gbuff2, shows modal warning DLOG 140 (STR# 3), and restores screen */
void warn(short str)
{
	FILE *fp;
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
	itemRect.left = 10;
	itemRect.right = 271;
	itemRect.bottom = 102;
	if (look) SetPort(mainwin);
	if (inswap) SetPort(gswap);
	else if (inbooty) SetPort(bootywindow);
	else if (initems) SetPort(itemswindow);
	else if (inshop) SetPort(gshop);
	else if (intemple) SetPort(templewindow);
	else if (spellwindow) SetPort(spellwindow);
	else if (inscroll) SetPort(scroll);
	else if (background) SetPort(background);
	else SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&screenBits, *gbuff2, &itemRect, &blit, 0, 0L);
	GetIndString(tempstr, 3, abs(str));
	ParamText(tempstr, "\p", "\p", "\p");
	warning = GetNewDialog(140, 0L, (WindowPtr)-1L);
	SetPort(warning);
	SetCCursor(mouse);
	ForeColor(yellowColor);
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
	itemHit = inspell = 0;
	ForeColor(blackColor);
	BackColor(whiteColor);
	SetPort(oldport);
	CopyBits(*gbuff2, &screenBits, &blit, &itemRect, 0, 0L);
	RGBBackColor(&back);
	RGBForeColor(&fore);
	FlushEvents(everyEvent, 0);
}
