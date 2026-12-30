/* Realmz 3.3 -- seg16_b_p2.c (CODE 16) */
#include "variables.h"
#include "prototypes.h"

#define curSample samplePtr
#define pad4e loopFlag

#include "SampleInt8Stereo16.c"
#include "SampleInt16Stereo16.c"
#include "SampleStereo16.c"
#include "DirectSaveStereo16.c"
#include "SampleInt8Stereo8.c"
#include "SampleInt16Stereo8.c"
#include "SampleStereo8.c"
#include "DirectSaveStereo8.c"
#include "GetMADCommand.c"
#include "CleanDriver.c"
#include "playerpro.c"
