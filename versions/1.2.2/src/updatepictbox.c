/* Realmz 1.2.2 -- updatepictbox.c */

/****************************** updatepictbox (CODE 11 + 0x1DF0, 308B) ***********************/
/* Draws character portrait icon plus unconscious/dead/bleeding overlays (2019/2015/177) */
void updatepictbox(mon, mode)
char mon, mode;
{
	if (mon > charnum) return;
	icon.top = mon * 50;
	icon.left = 320;
	icon.right = 380;
	icon.bottom = icon.top + 50;
	if (!mode) drawborder(1, icon);
	icon.left += 10;
	InsetRect(&icon, 9, 9);
	ploticon3(c[mon].portrait, icon);
	if (c[mon].stamina < 1) {
		InsetRect(&icon, -9, -9);
		ploticon3(2019, icon);
		InsetRect(&icon, 9, 9);
		if (c[mon].stamina < -9) ploticon3(2015, icon);
		else if (!c[mon].bleeding && incombat) ploticon3(177, icon);
	}
}
