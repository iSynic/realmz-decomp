/* Realmz 2.0.4 -- flashrange-loaddoor.c */

/***************************************** flashrange (CODE 05 + 0x08A8, 224B) */
/* Compute and display range to a party member or monster in infosmall. */
void flashrange(which, who)
char which;
char who;
{
	short range_val;

	if (which < 9) checkrange(who, pos[which][0], pos[which][1]);
	else checkrange(who, monpos[which - 10][0], monpos[which - 10][1]);

	range_val = currange;
#ifdef REALMZ_UNIFIED_BUILD
	SetPort(mainwin);
#else
	SetPort(look);
#endif
	pict(156, infosmall);
	TextSize(24);
	ForeColor(yellowColor);
	MoveTo(425, 440);
	DrawString("\pRange = ");
	ForeColor(redColor);
	string(range_val);
}

/****************************** loaddoor (CODE 05 + 0x0988, 150B) ************/
/* Load a 40-byte door/encounter record from :Data Files:CD or :Data Files:CL. */
#ifdef REALMZ_UNIFIED_BUILD
void loaddoor(id, index)
long id;
short index;
#else
void loaddoor(long id, short index)
#endif
{
	FILE *fp = NULL;

#ifdef REALMZ_UNIFIED_BUILD
	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch(56);
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch(57);
	}
#else
	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch(56);
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch(57);
	}
#endif
	fseek(fp, (id * (sizeof(field) + sizeof(door) + sizeof(randlevel))) + (index * sizeof(infodoor)), SEEK_SET);
	fread(&infodoor, sizeof(infodoor), 1, fp);
	fclose(fp);
}

/********************************** loaddoor2 (CODE 05 + 0x0A1E, 158B) *******/
/* Load encounter macro record from Data ED3 while preserving door location fields. */
#ifdef REALMZ_UNIFIED_BUILD
void loaddoor2(id)
short id;
#else
void loaddoor2(short id)
#endif
{
	FILE *fp = NULL;
	DoorRecord tempdoor;

	getfilename("Data ED3");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(58);
	fseek(fp, id * sizeof(infodoor), SEEK_SET);
	fread(&tempdoor, sizeof(tempdoor), 1, fp);
	fclose(fp);
	tempdoor.landx = infodoor.landx;
	tempdoor.landy = infodoor.landy;
	tempdoor.percent = infodoor.percent;
	tempdoor.landid = infodoor.landid;
	tempdoor.doorid = infodoor.doorid;
	infodoor = tempdoor;
}

/********************************** savedoor2 (CODE 05 + 0x0ABC, 102B) *******/
/* Write updated infodoor record back to Data ED3. */
void savedoor2(short id)
{
	FILE *fp = NULL;

	getfilename("Data ED3");
	if ((fp = fopen(filename, "r+b")) == NULL) scratch(59);
	fseek(fp, id * sizeof(infodoor), SEEK_SET);
	fwrite(&infodoor, sizeof(infodoor), 1, fp);
	fclose(fp);
}
