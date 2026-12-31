/* Realmz 5.1.5 -- updatecontrols.c */

/****************************** updatecontrols (CODE 11 + 0x28E8, 890B) **********************/
/* Redraws active character marker and context-sensitive action buttons (cast/shop/camp/turn) */
/* Changed in 5.1.5: early return on monster turn; c[charup].spec[13] check; 2-arg cancast. */
void updatecontrols(void)
{
	Rect controlrect;
	Boolean tag;

	SetPort(mainwin);
	ForeColor(blackColor);
	DrawPicture(grey, &selectrect);
	if (incombat && q[lightthresh] > 5) return;
	if (incombat) {
		SetRect(&controlrect, 522 + extrax, 366 + extray, 556 + extrax, 405 + extray);
		charselectnew = charup;
		if (!inspell && undead && turnundead_avail && c[charup].spec[13] > 0 && !c[charup].hasturned) {
			pict(181, controlrect);
		} else if (!inspell) {
			EraseRect(&controlrect);
		}
	}
	controlrect.left = 308 + extrax;
	controlrect.right = 358 + extrax;
	controlrect.top = 410 + extray;
	controlrect.bottom = 460 + extray;
	selectrect.top = charselectnew * 50;
	selectrect.bottom = selectrect.top + 50;
	selectrect.left = 321 + extrax;
	selectrect.right = 330 + extrax;
	DrawPicture(marker, &selectrect);
	charselectold = charselectnew;
	if (cancast(charselectnew, 1) && !inspell) pict(162, controlrect);
	else pict(154, controlrect);
	controlrect.left += 50;
	controlrect.right += 50;
	tag = false;
	if (!inspell && checkfortype(charselectnew, 13, 1)) {
		ShowControl(viewspellsbut);
		pict(151, controlrect);
	} else {
		HideControl(viewspellsbut);
		pict(154, controlrect);
	}
	if (!incombat) {
		controlrect.left = 408 + extrax;
		controlrect.right = controlrect.left + 50;
		if (!charnum) pict(154, controlrect);
		controlrect.left = 508 + extrax;
		controlrect.right = 558 + extrax;
		if (incamp) {
			HideControl(shopbut);
			ShowControl(rest);
			pict(157, controlrect);
		} else {
			if (canshop || shopavail) {
				HideControl(rest);
				campavail = false;
				ShowControl(shopbut);
				pict(225, controlrect);
			} else if (templeavail) {
				HideControl(rest);
				ShowControl(shopbut);
				pict(200, controlrect);
			} else {
				HideControl(rest);
				ShowControl(shopbut);
				pict(180, controlrect);
			}
		}
		controlrect.left = 558 + extrax;
		controlrect.right = 608 + extrax;
		if (incamp) {
			if (checkfortype(charselectnew, 13, 1)) {
				ShowControl(overviewbut);
				pict(175, controlrect);
			} else {
				HideControl(overviewbut);
				pict(154, controlrect);
			}
		} else {
			ShowControl(overviewbut);
			pict(195, controlrect);
		}
	}
}
