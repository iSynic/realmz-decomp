/*
 * Realmz 3.3 CODE 16 Part B1 (Segment 16, Functions 3..11)
 *
 * Functions:
 *   3: fade_gamma  (0xA0102000,  78 B)
 *   4: show_splash (0xA010204E, 286 B)
 *   5: delay       (0xA010216C,  58 B)
 *   6: DoVolSlide  (0xA01021A6,  62 B)
 *   7: CheckPeriod (0xA01021E4, 106 B)
 *   8: DoEffect    (0xA010224E, 690 B)
 *   9: SetUpEffect (0xA0102500, 816 B)
 *  10: InitMixBuf  (0xA0102830, 168 B)
 *  11: CloseMixBuf (0xA01028D8,  60 B)
 */

/* PlayerPRO + splash/fade/delay types */

typedef struct {
	unsigned char *maxPtr;  /* +0x00 */
	unsigned char *curPtr;  /* +0x04 */
	long pad08;             /* +0x08 */
	long loopBeg;           /* +0x0C */
	long loopSize;          /* +0x10 */
	short ins;              /* +0x14 */
	short prevIns;          /* +0x16 */
	short fineTune;         /* +0x18 */
	short note;             /* +0x1A */
	short noteOld;          /* +0x1C */
	short periodOld;        /* +0x1E */
	short period;           /* +0x20 */
	short vibPeriod;        /* +0x22 */
	short vol;              /* +0x24 */
	short cmd;              /* +0x26 */
	unsigned char arg;      /* +0x28 */
	char pad29;             /* +0x29 */
	short arp[3];           /* +0x2A */
	short arpindex;         /* +0x30 */
	short viboffset;        /* +0x32 */
	short vibdepth;         /* +0x34 */
	short slide;            /* +0x36 */
	short pitchgoal;        /* +0x38 */
	short pitchrate;        /* +0x3A */
	short pitchrateOld;     /* +0x3C */
	short volcmd;           /* +0x3E */
	short vibrato;          /* +0x40 */
	short vibOld;           /* +0x42 */
	short pad44;            /* +0x44 */
	short ID;               /* +0x46 */
	short amp;              /* +0x48 */
	long curSample;         /* +0x4A */
	char pad4e;             /* +0x4E */
	char pad4f;             /* +0x4F */
} Channel;

typedef struct {
	char pad0[0x4C];
	char insTable[0xD25 - 0x4C];
	unsigned char numPointers;
	unsigned char oPointers[128];
} MADSpec;

extern char nofade;
extern char nodelay;
extern short screenWidth;
extern short screenHeight;
extern short GlobalTop;
extern short GlobalLeft;
extern EventRecord gSplashEvent;
extern short delayspeed;

extern short **NoteTable[10];
extern short vibtab[64];
extern MADSpec *CurHeader;
extern unsigned char *SamplePtr[10];
extern short PeriodTable[84][16];
extern short gSpeed;
extern short gTempo;
extern short gPatPos;
extern short gPatIdx;
extern short gOrderPos;
extern char gPlaying;
extern char gEndReached;
extern char gLoopMusic;
extern long gBufSize;
extern long *gMixBuf16;
extern short *gMixBuf8;
extern unsigned char *gClipTab;

extern short gama_setup(void);
extern void gama_set(GDHandle gd, short level);
extern void hide_menubar(void);
extern void show_menubar(void);
extern void CleanDriver(void);

void delay(short timedelay);

/******************* fade_gamma (CODE 16 + 0x2000, 78 B) *********************/
void fade_gamma(short dir, short step)
{
	short i;

	if (gama_setup()) {
		if (!dir) {
			for (i = 100; i >= 0; i -= step) {
				gama_set(GetMainDevice(), i);
			}
		} else {
			for (i = 0; i <= 100; i += step) {
				gama_set(GetMainDevice(), i);
			}
		}
	}
}

/******************* show_splash (CODE 16 + 0x204E, 286 B) *******************/
void show_splash(short ticks)
{
	WindowPtr win;
	DialogPtr dlg;
	Rect r;
	Rect unused;

	HideCursor();
	if (!nofade) fade_gamma(0, 2);
	hide_menubar();
	win = GetNewCWindow(132, 0L, (WindowPtr)-1L);
	SizeWindow(win, screenWidth, screenHeight, FALSE);
	dlg = GetNewDialog(175, 0L, (WindowPtr)-1L);
	MoveWindow(dlg, GlobalLeft + 1, GlobalTop + 1, FALSE);
	DrawDialog(dlg);
	r.left = 0;
	r.top = 0;
	r.right = 640;
	r.bottom = 460;
	if (!nofade) fade_gamma(1, 1);

	if (ticks < 0) {
		ShowCursor();
		FlushEvents(everyEvent, 0);
		for (;;) {
			WaitNextEvent(-1, &gSplashEvent, 0L, 0L);
			if (gSplashEvent.what == 1 || gSplashEvent.what == 3) break;
		}
		FlushEvents(everyEvent, 0);
	} else if (ticks && !nodelay) {
		delay(ticks);
	}

	if (!nofade) fade_gamma(0, 2);
	show_menubar();
	DrawMenuBar();
	DisposeWindow(win);
	DisposDialog(dlg);
	ShowCursor();
}

