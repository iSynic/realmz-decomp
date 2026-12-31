/* Realmz 7.0.4 -- MyrRealmz.c (Myriad 1999 cross-platform compatibility layer) */

/****************************** MyrCopyScreen (0xA005E5F8, 40B) ******************************/
void MyrCopyScreen(CGrafPtr portSource, CGrafPtr portDest, Rect *rectSource, Rect *rectDest, short mode)
{
	CopyBits(&((GrafPtr)portSource)->portBits, &((GrafPtr)portDest)->portBits,
	         rectSource, rectDest, mode, (RgnHandle)0L);
}

/****************************** MyrCopyMask (0xA005E630, 46B) ********************************/
void MyrCopyMask(CGrafPtr portSource, CGrafPtr masque, CGrafPtr portDest,
                 Rect *rectSource, Rect *rectMask, Rect *rectDest)
{
	CopyMask(&((GrafPtr)portSource)->portBits, &((GrafPtr)masque)->portBits,
	         &((GrafPtr)portDest)->portBits, rectSource, rectMask, rectDest);
}

/****************************** MyrCopyIconMask (0xA005E66C, 48B) ****************************/
void MyrCopyIconMask(CIconHandle icon, CGrafPtr portDest, Rect *rectDest)
{
	CopyBits(&(**icon).iconBMap, &((GrafPtr)portDest)->portBits,
	         &(**icon).iconPMap.bounds, rectDest, 0, (RgnHandle)0L);
}

/****************************** MyrPreserveScreen (0xA005E6AE, 54B) **************************/
void MyrPreserveScreen(CGrafPtr portDest, Rect *rectSource, Rect *rectDest)
{
	GrafPtr savedPort;
#ifdef REALMZ_UNIFIED_BUILD
	GetPort(&savedPort);
	MyrCopyScreen((CGrafPtr)savedPort, portDest, rectSource, rectDest, 0);
#else
	CGrafPort tempPort;

	GetPort(&savedPort);
	OpenCPort(&tempPort);
	MyrCopyScreen((CGrafPtr)&tempPort, portDest, rectSource, rectDest, 0);
	SetPort(savedPort);
	CloseCPort(&tempPort);
#endif
}

/****************************** MyrRestoreScreen (0xA005E6F8, 54B) ***************************/
void MyrRestoreScreen(CGrafPtr portSource, Rect *rectSource, Rect *rectDest)
{
	GrafPtr savedPort;
#ifdef REALMZ_UNIFIED_BUILD
	GetPort(&savedPort);
	MyrCopyScreen(portSource, (CGrafPtr)savedPort, rectSource, rectDest, 0);
#else
	CGrafPort tempPort;

	GetPort(&savedPort);
	OpenCPort(&tempPort);
	MyrCopyScreen(portSource, (CGrafPtr)&tempPort, rectSource, rectDest, 0);
	SetPort(savedPort);
	CloseCPort(&tempPort);
#endif
}

/****************************** MyrScreenToScreen (0xA005E742, 36B) **************************/
void MyrScreenToScreen(CGrafPtr portSource, CGrafPtr portDest, Rect *rectSource, Rect *rectDest, short mode)
{
	CopyBits(&((GrafPtr)portSource)->portBits, &((GrafPtr)portDest)->portBits,
	         rectSource, rectDest, mode, (RgnHandle)0L);
}

/****************************** MyrStrPtoC (0xA005E77A, 8B) **********************************/
void MyrStrPtoC(char *str)
{
	(void)str;
}

/****************************** MyrStrCtoP (0xA005E790, 8B) **********************************/
void MyrStrCtoP(char *str)
{
	(void)str;
}

/****************************** MyrParamText (0xA005E7A6, 234B) ******************************/
void MyrParamText(char *p1, char *p2, char *p3, char *p4)
{
	char c1[256];
	char c2[256];
	char c3[256];
	char c4[256];

	strcpy(c1, "");
	strcpy(c2, "");
	strcpy(c3, "");
	strcpy(c4, "");
	if (p1) BlockMove(p1, c1, 255);
	if (p2) BlockMove(p2, c2, 255);
	if (p3) BlockMove(p3, c3, 255);
	if (p4) BlockMove(p4, c4, 255);
	CtoPstr(c1);
	CtoPstr(c2);
	CtoPstr(c3);
	CtoPstr(c4);
	ParamText((StringPtr)c1, (StringPtr)c2, (StringPtr)c3, (StringPtr)c4);
}

/****************************** MyrAppendMenu (0xA005E8A0, 42B) ******************************/
void MyrAppendMenu(MenuHandle menu, char *str)
{
	char chaine[256];

	strcpy(chaine, str);
	CtoPstr(chaine);
	AppendMenu(menu, (StringPtr)chaine);
}

/****************************** MyrFopen (0xA005E8DA, 30B) ***********************************/
FILE *MyrFopen(char *nomMac, char *type)
{
	return fopen(nomMac, type);
}

/****************************** MyrOpenResFile (0xA005E904, 26B) *****************************/
short MyrOpenResFile(unsigned char *nomMac)
{
	return OpenResFile(nomMac);
}

/****************************** MyrRemove (0xA005E930, 18B) **********************************/
short MyrRemove(char *nomMac)
{
	return (short)remove(nomMac);
}

/****************************** MyrDrawCString (0xA005E94E, 40B) *****************************/
void MyrDrawCString(char *str)
{
	char buf[256];

	BlockMove(str, buf, 255);
	buf[255] = 0;
	CtoPstr(buf);
	DrawString((StringPtr)buf);
}

/****************************** MyrPascalDiStr (0xA005E988, 50B) *****************************/
void MyrPascalDiStr(short item, StringPtr str)
{
	GetDItem(whichDialog, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, str);
}

/****************************** MyrCDiStr (0xA005E9CC, 74B) **********************************/
void MyrCDiStr(short item, char *str)
{
	char buf[256];

	strcpy(buf, str);
	CtoPstr(buf);
	GetDItem(whichDialog, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, (StringPtr)buf);
}

/****************************** MyrNumToString (0xA005EA22, 32B) *****************************/
void MyrNumToString(long num, char *str)
{
	NumToString(num, (StringPtr)str);
	PtoCstr(str);
}

/****************************** MyrDump (0xA005EA54, 8B) *************************************/
void MyrDump(char *str)
{
	(void)str;
}
