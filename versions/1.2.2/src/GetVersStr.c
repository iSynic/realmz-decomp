/* Realmz 1.2.2 -- GetVersStr.c */

/****************************** getversion (CODE 11 + 0x09C4, 68B) ***************************/
/* Copies the short version Pascal string from the app's 'vers' ID 1 resource */
void getversion(unsigned char *dst)
{
	Handle h;
	short len;

	h = Get1Resource('vers', 1);
	HLockHi(h);
	len = ((unsigned char *)*h)[6];
	BlockMove(*h + 6, dst, len + 1);
	HUnlock(h);
	ReleaseResource(h);
}
