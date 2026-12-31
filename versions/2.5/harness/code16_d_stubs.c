/*
 * Stubs and globals for Realmz 3.3 CODE 16 Part D (0x49DE..0x57B1).
 */

#include <Memory.h>
#include <Retrace.h>
#include <OSUtils.h>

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

Channel gChan[32];
short gChanVol[32];
short gNumTracks;
short gMixTracks;
long gBufSize;
short gBufSizeW;
long gFreqBase;
unsigned short **gFreqTable;
Ptr gVBLStubPtr;
Ptr gVolTable;
Ptr gIntDataPtr;
MyVBLTask gVBLTask;

void VBLSoundProc(void) {}

extern void SetSoundVector(Ptr proc, long mask, long slot);
extern void ClearSoundVector(long slot);
extern void InitVBLTask0(void);
extern void RemoveVBLDummy(void);
extern void InitVBLTask(void);
extern void KillVBLTask(void);
extern void InstallVBLTask(VBLTask *vbl);
extern void CopyASCMono(void);
extern void CopyASCStereo(void);
extern void SampleInt16_8(Channel *ch, short *dst);
extern void SampleInt16_16(Channel *ch, short *dst);
extern void SampleInt16(Channel *ch, short *dst);
extern void Sampler16Stereo(void);
extern void SampleInt16Multi_8(Channel *ch, short *dst, short stride);
extern void SampleInt16Multi_16(Channel *ch, short *dst, short stride);
extern void SampleInt16Multi(Channel *ch, short *dst, short stride);
extern void Sampler16Multi(void);
extern void Sampler16Mono(void);
extern void SampleInt8_8(Channel *ch, unsigned char *dst);
extern void SampleInt8_16(Channel *ch, unsigned char *dst);
extern void SampleInt8Multi_8(Channel *ch, unsigned char *dst, short stride);
extern void SampleInt8Multi_16(Channel *ch, unsigned char *dst, short stride);
extern void SampleInt8(Channel *ch, unsigned char *dst);
extern void SampleInt8Multi(Channel *ch, unsigned char *dst, short stride);
extern void Sampler8Mono(void);
extern void Sampler8Stereo(void);
extern void Sampler8Multi(void);
extern short MADStubZero(void);

int main(void)
{
	SetSoundVector(0L, 0, 0);
	ClearSoundVector(0);
	InitVBLTask0();
	RemoveVBLDummy();
	InitVBLTask();
	KillVBLTask();
	InstallVBLTask(0L);
	CopyASCMono();
	CopyASCStereo();
	SampleInt16_8(0L, 0L);
	SampleInt16_16(0L, 0L);
	SampleInt16(0L, 0L);
	Sampler16Stereo();
	SampleInt16Multi_8(0L, 0L, 1);
	SampleInt16Multi_16(0L, 0L, 1);
	SampleInt16Multi(0L, 0L, 1);
	Sampler16Multi();
	Sampler16Mono();
	SampleInt8_8(0L, 0L);
	SampleInt8_16(0L, 0L);
	SampleInt8Multi_8(0L, 0L, 1);
	SampleInt8Multi_16(0L, 0L, 1);
	SampleInt8(0L, 0L);
	SampleInt8Multi(0L, 0L, 1);
	Sampler8Mono();
	Sampler8Stereo();
	Sampler8Multi();
	MADStubZero();
	return 0;
}
