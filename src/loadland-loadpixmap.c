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
#ifdef REALMZ_SDL_BUILD
	BE_SwapDoorArray(door, 100);
	BE_SwapShorts(&field, 90 * 90);
	BE_SwapRandLevelRec(&randlevel);
#endif
	if (mode && !indung) {
		loadpixmap(randlevel.landlook);
	}
}

/****************************** loadpixmap (0xA0050282, 756B) ********************************/
/* Updated in 6.1.2: supports all 11 tilesets (0..10) including Custom 1..3, Swamp, Snow. */
short loadpixmap(short id)
{
	if (lastpix == id) return 0;
	return loadtileset_515(id);
}
