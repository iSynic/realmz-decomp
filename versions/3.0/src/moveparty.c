/* Realmz 3.3 -- moveparty.c */

/****************************** moveparty (0xA00719A4, 384B) ***************************/
/* Moves the party forward/backward on the overland map and handles moneypool/shops. */
void moveparty(forward)
char forward;
{
	/* Added in 3.3: pre-move hook */
	moveparty_hook();

	if ((moneypool[0] || moneypool[1] || moneypool[2]) && forward) {
		/* Added in 3.3: optionally transfer moneypool into bank/saved pool */
		if (savemoneyflag) {
			bankmoney[0] += moneypool[0];
			bankmoney[1] += moneypool[1];
			bankmoney[2] += moneypool[2];
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
		} else {
			if (question(6)) {
				in();
				swap();
				moneypool[0] = moneypool[1] = moneypool[2] = 0;
				updatemain(0, -1);
				return;
			} else {
				moneypool[0] = moneypool[1] = moneypool[2] = 0;
			}
		}
	}
	savemoneyflag = 0;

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
	/* Added in 3.3: record last movement delta */
	lastdeltax = deltax;
	lastdeltay = deltay;
	centerpict(1);
	SetPort(mainwin);
}
