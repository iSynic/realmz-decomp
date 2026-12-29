/* Realmz 2.0.4 -- GetVersStr.c */

/****************************** getversion (CODE 11 + 0x03AA, 68B) ***************************/
/* Copies the short version Pascal string from the app's 'vers' resource ID */
void getversion(unsigned char *dst, short id)
{
	Handle h;
	short len;

	h = Get1Resource('vers', id);
	HLockHi(h);
	len = ((unsigned char *)*h)[6];
	BlockMove(*h + 6, dst, len + 1);
	HUnlock(h);
	ReleaseResource(h);
}
