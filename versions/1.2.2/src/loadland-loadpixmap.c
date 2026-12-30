/* Realmz 1.2.2 -- loadland-loadpixmap.c */

/****************************** loadland (CODE 06 + 0x1784, 212B) ****************************/
/* Load land (:Data Files:CL) or dungeon (:Data Files:CD) level `id` and optional tileset. */
void loadland(id, mode)
long id;
Boolean mode;
{
	FILE *fp;

#ifdef REALMZ_UNIFIED_BUILD
	if (indung) {
		if ((fp = fopen(":Current:CD", "rb")) == NULL) scratch();
	} else {
		if ((fp = fopen(":Current:CL", "rb")) == NULL) scratch();
	}
#else
	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch();
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch();
	}
#endif
	fseek(fp, id * (sizeof(door) + sizeof(field) + sizeof(randlevel)), SEEK_SET);
	fread(door, sizeof(door), 1, fp);
	fread(&field, sizeof(field), 1, fp);
	fread(&randlevel, sizeof(randlevel), 1, fp);
	fclose(fp);
	if (mode) {
		if (!indung) loadpixmap(randlevel.landlook);
		else loadpixmap(1);
	}
}

/****************************** loadpixmap (CODE 06 + 0x1858, 282B) **************************/
/* Load 200KB tile atlas (:Data Files:Data P0..P3) into gthePixels and metadata from Data P BD. */
#ifdef REALMZ_UNIFIED_BUILD
void loadpixmap(id)
short id;
#else
void loadpixmap(short id)
#endif
{
	FILE *fp;

	if (lastpix == id) return;
#ifdef REALMZ_UNIFIED_BUILD
	switch (id) {
		case 0:
			if ((fp = fopen(":Data Files:Data P", "rb")) == NULL) scratch();
			break;
		case 1:
			if ((fp = fopen(":Data Files:Data I1", "rb")) == NULL) scratch();
			break;
		case 2:
			if ((fp = fopen(":Data Files:Data I2", "rb")) == NULL) scratch();
			break;
		case 3:
			if ((fp = fopen(":Data Files:Data SUB", "rb")) == NULL) scratch();
			break;
	}
	fread((**gthePixels).baseAddr, 0x32000L, 1, fp);
	fclose(fp);
	lastpix = id;
	if ((fp = fopen(":Data Files:Data RI", "rb")) == NULL) scratch();
#else
	switch (id) {
		case 0:
			if ((fp = fopen(":Data Files:Data P0", "rb")) == NULL) scratch();
			break;
		case 1:
			if ((fp = fopen(":Data Files:Data P1", "rb")) == NULL) scratch();
			break;
		case 2:
			if ((fp = fopen(":Data Files:Data P2", "rb")) == NULL) scratch();
			break;
		case 3:
			if ((fp = fopen(":Data Files:Data P3", "rb")) == NULL) scratch();
			break;
	}
	fread((**gthePixels).baseAddr, 0x32000L, 1, fp);
	fclose(fp);
	lastpix = id;
	if ((fp = fopen(":Data Files:Data P BD", "rb")) == NULL) scratch();
#endif
	fseek(fp, id * (long)sizeof(mapstats), SEEK_SET);
	fread(&mapstats, sizeof(mapstats), 1, fp);
	fclose(fp);
}
