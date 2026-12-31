/* Realmz 4.1.2 -- showitems-showspecial.c */

/****************************** showspecial (CODE 9 + 0x34D0, 302B) **************************/
/* Displays a character's non-zero special abilities (STR# 1201) in DLOG 160 */
void showspecial(void)
{
	short count = 1;
	DialogPtr dlg;

	dlg = GetNewDialog(160, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	TextFont(font);
	gCurrent = dlg;
	BackPixPat(backpat);
	ForeColor(yellowColor);
	if (!soundoff) sound(647);
	for (t = 17; t < 31; t++) {
		if (characterl.spec[t - 17]) {
			GetIndString(tempstr, 1201, t - 16);
			/* Added in 4.1.2: skip empty special ability strings */
			if (StringWidth(tempstr)) {
				DialogStr(count + 16, tempstr);
				DialogNum(count++ + 29, characterl.spec[t - 17]);
			}
		}
	}
	SizeWindow(dlg, 300, count * 32, false);
	MoveWindow(dlg, leftshift + 150, topshift + 10, false);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(dlg);
#endif
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &temp);
	sound(141);
	DisposDialog(dlg);
}

/****************************** drawspellfields (CODE 9 + 0x3ACC, 326B) **********************/
/* Renders up to 60 active area-of-effect spell fields using in-memory 7x7 shape masks */
/* Changed in 3.3: 60 spellfields (up from 20) and uses preloaded spellmask[][7][7] array. */
void drawspellfields(void)
{
	short t, sx, sy;
	char x, y;
	Rect r;

	for (t = 0; t < 60; t++) {
		if (spellfield[t].active) {
			sx = spellfield[t].x;
			sy = spellfield[t].y;
			r.top = ((sy - fieldy) * 32) - 32;
			r.bottom = r.top + 32;
			for (y = 0; y < 7; y++) {
				r.top += 32;
				r.bottom += 32;
				r.left = ((sx - fieldx) * 32) - 32;
				r.right = r.left + 32;
				for (x = 0; x < 7; x++) {
					r.left += 32;
					r.right += 32;
					if (spellmask[spellfield[t].shape - 1][y][x]) {
						if (!check_43a(field[sx + x][sy + y], f70e_a, f70f_b)) {
#ifdef REALMZ_UNIFIED_BUILD
							fastplot(spellfield[t].icon, r, 36, 1, 0);
#else
							fastplot(spellfield[t].icon, r, 36, 1);
#endif
						}
					}
				}
			}
		}
	}
}
