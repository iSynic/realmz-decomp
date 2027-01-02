/* Realmz 5.1.5 -- checkcomputer.c */
/************************ checkcomputer (CODE 02 + 0x3174, 226B) *************************/
void checkcomputer(void)
{
	short t, tt, count = 0;

	for (t = 0; t < 6; t++) {
		if (gCurCtrl == compbut[t]) {
			buttonrect = (**compbut[t]).contrlRect;
			if (!autocombat[t]) {
				sound(147);
				autocombat[t] = 1;
				updatechar(t, 3);
				downbutton(1);
				if ((incombat33) && (q[up_g] == t))
					gCurCtrl = campbut;
				for (tt = 0; tt <= charnum; tt++)
					if (autocombat[tt]) count++;
			} else {
				sound(139);
				autocombat[t] = 0;
				updatechar(t, 3);
			}
		}
	}
	if (count > charnum) warn(107);
}
