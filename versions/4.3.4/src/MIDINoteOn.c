/* Realmz 3.3 -- MIDINoteOn.c */

/* [31a] 0x3AD6 (64B) */
void MIDINoteOn(Channel *chanp, short ch, short note)
{
	unsigned char pkt[256];

	(void)chanp;
	(void)ch;
	pkt[0] = 0x80;
	pkt[1] = 0x09;
	*(long *)(pkt + 2) = 0;
	pkt[6] = 0x90;
	pkt[7] = (unsigned char)(note + 47);
	pkt[8] = 0x78;
	MIDIWritePacket(gMIDIRefNum, (Ptr)pkt);
}
