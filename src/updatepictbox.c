/* Realmz 6.1.2 -- updatepictbox.c */

/****************************** updatepictbox (0xA008067E, 454B) ***********************/
/* Draws character portrait icon plus unconscious/dead/bleeding overlays (2019/2015/177) */
void updatepictbox(mon, mode, flag)
short mon, mode, flag;
{
	short hshift;

	hshift = gHOffset - (short)((unsigned char)inpartyselect_8r1) * gHOffset;
	if ((mon < 0) || (mon > charnum)) return;
	icon.top = mon * 50;
	icon.left = 320 + hshift;
	icon.right = 380 + hshift;
	icon.bottom = icon.top + 50;
	if (!mode) {
		pict(1, icon);
		icon.left += 10;
		InsetRect(&icon, 9, 9);
	} else {
		icon.left += 10;
		InsetRect(&icon, 9, 9);
	}
	if (!flag) plotportrait(c[mon].portrait, icon, c[mon].caste, mon);
	else plotportrait(c[mon].portrait, icon, c[mon].caste, -1);
	if (c[mon].stamina < 1) {
		InsetRect(&icon, -9, -9);
		ploticon3(2019, icon);
		InsetRect(&icon, 9, 9);
		if (c[mon].stamina < -9) ploticon3(2015, icon);
		else if (!c[mon].bleeding && incombat) ploticon3(177, icon);
	}
}
