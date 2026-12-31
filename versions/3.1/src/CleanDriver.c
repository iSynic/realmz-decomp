/* Realmz 3.3 -- CleanDriver.c */

/*************** CleanDriver (CODE 16 + 0x306E, 182 B) ***********************/
void CleanDriver(void)
{
	short i, j;

	for (i = 0; i < 32; i++) {
		chan[i].vol = 64;
		chan[i].periodOld = 170;
		chan[i].period = 170;
		chan[i].curPtr = 0L;
		chan[i].maxPtr = 0L;
		chan[i].vibOld = 0;
		chan[i].pitchrateOld = 0;
		chan[i].note = 0;
		chan[i].noteOld = 20;
		chan[i].loopBeg = 0;
		chan[i].loopSize = 0;
		chan[i].prevIns = 0;
		chan[i].ins = 0;
		chan[i].cmd = 0;
		chan[i].arg = 0;
		chan[i].viboffset = 0;
		chan[i].vibdepth = 0;
		chan[i].slide = 0;
		chan[i].pitchgoal = 0;
		chan[i].pitchrate = 0;
		chan[i].volcmd = 0;
		chan[i].vibrato = 0;
		chan[i].ID = i;
		chan[i].amp = 8;
		chan[i].curSample = 0;
		chan[i].pad4e = 0;
		for (j = 0; j < 3; j++) chan[i].arp[j] = 0;
		chan[i].arpindex = 0;
	}
	gCurTick = 0;
	gMaxTick = 0;
}
