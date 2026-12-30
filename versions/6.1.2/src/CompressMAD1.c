/* Realmz 3.3 -- CompressMAD1.c */

/* [41] 0x42C0 (174B) */
PatHeader *CompressMAD1(PatHeader *src)
{
	PatHeader *dst;
	unsigned char *outPtr;
	Cmd *inPtr;
	short count;
	long bytes;

	dst = (PatHeader *)NewPtr((long)gCurMusic->numChn * src->size * 5L + sizeof(PatHeader));
	if (!dst)
		Debugger();
	BlockMove((Ptr)src, (Ptr)dst, sizeof(PatHeader));
	outPtr = (unsigned char *)dst + sizeof(PatHeader);
	inPtr = (Cmd *)((char *)src + sizeof(PatHeader));
	count = (short)((short)gCurMusic->numChn * (short)src->size);
	bytes = 0;
	while (count != 0) {
		count--;
		if (*(long *)inPtr == 0) {
			*outPtr++ = 0;
			bytes += 1;
		} else if (*(short *)inPtr == 0) {
			*outPtr++ = 1;
			*(short *)outPtr = *((short *)inPtr + 1);
			outPtr += 2;
			bytes += 3;
		} else if (*((short *)inPtr + 1) == 0) {
			*outPtr++ = 2;
			*(short *)outPtr = *(short *)inPtr;
			outPtr += 2;
			bytes += 3;
		} else {
			*outPtr++ = 3;
			*(long *)outPtr = *(long *)inPtr;
			outPtr += 4;
			bytes += 5;
		}
		inPtr++;
	}
	dst->patBytes = bytes;
	SetPtrSize((Ptr)dst, bytes + sizeof(PatHeader));
	return dst;
}
