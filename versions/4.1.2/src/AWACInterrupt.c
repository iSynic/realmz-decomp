/* Realmz 3.3 -- AWACInterrupt.c */

/* [45] 0x4716 (192B) */
void AWACInterrupt(void)
{
	Ptr savedPtr;
	Ptr dmaPtr;
	Boolean ready;
	long off;

	savedPtr = 0L;
	ready = false;
	if ((*(unsigned char *)0x50F14018L) & 0x40) {
		off = 0x10000L;
		*(unsigned char *)0x50F14018L |= 0x40;
		dmaPtr = (Ptr)(0x61000000L + off);
		ready = true;
	}
	if ((*(signed char *)0x50F14018L) < 0) {
		off = 0x12000L;
		*(unsigned char *)0x50F14018L |= 0x80;
		dmaPtr = (Ptr)(0x61000000L + off);
		ready = true;
	}
	if ((*(unsigned char *)0x50F14018L) & 0x20) {
		*(unsigned char *)0x50F14018L |= 0x20;
		*(unsigned char *)0x50F14010L |= 1;
		return;
	}
	if (ready) {
		savedPtr = gIntDataPtr;
		gIntDataPtr = dmaPtr;
		*(unsigned char *)0x50F14018L &= 0xF1;
		Sampler16Stereo();
		if (gAntiAliasing) {
			Interpolate16Stereo(gIntDataPtr);
			Interpolate16Stereo(gIntDataPtr + 2);
		}
		*(unsigned char *)0x50F14018L |= 0x0E;
		gIntDataPtr2 = gIntDataPtr;
		gIntDataPtr = savedPtr;
		NoteTickUpdate();
	}
}
