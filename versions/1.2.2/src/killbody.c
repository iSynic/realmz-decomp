/* Realmz 1.2.2 -- killbody.c */
/****************************** killbody (CODE 06 + 0x0004, 1054B) ***************************/
/* Handle a party member (mon <= 9) or monster (mon > 9) falling unconscious or dying. */
short killbody(mon)
char mon;
{
	Rect iconrect;
	short t, tempstamina;

	if (incombat) {
		if (mon > 9) {
			/********** monster killed in combat **********/
			tempstamina = monster[mon - 10].stamina;
			monster[mon - 10].stamina = 1; /* temporarily positive so center() finds it */
			center(mon);
			monster[mon - 10].stamina = tempstamina;
			size = monster[mon - 10].size;
			iconrect.top = monpos[mon - 10][1] * 32;
			iconrect.left = monpos[mon - 10][0] * 32;
			if (monster[mon - 10].traiter) killmon++;
			monster[mon - 10].traiter = 0;
			monster[mon - 10].movement = 0;
			for (t = 0; t < 40; t++) monster[mon - 10].condition[t] = 0;
		} else {
			/********** party character downed in combat **********/
			temp = c[mon].stamina;
			c[mon].stamina = 1;
			iconrect.top = pos[mon][1] * 32;
			iconrect.left = pos[mon][0] * 32;
			c[mon].stamina = temp;
			size = c[mon].inbattle = 0;
			if (temp > -10) c[mon].bleeding = 1; /* unconscious (-9..0) bleeds out */
			c[mon].position = -1;
			updatelight(mon, 0);
			if (!c[mon].traiter && c[mon].condition[25] < 1) killparty++;
			else if (c[mon].condition[25] < 1) killmon++;
			c[mon].condition[25] = 0; /* clear charmed/summoned flag */
			for (t = 0; t < 40; t++) if (c[mon].condition[t] > 0) c[mon].condition[t] = 0;
		}

		iconrect.bottom = iconrect.top + 32;
		iconrect.right = iconrect.left + 32;
		if (size == 1 || size == 3) iconrect.top -= 32;
		if (size > 1) iconrect.left -= 32;

		SetPort(look);
		iconhand = 0L;
		iconhand = GetCIcon(2015 + size);
		if (iconhand) {
			PlotCIcon(&iconrect, iconhand);
			DisposeCIcon(iconhand);
		}

		for (t = 1; t < 57; t++) if (q[t] == mon) q[t] = -1;
#ifdef REALMZ_UNIFIED_BUILD
		if (mon < 9) {
			if (c[mon].stamina > -10) showresults(mon, -11, 0);
			else showresults(mon, -2, 0);
		} else {
			if (monster[mon - 10].type1) showresults(mon, -14, 0);
			else if (monster[mon - 10].stamina > -10) showresults(mon, -11, 0);
			else showresults(mon, -2, 0);
		}
#else
		if (mon < 9) {
			if (c[mon].stamina > -10) showresults(mon, -11);
			else showresults(mon, -2);
		} else {
			if (monster[mon - 10].type1) showresults(mon, -14);
			else if (monster[mon - 10].stamina > -10) showresults(mon, -11);
			else showresults(mon, -2);
		}
#endif

		bodyground(mon, 0);
		bodyfield(mon);
		if (mon > 9) {
			monster[mon - 10].f6c = 0;
			monster[mon - 10].f70 = 0;
			monster[mon - 10].f6e = 0;
			monster[mon - 10].f72 = 0;
		}
		EraseRect(&spellrect);
	} else {
		if (incombat) spelleffect(mon);
		killparty++;
		sound(132);
		updatecharshort(mon, 1);
		MoveTo(30, 400);
		if (c[mon].stamina < -9) DrawString("\pDeath!");
		else DrawString("\pUnconscious!");
		delay(0);
		if (mon == charselectnew) updatecontrols();
		EraseRect(&textrect);
	}

	if (killparty > charnum) partyloss();
	for (t = 0; t <= charnum; t++) if (c[t].target == mon) c[t].target = -1;
	for (t = 0; t < nummon; t++) if (monster[t].target == mon) monster[t].target = -1;
	return 0;
}
