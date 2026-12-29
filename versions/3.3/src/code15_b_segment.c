/*
 * Realmz 3.3 -- CODE 15 Part B1 (0xA00F2090..0xA00F2615).
 *
 * checkcomputer, cansee, cansee2.
 */

#include "realmz_globals.h"

extern short incombat33;
extern ControlHandle gCurCtrl;
extern ControlHandle campbut;
extern ControlHandle compbut[6];
extern char compctrl[6];
extern char up_g;
extern unsigned char mapstats2[22][2];
extern char site_buf[10][10];

extern void sound(short id);
extern void downbutton(short flag);
extern void upbutton(short flag);
extern void warn(short id);
extern short twixt(short val, short lo, short hi);

void checkcomputer(void);
short cansee(short fromx, short fromy, short tox, short toy);
void cansee2(short fromx, short fromy);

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

/**************************** cansee (CODE 15 + 0x2160, 614B) ****************************/
short cansee(short fromx, short fromy, short tox, short toy)
{
	register short t;
	short newhit;
	Rect orig, dest;
	float deltx, delty, stepx, stepy, partx, party, steps;

	orig.top = fromy * 32;
	orig.left = fromx * 32;

	dest.top = toy * 32;
	dest.left = tox * 32;

	deltx = dest.left - orig.left;
	delty = dest.top - orig.top;

	steps = delayspeed + 128;
	stepx = deltx / steps;
	stepy = delty / steps;

	partx = orig.left;
	party = orig.top;

	for (t = 0; t < 128; t++) {
		newhit = field[fieldx + (orig.left + 16) / 32][fieldy + (orig.top + 16) / 32];
		if (twixt(newhit - 1000, mapstats2[12][0], mapstats2[12][1]))
			return 0;

		party += stepy;
		partx += stepx;

		orig.top = party;
		orig.left = partx;
	}
	return 1;
}

/*************************** cansee2 (CODE 15 + 0x23C6, 592B) ****************************/
void cansee2(short fromx, short fromy)
{
	short t, tt, curx, cury, dx, dy, hit;

	for (dy = -1; dy < 2; dy += 2) {
		for (t = 0; t < 10; t++) {
			cury = fromy;
			curx = fromx;
			if (t < 5) dx = -1;
			else if (t < 6) dx = 0;
			else dx = 1;

			for (tt = 0; tt < 6; tt++) {
				if (curx == t) dx = 0;
				hit = field[lookx + curx][looky + cury];
				if (hit > 999) {
					hit -= 1000;
					if (hit > 999) hit -= 1000;
					if (hit > 999) hit -= 1000;
				}
				if (!partycondition[4]) {
					if ((hit <= (short)mapstats2[6][1]) ||
						(twixt(hit, mapstats2[2][0], mapstats2[2][1]))) {
						if ((tt != 0) && (hit > -1)) tt = 10;
					}
				}
				site_buf[lookx + curx][looky + cury] = 1;
				curx += dx;
				cury += dy;
			}
		}
	}

	for (dx = -1; dx < 2; dx += 2) {
		for (t = 0; t < 10; t++) {
			cury = fromy;
			curx = fromx;
			if (t < 5) dy = -1;
			else if (t < 6) dy = 0;
			else dy = 1;

			for (tt = 0; tt < 6; tt++) {
				if (cury == t) dy = 0;
				hit = field[lookx + curx][looky + cury];
				if (hit > 999) {
					hit -= 1000;
					if (hit > 999) hit -= 1000;
					if (hit > 999) hit -= 1000;
				}
				if (!partycondition[4]) {
					if ((hit <= (short)mapstats2[6][1]) ||
						(twixt(hit, mapstats2[2][0], mapstats2[2][1]))) {
						if ((tt != 0) && (hit > -1)) tt = 10;
					}
				}
				site_buf[lookx + curx][looky + cury] = 1;
				curx += dx;
				cury += dy;
			}
		}
	}
}
