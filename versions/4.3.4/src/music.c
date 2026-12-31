/* Realmz 3.3 -- music.c */

/****************************** music (CODE 12 + 0x261C, 1012B) ******************************/
/* Added in 3.3: PlayerPRO/MADF/STrk background music driver initialization and playback */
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

	if (musictoggle[song] && mode != 0)
	{
		if (!musicplaying) return;
		currentplay = 0;
		musicplaying = FALSE;
		MADStop();
		MADDisposeMusic();
		MADReset();
		return;
	}

	if (song != 0)
	{
		if (song == currentplay) return;
		GetIndString(songname, 140, song);
		PtoCstr(songname);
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
		MADDisposeMusic();
		MADReset();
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
