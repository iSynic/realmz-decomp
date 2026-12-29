/*
 * Realmz 3.3 CODE 12 (part 2: 0x1FBE..0x2D1B) - HUD Update, PixMap Buffers,
 * Sound/Music Driver, and Item Stats Display.
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

typedef struct {
	short ac;            /* +0x00 */
	short pad02;         /* +0x02 */
	short damage;        /* +0x04 */
	short pad06[24];     /* +0x06 .. +0x35 */
	short vssmall;       /* +0x36 */
	short pad38;         /* +0x38 */
	short heat;          /* +0x3A */
	short cold;          /* +0x3C */
	short electric;      /* +0x3E */
	short vsundead;      /* +0x40 */
	short vsdd;          /* +0x42 */
	short vsevil;        /* +0x44 */
} Item33;

typedef struct {
	char pad[1056];
} MADSpec33;

extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
pascal OSErr SetDepth33(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth33
extern pascal OSErr stub_Gestalt(OSType selector, long *response);
#define Gestalt stub_Gestalt
extern pascal OSErr stub_FSOpen(unsigned char *name, short vRefNum, short *refNum);
#define FSOpen stub_FSOpen
extern pascal OSErr stub_FSClose(short refNum);
#define FSClose stub_FSClose
extern pascal OSErr stub_FSRead(short refNum, long *count, Ptr buffPtr);
#define FSRead stub_FSRead
extern pascal OSErr stub_GetEOF(short refNum, long *logEOF);
#define GetEOF stub_GetEOF
extern pascal OSErr stub_SetVol(unsigned char *volName, short vRefNum);
#define SetVol stub_SetVol
extern pascal OSErr stub_GetFInfo(unsigned char *name, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal OSErr stub_HGetVol(unsigned char *volName, short *vRefNum, long *dirID);
#define HGetVol stub_HGetVol

extern short incombat33;
extern short soundvol;
extern short currentplay;
extern short musictoggle[20];
extern unsigned short musictracks;
extern char revertgame;
extern char currentDepth;
extern char curchan, maxchan;
extern char nomusic, Stopmusic, nodispose;
extern char musicplaying;
extern char hasStereo, has16Bit, hasSndMgr3, hasASC;
extern char landtype33;
extern char incombat_flag;
extern char iteminfo33;
extern long compactResult;
extern OSType musicFileType;
extern Handle gMenuBar;
extern MenuHandle gMenu1, gMenu2, musicmenu;
extern PicHandle gMainPic;
extern PixMapHandle gbuff1pm, gbuff2pm, gbuff3pm;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern SndChannelPtr sndchan[8];
extern Handle sndhandle33[4];
extern short snderr33;
extern char *madHeaderPtr;
extern Rect iconrect33;
extern Item33 item33;

extern void warn(short id);
extern void delay(short ticks);
extern void string(short val);
extern void tickcheck(void);
extern void centerpict_2(short mode);
extern void updatefat(short a, short b, short c);
extern void updatetorch(void);
extern void drawparty(short mode);
extern void restoreback(void);
extern void updatepartyselect(void);
extern void stub_187_seg11(short who);
extern void stub_164_seg10(long v);
extern void MADStop(void);
extern void MADDisposeMusic(void);
extern void MADReset(void);
extern short MADInitDriver(short mode, long rate);
extern void MADConvertMOD(Ptr data, long len, MADSpec33 *spec);
extern void MADLoadSpec(MADSpec33 spec);
extern short MADLoadMADF(unsigned char *name);
extern void MADSetTracks(short tracks);
extern void MADStart(void);

void updatemain();
short allocbuffers(void);
void memout(void);
void initbuffers(void);
void quiet(short id);
void music(short mode, short song);
void selectmusic(void);
short sound(short id);
void showitemstats(void);

#include "main_seg12.c"
#include "GWorldInit_seg12.c"
#include "misc_seg12.c"
#include "initbuffers.c"
#include "quiet.c"
#include "music.c"
#include "selectmusic.c"
#include "sound.c"
#include "showitems-showspecial_seg12.c"
