/* Realmz 3.3 -- flashrange-loaddoor.c */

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
	SetPort(look);
	pict(156, infosmall);
	TextSize(24);
	ForeColor(yellowColor);
	MoveTo(425 + gHOffset, 440 + gVOffset);
	DrawString("\pRange = ");
	ForeColor(whiteColor);
	string(range_val);
}

/****************************** loaddoor (CODE 05 + 0x0988, 150B) ************/
/* Load a 40-byte door/encounter record from :Data Files:CD or :Data Files:CL. */
void loaddoor(long id, short index)
{
	FILE *fp = NULL;

	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch(56);
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch(57);
	}
	fseek(fp, (id * (sizeof(field) + sizeof(door) + sizeof(randlevel))) + (index * sizeof(infodoor)), SEEK_SET);
	fread(&infodoor, sizeof(infodoor), 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapDoorRec(&infodoor);
#endif
}

/********************************** loaddoor2 (CODE 05 + 0x0A1E, 158B) *******/
/* Load encounter macro record from Data ED3 while preserving door location fields. */
void loaddoor2(short id)
{
	FILE *fp = NULL;
	DoorRecord tempdoor;

	getfilename("Data ED3");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(58);
	fseek(fp, id * sizeof(infodoor), SEEK_SET);
	fread(&tempdoor, sizeof(tempdoor), 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapDoorRec(&tempdoor);
#endif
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
#ifdef REALMZ_SDL_BUILD
	BE_SwapDoorRec(&infodoor);
	fwrite(&infodoor, sizeof(infodoor), 1, fp);
	BE_SwapDoorRec(&infodoor);
#else
	fwrite(&infodoor, sizeof(infodoor), 1, fp);
#endif
	fclose(fp);
}
