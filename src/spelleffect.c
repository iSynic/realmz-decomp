/* Realmz 5.1.5 -- spelleffect.c */

/****************************** spelleffect (CODE 10 + 0x2BE4, 1174B) ****************************/
/* Updated in 5.1.5: simultaneous multi-target spell animation when multi != 0 && simspell_515 */
short spelleffect(short t, short multi)
{
	short start, tt, end, t2;
	Rect store, temprect;
	Boolean plotted;

	store.top = store.left = 0;
	store.bottom = store.right = 64;

	if (!spellinfo[20])
		start = 12032;
	else
		start = (spellinfo[20] * 8) + 11992;

	if (!incombat) {
		bodyrect.top = 50 * t + 9;
		bodyrect.bottom = bodyrect.top + 32;
		bodyrect.left = 339 + gHOffset;
		bodyrect.right = bodyrect.left + 32;
		if ((itemused) && (initems))
			SetPort(itemswindow);
		else
			SetPort(mainwin);
		ForeColor(blackColor);
		BackColor(whiteColor);
		CopyBits(&thePort->portBits, *gbuff2, &bodyrect, &store, 0, 0L);
		tt = start;
		end = start + 8;
		for (; tt < end; tt++) {
			CopyBits(*gbuff2, &thePort->portBits, &store, &bodyrect, 0, 0L);
			ploticon3(tt, bodyrect);
			delay(1 + delayspeed / 30);
		}
		updatechar(t, 3);
		RGBBackColor(&greycolor);
	} else if ((!multi) || (!simspell_515)) {
		SetPort(look);
		bodyground(t, 0);
		drawbody(t, 0, 0);
		if ((spellinfo[23] == 9) || (spellinfo[23] == 10)) {
			drawbody(t, TRUE, 0);
			delay(10);
			drawbody(t, 0, 0);
			return (0);
		}
		CopyBits(&look->portBits, *gbuff2, &bodyrect, &store, 0, 0L);
		for (tt = start; tt < start + 8; tt++) {
			if (SectRect(&bodyrect, &lookrect, &temprect))
				CopyBits(*gbuff2, &look->portBits, &store, &bodyrect, 0, 0L);
			ploticon3(tt, bodyrect);
			delay(1 + delayspeed / 30);
		}
		if (SectRect(&bodyrect, &lookrect, &temprect))
			CopyBits(*gbuff2, &look->portBits, &store, &bodyrect, 0, 0L);
	} else {
		SetPort(look);
		ForeColor(blackColor);
		BackColor(whiteColor);
		CopyBits(&look->portBits, *gbuff1, &lookrect, &lookrect, 0, 0L);
		end = start + 8;
		for (tt = start; tt < end; tt++) {
			plotted = FALSE;
			iconhand = GetCIcon(tt);
			CopyBits(*gbuff1, *gbuff2, &lookrect, &lookrect, 0, 0L);
			for (t2 = 0; t2 < 110; t2++) {
				if (track[t2] && (t2 > 9 || (t2 >= 0 && t2 <= charnum))) {
					if (t2 < 10) {
						size = 0;
						bodyrect.top = pos[t2][1] * 32;
						bodyrect.left = pos[t2][0] * 32;
					} else {
						size = monster33[t2 - 10].size;
						bodyrect.top = monpos[t2 - 10][1] * 32;
						bodyrect.left = monpos[t2 - 10][0] * 32;
					}
					bodyrect.bottom = bodyrect.top + 32;
					bodyrect.right = bodyrect.left + 32;
					if (size == 1 || size == 3) bodyrect.top -= 32;
					if (size > 1) bodyrect.left -= 32;
					if (SectRect(&bodyrect, &lookrect, &temprect) && iconhand) {
						if (!plotted) {
							PlotCIcon(&bodyrect, iconhand);
							plotted = TRUE;
						}
						CopyBits((BitMap *)&(**iconhand).iconPMap, *gbuff2,
							&(**iconhand).iconPMap.bounds, &bodyrect, transparent, 0L);
					}
				}
			}
			CopyBits(*gbuff2, &look->portBits, &lookrect, &lookrect, 0, 0L);
			if (iconhand) DisposCIcon(iconhand);
			if (!fastspell_515) delay(4);
		}
		CopyBits(*gbuff1, &look->portBits, &lookrect, &lookrect, 0, 0L);
	}
	return (0);
}
