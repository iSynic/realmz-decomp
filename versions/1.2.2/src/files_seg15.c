/* Realmz 1.2.2 -- files_seg15.c */

/****************************** setfiletype (CODE 15 + 0x1BA0, 82B) **************************/
/* Sets a file's Mac Finder type and 'RLMZ' creator code */
#ifdef REALMZ_UNIFIED_BUILD
void setfiletype(name, type)
char *name, *type;
#else
void setfiletype(char *name, char *type)
#endif
{
	CtoPstr(name);
	GetFInfo((unsigned char *)name, 0, &gFInfo);
	strcpy((char *)&gFInfo.fdType, type);
	strcpy((char *)&gFInfo.fdCreator, "RLMZ");
	SetFInfo((unsigned char *)name, 0, &gFInfo);
}

/****************************** setfilekind (CODE 15 + 0x1BF2, 184B) *************************/
/* Maps character caste / file kind (1..8) to its 4-char Mac Finder file type */
void setfilekind(name, kind)
char *name;
char kind;
{
	switch (kind) {
		case 0: break;
		case 1: setfiletype(name, "SAVE"); break;
		case 2: setfiletype(name, "CHAR"); break;
		case 3: setfiletype(name, "PART"); break;
		case 4: setfiletype(name, "MAPD"); break;
		case 5: setfiletype(name, "LOGD"); break;
		case 6: setfiletype(name, "ITEM"); break;
		case 7: setfiletype(name, "MONS"); break;
		case 8: setfiletype(name, "SPEL"); break;
	}
}
