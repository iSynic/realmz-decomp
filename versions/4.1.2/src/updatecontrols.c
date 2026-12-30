/* Realmz 4.1.2 -- updatecontrols.c */

/****************************** updatecontrols (CODE 11 + 0x536E, 890B) **********************/
/* Redraws active character marker and context-sensitive action buttons (cast/shop/camp/turn) */
void updatecontrols(void)
{
	Rect controlrect;
	Boolean tag;

	SetPort(mainwin);
	ForeColor(blackColor);
	DrawPicture(grey, &selectrect);
	if (incombat) {
		charselectnew = charup;
		/* Changed in 3.3: added turnundead_avail gate */
		if (!inspell && undead && turnundead_avail && !c[charup].hasturned) {
			/* Changed in 3.3: shifted turn-undead button rect */
			controlrect.left = 522;
			controlrect.right = controlrect.left + 34;
			controlrect.top = 366;
			controlrect.bottom = controlrect.top + 39;
			if ((c[charselectnew].caste == 7) || (c[charselectnew].caste == 3 && c[charselectnew].level > 3)) {
				pict(181, controlrect);
			}
		}
	}
	controlrect.left = 308;
	controlrect.right = 358;
	controlrect.top = 410;
	controlrect.bottom = 460;
	selectrect.top = charselectnew * 50;
	selectrect.bottom = selectrect.top + 50;
	selectrect.left = 321;
	selectrect.right = 330;
	DrawPicture(marker, &selectrect);
	charselectold = charselectnew;
	if (cancast(charselectnew) && !inspell) pict(162, controlrect);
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
		controlrect.left = 408;
		controlrect.right = controlrect.left + 50;
		if (!charnum) pict(154, controlrect);
		controlrect.left = 508;
		controlrect.right = 558;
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
		controlrect.left = 558;
		controlrect.right = 608;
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
