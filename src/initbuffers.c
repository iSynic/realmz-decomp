/* Realmz 5.1.5 -- initbuffers.c */

/**************************** initbuffers (CODE 02 + 0x3BFA, 700B) ***************************/
/* Changed in 5.1.5: 3 offscreen 8-bit Color QuickDraw PixMaps (640x640 gthePixels, removed gbuff1pm) */
void initbuffers(void)
{
	long unused;
	Rect r;
	register short err;

	r.top = 0;
	r.left = 0;
	r.right = 640;
	r.bottom = 640;
	gMainDevice = GetMainDevice();
	gthePixels = NewPixMap();
	gbuff2pm = NewPixMap();
	gbuff3pm = NewPixMap();
	(**gthePixels).bounds = r;
	(**gthePixels).pixelSize = 8;

	r.top = 0;
	r.left = 0;
	r.right = 320 + gHOffset;
	r.bottom = 320 + gVOffset;
	(**gbuff2pm).bounds = r;
	(**gbuff2pm).pixelSize = 8;
	(**gbuff3pm).bounds = r;
	(**gbuff3pm).pixelSize = 8;

	allocbuffers();

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Use standard 8-bit System CLUT (GetCTable(8)) when the display is in
	 * 16/32-bit direct color (e.g. SheepShaver Thousands/Millions of colors),
	 * where gdPMap->pmTable has no 256-color table.
	 */
#ifndef REALMZ_SDL_BUILD
	if ((**(**gMainDevice).gdPMap).pixelSize != 8 ||
	    (**(**(**gMainDevice).gdPMap).pmTable).ctSize < 255)
	{
		gColorTable = GetCTable(8);
		err = (gColorTable != 0L) ? noErr : memFullErr;
	}
	else
#endif
	{
		gColorTable = (**(**gMainDevice).gdPMap).pmTable;
		err = HandToHand((Handle *)&gColorTable);
	}
	/* *** END CHANGES *** */
	if (err == noErr)
	{
		(**gColorTable).ctFlags = 0;
		for (err = 0; err <= (**gColorTable).ctSize; err++)
			(**gColorTable).ctTable[err].value = err;
		DisposHandle((Handle)(**gthePixels).pmTable);
		(**gthePixels).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff2pm).pmTable);
		(**gbuff2pm).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff3pm).pmTable);
		(**gbuff3pm).pmTable = gColorTable;
	}
	else
		memout();

	(**gthePixels).pixelType = 0;
	(**gthePixels).cmpCount = 1;
	(**gthePixels).cmpSize = 8;
	(**gthePixels).packType = 0;
	(**gthePixels).packSize = 0;
	(**gthePixels).planeBytes = 0;
	(**gthePixels).pmVersion = 0;

	(**gbuff2pm).pixelType = 0;
	(**gbuff2pm).cmpCount = 1;
	(**gbuff2pm).cmpSize = 8;
	(**gbuff2pm).packType = 0;
	(**gbuff2pm).packSize = 0;
	(**gbuff2pm).planeBytes = 0;
	(**gbuff2pm).pmVersion = 0;

	(**gbuff3pm).pixelType = 0;
	(**gbuff3pm).cmpCount = 1;
	(**gbuff3pm).cmpSize = 8;
	(**gbuff3pm).packType = 0;
	(**gbuff3pm).packSize = 0;
	(**gbuff3pm).planeBytes = 0;
	(**gbuff3pm).pmVersion = 0;

	HNoPurge((Handle)gthePixels);
	HNoPurge((Handle)gbuff2pm);
	HNoPurge((Handle)gbuff3pm);
	HLock((Handle)gthePixels);
	HLock((Handle)gbuff2pm);
	HLock((Handle)gbuff3pm);
}
