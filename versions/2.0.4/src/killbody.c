/* Realmz 2.0.4 -- killbody.c */

/****************************** killbody (CODE 06 + 0x2C9E, 1110B) ***************************/
/* Handle a party member (mon <= 9) or monster (mon > 9) falling unconscious or dying. */
void killbody(short mon)
{
	Rect iconrect;
	short t, tempstamina, escape = 0;

	if (incombat_w) {
		if (mon > 9) {
			/********** monster killed in combat **********/
			tempstamina = monster204[mon - 10].stamina;
			monster204[mon - 10].stamina = 1;
			center(mon);
			monster204[mon - 10].stamina = tempstamina;
			size = monster204[mon - 10].size;
			iconrect.top = monpos[mon - 10][1] * 32;
			iconrect.left = monpos[mon - 10][0] * 32;
			if (monster204[mon - 10].traiter) killmon++;
			monster204[mon - 10].traiter = 0;
			monster204[mon - 10].movement = 0;
			for (t = 0; t < 40; t++) monster204[mon - 10].condition[t] = 0;
		} else {
			/********** party character downed in combat **********/
			temp = c[mon].stamina;
			c[mon].stamina = 1;
			iconrect.top = pos[mon][1] * 32;
			iconrect.left = pos[mon][0] * 32;
			c[mon].stamina = temp;
			size = c[mon].inbattle = 0;
			if (temp > -10) c[mon].bleeding = 1;
			c[mon].position = -1;
			updatelight(mon, 0);
			if (c[mon].traiter) killmon++;
			else if (!c[mon].traiter && c[mon].condition[25] < 1) killparty++;
			c[mon].condition[25] = 0;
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
			if (monster204[mon - 10].type1) showresults(mon, -14, 0);
			else if (monster204[mon - 10].stamina > -10) showresults(mon, -11, 0);
			else showresults(mon, -2, 0);
		}
#else
		if (mon < 9) {
			if (c[mon].stamina > -10) showresults(mon, -11);
			else showresults(mon, -2);
		} else {
			if (monster204[mon - 10].type1) showresults(mon, -14);
			else if (monster204[mon - 10].stamina > -10) showresults(mon, -11);
			else showresults(mon, -2);
		}
#endif

		bodyground(mon, 0);
		bodyfield(mon);
		if (mon > 9) {
			monster204[mon - 10].f6c = 0;
			monster204[mon - 10].f70 = 0;
			monster204[mon - 10].f6e = 0;
			monster204[mon - 10].f72 = 0;
		}
		EraseRect(&spellrect);
	} else {
		if (incombat_w) spelleffect(mon);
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

	if (killparty > charnum) partyloss(0);

	for (t = 0; t <= charnum; t++) {
		if (c[t].position == -1 || c[t].stamina < 1 || c[t].traiter || c[t].condition[25])
			escape++;
	}
	if (escape > charnum) {
		killmon = numenemy;
		for (t = 0; t < 50; t++) {
			monster204[t].traiter = 0;
			monster204[t].stamina = 1;
		}
		booty(2);
		getup(0);
	}

	for (t = 0; t <= charnum; t++) if (c[t].target == mon) c[t].target = -1;
	for (t = 0; t < nummon_w; t++) if (monster204[t].target == mon) monster204[t].target = -1;
}
