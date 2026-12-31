/* Realmz 5.1.5 -- music.c */

/****************************** music (CODE 17 + 0x11EA, 1024B) ******************************/
/* Updated in 5.1.5: inverted musictoggle polarity (0 = stop, 1 = play), CleanDriver on stop */
void music(short mode, short song)
{
	long resp;
	long fsize;
	short refnum;
	short vref;
	long dirid;
	short err;
	Ptr buf;
	unsigned char fname[64];
	FInfo finfo;
	Str255 songname;
	MADSpec33 spec;
	unsigned char volname[68];
	NumVersion sndver;
	FILE *mfp;

	if (nomusic) return;
	if (Stopmusic) return;
	if (nodispose) return;

	if (musicplaying && !musictoggle[song])
	{
		musicplaying = FALSE;
		MADStop();
		CleanDriver();
		MADDisposeMusic();
		currentplay = -1;
		return;
	}
	if (musictoggle[song] != 1 && mode != 0) return;

	if (song != 0)
	{
		if (song == currentplay) return;
		/* Updated in 6.1.2: support scenario Custom 1..3 Music tracks (15..17) */
		if (song < 15) {
			GetIndString(songname, 140, song);
			PtoCstr(songname);
		} else if (song == 15) {
			makepath("Custom 1 Music");
			strcpy((char *)songname, filename);
		} else if (song == 16) {
			makepath("Custom 2 Music");
			strcpy((char *)songname, filename);
		} else if (song == 17) {
			makepath("Custom 3 Music");
			strcpy((char *)songname, filename);
		} else {
			return;
		}
		mfp = fopen((char *)songname, "rb");
		if (!mfp) return;
		fclose(mfp);
		currentplay = song;
		CtoPstr((char *)songname);
	}

	if (mode == -2 && musicplaying)
	{
		musicplaying = FALSE;
		MADStop();
		CleanDriver();
		MADDisposeMusic();
	}

	compactResult = CompactMem(0);

	if (mode == 0)
	{
		Gestalt('hdwr', &resp);
		hasASC = (BitTst(&resp, 28) != 0);
		Gestalt('snd ', &resp);
		hasStereo = BitTst(&resp, 31);
		has16Bit = BitTst(&resp, 30);
		sndver = SndSoundManagerVersion();
		hasSndMgr3 = (sndver.majorRev > 2);

		if (hasStereo == 1 && has16Bit == 1)
		{
			if (hasSndMgr3)
			{
				if (MADInitDriver(4, 0x00040000L)) ExitToShell();
				return;
			}
			if (hasASC == 1)
			{
				if (MADInitDriver(2, 0x00040000L)) ExitToShell();
				return;
			}
			if (MADInitDriver(5, 0x00040000L)) ExitToShell();
			return;
		}
		else
		{
			if (hasSndMgr3)
			{
				if (MADInitDriver(3, 0x00040000L)) ExitToShell();
				return;
			}
			if (hasASC == 1)
			{
				if (MADInitDriver(1, 0x00040000L)) ExitToShell();
				return;
			}
		}
		return;
	}

	HGetVol(tempstr, &vref, &dirid);
	finfo.fdType = 'MADF';
	finfo.fdCreator = 'STrk';
	GetFInfo(songname, 0, &finfo);
	strcpy((char *)fname, (char *)songname);
	musicFileType = finfo.fdType;
	SetVol(0L, vref);

	if (musicFileType == 'STrk')
	{
		if (FSOpen(fname, 0, &refnum) != noErr) goto done;
		GetEOF(refnum, &fsize);
		buf = NewPtr(fsize);
		err = FSRead(refnum, &fsize, buf);
		FSClose(refnum);
		if (err != noErr) goto done;
		MADConvertMOD(buf, fsize, &spec);
		MADLoadSpec(spec);
		if (madHeaderPtr[0xDA6] != 4)
		{
			SysBeep(20);
			goto done;
		}
		DisposPtr(buf);
	}
	else if (musicFileType == 'MADF')
	{
		if (MADLoadMADF(fname) != 0) goto done;
	}
	else
	{
		goto done;
	}

	if ((unsigned char)madHeaderPtr[0xDA6] != musictracks)
	{
		musictracks = (unsigned char)madHeaderPtr[0xDA6];
		MADSetTracks(musictracks);
	}
	MADStart();
	musicplaying = TRUE;
	SetItem(musicmenu, 5, fname);
	CheckItem(musicmenu, 1, TRUE);

done:
	SetVol(0L, vref);
}
