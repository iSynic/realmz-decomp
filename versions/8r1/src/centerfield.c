/* Realmz 5.1.5 -- centerfield.c */

/*************************** centerfield (CODE 3 + 0x0D68, 666B) ****************************/
/* Centers the 11x11 combat viewport on (x, y) and redraws terrain, bodies, and targets */
void centerfield(x, y)
char x, y;
{
	short t, tt;
	char newx, newy;
	short tempicon, ten, single;
	char bq[110];

	/* Added in 8r1: delegate to centerpict when not in combat */
	if (!incombat_s) {
		centerpict();
		return;
	}

	SelectWindow(look);
	SetPort(look);

	backrect.left = 0;
	for (t = 0; t < 110; t++) bq[t] = 0;

	/* Changed in 8r1: 16x14 combat viewport centered at (7, 6) */
	newx = fieldx + x - 7;
	newy = fieldy + y - 6;

	if (newx < 0) x -= newx;
	if (newy < 0) y -= newy;

	if (newx > 75) x -= (newx - 75);
	if (newy > 76) y -= (newy - 76);

	fieldx += (x - 7);
	fieldy += (y - 6);

	for (t = 0; t <= charnum; t++) {
		pos[t][0] -= (x - 7);
		pos[t][1] -= (y - 6);
	}

	/* Changed in 3.3: shift all 100 monster positions */
	for (t = 0; t < 100; t++) {
		monpos[t][0] -= (x - 7);
		monpos[t][1] -= (y - 6);
	}

	SetPort(look);
	icon.top = -32;
	icon.bottom = 0;
	ForeColor(blackColor);
	BackColor(whiteColor);

	for (tt = fieldy; tt < fieldy + 14; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = fieldx; t < fieldx + 16; t++) {
			icon.left += 32;
			icon.right += 32;
			tempicon = field[t][tt];
			point.v = tt;
			point.h = t;
			/* Changed in 3.3: terrain tiles stored >= 1000 */
			if (tempicon >= 1000) {
				tempicon -= 1000;
				ten = (tempicon - 1) / 20;
				single = tempicon - (ten * 20) - 1;
				itemRect.top = 32 * ten;
				itemRect.left = 32 * single;
				itemRect.right = itemRect.left + 32;
				itemRect.bottom = itemRect.top + 32;
				CopyBits((BitMap *)*gthePixels, *gbuff1, &itemRect, &icon, 0, 0L);
			} else if (tempicon > -1) {
				bodyground(tempicon, 1);
				bq[tempicon] = 1;
			}
		}
	}

	showque();
	itemRect.top = itemRect.left = -32;
	itemRect.bottom = itemRect.right = 0;
	for (t = 0; t < 110; t++)
		if (bq[t]) drawbody(t, inspell_s, 1);

	/* Added in 3.3: redraw spell targets and blit gbuff1 to look window */
	if (inspell_s) showtargets(1);
	/* Added in 6.1.2: draw range hashmarks via gedge when active combatant is PC */
	if ((q[lightthresh] < 9) && (usehashmarks)) {
		CopyBits(*gbuff1, (BitMap *)*gedge, &backrect, &backrect, 0, 0L);
		showrange(1);
		InsetRect(&backrect, 10, 10);
		CopyBits(*gbuff1, (BitMap *)*gedge, &backrect, &backrect, 0, 0L);
		InsetRect(&backrect, -10, -10);
		CopyBits((BitMap *)*gedge, &look->portBits, &backrect, &backrect, 0, 0L);
	} else {
		CopyBits(*gbuff1, &look->portBits, &backrect, &backrect, 0, 0L);
	}
	SetPort(mainwin);
}
