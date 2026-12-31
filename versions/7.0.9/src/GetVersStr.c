/* Realmz 6.1.2 -- GetVersStr.c */
/****************************** getversion / GetVersStr (0xA00475C6, 100B) **************/
/* Updated in 6.1.2: NULL-safe 'vers' resource reader returning length + 1. */
short getversion(short id)
{
	register Handle h;
	register short len = 0;

	h = Get1Resource('vers', id);
	if (h) {
		HLockHi(h);
		len = ((unsigned char *)*h)[6];
		BlockMove(*h + 6, versionstr, len + 1);
		HUnlock(h);
		ReleaseResource(h);
	}
	return len + 1;
}
