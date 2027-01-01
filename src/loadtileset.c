/* Realmz 6.1.2 -- new_515_seg06.c */

/********************** loadtileset_515 (0xA0050282, 756B) *******************************/
/* Updated in 6.1.2: loads 640x320 tile sheet from PICT (300 + set) in The Family Jewels  */
/* (or scenario resource fork for Custom 1..3) into gthePixels, then loads matching " BD"  */
/* tile definition table (201 x 40 B = 0x1F68 B into tiledef_515[] plus base/alt IDs).     */
short loadtileset_515(short set)
{
	FILE *fp;
	PicHandle pic;
	GWorldPtr gw;
	CGrafPtr oldPort;
	GDHandle oldDev;
	PixMapHandle pm;
	Rect r;
	char path[256];
	Boolean isCustom = FALSE;

	if (set == lastpix) return 0;

	if (set >= 6 && set <= 8) {
		strcpy(path, scenarioname);
		isCustom = TRUE;
	} else {
		strcpy(path, ":Data Files:");
	}
	switch (set) {
	case 0:  strcat(path, "Data P BD"); break;
	case 1:
		flashmessage((StringPtr)"\pOutdated files or scenario. Please udpate.", 50, 50, 0, 5000);
		break;
	case 2:  strcat(path, "Combat Data BD"); break;
	case 3:  strcat(path, "Data SUB BD"); break;
	case 4:  strcat(path, "Data Castle BD"); break;
	case 5:  strcat(path, "Data Desert BD"); break;
	case 6:  strcat(path, "Data Custom 1"); break;
	case 7:  strcat(path, "Data Custom 2"); break;
	case 8:  strcat(path, "Data Custom 3"); break;
	case 9:  strcat(path, "Data Swamp BD"); break;
	case 10: strcat(path, "Data Snow BD"); break;
	}

	pic = GetPicture(300 + set);
	if (pic != 0L) {
		SetRect(&r, 0, 0, 640, 320);
		GetGWorld(&oldPort, &oldDev);
		/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
		 * Copy into gthePixels while gw is still active with black ForeColor /
		 * white BackColor and matching gColorTable; restoring oldPort first
		 * caused Color QuickDraw (SheepShaver / Basilisk / real Macs) to
		 * colorize terrain tiles bright yellow whenever mainwin left
		 * ForeColor(yellowColor) active.
		 */
		if (NewGWorld(&gw, 8, &r, gColorTable, 0L, 0L) == noErr && gw != 0L) {
			SetGWorld(gw, 0L);
			ForeColor(blackColor);
			BackColor(whiteColor);
			pm = gw->portPixMap;
			LockPixels(pm);
			DrawPicture(pic, &(**pic).picFrame);
			ForeColor(blackColor);
			BackColor(whiteColor);
			CopyBits((BitMap *)*pm, (BitMap *)*gthePixels, &r, &r, 0, 0L);
			UnlockPixels(pm);
			SetGWorld(oldPort, oldDev);
			DisposeGWorld(gw);
		} else {
			SetGWorld(oldPort, oldDev);
		}
		/* *** END CHANGES *** */
		ReleaseResource((Handle)pic);
	} else {
		flashmessage((StringPtr)"\pCould not locate required map data.", 50, 50, 0, 5000);
		flashmessage((StringPtr)"\pYou need to update your copy of Realmz.", 50, 50, 0, 5000);
		scratch(412);
	}

	if (isCustom) strcat(path, " BD");
	if ((fp = fopen(path, "rb")) == NULL) {
		flashmessage((StringPtr)"\pCould not locate required map data.", 50, 50, 0, 5000);
		flashmessage((StringPtr)"\pYou need to update your copy of Realmz.", 50, 50, 0, 5000);
		scratch(412);
	} else {
		fread(tiledef_515, 0x1F68L, 1, fp);
		fread(&tile_base_515[set], 2, 1, fp);
		fread(&tile_alt_515[set], 2, 1, fp);
		fclose(fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapTileDefTable(tiledef_515);
		BE_Swap16(&tile_base_515[set]);
		BE_Swap16(&tile_alt_515[set]);
#endif
	}
	lastpix = (char)set;
	return 0;
}
