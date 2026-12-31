/* Realmz 6.1.2 -- gammafade.c (ColorGammaLib by Drew Thaler / Matt Slot) */

#ifndef __COLORGAMMA_TYPES__
#define __COLORGAMMA_TYPES__

typedef struct CG_GammaTbl {
	short gVersion;
	short gType;
	short gFormulaSize;
	short gChanCnt;
	short gDataCnt;
	short gDataWidth;
	short gFormulaData[1];
} CG_GammaTbl, *CG_GammaTblPtr, **CG_GammaTblHandle;

typedef struct OpaqueGammaInfo GammaInfo, *GammaInfoPtr, **GammaInfoHdl;
typedef GammaInfoHdl GammaRef;

struct OpaqueGammaInfo {
	GammaInfoHdl next;
	GDHandle cgDevice;
	CG_GammaTblHandle original;
	CG_GammaTblHandle unmodified;
	CG_GammaTblHandle hacked;
	unsigned short size;
	Boolean canDoColor;
};

typedef unsigned short FadeType;

#define cgInverseFade         1
#define cgLinearFade          2
#define cgQuadraticFade       4
#define cgInverseQuadraticFade (cgQuadraticFade | cgInverseFade)

#define cgNoMonitorsCanFade       (-19400)
#define cgInvalidFadeType         (-19401)
#define cgMonitorCantDoColorGamma (-19402)
#define cgNotEnoughHardwareErr    (-201)
#define cgCDevErr                 (-153)

#define cgFadeToColor 0
#define cgFadeToGamma 1

#define cgCscGetGamma         4
#define cgCscSetGamma         4
#define cgScreenDeviceAttr    13
#define cgNoDriverAttr        12
#define cgFixedType           2
#ifndef _GetDeviceList
#define _GetDeviceList 0xAA29
#endif
#ifndef _Unimplemented
#define _Unimplemented 0xA89F
#endif
#ifndef ToolTrap
#define ToolTrap 1
#endif
#ifndef OSTrap
#define OSTrap 0
#endif

#endif /* __COLORGAMMA_TYPES__ */

static unsigned long colorGammaState = 0;
#define cgNotAvailable 1
#define cgAvailable    2

static OSErr cgLastErr = noErr;

/* Forward declarations for internal ColorGamma helpers */
static Boolean ColorGamma_TrapAvailable(short trap);
static void *ColorGamma_memset(void *ptr, unsigned char val, long len);
static OSErr GetDeviceGammaTable(GDHandle theGDevice, CG_GammaTblPtr *theTable);
static OSErr SetDeviceGammaTable(GDHandle theGDevice, CG_GammaTblHandle theTable);
static OSErr XCalcFadeToColor(GammaInfoHdl from, const RGBColor *color,
                              unsigned short whichStep, unsigned short numSteps);
static OSErr XCalcFadeToGamma(GammaInfoHdl from, GammaInfoHdl to,
                              unsigned short whichStep, unsigned short numSteps);
static OSErr XHighLevelFade(GDHandle theDevice, short command, void *to,
                            unsigned short numSteps, FadeType typeOfFade);

pascal GammaInfoHdl GetMonitorState(void);
pascal GammaInfoHdl Get1MonitorState(GDHandle theDevice);
pascal OSErr SetMonitorState(GammaInfoHdl state);
pascal OSErr DisposeGammaRef(GammaInfoHdl state);
pascal OSErr FadeFromGammaToColor(GammaInfoHdl from, const RGBColor *color,
                                  unsigned short whichStep, unsigned short numSteps);
pascal OSErr FadeFromGammaToGamma(GammaInfoHdl from, GammaInfoHdl to,
                                  unsigned short whichStep, unsigned short numSteps);

/****************************** IsColorGammaAvailable (0xA0043FCC, 70B) **********************/
pascal Boolean IsColorGammaAvailable(void)
{
	if (colorGammaState)
		return (Boolean)(colorGammaState == cgAvailable);

	if (!ColorGamma_TrapAvailable((short)_GetDeviceList)) {
		colorGammaState = cgNotAvailable;
		return FALSE;
	}

	colorGammaState = cgAvailable;
	return TRUE;
}