/******************* delay (CODE 16 + 0x216C, 58 B) **************************/
void delay(short timedelay)
{
	unsigned long oldtick;

	if (!timedelay) timedelay = delayspeed;
	oldtick = TickCount();
	while (!Button()) {
		if (TickCount() - oldtick > (unsigned long)timedelay) break;
	}
}

/******************* DoVolSlide (CODE 16 + 0x21A6, 62 B) *********************/
void DoVolSlide(Channel *ch, unsigned char arg)
{
	short lo, hi;

	lo = arg & 0x0F;
	hi = arg;
	if (lo != 0) ch->volcmd = -lo;
	else ch->volcmd = hi >> 4;
}

/******************* CheckPeriod (CODE 16 + 0x21E4, 106 B) *******************/
void CheckPeriod(Channel *ch, Boolean dir)
{
	short p;

	p = ch->period;
	if (p < 13) ch->period = 13;
	else if (p > 1918) ch->period = 1918;
	ch->periodOld = ch->period;
	if (dir) {
		while (!*NoteTable[ch->periodOld]) ch->periodOld++;
	} else {
		while (!*NoteTable[ch->periodOld]) ch->periodOld--;
	}
}

/******************* DoEffect (CODE 16 + 0x224E, 690 B) **********************/
void DoEffect(Channel *ch, short tick)
{
	switch (ch->cmd) {
	case 0:
		if (ch->arp[0]) {
			ch->arpindex++;
			if (ch->arpindex > 2) ch->arpindex = 0;
			ch->period = ch->arp[ch->arpindex];
		}
		break;

	case 1:
		if (ch->period > 13) {
			ch->period -= ch->slide;
		}
		break;

	case 2:
		if (ch->period < 1918) {
			ch->period += ch->slide;
		}
		break;

	case 3:
		if (ch->period != ch->pitchgoal) {
			if (ch->period < ch->pitchgoal) {
				ch->period += ch->pitchrate;
				if (ch->period > ch->pitchgoal) {
					ch->cmd = 0;
					ch->period = ch->pitchgoal;
				}
			} else if (ch->period > ch->pitchgoal) {
				ch->period -= ch->pitchrate;
				if (ch->period < ch->pitchgoal) {
					ch->cmd = 0;
					ch->period = ch->pitchgoal;
				}
			}
		}
		break;

	case 4:
		ch->viboffset += ch->vibrato;
		ch->viboffset &= 0x3F;
		ch->period = (short)(((long)ch->vibdepth * (long)vibtab[ch->viboffset]) / 256) + ch->vibPeriod;
		break;

	case 5:
		ch->cmd = 3;
		DoEffect(ch, tick);
		ch->cmd = 10;
		DoEffect(ch, tick);
		ch->cmd = 5;
		break;

	case 6:
		ch->cmd = 4;
		DoEffect(ch, tick);
		ch->cmd = 10;
		DoEffect(ch, tick);
		ch->cmd = 6;
		break;

	case 10:
		ch->vol += ch->volcmd;
		if (ch->vol < 0) ch->vol = 0;
		else if (ch->vol > 64) ch->vol = 64;
		break;

	case 11:
		if (tick == gSpeed - 1) {
			gOrderPos = ch->arg;
			gPatIdx = CurHeader->oPointers[gOrderPos];
			if (ch->arg >= CurHeader->numPointers) {
				gOrderPos = 0;
				gPatIdx = CurHeader->oPointers[0];
				CleanDriver();
				if (!gLoopMusic) gPlaying = FALSE;
				gEndReached = TRUE;
			}
			gPatPos = 0;
			ch->cmd = 0;
			ch->arg = 0;
		}
		break;

	case 13:
		if (tick == gSpeed - 1) {
			if (gPatPos != 0) {
				gOrderPos++;
				gPatIdx = CurHeader->oPointers[gOrderPos];
			}
			gPatPos = (ch->arg & 0x0F) + (ch->arg >> 4) * 10;
			if (gOrderPos >= CurHeader->numPointers) {
				gOrderPos = 0;
				gPatIdx = CurHeader->oPointers[0];
				CleanDriver();
				if (!gLoopMusic) gPlaying = FALSE;
				gEndReached = TRUE;
			}
			ch->cmd = 0;
			ch->arg = 0;
		}
		break;

	default:
		ch->cmd = 0;
		return;
	}

	if (tick == gSpeed - 1) {
		ch->arg = 0;
		ch->cmd = 0;
	}
}

