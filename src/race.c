/* Realmz 5.1.5 -- race.c */
/****************************** plotportrait (CODE 8 + 0x3F56, 972B) *************************/
/* Rewritten in 5.1.5 (NEW_515_seg08_3F56, replaces 4.1.2 3-arg plotportrait & removed pickrace).
 * Draws character portrait cicn (insetting 44px portraits), optional condition status badges
 * (cicns 180..185) when who >= 0, and optional caste name label overlay when showcaste != 0. */
void plotportrait(short id, Rect where, char caste, char who)
{
	short oldfont, oldmode, oldsize;
	Style oldstyle;
	char buf[256];
	Rect saved;
	short skip_badges = 0;
	short badge_a, badge_b, badge_c, badge_d, badge_e, badge_f;

	where.right = where.left + 32;
	where.bottom = where.top + 32;
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if (iconhand && (**iconhand).iconBMap.bounds.bottom == 44)
		InsetRect(&where, -6, -6);
	if (iconhand) {
		PlotCIcon(&where, iconhand);
		DisposCIcon(iconhand);
	}

	if (who > -1) {
		saved = where;
		if (thePort == (GrafPtr)look || thePort == (GrafPtr)mainwin)
			where.left = 574 + gHOffset;
		if (thePort == (GrafPtr)gitems) {
			where.left = 629 + gHOffset;
			where.top += 47;
		} else if (thePort == (GrafPtr)charstat) {
			where.left = 575 + gHOffset;
			where.top += 1;
		} else if (thePort == (GrafPtr)gshop) {
			where.left = saved.left + 245;
			where.top += 39;
		} else if (thePort == (GrafPtr)templewindow) {
			where.left = 631;
			where.top += 20;
		} else if (thePort != (GrafPtr)mainwin) {
			skip_badges = 1;
		}

		where.top += 3;
		where.bottom = where.top + 16;

		badge_a = badge_b = badge_c = badge_d = badge_e = badge_f = 0;
		if (c[who].condition[9] || c[who].condition[28] || c[who].condition[2])
			badge_c = 1;
		if (c[who].condition[25] < 0 || var_3560[who] || c[who].traiter)
			badge_d = 1;
		if (c[who].condition[0] || c[who].condition[2] || c[who].condition[6])
			badge_a = 1;
		if (c[who].condition[1] || c[who].condition[26] || c[who].condition[27])
			badge_b = 1;
		if (c[who].condition[5] || c[who].condition[29] || c[who].condition[39])
			badge_f = 1;
		if (c[who].condition[36] || c[who].condition[37] || c[who].condition[3])
			badge_e = 1;

		if (!skip_badges) {
			if (badge_a) {
				where.left -= 16;
				where.right = where.left + 16;
				ploticon3(180, where);
			}
			if (badge_b) {
				where.left -= 16;
				where.right = where.left + 16;
				ploticon3(183, where);
			}
			if (badge_c) {
				where.left -= 16;
				where.right = where.left + 16;
				ploticon3(181, where);
			}
			if (badge_d) {
				where.left -= 16;
				where.right = where.left + 16;
				ploticon3(182, where);
			}
			if (badge_e) {
				where.left -= 16;
				where.right = where.left + 16;
				ploticon3(185, where);
			}
			if (badge_f) {
				where.left -= 16;
				where.right = where.left + 16;
				ploticon3(184, where);
			}
		}
		where = saved;
	}

	if (showcaste) {
		oldfont = thePort->txFont;
		oldstyle = thePort->txFace;
		oldsize = thePort->txSize;
		oldmode = thePort->txMode;
		MoveTo(where.left, where.bottom - 3);
		TextFont(1);
		TextMode(1);
		TextFace(bold);
		TextSize(10);
		ForeColor(whiteColor);
		GetIndString(tempstr, 131, caste);
		PtoCstr(tempstr);
		strcpy(buf, (char *)tempstr);
		buf[7] = 0;
		CtoPstr(buf);
		temp = StringWidth((StringPtr)buf);
		if (StringWidth((StringPtr)buf) > 46)
			buf[0]--;
		DrawString((StringPtr)buf);
		TextFont(oldfont);
		TextFace(oldstyle);
		TextSize(oldsize);
		TextMode(oldmode);
	}
}

void pickrace(void)
{
	pickrace_515(0);
}
