/*
 * Realmz 3.3 CODE 16 Part D (functions 48..73, 0x49DE..0x57B1)
 * MADLibrary / PlayerPRO VBL/ASC helpers and 16-bit / 8-bit audio mixers.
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

/* Globals */
extern Channel gChan[32];
extern short gChanVol[32];
extern short gNumTracks;
extern short gMixTracks;
extern long gBufSize;
extern short gBufSizeW;
extern long gFreqBase;
extern unsigned short **gFreqTable;
extern Ptr gVBLStubPtr;
extern Ptr gVolTable;
extern Ptr gIntDataPtr;
extern MyVBLTask gVBLTask;

extern void VBLSoundProc(void);

/* Forward declarations */
void InstallVBLTask(VBLTask *vbl);

#include "SetSoundVector.c"
#include "ClearSoundVector.c"
#include "InitVBLTask0.c"
#include "RemoveVBLDummy.c"
#include "InitVBLTask.c"
#include "KillVBLTask.c"
#include "InstallVBLTask.c"
#include "CopyASCMono.c"
#include "CopyASCStereo.c"
#include "SampleInt16_8.c"
#include "SampleInt16_16.c"
#include "SampleInt16.c"
#include "Sampler16Stereo.c"
#include "SampleInt16Multi_8.c"
#include "SampleInt16Multi_16.c"
#include "SampleInt16Multi.c"
#include "Sampler16Multi.c"
#include "Sampler16Mono.c"
#include "SampleInt8_8.c"
#include "SampleInt8_16.c"
#include "SampleInt8Multi_8.c"
#include "SampleInt8Multi_16.c"
#include "SampleInt8.c"
#include "SampleInt8Multi.c"
#include "Sampler8Mono.c"
#include "Sampler8Stereo.c"
#include "Sampler8Multi.c"
#include "MADStubZero.c"
