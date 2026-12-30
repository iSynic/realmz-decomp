/* Realmz 3.3 -- centerfield.c */

/*************************** centerfield (CODE 3 + 0x26C2, 750B) ****************************/
/* Centers the 11x11 combat viewport on (x, y) and redraws terrain, bodies, and targets */
void centerfield(x, y)
char x, y;
{
	short t, tt;
	char newx, newy;
	short tempicon, ten, single;
	char bq[110];

	SelectWindow(look);
	SetPort(look);
	/* Added in 3.3: skip recentering for off-screen monsters in fast combat mode */
	if (q[lightthresh] > 9 && fastcombat_flag) {
		if (!inwindow(q[lightthresh]) && combat_drawn_flag) {
			SetPort(mainwin);
			return;
		}
		x = y = 5;
		combat_drawn_flag = 1;
	}

	backrect.left = 0;
	for (t = 0; t < 110; t++) bq[t] = 0;

	newx = fieldx + x - 5;
	newy = fieldy + y - 5;

	if (newx < 0) x -= newx;
	if (newy < 0) y -= newy;

	if (newx > 79) x -= (newx - 79);
	if (newy > 79) y -= (newy - 79);

	fieldx += (x - 5);
	fieldy += (y - 5);

	for (t = 0; t <= charnum; t++) {
		pos[t][0] -= (x - 5);
		pos[t][1] -= (y - 5);
	}

	/* Changed in 3.3: shift all 100 monster positions */
	for (t = 0; t < 100; t++) {
		monpos[t][0] -= (x - 5);
		monpos[t][1] -= (y - 5);
	}

	SetPort(look);
	icon.top = -32;
	icon.bottom = 0;
	ForeColor(blackColor);
	BackColor(whiteColor);

	for (tt = fieldy; tt < fieldy + 11; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = fieldx; t < fieldx + 11; t++) {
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
		if (bq[t]) drawbody(t, 0, 1);

	/* Added in 3.3: redraw spell targets and blit gbuff1 to look window */
	if (inspell_s) showtargets(1);
	CopyBits(*gbuff1, &look->portBits, &backrect, &backrect, 0, 0L);
	SetPort(mainwin);
}
