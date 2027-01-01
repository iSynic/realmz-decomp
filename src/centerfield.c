/* Realmz 5.1.5 -- centerfield.c */

/*************************** centerfield (CODE 3 + 0x0D68, 666B) ****************************/
/* Centers the 11x11 combat viewport on (x, y) and redraws terrain, bodies, and targets */
void centerfield(x, y)
char x, y;
{
	short t, tt;
	char newx, newy;
	short cx, cy, maxx, maxy, vrows, vcols;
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

	/* Dual-resolution combat viewport (800x600: 16x14 @ (7,6); 640x480: 11x11 @ (5,5)) */
	cx = screensize ? 7 : 5;
	cy = screensize ? 6 : 5;
	maxx = screensize ? 75 : 79;
	maxy = screensize ? 77 : 79;
	vrows = screensize ? 14 : 11;
	vcols = screensize ? 16 : 11;

	newx = fieldx + x - cx;
	newy = fieldy + y - cy;

	if (newx < 0) x -= newx;
	if (newy < 0) y -= newy;

	if (newx > maxx) x -= (newx - maxx);
	if (newy > maxy) y -= (newy - maxy);

	fieldx += (x - cx);
	fieldy += (y - cy);

	for (t = 0; t <= charnum; t++) {
		pos[t][0] -= (x - cx);
		pos[t][1] -= (y - cy);
	}

	/* Changed in 3.3: shift all 100 monster positions */
	for (t = 0; t < 100; t++) {
		monpos[t][0] -= (x - cx);
		monpos[t][1] -= (y - cy);
	}

	SetPort(look);
	icon.top = -32;
	icon.bottom = 0;
	ForeColor(blackColor);
	BackColor(whiteColor);

	for (tt = fieldy; (tt < fieldy + vrows) && (tt < 90); tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = fieldx; (t < fieldx + vcols) && (t < 90); t++) {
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
			} else if (tempicon > -1 && tempicon < 110) {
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
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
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
