/* Realmz 3.3 -- GetVersStr.c */
/****************************** getversion (0xA00B0004, 70B) ***************************/
/* Changed in 3.3: writes directly to global versionstr instead of taking a dst pointer. */
void getversion(short id)
{
	register Handle h;
	register short len;

	h = Get1Resource('vers', id);
	HLockHi(h);
	len = ((unsigned char *)*h)[6];
	BlockMove(*h + 6, versionstr, len + 1);
	HUnlock(h);
	ReleaseResource(h);
}
