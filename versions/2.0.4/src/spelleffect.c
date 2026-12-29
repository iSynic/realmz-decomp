/* Realmz 2.0.4 -- spelleffect.c */

/****************************** spelleffect (CODE 10 + 0x1D12, 604B) ****************************/
#ifdef REALMZ_UNIFIED_BUILD
void spelleffect(t)
short t;
#else
void spelleffect(short t)
#endif
{
	short start, tt, end;
	Rect store, temprect;

	store.top = store.left = 0;
	store.bottom = store.right = 64;

	if (!spellinfo[20])
		start = 12032;
	else
		start = (spellinfo[20] * 8) + 11992;

	if (!incombat) {
		bodyrect.top = 50 * t + 9;
		bodyrect.bottom = bodyrect.top + 32;
		bodyrect.left = 339;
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
		updatechar(t, 1);
		RGBBackColor(&greycolor);
	} else {
		SetPort(look);
		bodyground(t, 0);
		drawbody(t, 0, 0);
		if ((spellinfo[23] == 9) || (spellinfo[23] == 10)) {
			drawbody(t, TRUE, 0);
			delay(10);
			drawbody(t, 0, 0);
			return;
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
	}
}
