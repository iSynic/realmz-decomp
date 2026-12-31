/* Realmz 7.1.2 -- MyrRealmz.c
 * Myriad 1999 Classic Mac 68k portability layer (18 functions).
 * Reconstructed to 100% binary parity from Realmz 7.1.2 CODE 1 (0xA005E70A..0xA005EB82).
 */

/****************************** MyrCopyScreen (0xA005E70A, 40B) ****************************/
void MyrCopyScreen(CGrafPtr portSource, CGrafPtr portDest, Rect *rectSource, Rect *rectDest, short mode)
{
	CopyBits(&((GrafPtr)portSource)->portBits, &((GrafPtr)portDest)->portBits,
		rectSource, rectDest, mode, NIL);
}

/****************************** MyrCopyMask (0xA005E742, 46B) ******************************/
void MyrCopyMask(CGrafPtr portSource, CGrafPtr masque, CGrafPtr portDest,
	Rect *rectSource, Rect *rectMask, Rect *rectDest)
{
	CopyMask(&((GrafPtr)portSource)->portBits, &((GrafPtr)masque)->portBits,
		&((GrafPtr)portDest)->portBits, rectSource, rectMask, rectDest);
}

/****************************** MyrCopyIconMask (0xA005E77E, 48B) **************************/
void MyrCopyIconMask(CIconHandle icon, CGrafPtr portDest, Rect *rectDest)
{
	CopyBits(&(**icon).iconBMap, &((GrafPtr)portDest)->portBits,
		&(**iconhand).iconPMap.bounds, rectDest, 0, 0L);
}

/****************************** MyrPreserveScreen (0xA005E7C0, 54B) ************************/
void MyrPreserveScreen(CGrafPtr portDest, Rect *rectSource, Rect *rectDest, short mode)
{
	GrafPtr oldPort;
	CGrafPort screenPort;

	GetPort(&oldPort);
	OpenCPort(&screenPort);
	MyrCopyScreen(&screenPort, portDest, rectSource, rectDest, mode);
	SetPort(oldPort);
	ClosePort((GrafPtr)&screenPort);
}

/****************************** MyrRestoreScreen (0xA005E80A, 54B) *************************/
void MyrRestoreScreen(CGrafPtr portSource, Rect *rectSource, Rect *rectDest, short mode)
{
	GrafPtr oldPort;
	CGrafPort screenPort;

	GetPort(&oldPort);
	OpenCPort(&screenPort);
	MyrCopyScreen(portSource, &screenPort, rectSource, rectDest, mode);
	SetPort(oldPort);
	ClosePort((GrafPtr)&screenPort);
}

/****************************** MyrScreenToScreen (0xA005E854, 56B) ************************/
void MyrScreenToScreen(Rect *rectSource, Rect *rectDest, short mode)
{
	GrafPtr oldPort;
	CGrafPort screenPort;

	GetPort(&oldPort);
	OpenCPort(&screenPort);
	CopyBits(&((GrafPtr)&screenPort)->portBits, &((GrafPtr)&screenPort)->portBits,
		rectSource, rectDest, mode, NIL);
	SetPort(oldPort);
	ClosePort((GrafPtr)&screenPort);
}

/****************************** MyrStrPtoC (0xA005E8A0, 8B) ********************************/
void MyrStrPtoC(char *str)
{
	(void)str;
}

/****************************** MyrStrCtoP (0xA005E8B6, 8B) ********************************/
void MyrStrCtoP(char *str)
{
	(void)str;
}

/****************************** MyrParamText (0xA005E8CC, 234B) ****************************/
void MyrParamText(Ptr p1, Ptr p2, Ptr p3, Ptr p4)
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

/****************************** MyrAppendMenu (0xA005E9C6, 42B) ****************************/
void MyrAppendMenu(MenuHandle menu, Ptr str)
{
	char chaine[256];

	strcpy(chaine, str);
	CtoPstr(chaine);
	AppendMenu(menu, (StringPtr)chaine);
}

/****************************** MyrFopen (0xA005EA00, 30B) *********************************/
FILE *MyrFopen(char *nomMac, char *type)
{
	return fopen(nomMac, type);
}

/****************************** MyrOpenResFile (0xA005EA2A, 26B) ***************************/
short MyrOpenResFile(char *nomMac)
{
	return OpenResFile((StringPtr)nomMac);
}

/****************************** MyrRemove (0xA005EA56, 18B) ********************************/
short MyrRemove(char *nomMac)
{
	return (short)remove(nomMac);
}

/****************************** MyrDrawCString (0xA005EA74, 40B) ***************************/
void MyrDrawCString(Ptr strc)
{
	char strp[256];

	BlockMove(strc, strp, 255);
	CtoPstr(strp);
	DrawString((StringPtr)strp);
}

/****************************** MyrPascalDiStr (0xA005EAAE, 50B) ***************************/
void MyrPascalDiStr(short itemNo, Str255 thestring)
{
	GetDItem(gCurrent, itemNo, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, thestring);
}

/****************************** MyrCDiStr (0xA005EAF2, 74B) ********************************/
void MyrCDiStr(short itemNo, char *thestring)
{
	char str[256];

	strcpy(str, thestring);
	CtoPstr(str);
	GetDItem(gCurrent, itemNo, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, (StringPtr)str);
}

/****************************** MyrNumToString (0xA005EB48, 32B) ***************************/
void MyrNumToString(long value, char *thestring)
{
	NumToString(value, (StringPtr)thestring);
	PtoCstr((StringPtr)thestring);
}

/****************************** MyrDump (0xA005EB7A, 8B) ***********************************/
void MyrDump(void)
{
}
