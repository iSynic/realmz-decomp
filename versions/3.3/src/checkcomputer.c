/* Realmz 3.3 -- checkcomputer.c */
/************************ checkcomputer (CODE 15 + 0x2090, 208B) *************************/
void checkcomputer(void)
{
	short t, tt, count = 0;

	for (t = 0; t < 6; t++) {
		if (gCurCtrl == compbut[t]) {
			buttonrect = (**compbut[t]).contrlRect;
			sound(141);
			if (!compctrl[t]) {
				compctrl[t] = 1;
				downbutton(1);
				if ((incombat33) && (q[up_g] == t))
					gCurCtrl = campbut;
				for (tt = 0; tt <= charnum; tt++)
					if (compctrl[tt]) count++;
			} else {
				compctrl[t] = 0;
				upbutton(1);
			}
		}
	}
	if (count > charnum) warn(107);
}
