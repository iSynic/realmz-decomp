/* Realmz 3.3 -- fastplot.c */
/********************************* fastplot (CODE 05 + 0x17C4, 344B) *********/
/* Changed in 3.3: added 5th param (set) for second tile sheet and >999 wrap. */
short fastplot(id, destrect, mode, where, set)
short id;
Rect destrect;
char mode;
char where;
char set;
{
	if (id < 0) return (0);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (id > 999) id -= 1000;
	tempid = (id - 1) / 20;
	temp = id - (tempid * 20) - 1;
	itemRect.top = 32 * tempid;
	itemRect.left = 32 * temp;
	itemRect.right = itemRect.left + 32;
	itemRect.bottom = itemRect.top + 32;

	switch (set) {
	case 0:
		if (!where) {
			CopyBits((BitMap *)*gthePixels, &look->portBits, &itemRect, &destrect, mode, 0L);
		} else if (where == 1) {
			CopyBits((BitMap *)*gthePixels, *gbuff, &itemRect, &destrect, mode, 0L);
		}
		break;
	case 1:
		if (!where) {
			CopyBits((BitMap *)*gthePixels2, &look->portBits, &itemRect, &destrect, mode, 0L);
		} else if (where == 1) {
			CopyBits((BitMap *)*gthePixels2, *gbuff, &itemRect, &destrect, mode, 0L);
		}
		break;
	}
}
