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
		SetRect(&controlrect, 522 + gHOffset, 366 + gVOffset, 556 + gHOffset, 405 + gVOffset);
		charselectnew = charup;
		if (!inspell && undead && turnundead_avail && c[charup].spec[13] > 0 && !c[charup].hasturned) {
			pict(181, controlrect);
		} else if (!inspell) {
			EraseRect(&controlrect);
		}
	}
	controlrect.left = 308 + gHOffset;
	controlrect.right = 358 + gHOffset;
	controlrect.top = 410 + gVOffset;
	controlrect.bottom = 460 + gVOffset;
	selectrect.top = charselectnew * 50;
	selectrect.bottom = selectrect.top + 50;
	selectrect.left = 321 + gHOffset;
	selectrect.right = 330 + gHOffset;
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
		controlrect.left = 408 + gHOffset;
		controlrect.right = controlrect.left + 50;
		if (!charnum) pict(154, controlrect);
		controlrect.left = 508 + gHOffset;
		controlrect.right = 558 + gHOffset;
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
		controlrect.left = 558 + gHOffset;
		controlrect.right = 608 + gHOffset;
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