/******************* SetUpEffect (CODE 16 + 0x2500, 816 B) *******************/
void SetUpEffect(Channel *ch)
{
	short noteIdx;

	switch (ch->cmd) {
	case 0:
		if (ch->arg == 0) {
			ch->arp[0] = 0;
		} else if (ch->note != 0) {
			noteIdx = ch->note + (ch->arg >> 4);
			if (noteIdx < 84) ch->arp[1] = PeriodTable[noteIdx][0];
			else DebugStr("\pTo LOW");
			noteIdx = ch->note + (ch->arg & 0x0F);
			if (noteIdx < 84) ch->arp[2] = PeriodTable[noteIdx][0];
			else DebugStr("\pTo LOW");
			ch->arpindex = 0;
			ch->arp[0] = ch->period;
		}
		break;

	case 1:
		if (ch->arg != 0) ch->slide = ch->arg;
		break;

	case 2:
		if (ch->arg != 0) ch->slide = ch->arg;
		break;

	case 3:
		if (ch->arg == 0) ch->pitchrate = ch->pitchrateOld;
		else ch->pitchrate = ch->arg;
		ch->pitchrateOld = ch->pitchrate;
		ch->arg = (unsigned char)ch->pitchrate;
		if (ch->note != 0) {
			ch->pitchgoal = ch->period;
			ch->period = PeriodTable[ch->noteOld][0];
		}
		break;

	case 4:
		if (ch->arg == 0) ch->arg = (unsigned char)ch->vibOld;
		else ch->vibOld = ch->arg;
		ch->vibPeriod = ch->period;
		if ((ch->arg >> 4) != 0) ch->vibrato = ch->arg >> 4;
		if ((ch->arg & 0x0F) != 0) ch->vibdepth = ch->arg & 0x0F;
		break;

	case 5:
		if (ch->note != 0) {
			ch->pitchgoal = ch->period;
			ch->period = PeriodTable[ch->noteOld][0];
		}
		DoVolSlide(ch, ch->arg);
		break;

	case 6:
		ch->vibPeriod = ch->period;
		DoVolSlide(ch, ch->arg);
		break;

	case 9:
		ch->curPtr = SamplePtr[ch->ins];
		ch->curPtr += (long)(*(short *)((char *)CurHeader + 0x4C + ch->ins * 0x34)) * (long)ch->arg * 256L;
		break;

	case 10:
		DoVolSlide(ch, ch->arg);
		break;

	case 12:
		ch->vol = ch->arg;
		if (ch->vol < 0) ch->vol = 0;
		else if (ch->vol > 64) ch->vol = 64;
		break;

	case 14:
		ch->cmd = 0;
		switch (ch->arg >> 4) {
		case 1:
			ch->period -= (ch->arg & 0x0F);
			break;
		case 2:
			ch->period += (ch->arg & 0x0F);
			break;
		case 5:
			ch->fineTune = ch->arg & 0x0F;
			ch->period = PeriodTable[ch->note][ch->fineTune];
			break;
		case 10:
			ch->vol += (ch->arg & 0x0F);
			if (ch->vol < 0) ch->vol = 0;
			else if (ch->vol > 64) ch->vol = 64;
			break;
		case 11:
			ch->vol -= (ch->arg & 0x0F);
			if (ch->vol < 0) ch->vol = 0;
			else if (ch->vol > 64) ch->vol = 64;
			break;
		}
		break;

	case 15:
		if (ch->arg < 32) {
			if (ch->arg != 0) gSpeed = ch->arg;
		} else {
			gTempo = ch->arg;
		}
		break;
	}
}

/******************* InitMixBuf (CODE 16 + 0x2830, 168 B) ********************/
void InitMixBuf(short mode)
{
	short i, j;
	long unused;

	if (mode == 9) {
		gMixBuf16 = (long *)NewPtrClear(gBufSize * 8L + 20L);
		if (!gMixBuf16) Debugger();
	}
	if (mode == 10) {
		gMixBuf8 = (short *)NewPtrClear(gBufSize * 4L + 20L);
		if (!gMixBuf8) Debugger();
		gClipTab = (unsigned char *)NewPtrClear(0x2000L);
		for (i = 0; i < 0x1000; i++) gClipTab[i] = 0;
		for (i = 0x1000, j = 0; i < 0x1100; i++, j++) gClipTab[i] = (unsigned char)j;
		for (i = 0x1100; i < 0x2000; i++) gClipTab[i] = 0xFF;
		gClipTab += 0x1000;
		gClipTab += 0x80;
	}
}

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
