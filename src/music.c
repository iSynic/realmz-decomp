/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
 * Realmz 8.0.7 (8r1) removed PlayerPRO music on PPC; this file restores full
 * PlayerPRO 5 / MADH + Plugs/ playback for 68k, plus a 22.05/44.1 kHz rate
 * preference (pref_hq_audio) and MADStopDriver() before re-attaching tracks.
 */

static void DoCorrectBugMADRepeat(void)
{
	if (MADDriver != 0L) {
		MADDriver->DriverSettings.repeatMusic = TRUE;
	}
}

/****************************** music (PlayerPRO 5 / MADH) *********************************/
void music(short mode, short song)
{
	char mtype[8];
	char path[256];
	Str255 songname;
	Str255 menuLabel;
	char *baseName;
	char *p;
	FILE *mfp;
	long fullT, curT, pos, scaled, maxv;
	OSErr err;
	short idx;

	if (nomusic) return;

	/* mode == 0: one-time PlayerPRO 5 library + driver init (from ToolBoxInit) */
	if (mode == 0) {
		if (MADDriver != 0L) return;
		MADGetBestDriver(&gMADInit);
		if (!pref_hq_audio && gMADInit.outPutRate > 0x56220000UL)
			gMADInit.outPutRate = 0x56220000UL; /* 22.05 kHz */
		if (pref_mono_audio)
			gMADInit.outPutMode = P5_OUT_MONO;
		gMADInit.repeatMusic = TRUE;
		gMADInit.MicroDelaySize = 0;
		gMADInit.Reverb = FALSE;
		gMADInit.surround = FALSE;
		err = MADInitLibrary("Plugs", FALSE);
		if (err != noErr) {
			nomusic = TRUE;
			nodispose = TRUE;
			SetItem(musicmenu, 5, "\pMusic Init Failed");
			return;
		}
		err = MADCreateDriver(&gMADInit, &MADDriver);
		if (err != noErr || MADDriver == 0L) {
			MADDisposeLibrary();
			nomusic = TRUE;
			nodispose = TRUE;
			SetItem(musicmenu, 5, "\pMusic Driver Failed");
			return;
		}
		if (musicvol < 0) musicvol = 0;
		if (musicvol > 7) musicvol = 7;
		MADDriver->VolGlobal = musicvol * 9;
		DoCorrectBugMADRepeat();
		musicloaded = FALSE;
		musicplaying = FALSE;
		currentplay = -1;
		nodispose = FALSE;
		return;
	}

	if (nodispose || MADDriver == 0L) return;

	/* mode == -1: stop/pause current music */
	if (mode == -1) {
		if (musicplaying) {
			if (currentplay >= 1 && currentplay <= 20) {
				MADGetMusicStatus(MADDriver, &fullT, &curT);
				musicpostionsave[currentplay - 1] = curT;
			}
			MADStopMusic(MADDriver);
			MADStopDriver(MADDriver);
			musicplaying = FALSE;
		}
		return;
	}

	/* mode == -3: live driver re-init for 22/44 kHz or Mono/Stereo toggle */
	if (mode == -3) {
		short was_playing = musicplaying;
		short saved_song = currentplay;
		long saved_pos = 0L;
		long saved_full = 0L;

		if (musicplaying) {
			MADGetMusicStatus(MADDriver, &saved_full, &saved_pos);
			MADStopMusic(MADDriver);
			MADStopDriver(MADDriver);
			musicplaying = FALSE;
		}
		MADDisposeDriver(MADDriver);
		MADDriver = 0L;

		MADGetBestDriver(&gMADInit);
		if (!pref_hq_audio && gMADInit.outPutRate > 0x56220000UL)
			gMADInit.outPutRate = 0x56220000UL;
		if (pref_mono_audio)
			gMADInit.outPutMode = P5_OUT_MONO;
		gMADInit.repeatMusic = TRUE;
		gMADInit.MicroDelaySize = 0;
		gMADInit.Reverb = FALSE;
		gMADInit.surround = FALSE;

		err = MADCreateDriver(&gMADInit, &MADDriver);
		if (err != noErr || MADDriver == 0L) {
			nomusic = TRUE;
			nodispose = TRUE;
			SetItem(musicmenu, 5, "\pMusic Driver Failed");
			return;
		}
		MADDriver->VolGlobal = (musicvol >= 0 && musicvol <= 7) ? (musicvol * 9) : 63;
		DoCorrectBugMADRepeat();

		if (musicloaded && musicfile != 0L) {
			MADAttachDriverToMusic(MADDriver, musicfile);
			if (was_playing && !Stopmusic) {
				if (MADStartDriver(MADDriver) == noErr) {
					if (saved_full > 0L && saved_pos > 0L && saved_pos < saved_full) {
						scaled = (saved_full > 1000L) ? (saved_pos / (saved_full / 1000L)) : saved_pos;
						maxv   = (saved_full > 1000L) ? 1000L : saved_full;
						if (scaled > 0L && scaled < maxv)
							MADSetMusicStatus(MADDriver, 0L, maxv, scaled);
					}
					MADPlayMusic(MADDriver);
					musicplaying = TRUE;
					currentplay = saved_song;
				}
			}
		}
		return;
	}

	/* mode == -2 (or >0): switch to / play track `song` (1..17) */
	if (song < 1 || song > 17) return;
	idx = song - 1;

	/* Save current track position if switching tracks */
	if (musicplaying && currentplay >= 1 && currentplay <= 20) {
		MADGetMusicStatus(MADDriver, &fullT, &curT);
		musicpostionsave[currentplay - 1] = curT;
	}

	/* Globally paused or this track toggled off in Music menu */
	if (Stopmusic || musictoggle[idx] == 0) {
		if (musicplaying) {
			MADStopMusic(MADDriver);
			MADStopDriver(MADDriver);
			musicplaying = FALSE;
		}
		if (musicloaded && musicfile != 0L) {
			MADDisposeMusic(&musicfile);
			musicfile = 0L;
			musicloaded = FALSE;
		}
		currentplay = song;
		SetItem(musicmenu, 5, "\pNo Music Selected");
		return;
	}

	/* Already playing this exact track */
	if (musicplaying && currentplay == song && musicloaded) {
		return;
	}

	/* Resolve track file path from STR# 140 (or active scenario for Custom 1..3) */
	if (song < 15) {
		GetIndString(songname, 140, song);
		PtoCstr(songname);
		if (songname[0] == '\0') return;
		strcpy(path, (char *)songname);
	} else if (song == 15) {
		makepath("Custom 1 Music");
		strcpy(path, filename);
	} else if (song == 16) {
		makepath("Custom 2 Music");
		strcpy(path, filename);
	} else {
		makepath("Custom 3 Music");
		strcpy(path, filename);
	}

	/* Verify track file exists before stopping current track */
	mfp = fopen(path, "rb");
	if (!mfp) return;
	fclose(mfp);

	/* Stop & dispose previous track */
	if (musicplaying) {
		MADStopMusic(MADDriver);
		MADStopDriver(MADDriver);
		musicplaying = FALSE;
	}
	if (musicloaded && musicfile != 0L) {
		MADDisposeMusic(&musicfile);
		musicfile = 0L;
		musicloaded = FALSE;
	}

	/* Identify & load via MADH or loaded Plugs/ format plug-in */
	mtype[0] = '\0';
	if (MADMusicIdentifyCString(mtype, path) != noErr) return;
	if (!MADPlugAvailable(mtype)) return;
	if (MADLoadMusicFileCString(&musicfile, mtype, path) != noErr || musicfile == 0L) {
		musicfile = 0L;
		return;
	}

	musicloaded = TRUE;
	currentplay = song;
	MADStopDriver(MADDriver);
	MADAttachDriverToMusic(MADDriver, musicfile);
	MADDriver->VolGlobal = (musicvol >= 0 && musicvol <= 7) ? (musicvol * 9) : 63;
	DoCorrectBugMADRepeat();

	if (MADStartDriver(MADDriver) != noErr) {
		MADDisposeMusic(&musicfile);
		musicfile = 0L;
		musicloaded = FALSE;
		return;
	}

	/* Resume saved position when track is set to mode 2 (diamond) */
	pos = musicpostionsave[idx];
	if (musictoggle[idx] == 2 && pos > 0) {
		MADGetMusicStatus(MADDriver, &fullT, &curT);
		if (fullT > 0 && pos < fullT) {
			/* Scale down to 0..1000 so loader.c's fullTime * curVal never overflows 32-bit long */
			scaled = (fullT > 1000L) ? (pos / (fullT / 1000L)) : pos;
			maxv   = (fullT > 1000L) ? 1000L : fullT;
			if (scaled > 0 && scaled < maxv) {
				MADSetMusicStatus(MADDriver, 0L, maxv, scaled);
			}
		}
	}

	MADPlayMusic(MADDriver);
	musicplaying = TRUE;

	/* Update Music menu item 5 with track basename */
	baseName = path;
	for (p = path; *p; p++) {
		if (*p == ':') baseName = p + 1;
	}
	strcpy((char *)menuLabel, baseName);
	CtoPstr((char *)menuLabel);
	SetItem(musicmenu, 5, menuLabel);
	CheckItem(musicmenu, 1, TRUE);
}