/****************************** StartFading (0xA004402A, 34B) ********************************/
pascal OSErr StartFading(GammaInfoHdl *returnedState)
{
	*returnedState = GetMonitorState();
	return cgLastErr;
}

/****************************** StopFading (0xA004405A, 44B) *********************************/
pascal void StopFading(GammaInfoHdl initialState, Boolean restore)
{
	if (restore) SetMonitorState(initialState);
	DisposeGammaRef(initialState);
}

/****************************** GetMonitorState (0xA0044094, 122B) ***************************/
pascal GammaInfoHdl GetMonitorState(void)
{
	GDHandle theDevice;
	GammaInfoHdl tmp, state = 0L;

	if (colorGammaState == 0)
		IsColorGammaAvailable();
	if (colorGammaState == cgNotAvailable) {
		cgLastErr = cgNotEnoughHardwareErr;
		return 0L;
	}

	for (theDevice = GetDeviceList(); theDevice; theDevice = GetNextDevice(theDevice)) {
		tmp = Get1MonitorState(theDevice);
		if (!tmp) continue;
		(**tmp).next = state;
		state = tmp;
	}

	if (state == 0L)
		cgLastErr = cgNoMonitorsCanFade;

	return state;
}

/****************************** Get1MonitorState (0xA0044120, 602B) **************************/
pascal GammaInfoHdl Get1MonitorState(GDHandle theDevice)
{
	GammaInfoHdl state = 0L;
	CG_GammaTblPtr masterGTable;
	CG_GammaTblHandle original = 0L, hacked = 0L, unmodified = 0L;
	unsigned short sz;
	OSErr err;

	if (colorGammaState == 0)
		IsColorGammaAvailable();
	if (colorGammaState == cgNotAvailable) {
		cgLastErr = cgNotEnoughHardwareErr;
		return 0L;
	}

	if (!TestDeviceAttribute(theDevice, cgScreenDeviceAttr) ||
	    TestDeviceAttribute(theDevice, cgNoDriverAttr) ||
	    (**theDevice).gdType == cgFixedType) {
		cgLastErr = cgCDevErr;
		return 0L;
	}

	err = GetDeviceGammaTable(theDevice, &masterGTable);
	if (err) {
		cgLastErr = err;
		return 0L;
	}

	sz = (unsigned short)(sizeof(CG_GammaTbl) + masterGTable->gFormulaSize +
	     (masterGTable->gChanCnt * masterGTable->gDataCnt * masterGTable->gDataWidth / 8));

	state = (GammaInfoHdl)NewHandle((long)sizeof(GammaInfo));
	original = (CG_GammaTblHandle)NewHandle((long)sz);
	hacked = (CG_GammaTblHandle)NewHandle((long)sz);
	if (!state || !original || !hacked) {
		cgLastErr = MemError();
		if (cgLastErr == noErr) cgLastErr = memFullErr;
		if (state) DisposHandle((Handle)state);
		if (original) DisposHandle((Handle)original);
		if (hacked) DisposHandle((Handle)hacked);
		return 0L;
	}

	BlockMove((Ptr)masterGTable, (Ptr)*original, (long)sz);

	if ((**original).gChanCnt == 1) {
		Ptr data;
		unsigned long dataSize;

		BlockMove((Ptr)*original, (Ptr)*hacked, (long)sz);
		dataSize = (unsigned long)((**original).gDataCnt * (**original).gDataWidth / 8);
		SetHandleSize((Handle)hacked,
		              (long)(sizeof(CG_GammaTbl) + (**original).gFormulaSize + dataSize * 3));
		data = (Ptr)(**hacked).gFormulaData + (**hacked).gFormulaSize;
		BlockMove(data, data + dataSize, (long)dataSize);
		BlockMove(data, data + dataSize * 2, (long)dataSize);
		(**hacked).gChanCnt = 3;
		err = SetDeviceGammaTable(theDevice, hacked);
		if (err == noErr) {
			unmodified = original;
			original = hacked;
			HandToHand((Handle *)&original);
			sz = (unsigned short)(sz + dataSize * 2);
		}
	}

	(**state).next = 0L;
	(**state).cgDevice = theDevice;
	(**state).original = original;
	(**state).unmodified = unmodified;
	(**state).hacked = hacked;
	(**state).size = sz;
	(**state).canDoColor = ((**original).gChanCnt == 3) ? TRUE : FALSE;

	return state;
}

