/* Realmz 1.2.2 -- checkkeypad.c */
/****************************** checkkeypad (CODE 3 + 0x147A, 418B) **************************/
/* Decode arrow/keypad movement keys, 'c' center-map, and Return character-select shortcut. */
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
		case 0x0863:
			if (!incombat) {
				centerpict();
				key = 0;
			}
			break;
		case 0x240d:
			point.v = charselectnew * 51;
			theControl = charmainbut;
			key = 0;
			break;
	}
	if (deltax || deltay) theControl = movelook;
}
