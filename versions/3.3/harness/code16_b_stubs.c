/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3
 * for Realmz 3.3 CODE 16 Part B (Functions 3..22: 0x2000..0x37A9).
 */

typedef Ptr SndChannelPtr;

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
	long size;
	char pad[0x20];
	long Cmds[1];
} PatData;

typedef struct {
	char pad0[0x4C];
	char insTable[0xD25 - 0x4C];
	unsigned char numPointers;   /* +0xD25 */
	unsigned char oPointers[128]; /* +0xD26 */
} MADSpec;

/* Globals for fade_gamma, show_splash, delay */
char nofade;
char nodelay;
short screenWidth;
short screenHeight;
short GlobalTop;
short GlobalLeft;
EventRecord gSplashEvent;
short delayspeed;

/* PlayerPRO / MADLibrary globals (compact sizes to stay under 32 KB A5 limit) */
short **NoteTable[10];
short vibtab[64];
MADSpec *CurHeader;
unsigned char *SamplePtr[10];
short PeriodTable[84][16];
Channel chan[32];
short gMode;
short gMadSpeed;
short gTempo;
short gPatPos;
short gPatIdx;
short gOrderPos;
unsigned char gTrackVol[32];
short gTrackPan[32];
short gMasterVol1;
short gMasterVol2;
short gNumTracks;
short gBits;
char gUseSysHeap;
char gPlaying;
char gEndReached;
char gAutoRepeat;
char gLoopMusic;
char gUseFilter;
char gStereo;
short gCurTrackCount;
long gBufSize;
long gSampleRateDiv;
long gBaseOffset;
Ptr gVolTable;
Ptr gMixOutBuf;
Ptr gMixOutBuf2;
long gSndRateFixed;
long gBufBytes;
long gCurTick;
long gMaxTick;
SndChannelPtr gSndChan;
long gSndOutRef;
long *gMixBuf16;
short *gMixBuf8;
unsigned char *gClipTab;

/* Cross-segment stubs */
short gama_setup(void) { return 1; }
void gama_set(GDHandle gd, short level) { (void)gd; (void)level; }
void hide_menubar(void) {}
void show_menubar(void) {}
short CheckSoundManager(void) { return 0; }
short CreateVolumeTable(long tracks, long bits, Boolean stereo) { (void)tracks; (void)bits; (void)stereo; return 0; }
short CreateNoteTable(long rate, long bufSize) { (void)rate; (void)bufSize; return 0; }
void InstallDBRoutine(void) {}
void InitCase8(void) {}
short InitDirectSound(long flags) { (void)flags; return 0; }

/* Entry point referencing root CODE 16 Part B functions */
extern void show_splash(short ticks);
extern void CheckPeriod(Channel *ch, Boolean dir);
extern void DoEffect(Channel *ch, short tick);
extern void SetUpEffect(Channel *ch);
extern void CloseMixBuf(short mode);
extern void DirectSaveStereo16(void);
extern void DirectSaveStereo8(void);
extern long *GetMADCommand(short row, short track, PatData *pat);
extern short RInitMusic(short mode, short tracks, Boolean useSysHeap);

void main(void)
{
	show_splash(10);
	CheckPeriod(&chan[0], 0);
	DoEffect(&chan[0], 0);
	SetUpEffect(&chan[0]);
	CloseMixBuf(9);
	DirectSaveStereo16();
	DirectSaveStereo8();
	GetMADCommand(0, 0, 0L);
	RInitMusic(1, 4, 0);
}
