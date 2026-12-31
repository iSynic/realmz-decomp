/* Realmz 3.3 -- tickcheck.c-updatetorch_seg10.c */
/****************************** tickcheck (CODE 10 + 0x647C, 298B) ****************************/
/* Animates torch flame and active party condition icons every 10 ticks */
void tickcheck(void)
{
	if (!look) return;
	/* Added in 3.3: reset font if invalid */
	if ((font != 1601) && (font != 3))
		font = 3;
	if (TickCount() > oldflametick + 10) {
		SetPort(mainwin);
		oldflametick = TickCount();
		if (partycondition[0]) {
			/* Updated in 8.0.7 Beta: extrax/extray HUD offsets */
			icon.top = 367 + extray - partycondition[0] / 4;
			if (icon.top < 331 + extray)
				icon.top = 331 + extray;
			icon.left = 526 + extrax;
			icon.right = icon.left + 16;
			icon.bottom = icon.top + 30;
			ploticon3(146 + flamestage, icon);
		}
		icon.top = 330 + extray;
		icon.left = 328 + extrax;
		for (t = 1; t < 9; t++) {
			OffsetRect(&icon, 39, 0);
			if (t == 5) OffsetRect(&icon, -156, 40);
			if (partycondition[t]) ploticon2(t * 8 + 13992 + flamestage);
		}
		flamestage++;
		if (flamestage > 7) flamestage = 0;
	}
}

/****************************** updatetorch (CODE 10 + 0x65A6, 288B) ****************************/
/* Redraws the torch indicator and bevel state based on party light duration */
void updatetorch(void)
{
	Rect mainrect;
	char stop = 0;

	RGBBackColor(&greycolor);
	mainrect.left = 530 + extrax;
	mainrect.right = mainrect.left + 8;

	buttonrect = (**torch).contrlRect;
	if (checkforitem(805, FALSE, -1)) upbutton(TRUE);

	if (partycondition[0]) {
		stop = partycondition[0] / 31 + 1;
	} else if (checkforitem(805, FALSE, -1)) {
		stop = 2;
		mainrect.left -= 6;
		mainrect.right += 7;
		mainrect.top = 331 + extray;
		mainrect.bottom = mainrect.top + 70;
		EraseRect(&mainrect);
	}

	mainrect.left = 530 + extrax;
	mainrect.right = mainrect.left + 8;
	mainrect.top = 391 + extray;

	if (stop) {
		for (t = 0; t < stop; t++) {
			mainrect.top -= 7;
			mainrect.bottom = mainrect.top + 16;
			ploticon3(154, mainrect);
		}
	} else {
		mainrect.left -= 6;
		mainrect.right += 7;
		mainrect.top = 331 + extray;
		mainrect.bottom = mainrect.top + 70;
		EraseRect(&mainrect);
	}
}
