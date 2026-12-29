/* Realmz 3.3 -- MIDINoteOff.c */

/* [30] 0x3A96 (64B) */
void MIDINoteOff(short ch, short note, short vel)
{
	unsigned char pkt[256];

	(void)ch;
	(void)vel;
	pkt[0] = 0x80;
	pkt[1] = 0x09;
	*(long *)(pkt + 2) = 0;
	pkt[6] = 0x80;
	pkt[7] = (unsigned char)(note + 47);
	pkt[8] = 0x78;
	MIDIWritePacket(gMIDIRefNum, (Ptr)pkt);
}
