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
extern short gMadSpeed;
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

void delay_seg16(short timedelay);

#include "fade.c"
#include "show_splash.c"
#include "delay_seg16.c"
#include "DoVolSlide.c"
#include "CheckPeriod.c"
#include "DoEffect.c"
#include "SetUpEffect.c"
#include "InitMixBuf.c"
#include "CloseMixBuf.c"
