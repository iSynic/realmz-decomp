/* Realmz 7.0.9 (Divine Right 7.0.9) -- myr.c */
/* Metrowerks CW 68k / Myriad cross-platform abstraction layer (20 functions) */

/****************************** MyrInitCheckMemory (0xA005474C, 8B) *************************/
void MyrInitCheckMemory(void)
{
}

/****************************** MyrCheckMemory (0xA005476A, 8B) *****************************/
void MyrCheckMemory(short tag)
{
	(void)tag;
}

/****************************** MyrCopyScreen (0xA00607BA, 40B) *****************************/
void MyrCopyScreen(BitMap *srcBits, BitMap *dstBits, Rect *srcRect, Rect *dstRect, short mode, RgnHandle maskRgn)
{
	CopyBits(srcBits, dstBits, srcRect, dstRect, mode, maskRgn);
}

/****************************** MyrCopyMask (0xA00607F2, 46B) *******************************/
void MyrCopyMask(BitMap *srcBits, BitMap *maskBits, BitMap *dstBits, Rect *srcRect, Rect *maskRect, Rect *dstRect)
{
	CopyMask(srcBits, maskBits, dstBits, srcRect, maskRect, dstRect);
}

/****************************** MyrCopyIconMask (0xA006082E, 48B) ***************************/
void MyrCopyIconMask(BitMap *srcBits, BitMap *dstBits, Rect *srcRect, Rect *dstRect, short mode, RgnHandle maskRgn)
{
	CopyBits(srcBits, dstBits, srcRect, dstRect, mode, maskRgn);
}

/****************************** MyrPreserveScreen (0xA0060870, 54B) *************************/
void MyrPreserveScreen(BitMap *dstBits, Rect *srcRect, Rect *dstRect)
{
	GrafPtr savePort;
	CGrafPort cport;

	GetPort(&savePort);
	OpenCPort(&cport);
	MyrCopyScreen((BitMap *)*cport.portPixMap, dstBits, srcRect, dstRect, srcCopy, 0L);
	SetPort(savePort);
	CloseCPort(&cport);
}

/****************************** MyrRestoreScreen (0xA00608BA, 54B) **************************/
void MyrRestoreScreen(BitMap *srcBits, Rect *srcRect, Rect *dstRect)
{
	GrafPtr savePort;
	CGrafPort cport;

	GetPort(&savePort);
	OpenCPort(&cport);
	MyrCopyScreen(srcBits, (BitMap *)*cport.portPixMap, srcRect, dstRect, srcCopy, 0L);
	SetPort(savePort);
	CloseCPort(&cport);
}

/****************************** MyrScreenToScreen (0xA0060904, 36B) *************************/
void MyrScreenToScreen(Rect *srcRect, Rect *dstRect)
{
	GrafPtr curPort;

	GetPort(&curPort);
	CopyBits(&curPort->portBits, &curPort->portBits, srcRect, dstRect, srcCopy, 0L);
}

/****************************** MyrStrPtoC (0xA006093C, 8B) *********************************/
void MyrStrPtoC(unsigned char *s)
{
	PtoCstr(s);
}

/****************************** MyrStrCtoP (0xA0060952, 8B) *********************************/
void MyrStrCtoP(char *s)
{
	CtoPstr(s);
}

/****************************** MyrParamText (0xA0060968, 234B) *****************************/
void MyrParamText(char *p0, char *p1, char *p2, char *p3)
{
	char b0[256], b1[256], b2[256], b3[256];

	b0[0] = b1[0] = b2[0] = b3[0] = 0;
	if (p0) strcpy(b0, p0);
	if (p1) strcpy(b1, p1);
	if (p2) strcpy(b2, p2);
	if (p3) strcpy(b3, p3);
	CtoPstr(b0);
	CtoPstr(b1);
	CtoPstr(b2);
	CtoPstr(b3);
	ParamText((StringPtr)b0, (StringPtr)b1, (StringPtr)b2, (StringPtr)b3);
}

/****************************** MyrAppendMenu (0xA0060A62, 42B) *****************************/
void MyrAppendMenu(MenuHandle menu, char *cstr)
{
	char buf[256];

	strcpy(buf, cstr);
	CtoPstr(buf);
	AppendMenu(menu, (StringPtr)buf);
}

/****************************** MyrFopen (0xA0060A9C, 30B) **********************************/
FILE *MyrFopen(char *path, char *mode)
{
	return fopen(path, mode);
}

/****************************** MyrOpenResFile (0xA0060AC6, 26B) ****************************/
short MyrOpenResFile(unsigned char *pstr)
{
	return OpenResFile(pstr);
}

/****************************** MyrRemove (0xA0060AF2, 18B) *********************************/
short MyrRemove(char *path)
{
	return (short)remove(path);
}

/****************************** MyrDrawCString (0xA0060B10, 40B) ****************************/
void MyrDrawCString(char *cstr)
{
	char buf[256];

	strcpy(buf, cstr);
	CtoPstr(buf);
	DrawString((StringPtr)buf);
}

/****************************** MyrPascalDiStr (0xA0060B4A, 50B) ****************************/
void MyrPascalDiStr(short item, unsigned char *pstr)
{
	short itemType;
	Handle itemHandle;
	Rect itemRect;

	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, pstr);
}

/****************************** MyrCDiStr (0xA0060B8E, 74B) *********************************/
void MyrCDiStr(short item, char *cstr)
{
	char buf[256];
	short itemType;
	Handle itemHandle;
	Rect itemRect;

	strcpy(buf, cstr);
	CtoPstr(buf);
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, (StringPtr)buf);
}

/****************************** MyrNumToString (0xA0060BE4, 32B) ****************************/
void MyrNumToString(long n, char *buf)
{
	NumToString(n, (StringPtr)buf);
	PtoCstr((StringPtr)buf);
}

/****************************** MyrDump (0xA0060C16, 8B) ************************************/
void MyrDump(char *msg)
{
	(void)msg;
}
