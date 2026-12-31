/* Realmz 2.0.4 -- fade.c */
/****************************** SetupFade (CODE 11 + 0x0004, 80B) ****************************/
/* Snapshots main GDevice CLUT into gOrigClut and locks both handles for palette fade */
void SetupFade(GDHandle dev)
{
	CTabHandle ct;

	ct = (**(**dev).gdPMap).pmTable;
	gClut = ct;
	gTempHandle = (Handle)ct;
	HandToHand(&gTempHandle);
	gOrigClut = (CTabHandle)gTempHandle;
	HLock((Handle)gClut);
	HLock((Handle)gOrigClut);
}

/****************************** CalcFadeStep (CODE 11 + 0x0054, 114B) ************************/
/* Computes per-step RGB decrements across 255 palette entries */
void CalcFadeStep(short steps, FadeSteps *fs)
{
	short i;

	for (i = 0; i < 255; i++) {
		fs->r[i] = (**gClut).ctTable[i].rgb.red / steps;
		fs->g[i] = (**gClut).ctTable[i].rgb.green / steps;
		fs->b[i] = (**gClut).ctTable[i].rgb.blue / steps;
	}
}

/****************************** FadeOut (CODE 11 + 0x00C6, 184B) *****************************/
/* Steps CLUT entries down to black over N steps (entries 0..126, then FadeBlack) */
void FadeOut(short steps, FadeSteps fs)
{
	short i, s;

	for (s = steps; s >= 0; s--) {
		for (i = 0; i < 127; i++) {
			if ((**gClut).ctTable[i].rgb.red > fs.r[i])
				(**gClut).ctTable[i].rgb.red -= fs.r[i];
			if ((**gClut).ctTable[i].rgb.green > fs.g[i])
				(**gClut).ctTable[i].rgb.green -= fs.g[i];
			if ((**gClut).ctTable[i].rgb.blue > fs.b[i])
				(**gClut).ctTable[i].rgb.blue -= fs.b[i];
		}
		SetEntries(0, 254, (**gClut).ctTable);
	}
	FadeBlack();
}

/****************************** FadeIn (CODE 11 + 0x017E, 216B) ******************************/
/* Steps CLUT entries up from black toward gOrigClut over N steps */
void FadeIn(short steps, FadeSteps fs)
{
	short i, s;

	FadeBlack();
	for (s = 0; s < steps; s++) {
		for (i = 0; i < 255; i++) {
			if ((**gClut).ctTable[i].rgb.red < (**gOrigClut).ctTable[i].rgb.red)
				(**gClut).ctTable[i].rgb.red += fs.r[i];
			if ((**gClut).ctTable[i].rgb.green < (**gOrigClut).ctTable[i].rgb.green)
				(**gClut).ctTable[i].rgb.green += fs.g[i];
			if ((**gClut).ctTable[i].rgb.blue < (**gOrigClut).ctTable[i].rgb.blue)
				(**gClut).ctTable[i].rgb.blue += fs.b[i];
		}
		SetEntries(0, 254, (**gClut).ctTable);
	}
}

/****************************** FadeBlack (CODE 11 + 0x0256, 82B) ****************************/
/* Zeroes all 255 palette entries on the main display */
void FadeBlack(void)
{
	short i;

	for (i = 0; i < 255; i++) {
		(**gClut).ctTable[i].rgb.red = 0;
		(**gClut).ctTable[i].rgb.green = 0;
		(**gClut).ctTable[i].rgb.blue = 0;
	}
	SetEntries(0, 254, (**gClut).ctTable);
}

/****************************** CleanupFade (CODE 11 + 0x02A8, 130B) *************************/
/* Restores original CLUT, refreshes inverse color table, and unlocks handles */
void CleanupFade(void)
{
	short i;

	for (i = 0; i < 255; i++) {
		(**gClut).ctTable[i].rgb.red = (**gOrigClut).ctTable[i].rgb.red;
		(**gClut).ctTable[i].rgb.green = (**gOrigClut).ctTable[i].rgb.green;
		(**gClut).ctTable[i].rgb.blue = (**gOrigClut).ctTable[i].rgb.blue;
	}
	(**gClut).ctSeed = GetCTSeed();
	MakeITable(0L, 0L, 0);
	HUnlock((Handle)gClut);
	HUnlock((Handle)gOrigClut);
}

/****************************** FadeScreen (CODE 11 + 0x032A, 128B) **************************/
/* Full screen fade out (mode 0) or fade in (mode != 0) on the main display */
void FadeScreen(short steps, short mode)
{
	FadeSteps fs;
	GDHandle oldDev, mainDev;

	oldDev = GetGDevice();
	mainDev = GetMainDevice();
	SetGDevice(mainDev);
	SetupFade(mainDev);
	CalcFadeStep(steps, &fs);
	if (mode == 0) FadeOut(steps, fs);
	else FadeIn(steps, fs);
	CleanupFade();
	SetGDevice(oldDev);
	DisposHandle((Handle)gOrigClut);
}
