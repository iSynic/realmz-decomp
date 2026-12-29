/* Realmz 1.2.2 -- moveparty.c */

/****************************** moveparty (0xA00728B0, 286B) ***************************/
/* Moves the party forward/backward on the overland map and handles moneypool/shops. */
void moveparty(forward)
char forward;
{
	long unused;

	if ((moneypool[0] || moneypool[1] || moneypool[2]) && forward) {
		if (question(6)) {
			in();
			swap();
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			updatemain(-1, 0);
			return;
		} else {
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
		}
	}

	if (indung) return;

	if (forward) {
		if (logloaded || templeavail) {
			campavail = TRUE;
			logloaded = inshop = currentlog = intemple = templeavail = FALSE;
			updatecontrols();
		}
		campavail = TRUE;
		logloaded = inshop = currentlog = intemple = templeavail = FALSE;
	}

	lookx += deltax * forward;
	looky += deltay * forward;
	centerpict(1);
	SetPort(mainwin);
}
