/* Realmz 3.3 -- CloseMixBuf.c */

/******************* CloseMixBuf (CODE 16 + 0x28D8, 60 B) ********************/
void CloseMixBuf(short mode)
{
	if (mode == 9) {
		DisposPtr((Ptr)gMixBuf16);
		gMixBuf16 = 0L;
	}
	if (mode == 10) {
		gClipTab -= 0x80;
		gClipTab -= 0x1000;
		DisposPtr((Ptr)gClipTab);
		gClipTab = 0L;
	}
}
