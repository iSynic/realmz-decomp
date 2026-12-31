/* Realmz 7.1.2 -- GetVersStr.c */
/****************************** getversion / GetVersStr (0xA004A43C, 140B) **************/
/* Updated in 7.1.2: NULL-safe 'vers' reader with empty-string fallback and MyrStrPtoC. */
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
		MyrStrPtoC((char *)versionstr);
	} else {
		strcpy((char *)versionstr, "");
	}
	return len + 1;
}