/****************************** SetMonitorState (0xA004438E, 68B) ****************************/
pascal OSErr SetMonitorState(GammaInfoHdl state)
{
	CG_GammaTblHandle table;

	for (; state; state = (**state).next) {
		table = (**state).unmodified;
		if (!table) table = (**state).original;
		SetDeviceGammaTable((**state).cgDevice, table);
	}
	return noErr;
}

/****************************** DisposeGammaRef (0xA00443E4, 84B) ****************************/
pascal OSErr DisposeGammaRef(GammaInfoHdl state)
{
	GammaInfoHdl tmp;

	if (!state) return nilHandleErr;

	while (state) {
		tmp = (**state).next;
		if ((**state).unmodified)
			DisposHandle((Handle)(**state).unmodified);
		DisposHandle((Handle)(**state).original);
		DisposHandle((Handle)(**state).hacked);
		DisposHandle((Handle)state);
		state = tmp;
	}
	return noErr;
}

/****************************** FadeToGamma (0xA004444A, 38B) ********************************/
pascal OSErr FadeToGamma(GammaInfoHdl to, unsigned short numSteps, FadeType typeOfFade)
{
	return XHighLevelFade(0L, cgFadeToGamma, (void *)to, numSteps, typeOfFade);
}

/****************************** FadeToBlack (0xA004447E, 52B) ********************************/
pascal OSErr FadeToBlack(unsigned short numSteps, FadeType typeOfFade)
{
	RGBColor black;

	black.red = 0;
	black.green = 0;
	black.blue = 0;
	return XHighLevelFade(0L, cgFadeToColor, (void *)&black, numSteps, typeOfFade);
}

/****************************** XHighLevelFade (0xA00444C0, 274B) ****************************/
static OSErr XHighLevelFade(GDHandle theDevice, short command, void *to,
                            unsigned short numSteps, FadeType typeOfFade)
{
	register GammaInfoHdl currentState;
	register unsigned long i, which, total;
	register OSErr err = cgInvalidFadeType;

	if (typeOfFade & cgQuadraticFade) {
		while (numSteps > 256)
			numSteps >>= 1;
	}

	switch (typeOfFade) {
		case cgLinearFade:
			total = numSteps;
			break;
		case cgQuadraticFade:
		case cgInverseQuadraticFade:
			total = (unsigned long)numSteps * (unsigned long)numSteps;
			break;
		default:
			return cgInvalidFadeType;
	}

	HideCursor();
	if (theDevice)
		currentState = Get1MonitorState(theDevice);
	else
		currentState = GetMonitorState();
	if (!currentState) {
		ShowCursor();
		return cgLastErr;
	}

	for (i = 0; i <= numSteps; ++i) {
		switch (typeOfFade) {
			case cgLinearFade:
				which = i;
				break;
			case cgQuadraticFade:
				which = i * i;
				break;
			case cgInverseQuadraticFade:
				which = total - (numSteps - i) * (numSteps - i);
				break;
			default:
				which = i;
				break;
		}
		if (command == cgFadeToColor)
			err = FadeFromGammaToColor(currentState, (const RGBColor *)to,
			                           (unsigned short)which, (unsigned short)total);
		else
			err = FadeFromGammaToGamma(currentState, (GammaInfoHdl)to,
			                           (unsigned short)which, (unsigned short)total);
		if (err) break;
	}

	DisposeGammaRef(currentState);
	ShowCursor();
	cgLastErr = err;
	return err;
}

