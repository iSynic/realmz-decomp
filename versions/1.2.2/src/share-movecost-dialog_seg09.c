/* Realmz 1.2.2 -- share-movecost-dialog_seg09.c */

/****************************** Rand (CODE 9 + 0x14A6, 56B) **********************************/
/* Returns a uniform random integer in [1, range] using QuickDraw Random() */
short Rand(register short range)
{
	long rawResult;

	rawResult = Random();
	if (rawResult < 0) rawResult *= -1;
	return(1 + (rawResult * range) / 32768);
}

/****************************** DialogNumLong (CODE 9 + 0x14DE, 78B) *************************/
/* Formats a 32-bit integer into a dialog text item in gCurrent */
void DialogNumLong(register short item, register long val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogNum (CODE 9 + 0x152C, 80B) *****************************/
/* Formats a 16-bit integer into a dialog text item in gCurrent */
void DialogNum(register short item, register short val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogStr (CODE 9 + 0x157C, 50B) *****************************/
/* Writes a Pascal string into a dialog text item in gCurrent */
#ifdef REALMZ_UNIFIED_BUILD
void DialogStr(item, str)
short item;
Str255 str;
#else
void DialogStr(short item, Str255 str)
#endif
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, str);
}

/****************************** seg09_15ae (CODE 9 + 0x15AE, 226B) ***************************/
/* Tallies ranged/line-of-sight obstruction weight for target tile */
short seg09_15ae(short who)
{
	char cnt = 0;

	if (check_43a(who, f712_a, f712_b)) cnt++;
	if (check_43a(who, f714_a, f714_b)) cnt++;
	if (check_43a(who, f716_a, f716_b)) cnt++;
	if (check_43a(who, f718_a, f718_b)) cnt += 2;
	if (check_43a(who, f71a_a, f71a_b + f721_off)) cnt++;
	if (flag_e74c) cnt++;
	if (flag_e74d) cnt++;
	return cnt;
}

/****************************** scatter (CODE 9 + 0x1690, 410B) ******************************/
/* Randomizes missed missile/spell scatter offset (flag_e74c, flag_e74d) around target */
void scatter(x, y, who)
char x, y, who;
{
	char tx, ty, dx, dy;
	short r;

	if (who < 9) {
		tx = pos[who][0];
		ty = pos[who][1];
	} else {
		tx = monpos[who - 10][0];
		ty = monpos[who - 10][1];
	}
	dx = abs(tx - x);
	dy = abs(ty - y);
	if (dx > dy) {
		if (flag_e74d) {
			if (Rand(2) == 1) {
				flag_e74d = 0;
				return;
			}
		}
		flag_e74d = -1;
		r = Rand(3);
		if (r == 1) flag_e74d = 1;
		if (r == 2) flag_e74d = 0;
		r = Rand(3);
		if (r == 1) flag_e74c = -1;
		if (r == 2) flag_e74c = 1;
		if ((r == 3) && (flag_e74d)) {
			flag_e74c = 0;
			return;
		}
		flag_e74c = 1;
		if (Rand(2) == 1) flag_e74c = -flag_e74c;
	} else {
		if (flag_e74c) {
			flag_e74c = 0;
			return;
		}
		flag_e74c = -1;
		r = Rand(3);
		if (r == 1) flag_e74c = 1;
		if (r == 2) flag_e74c = 0;
		r = Rand(3);
		if (r == 1) flag_e74d = -1;
		if (r == 2) flag_e74d = 1;
		if (r == 3) flag_e74d = 0;
	}
}
