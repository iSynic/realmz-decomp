/* Realmz 3.3 -- loadland-loadpixmap.c */

/****************************** loadland (CODE 06 + 0x4B80, 308B) ****************************/
/* Load land (:Data Files:CL) or dungeon (:Data Files:CD) level `id` and optional tileset. */
/* Changed in 3.3: id > 10 guard + 90x90 landmap block for land levels. */
void loadland(id, mode)
long id;
Boolean mode;
{
	FILE *fp = NULL;

	if (id > 10) stub_seg11_175(8);
	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch(106);
		fseek(fp, id * (sizeof(door) + sizeof(field) + sizeof(randlevel)), SEEK_SET);
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch(107);
		fseek(fp, id * (sizeof(door) + sizeof(field) + sizeof(randlevel) + 0x1FA4L), SEEK_SET);
	}
	fread(door, sizeof(door), 1, fp);
	fread(&field, sizeof(field), 1, fp);
	fread(&randlevel, sizeof(randlevel), 1, fp);
	if (!indung) fread(landmap, 0x1FA4, 1, fp);
	fclose(fp);
	if (mode) {
		if (!indung) loadpixmap(randlevel.landlook);
		else loadpixmap(1);
	}
}

/****************************** loadpixmap (CODE 06 + 0x4CB4, 370B) **************************/
/* Load 200KB tile atlas (:Data Files:Data P0..P4) into gthePixels and metadata from Data P BD. */
/* Changed in 3.3: added case 4 (Data P4, scratch 411). */
short loadpixmap(short id)
{
	FILE *fp = NULL;

	if (lastpix == id) return 0;
	switch (id) {
		case 0:
			if ((fp = fopen(":Data Files:Data P0", "rb")) == NULL) scratch(108);
			break;
		case 1:
			if ((fp = fopen(":Data Files:Data P1", "rb")) == NULL) scratch(109);
			break;
		case 2:
			if ((fp = fopen(":Data Files:Data P2", "rb")) == NULL) scratch(110);
			break;
		case 3:
			if ((fp = fopen(":Data Files:Data P3", "rb")) == NULL) scratch(111);
			break;
		case 4:
			if ((fp = fopen(":Data Files:Data P4", "rb")) == NULL) scratch(411);
			break;
	}
	fread((**gthePixels).baseAddr, 0x32000L, 1, fp);
	fclose(fp);
	lastpix = id;
	if ((fp = fopen(":Data Files:Data P BD", "rb")) == NULL) scratch(112);
	fseek(fp, id * (long)sizeof(mapstats), SEEK_SET);
	fread(&mapstats, sizeof(mapstats), 1, fp);
	fclose(fp);
}
