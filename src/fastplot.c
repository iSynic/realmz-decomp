/* Realmz 5.1.5 -- fastplot.c */
/********************************* fastplot (CODE 05 + 0x12D6, 232B) *********/
/* Changed in 5.1.5: removed 5th param (set / gthePixels2); always draws from gthePixels. */
short fastplot(id, destrect, mode, where)
short id;
Rect destrect;
char mode;
char where;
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

	if (!where) {
		CopyBits((BitMap *)*gthePixels, &look->portBits, &itemRect, &destrect, mode, 0L);
	} else if (where == 1) {
		CopyBits((BitMap *)*gthePixels, *gbuff, &itemRect, &destrect, mode, 0L);
	}
}
