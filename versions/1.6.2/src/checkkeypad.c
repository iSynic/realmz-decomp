/* Realmz 2.0.4 -- checkkeypad.c */

/****************************** checkkeypad (CODE 3 + 0x3690, 972B) **************************/
/* Decode arrow/keypad movement keys and overland action shortcut keys. */
void checkkeypad(void)
{
	deltax = deltay = 0;
	switch (key) {
		case 0x7e1e: deltay = -1; break;
		case 0x5b38: deltay = -1; break;
		case 0x7d1f: deltay = 1; break;
		case 0x5432: deltay = 1; break;
		case 0x7b1c: deltax = -1; break;
		case 0x5634: deltax = -1; break;
		case 0x7c1d: deltax = 1; break;
		case 0x5836: deltax = 1; break;
		case 0x5937: deltax = -1; deltay = -1; break;
		case 0x5c39: deltax = 1; deltay = -1; break;
		case 0x5331: deltax = -1; deltay = 1; break;
		case 0x5533: deltax = 1; deltay = 1; break;
		case 0x240d:
			point.v = charselectnew * 51;
			theControl = charmainbut;
			key = 0;
			break;
	}
	if (!incombat_s) {
		switch (key) {
			case 0x0061:
				if (!inboat) theControl = btn_a3c0;
				break;
			case 0x0173:
				theControl = btn_a3e4;
				break;
			case 0x0468:
				theControl = btn_a3f0;
				break;
			case 0x0567:
				if (!inboat && (incamp || keypad_flag_a947)) theControl = btn_a3ac;
				break;
			case 0x0863:
				theControl = btn_a3cc;
				break;
			case 0x0e65:
				if (!inboat && !incamp && !keypad_flag_a947) theControl = btn_a3ac;
				break;
			case 0x0f72:
				if (inboat == 1) theControl = btn_a3ec;
				break;
			case 0x1174:
				if (keypad_flag_a89f) theControl = btn_a3bc;
				break;
			case 0x2269:
				theControl = btn_a3d0;
				break;
			case 0x256c:
				if (!inspell_s && checkfortype(-1, 1, 1)) theControl = btn_a3e8;
				break;
			case 0x286b:
				if (!inspell_s && checkfortype(-1, 1, 1) && inboat && c[charselectnew].stamina > 0)
					theControl = btn_a3c0;
				break;
			case 0x2e6d:
				theControl = btn_a3c4;
				break;
		}
	}
	if (!incombat_s) {
		if (partyx + lookx + deltax < 0 || partyx + lookx + deltax > 89)
			deltax = deltay = 0;
		if (partyy + looky + deltay < 0 || partyy + looky + deltay > 89)
			deltax = deltay = 0;
	}
	if (deltax || deltay) theControl = movelook;
}
