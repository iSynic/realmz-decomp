/*
 * Stubs and globals for Realmz 3.3 CODE 16 Part C (0x37AA..0x49DD).
 */

#include <Memory.h>
#include <Resources.h>
#include <Files.h>
#include <Sound.h>
#include <Retrace.h>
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

typedef struct {
	VBLTask task;
	long savedA5;
} MyVBLTask;

MADMusic gMadMusic;
MADSpec *gCurMusic;
Channel gChan[32];
short gDriverMode;
short gTrackVol[32];
short gPL;
short gPat;
short gPartitionReader;
short gChanVol[32];
short gMadSpeed;
short gTempo;
short gInsVol[64];
short gTempoDiv;
short gNumTracks;
short gOutBits;
Boolean gSysHeap;
Boolean gReading;
Boolean gMusicEnd;
Boolean gAntiAliasing;
short gSpeedCounter;
short gMixTracks;
long gBufSize;
short gBufSizeW;
long gFreqBase;
unsigned short **gFreqTable;
short gInsChan[64];
Ptr gVBLStubPtr;
Ptr gVolTable;
Ptr gIntDataPtr;
Ptr gIntDataPtr2;
Boolean gRepeatMusic;
Boolean gPlayMode;
Boolean gStereo;
short gPeriodTable[88][16];
long gTickDiv;
long gBufCounter;
long gTickCounter;
MyVBLTask gVBLTask;
short gMIDIRefNum;
SndChannelPtr gSndChan;
short gMIDIIns[32];
short gMIDINote[32];
short gMIDIVel[32];

pascal OSErr stub_FSOpen(Str255 fileName, short vRefNum, short *refNum) { (void)fileName; (void)vRefNum; (void)refNum; return 0; }
pascal OSErr stub_GetEOF(short refNum, long *logEOF) { (void)refNum; (void)logEOF; return 0; }
pascal OSErr stub_FSClose(short refNum) { (void)refNum; return 0; }
pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr) { (void)refNum; (void)count; (void)buffPtr; return 0; }
pascal OSErr stub_SetFPos(short refNum, short posMode, long posOff) { (void)refNum; (void)posMode; (void)posOff; return 0; }

void MADClearChannels(void) {}
void MADSetPeriod(Channel *ch, Boolean flag) { (void)ch; (void)flag; }
void MADDoEffect(Channel *ch) { (void)ch; }
void MADDoTickEffect(Channel *ch, short speed) { (void)ch; (void)speed; }
void MADDriverInitMode(short mode) { (void)mode; }
void Sampler16StereoInterp(void) {}
void Sampler8StereoInterp(void) {}
Cmd *GetMADCommand(short row, short track, PatHeader *pat) { (void)row; (void)track; (void)pat; return 0L; }
void Sampler16Stereo(void) {}
void Sampler16Multi(void) {}
void Sampler16Mono(void) {}
void Sampler8Mono(void) {}
void Sampler8Stereo(void) {}
void Sampler8Multi(void) {}
void CloseSndChannel(void) {}
void StopDoubleBuffer(void) {}
void RestartDoubleBuffer(void) {}
void NoteTickUpdate(void) {}
void Interpolate16Stereo(Ptr buf) { (void)buf; }
void RemoveVBLDummy(void) {}
void KillVBLTask(void) {}
void CopyASCMono(void) {}
void CopyASCStereo(void) {}

extern short MADLoadMusicRsrc(OSType resType, short resID);
extern short MADLoadMusicPtr(Ptr memPtr);
extern short MADLoadMusicFile(Str255 fName);
extern short MADStartDriver(void);
extern short MADStopDriver(void);
extern short MADDisposeDriver(void);
extern short MADReset(void);
extern short MADDisposeMusic(void);
extern void MIDINoteOff(short ch, short note, short vel);
extern void MIDINoteOn(Channel *chan, short ch, short note);
extern void KillVolTable(void);
extern short InitVolTable(long numChn, long bits, Boolean stereo);
extern void MADChangeTracks(short numTracks);
extern void KillFreqTable(void);
extern short LoadPeriodTable(void);
extern short InitFreqTable(long rate, long bufSize);
extern short MADPlaySoundData(Ptr soundPtr, long size, long ch, long note, long ampBits, long loopBeg, long loopSize);
extern void MADReadNote(Channel *ch, Cmd *cmd);
extern void ASCSoundEnable(void);
extern void ASCSoundWait(void);
extern void ASCSoundClear(void);
extern short MADAttachDriver(MADMusic music);
extern PatHeader *DecompressMAD1(PatHeader *src);
extern PatHeader *CompressMAD1(PatHeader *src);
extern Ptr MACEExpand(Ptr src, long *sizePtr);
extern long MADIdentity(long val);
extern short MADLoadMusic(short refNum, short mode, Handle rsrcH, Ptr memPtr);
extern void AWACReset(void);
extern void AWACInterrupt(void);
extern void VBLSoundProc(void);
extern Boolean MADDirectSave(Ptr buf, short mode, short bits);

int main(void)
{
	MADLoadMusicRsrc(0, 0);
	MADLoadMusicPtr(0L);
	MADLoadMusicFile((unsigned char *)"");
	MADStartDriver();
	MADStopDriver();
	MADDisposeDriver();
	MADReset();
	MADDisposeMusic();
	MIDINoteOff(0, 0, 0);
	MIDINoteOn(0L, 0, 0);
	KillVolTable();
	InitVolTable(0, 0, 0);
	MADChangeTracks(0);
	KillFreqTable();
	LoadPeriodTable();
	InitFreqTable(0, 0);
	MADPlaySoundData(0L, 0, 0, 0, 0, 0, 0);
	MADReadNote(0L, 0L);
	ASCSoundEnable();
	ASCSoundWait();
	ASCSoundClear();
	MADAttachDriver(gMadMusic);
	DecompressMAD1(0L);
	CompressMAD1(0L);
	MACEExpand(0L, 0L);
	MADIdentity(0);
	MADLoadMusic(0, 0, 0L, 0L);
	AWACReset();
	AWACInterrupt();
	VBLSoundProc();
	MADDirectSave(0L, 0, 0);
	return 0;
}
