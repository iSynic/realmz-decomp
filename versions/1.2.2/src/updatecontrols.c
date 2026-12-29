/* Realmz 1.2.2 -- updatecontrols.c */

/****************************** updatecontrols (CODE 11 + 0x1700, 866B) **********************/
/* Redraws active character marker and context-sensitive action buttons (cast/shop/camp/turn) */
#ifdef REALMZ_UNIFIED_BUILD
void updatecontrols()
#else
void updatecontrols(void)
#endif
{
	Rect controlrect;
	Boolean tag;

	SetPort(mainwin);
	ForeColor(blackColor);
	DrawPicture(grey, &selectrect);
	if (incombat) {
		charselectnew = charup;
		if (!inspell && undead && !c[charup].hasturned) {
			controlrect.left = 526;
			controlrect.right = 559;
			controlrect.top = 333;
			controlrect.bottom = 383;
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
	if (!inspell && c[charselectnew].armor[13]) {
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
		if (canshop || shopavail) {
			campavail = false;
			ShowControl(shopbut);
			pict(225, controlrect);
		} else if (templeavail) {
			ShowControl(shopbut);
			pict(200, controlrect);
		} else {
			HideControl(shopbut);
		}
		if (incamp) {
			ShowControl(rest);
			pict(157, controlrect);
		} else if (!canshop && !shopavail && !templeavail) {
			HideControl(rest);
			pict(154, controlrect);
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
