/* Realmz 6.1.2 -- showque.c */

/****************************** showque (0xA0075098, 378B) *********************************/
/* Renders up to 60 active area-of-effect spell fields onto gbuff using 7x7 shape masks */
void showque(void)
{
	register char x, y;
	short startx, starty, showloop, tile;
	Rect temprect;
	short spellsize;

	for (showloop = 0; showloop < 60; showloop++) {
		if (spellfield[showloop].active) {
			spellsize = spellfield[showloop].shape - 1;
			startx = spellfield[showloop].x;
			starty = spellfield[showloop].y;

			temprect.top = (starty - fieldy) * 32 - 32;
			temprect.bottom = temprect.top + 32;

			for (y = 0; y < 7; y++) {
				temprect.top += 32;
				temprect.bottom += 32;
				temprect.left = (startx - fieldx) * 32 - 32;
				temprect.right = temprect.left + 32;
				for (x = 0; x < 7; x++) {
					temprect.left += 32;
					temprect.right += 32;
					if (spellmask[spellsize][y][x]) {
						tile = field[x + startx][y + starty];
						if (tile > 999) {
							if (!tiledef_515[tile - 1000].solid) {
								fastplot(200 + spellfield[showloop].icon, temprect, 36, 1);
							}
						}
					}
				}
			}
		}
	}
}
