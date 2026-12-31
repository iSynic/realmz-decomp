/* Realmz 3.3 -- drawquickslot.c */

/************************** drawquickslot (CODE 3 + 0x1C88, 120B) ***************************/
/* Added in 3.3: draws the active column cursor indicator icon in the castspell dialog.      */
void drawquickslot(short offset)
{
	GetDItem(spellwindow, quickmode + 46, &itemType, &itemHandle, &quickrect);
	quickrect.bottom = quickrect.top + 18;
	quickrect.right = quickrect.left + 18;
	if (quickmode == 1) OffsetRect(&quickrect, 87, 0);
	ploticon3(offset + 155, quickrect);
}
