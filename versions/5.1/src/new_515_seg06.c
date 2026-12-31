/* Realmz 5.1.5 -- new_515_seg06.c */

/********************** loadtileset_515 (CODE 06 + 0x6798, 570B) ***********************/
/* Loads 640x320 tile graphic sheet (0x32000 B) and matching " BD" tile definition table */
/* (201 x 40 B = 0x1F68 B into tiledef_515[] plus base/alt tile IDs) for tileset `set`.  */
short loadtileset_515(short set)
{
	FILE *fp;
	char path[256];

	if (set == lastpix) return 0;

	strcpy(path, ":Data Files:");
	switch (set) {
	case 0:  strcat(path, "Data P"); break;
	case 1:
		flashmessage((StringPtr)"\pOutdated files or scenario. Please udpate.", 50, 50, 0, 5000);
		break;
	case 2:  strcat(path, "Combat Data"); break;
	case 3:  strcat(path, "Data SUB"); break;
	case 4:  strcat(path, "Data Castle"); break;
	case 5:  strcat(path, "Data Desert"); break;
	case 6:  strcat(path, "Data Custom 1"); break;
	case 7:  strcat(path, "Data Custom 2"); break;
	case 8:  strcat(path, "Data Custom 3"); break;
	case 9:  strcat(path, "Data Swamp"); break;
	case 10: strcat(path, "Data Snow"); break;
	}

	if ((fp = fopen(path, "rb")) == NULL) {
		flashmessage((StringPtr)"\pCould not locate required map graphics.", 50, 50, 0, 5000);
		scratch(0);
	} else {
		fread((*(BitMap *)*gthePixels).baseAddr, 0x32000L, 1, fp);
		fclose(fp);
	}

	lastpix = (char)set;
	strcat(path, " BD");
	if ((fp = fopen(path, "rb")) == NULL) {
		flashmessage((StringPtr)"\pCould not locate required map data.", 50, 50, 0, 5000);
		flashmessage((StringPtr)"\pYou need to update your copy of Realmz.", 50, 50, 0, 5000);
		scratch(0);
	}
	fread(tiledef_515, 0x1F68L, 1, fp);
	fread(&tile_base_515[set], 2, 1, fp);
	fread(&tile_alt_515[set], 2, 1, fp);
	return (short)fclose(fp);
}