/****************************** FadeFromGammaToColor (0xA00445E4, 122B) **********************/
pascal OSErr FadeFromGammaToColor(GammaInfoHdl from, const RGBColor *color,
                                  unsigned short whichStep, unsigned short numSteps)
{
	OSErr err;

	cgLastErr = noErr;
	for (; from; from = (**from).next) {
		err = XCalcFadeToColor(from, color, whichStep, numSteps);
		if (err) {
			cgLastErr = err;
			continue;
		}
		err = SetDeviceGammaTable((**from).cgDevice, (**from).hacked);
		if (err) cgLastErr = err;
	}
	return cgLastErr;
}

/****************************** FadeFromGammaToGamma (0xA0044676, 122B) **********************/
pascal OSErr FadeFromGammaToGamma(GammaInfoHdl from, GammaInfoHdl to,
                                  unsigned short whichStep, unsigned short numSteps)
{
	OSErr err;

	cgLastErr = noErr;
	for (; from; from = (**from).next) {
		err = XCalcFadeToGamma(from, to, whichStep, numSteps);
		if (err) {
			cgLastErr = err;
			continue;
		}
		err = SetDeviceGammaTable((**from).cgDevice, (**from).hacked);
		if (err) cgLastErr = err;
	}
	return cgLastErr;
}

/****************************** XCalcFadeToColor (0xA0044708, 320B) **************************/
static OSErr XCalcFadeToColor(GammaInfoHdl from, const RGBColor *color,
                              unsigned short whichStep, unsigned short numSteps)
{
	CG_GammaTblHandle original = (**from).original;
	CG_GammaTblHandle hacked = (**from).hacked;
	register unsigned long maxval, i, sz, chan;
	register unsigned char *srcptr, *dstptr;
	unsigned long chanindex;
	long channelDestination;
	const unsigned short *rgb;

	if ((**from).canDoColor == FALSE)
		return cgMonitorCantDoColorGamma;

	BlockMove((Ptr)*original, (Ptr)*hacked,
	          (long)(sizeof(CG_GammaTbl) + (**original).gFormulaSize));

	maxval = (1UL << (**hacked).gDataWidth) - 1UL;
	if (numSteps > 256) {
		whichStep = (unsigned short)(((long)whichStep) * 256L / numSteps);
		numSteps = 256;
	}

	srcptr = (unsigned char *)(**original).gFormulaData + (**original).gFormulaSize;
	dstptr = (unsigned char *)(**hacked).gFormulaData + (**hacked).gFormulaSize;
	rgb = (const unsigned short *)color;

	sz = (unsigned long)(**hacked).gDataCnt;
	for (chan = 0; chan < (unsigned long)(**hacked).gChanCnt; ++chan) {
		chanindex = (chan < 3) ? chan : 2;
		channelDestination = (long)(((unsigned long)rgb[chanindex] * maxval) / 0xFFFFUL);
		for (i = 0; i < sz; i++) {
			dstptr[i] = (unsigned char)(srcptr[i] -
			            ((long)srcptr[i] - channelDestination) * whichStep / numSteps);
		}
		srcptr += sz;
		dstptr += sz;
	}
	return noErr;
}

