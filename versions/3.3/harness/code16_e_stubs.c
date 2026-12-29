/*
 * Stubs and globals for Realmz 3.3 CODE 16 Part E (0x57B2..0x6A0B).
 */

#include <Memory.h>
#include <Files.h>
#include <Sound.h>
#include <OSUtils.h>

typedef struct {
	unsigned char ins;
	unsigned char note;
	unsigned char cmd;
	unsigned char arg;
} Cmd;

typedef struct {
	long size;
	OSType compMode;
	char name[20];
	long patBytes;
	long unused2;
} PatHeader;

typedef struct {
	char name[32];
	long size;
	unsigned char fineTune;
	unsigned char vol;
	short amp;
	short numSamples;
	unsigned char bits;
	unsigned char pad2b;
	long loopBeg;
	long loopSize;
} InstrData;

typedef struct {
	OSType MAD;
	char name[32];
	InstrData fid[64];
	unsigned char numPat;
	unsigned char numPointers;
	unsigned char oPointers[128];
	unsigned char numChn;
	unsigned char padDA7;
} MADSpec;

typedef struct {
	MADSpec *header;
	PatHeader *partition[200];
	char *sample[64];
} MADMusic;

typedef struct {
	char *maxPtr;
	char *curPtr;
	char *begPtr;
	long loopBeg;
	long loopSize;
	short ins;
	short insOld;
	short fineTune;
	short note;
	short noteOld;
	short period;
	short periodOld;
	short pad22;
	short vol;
	short cmd;
	unsigned char arg;
	unsigned char pad29;
	char pad2a[8];
	short amp;
	char pad34[18];
	short ID;
	short ampBits;
	char *samplePtr;
	Boolean loopFlag;
	char pad4f;
} Channel;

MADMusic gMadMusic;
MADSpec *gCurMusic;
Channel gChan[32];
short gDriverMode;
short gPL;
short gPat;
short gPartitionReader;
short gMadSpeed;
short gTempo;
short gTempoDiv;
short gNumTracks;
Boolean gReading;
Boolean gMusicEnd;
Boolean gAntiAliasing;
short gSpeedCounter;
long gBufSize;
short gBufSizeW;
Ptr gIntDataPtr;
Ptr gIntDataPtr2;
Boolean gRepeatMusic;
Boolean gPlayMode;
short gPeriodTable[88][16];
long gTickDiv;
long gBufCounter;
long gTickCounter;
SndDoubleBufferHeader gDBHeader;
SndChannelPtr gSndChanDB;

pascal OSErr stub_FSOpen(Str255 fileName, short vRefNum, short *refNum) { (void)fileName; (void)vRefNum; (void)refNum; return 0; }
pascal OSErr stub_GetEOF(short refNum, long *logEOF) { (void)refNum; (void)logEOF; return 0; }
pascal OSErr stub_FSClose(short refNum) { (void)refNum; return 0; }
pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr) { (void)refNum; (void)count; (void)buffPtr; return 0; }
pascal long stub_GetPtrSize(Ptr p) { (void)p; return 0; }
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }

void MADClearChannels(void) {}
void MADSetPeriod(Channel *ch, Boolean flag) { (void)ch; (void)flag; }
void MADDoTickEffect(Channel *ch, short speed) { (void)ch; (void)speed; }
void MADReadNote(Channel *ch, Cmd *cmd) { (void)ch; (void)cmd; }
Cmd *GetMADCommand(short row, short track, PatHeader *pat) { (void)row; (void)track; (void)pat; return 0L; }
void Sampler16Stereo(void) {}
void Sampler16StereoInterp(void) {}
void Sampler8StereoInterp(void) {}
void Sampler8Stereo(void) {}
void Sampler8Mono(void) {}

extern SndChannelPtr CreateSndChannel(long init);
extern short CloseSndChannel(void);
extern short OpenSndChannel(long init);
extern short GetSoundHeaderLen(void);
extern short StartDoubleBuffer(SndChannelPtr ch);
extern void StopDoubleBuffer(void);
extern void RestartDoubleBuffer(void);
extern void NoteTickUpdate(void);
extern void Interpolate8Mono(unsigned char *buf);
extern void Interpolate8Stereo(unsigned char *buf);
extern void Interpolate16Stereo(short *buf);
extern pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf);
extern void TestMODFormat(OSType sig, short *numIns, long *patSize, short *numChn, Ptr modPtr);
extern short FindNoteFromPeriod(short period);
extern void LoadMODFile(Str255 fName, short vRefNum);
extern void *GetMODCommandPtr(short row, short track, short pat, short numChn, Ptr patBase);
extern short ConvertMODToMAD(Ptr modPtr, long modSize, MADMusic *dst);
extern Ptr ConvertMADToMOD(MADMusic *src);

int main(void)
{
	CreateSndChannel(0);
	CloseSndChannel();
	OpenSndChannel(0);
	GetSoundHeaderLen();
	StartDoubleBuffer(0L);
	StopDoubleBuffer();
	RestartDoubleBuffer();
	NoteTickUpdate();
	Interpolate8Mono(0L);
	Interpolate8Stereo(0L);
	Interpolate16Stereo(0L);
	MyDoubleBackProc(0L, 0L);
	TestMODFormat(0, 0L, 0L, 0L, 0L);
	FindNoteFromPeriod(0);
	LoadMODFile((unsigned char *)"", 0);
	GetMODCommandPtr(0, 0, 0, 0, 0L);
	ConvertMODToMAD(0L, 0, 0L);
	ConvertMADToMOD(0L);
	return 0;
}
