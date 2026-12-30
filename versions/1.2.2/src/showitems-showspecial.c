/* Realmz 1.2.2 -- showitems-showspecial.c */

/****************************** showspecial (CODE 9 + 0x2714, 232B) **************************/
/* Displays a character's non-zero special abilities (STR# 1201) in DLOG 160 */
void showspecial(void)
{
	short count = 1;
	DialogPtr dlg;

	dlg = GetNewDialog(160, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	ForeColor(yellowColor);
	sound(647);
	for (t = 17; t < 31; t++) {
		if (characterl.spec[t - 17]) {
			GetIndString(tempstr, 1201, t - 16);
			DialogStr(count + 16, tempstr);
			DialogNum(count++ + 29, characterl.spec[t - 17]);
		}
	}
	SizeWindow(dlg, 300, count * 32, false);
	MoveWindow(dlg, 150, 30, false);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &temp);
	sound(647);
	DisposDialog(dlg);
}

/****************************** drawspellfields (CODE 9 + 0x27FC, 380B) **********************/
/* Renders all active area-of-effect spell fields using 7x7 shape masks from Data AD */
void drawspellfields(void)
{
	FILE *fp;
	short t, sx, sy;
	char x, y;
	Rect r;
	char mask[7][7];

	if ((fp = fopen(":Data Files:Data AD", "rb")) == NULL) scratch();
	for (t = 0; t < 20; t++) {
		if (spellfield[t].active) {
			fseek(fp, (spellfield[t].shape - 1) * 49L, SEEK_SET);
			fread(mask, 49, 1, fp);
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
					if (mask[y][x]) {
						if (!check_43a(field[sx + x][sy + y], f70e_a, f70f_b)) {
							fastplot(spellfield[t].icon, r, 36, 1);
						}
					}
				}
			}
		}
	}
	fclose(fp);
}
