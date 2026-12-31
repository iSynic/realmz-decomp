/* Realmz 5.1.5 -- killbody.c */
/****************************** killbody (CODE 06 + 0x4558, 1782B) ***************************/
/* Handle a party member (mon <= 9) or monster (mon > 9) falling unconscious or dying. */
/* Changed in 3.3: takes defer_idx for monster death events, queues nested death events, draws pict 207. */
void killbody(short mon, short defer_idx)
{
	short save_a[8];
	short save_b[8];
	Rect iconrect;
	short tempstamina;
	short t, escape;

	escape = 0;

	if (incombat_w) {
		if (!defer_idx) {
			if (mon > 9) {
				/********** monster killed in combat **********/
				tempstamina = monster33[mon - 10].stamina;
				monster33[mon - 10].stamina = 1;
				center(mon);
				monster33[mon - 10].stamina = tempstamina;
				size = monster33[mon - 10].size;
				iconrect.top = monpos[mon - 10][1] * 32;
				iconrect.left = monpos[mon - 10][0] * 32;
				if (monster33[mon - 10].traiter) killmon++;
				monster33[mon - 10].movement = 0;
				for (t = 0; t < 40; t++) monster33[mon - 10].condition[t] = 0;
			} else {
				/********** party character downed in combat **********/
				/* Added in 6.1.2: bounds check party index */
				if (mon < 0 || mon > charnum) return;
				temp = c[mon].stamina;
				c[mon].stamina = 1;
				iconrect.top = pos[mon][1] * 32;
				iconrect.left = pos[mon][0] * 32;
				c[mon].stamina = temp;
				char_extra6[mon] = 0;
				size = c[mon].inbattle = 0;
				/* Added in 5.1.5: track career deaths / unconscious counts */
				if (temp < -9) {
					c[mon].stat_deaths++;
				} else {
					c[mon].bleeding = 1;
					c[mon].stat_unconscious++;
				}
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

			/* Changed in 3.3: queue size expanded from 57 to 110 */
			for (t = 1; t < 110; t++) if (q[t] == mon) q[t] = -1;
#ifdef REALMZ_UNIFIED_BUILD
			if (mon < 9) {
				if (c[mon].stamina > -10) showresults(mon, -11, 0);
				else showresults(mon, -2, 0);
			} else {
				if (monster33[mon - 10].type1) showresults(mon, -14, 0);
				else if (monster33[mon - 10].stamina > -10) showresults(mon, -11, 0);
				else showresults(mon, -2, 0);
#else
			if (mon < 9) {
				if (c[mon].stamina > -10) showresults(mon, -11);
				else showresults(mon, -2);
			} else {
				if (monster33[mon - 10].type1) showresults(mon, -14);
				else if (monster33[mon - 10].stamina > -10) showresults(mon, -11);
				else showresults(mon, -2);
#endif

				/* Added in 3.3: monster death-event trigger / queue */
				if (monster33[mon - 10].deathevent) {
					if (!indeathevent && !inspell_w) goto dodeathevent;
					deathq[deathq_count].pict = monster33[mon - 10].pict;
					deathq[deathq_count].traiter = monster33[mon - 10].traiter;
					deathq[deathq_count].monnum = mon - 10;
					deathq[deathq_count].eventid = monster33[mon - 10].deathevent;
					deathq[deathq_count].x = fieldx + monpos[mon - 10][0];
					deathq[deathq_count].y = fieldy + monpos[mon - 10][1];
					deathq_count++;
				}
			}

			bodyground(mon, 0);
			bodyfield(mon);
		} else {
		dodeathevent:
			/* Added in 3.3: execute monster death event */
			indeathevent = 1;
			for (t = 0; t < 8; t++) {
				save_a[t] = saved_a[t];
				save_b[t] = saved_b[t];
			}
			if (!defer_idx) {
				loaddoor2(monster33[mon - 10].deathevent);
				bodyground(mon, 0);
				bodyfield(mon);
				deathq_mon = mon - 10;
				newland(0, 0, 0, 0, -1, monster33[mon - 10].deathevent, mon);
				deathq_mon = 0;
			} else {
				loaddoor2(deathq[defer_idx - 1].eventid);
				if (deathq[defer_idx - 1].monnum != 0)
					deathq_mon = deathq[defer_idx - 1].monnum;
				newland(0, 0, 0, 0, -1, deathq[defer_idx - 1].eventid, -defer_idx);
			}
			monster33[mon - 10].traiter = 0;
			if (q[q_idx] != -1) combatupdate2(q[q_idx]);
			for (t = 0; t < 8; t++) {
				saved_a[t] = save_a[t];
				saved_b[t] = save_b[t];
			}
			deathq_flag = 0;
			indeathevent = 0;
		}
		pict(207, spellrect);
	} else {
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

	if (incombat_w) {
		if (!defer_idx) {
			for (t = 0; t <= charnum; t++) {
				if (c[t].position == -1 || c[t].stamina < 1 || c[t].traiter || c[t].condition[25] < 0)
					escape++;
			}
			if (escape > charnum) {
				killmon = numenemy;
				party_fled = 1;
				getup(0);
			}
		}
		for (escape = 0; escape <= charnum; escape++) if (c[escape].target == mon) c[escape].target = -1;
		for (escape = 0; escape < nummon_w; escape++) if (monster33[escape].target == mon) monster33[escape].target = -1;
	}
}
