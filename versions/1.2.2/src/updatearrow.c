/* Realmz 1.2.2 -- updatearrow.c */

/****************************** updatearrow (CODE 11 + 0x0AF6, 274B) *************************/
/* Updates 8-way directional color cursor (crsr 138..146) relative to party/active tile */
void updatearrow(short mode)
{
	CCrsrHandle crsr;

	curdir = 0;
	if (mode) {
		if (point.v > looky * 32) curdir += 3;
		if (point.v > looky * 32 + 32) curdir += 3;
		if (point.h > lookx * 32) curdir += 1;
		if (point.h > lookx * 32 + 32) curdir += 1;
	} else {
		if (point.v > pos[charup][1] * 32) curdir += 3;
		if (point.v > pos[charup][1] * 32 + 32) curdir += 3;
		if (point.h > pos[charup][0] * 32) curdir += 1;
		if (point.h > pos[charup][0] * 32 + 32) curdir += 1;
	}
	if (curdir != lastdir) {
		crsr = GetCCursor(138 + curdir);
		SetCCursor(crsr);
		DisposCCursor(crsr);
		lastdir = curdir;
	}
}
