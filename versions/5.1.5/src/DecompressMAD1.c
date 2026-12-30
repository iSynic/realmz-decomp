/* Realmz 3.3 -- DecompressMAD1.c */

/* [40] 0x41FE (194B) */
PatHeader *DecompressMAD1(PatHeader *src)
{
	PatHeader *dst;
	unsigned char *inPtr;
	Cmd *outPtr;
	short count;
	long sz;

	sz = (long)gCurMusic->numChn * src->size * 4L + sizeof(PatHeader);
	if (gSysHeap)
		dst = (PatHeader *)NewPtrSys(sz);
	else
		dst = (PatHeader *)NewPtr(sz);
	if (!dst)
		Debugger();
	BlockMove((Ptr)src, (Ptr)dst, sizeof(PatHeader));
	inPtr = (unsigned char *)src + sizeof(PatHeader);
	outPtr = (Cmd *)((char *)dst + sizeof(PatHeader));
	count = (short)((short)gCurMusic->numChn * (short)dst->size);
	while (count != 0) {
		count--;
		switch (*inPtr) {
		case 3:
			inPtr++;
			*(short *)outPtr = *(short *)inPtr;
			*((short *)outPtr + 1) = *((short *)inPtr + 1);
			inPtr += 4;
			break;
		case 2:
			inPtr++;
			*(short *)outPtr = *(short *)inPtr;
			*((short *)outPtr + 1) = 0;
			inPtr += 2;
			break;
		case 1:
			inPtr++;
			*(short *)outPtr = 0;
			*((short *)outPtr + 1) = *(short *)inPtr;
			inPtr += 2;
			break;
		case 0:
			inPtr++;
			*(long *)outPtr = 0;
			break;
		default:
			DebugStr("\pDecompress MAD1 failed.");
			break;
		}
		outPtr++;
	}
	return dst;
}