/****************************** XCalcFadeToGamma (0xA004485C, 354B) **************************/
static OSErr XCalcFadeToGamma(GammaInfoHdl from, GammaInfoHdl to,
                              unsigned short whichStep, unsigned short numSteps)
{
	GDHandle theDevice = (**from).cgDevice;
	CG_GammaTblHandle original = (**from).original;
	CG_GammaTblHandle hacked = (**from).hacked;
	CG_GammaTblHandle src2;
	GammaInfoHdl src2Info;
	register unsigned long i, sz;
	register unsigned char *src1ptr, *src2ptr, *dstptr;

	for (src2Info = to; src2Info; src2Info = (**src2Info).next) {
		if ((**src2Info).cgDevice == theDevice)
			break;
	}
	if (!src2Info) return fnfErr;

	src2 = (**src2Info).original;
	if (((**src2).gChanCnt != (**original).gChanCnt) ||
	    ((**src2).gDataCnt != (**original).gDataCnt))
		return cgCDevErr;

	BlockMove((Ptr)*original, (Ptr)*hacked,
	          (long)(sizeof(CG_GammaTbl) + (**original).gFormulaSize));

	if (numSteps > 256) {
		whichStep = (unsigned short)(((long)whichStep) * 256L / numSteps);
		numSteps = 256;
	}

	src1ptr = (unsigned char *)(**original).gFormulaData + (**original).gFormulaSize;
	src2ptr = (unsigned char *)(**src2).gFormulaData + (**src2).gFormulaSize;
	dstptr = (unsigned char *)(**hacked).gFormulaData + (**hacked).gFormulaSize;

	sz = (unsigned long)(**hacked).gDataCnt * (unsigned long)(**hacked).gChanCnt;
	for (i = 0; i < sz; i++) {
		dstptr[i] = (unsigned char)(src1ptr[i] -
		            (((long)src1ptr[i] - (long)src2ptr[i]) * whichStep / numSteps));
	}
	return noErr;
}

/****************************** GetDeviceGammaTable (0xA00449D2, 72B) ************************/
static OSErr GetDeviceGammaTable(GDHandle theGDevice, CG_GammaTblPtr *theTable)
{
	OSErr err = noErr;
	CntrlParam cpb;

	*theTable = 0L;
	ColorGamma_memset(&cpb, 0, (long)sizeof(cpb));
	cpb.csCode = cgCscGetGamma;
	cpb.ioCRefNum = (**theGDevice).gdRefNum;
	*((CG_GammaTblPtr **)cpb.csParam) = theTable;

	err = PBStatus_glue((ParmBlkPtr)&cpb, FALSE);
	return err;
}

/****************************** SetDeviceGammaTable (0xA0044A30, 116B) ***********************/
static OSErr SetDeviceGammaTable(GDHandle theGDevice, CG_GammaTblHandle theTable)
{
	register OSErr err = noErr;
	CntrlParam cpb;

	ColorGamma_memset(&cpb, 0, (long)sizeof(cpb));
	cpb.csCode = cgCscSetGamma;
	cpb.ioCRefNum = (**theGDevice).gdRefNum;
	((CG_GammaTblPtr **)cpb.csParam)[0] = (CG_GammaTblPtr *)theTable;

	err = PBControl_glue((ParmBlkPtr)&cpb, FALSE);
	if (err == noErr) {
		register CTabPtr cTab;
		register GDHandle saveGDevice;

		saveGDevice = GetGDevice();
		SetGDevice(theGDevice);
		cTab = *((**(**theGDevice).gdPMap).pmTable);
		SetEntries(0, cTab->ctSize, cTab->ctTable);
		SetGDevice(saveGDevice);
	}
	return err;
}

/****************************** ColorGamma_TrapAvailable (0xA0044ABA, 70B) *******************/
static Boolean ColorGamma_TrapAvailable(short trap)
{
	return (Boolean)(NGetTrapAddress(trap, (trap & 0x0800) ? ToolTrap : OSTrap) !=
	                 NGetTrapAddress((short)_Unimplemented, ToolTrap));
}

/****************************** ColorGamma_memset (0xA0044B1C, 134B) *************************/
static void *ColorGamma_memset(void *ptr, unsigned char val, long len)
{
	register unsigned char *charp = (unsigned char *)ptr;

	if (len & 3) {
		register long len3 = len & 3;
		len -= len3;
		charp--;
		for (; len3 > 0; --len3)
			(*++charp) = val;
	}
	if (len > 4) {
		register unsigned long *longp = (unsigned long *)charp;
		register unsigned long longval = 0;
		register long len4;

		if (val) {
			longval = (unsigned long)val | ((unsigned long)val << 8);
			longval |= longval << 16;
		}
		longp--;
		for (len4 = len >> 2; len4 > 0; --len4)
			(*++longp) = longval;
		charp = (unsigned char *)longp;
		len = len & 3;
	}
	charp--;
	for (; len > 0; --len)
		(*++charp) = val;

	return ptr;
}
