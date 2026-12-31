/* Realmz 3.3 -- MyDoubleBackProc.c */

/* [85a] 0x5BD2 (262B) */
pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf)
{
	long oldA5, newA5;
	Ptr savedPtr;

	(void)ch;
	newA5 = buf->dbUserInfo[0];
	asm {
		move.l newA5, d0
		exg d0, a5
		move.l d0, oldA5
	}
	NoteTickUpdate();
	savedPtr = gIntDataPtr;
	gIntDataPtr = (Ptr)&buf->dbSoundData[0];
	switch (gDriverMode) {
	case 5:
		Sampler16Stereo();
		if (gAntiAliasing) {
			Interpolate16Stereo((short *)gIntDataPtr);
			Interpolate16Stereo((short *)(gIntDataPtr + 2));
		}
		break;
	case 9:
		Sampler16StereoInterp();
		if (gAntiAliasing) {
			Interpolate16Stereo((short *)gIntDataPtr);
			Interpolate16Stereo((short *)(gIntDataPtr + 2));
		}
		break;
	case 10:
		Sampler8StereoInterp();
		if (gAntiAliasing) {
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[0]);
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[1]);
		}
		break;
	case 4:
		Sampler8Stereo();
		if (gAntiAliasing) {
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[0]);
			Interpolate8Stereo((unsigned char *)&buf->dbSoundData[1]);
		}
		break;
	case 3:
		Sampler8Mono();
		if (gAntiAliasing)
			Interpolate8Mono((unsigned char *)&buf->dbSoundData[0]);
		break;
	}
	gIntDataPtr = savedPtr;
	gIntDataPtr2 = (Ptr)&buf->dbSoundData[0];
	buf->dbNumFrames = gBufSize;
	buf->dbFlags |= dbBufferReady;
	asm {
		move.l oldA5, d0
		exg d0, a5
	}
}
