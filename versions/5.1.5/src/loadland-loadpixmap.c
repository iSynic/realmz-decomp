/* Realmz 5.1.5 -- loadland-loadpixmap.c */

/****************************** NEW_515_seg06_6478 (CODE 06 + 0x6478, 270B) ******************/
/* Fast in-memory item lookup (5.1.5): copies 100B ItemRecord from cached banks & abs(type). */
void NEW_515_seg06_6478(short id)
{
	short bank;

	id = abs(id);
	bank = (id / 200) * 200;
	switch (bank) {
		case 0:
			item = allweapons[id - bank];
			break;
		case 200:
			item = allarmor[id - bank];
			break;
		case 400:
			item = allhelms[id - bank];
			break;
		case 600:
			item = allmagic[id - bank];
			break;
		case 800:
			item = allsupply[id - bank];
			break;
	}
	item.type = abs(item.type);
}

/****************************** loadland (CODE 06 + 0x6682, 278B) ****************************/
/* Load land (:Data Files:CL) or dungeon (:Data Files:CD) level `id` and optional tileset. */
/* Changed in 5.1.5: only loads tileset when !indung (dropped else loadpixmap(1)). */
void loadland(id, mode)
long id;
Boolean mode;
{
	FILE *fp = NULL;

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
	if (mode && !indung) {
		loadpixmap(randlevel.landlook);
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
			if ((fp = fopen(":Data Files:Data P", "rb")) == NULL) scratch(108);
			break;
		case 1:
			if ((fp = fopen(":Data Files:Data I1", "rb")) == NULL) scratch(109);
			break;
		case 2:
			if ((fp = fopen(":Data Files:Data I2", "rb")) == NULL) scratch(110);
			break;
		case 3:
			if ((fp = fopen(":Data Files:Data SUB", "rb")) == NULL) scratch(111);
			break;
		case 4:
			if ((fp = fopen(":Data Files:Data Castle", "rb")) == NULL) scratch(411);
			break;
	}
	fread((**gthePixels).baseAddr, 0x32000L, 1, fp);
	fclose(fp);
	lastpix = id;
	if ((fp = fopen(":Data Files:Data RI", "rb")) == NULL) scratch(112);
	fseek(fp, id * (long)sizeof(mapstats), SEEK_SET);
	fread(&mapstats, sizeof(mapstats), 1, fp);
	fclose(fp);
}
