/* Realmz 3.3 -- InitMixBuf.c */

/******************* InitMixBuf (CODE 16 + 0x2830, 168 B) ********************/
void InitMixBuf(short mode)
{
	short i, j;
	long unused;

	if (mode == 9) {
		gMixBuf16 = (long *)NewPtrClear(gBufSize * 8L + 20L);
		if (!gMixBuf16) Debugger();
	}
	if (mode == 10) {
		gMixBuf8 = (short *)NewPtrClear(gBufSize * 4L + 20L);
		if (!gMixBuf8) Debugger();
		gClipTab = (unsigned char *)NewPtrClear(0x2000L);
		for (i = 0; i < 0x1000; i++) gClipTab[i] = 0;
		for (i = 0x1000, j = 0; i < 0x1100; i++, j++) gClipTab[i] = (unsigned char)j;
		for (i = 0x1100; i < 0x2000; i++) gClipTab[i] = 0xFF;
		gClipTab += 0x1000;
		gClipTab += 0x80;
	}
}
