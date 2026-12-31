/* Realmz 3.3 -- MACEExpand.c */

/* [42] 0x436E (110B) */
Ptr MACEExpand(Ptr src, long *sizePtr)
{
	Ptr outState, inState, dst;

	outState = NewPtrClear(128);
	inState = NewPtrClear(128);
	dst = NewPtr((*sizePtr) * 6L);
	if (!dst)
		DebugStr("\pMusicDriver needs more memory");
	Exp1to6Trap(src, dst, *sizePtr, inState, outState, 1, 1);
	DisposePtr(src);
	src = dst;
	DisposePtr(inState);
	DisposePtr(outState);
	return src;
}
