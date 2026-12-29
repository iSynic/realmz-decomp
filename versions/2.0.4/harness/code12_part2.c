/*
 * Realmz 2.0.4 CODE 12 (part 2: 0x1A14..0x27D1) - Buffers, Party Helpers,
 * Saving Throws, Quit Cleanup, Scenario Loading, and Multi-Channel Sound.
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

typedef struct {
	char pad0[0x15];
	char undead_flag;       /* +0x15 */
	char attacks[6][4];     /* +0x16 .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad2[0xD2 - 0x3A]; /* total 0xD2 = 210 */
} Monster204;

extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
pascal OSErr SetDepth204(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth204

extern Monster204 mon204[];
extern short incombat204;
extern char partyflag;
extern char monpos_flag;
extern char linex, liney;
extern char curchan, maxchan;
extern char spell_e18, spell_e1b, spell_e1c, caster_d58;
extern char currentDepth;
extern char flag_e700;
extern short soundvol, origvol, gScenRes;
extern PixMapHandle gbuff2pm, gbuff3pm;
extern BitMap **gbuff1;
extern BitMap linebm;
extern Rect backrect, liner1, liner2;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern SndChannelPtr sndchan[8];
extern Handle sndhandle;
extern char basepath[64];
extern char quitbuf[16];

extern void helper_44a(void);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void warn(short id);
extern short inview(short coord, short a, short b);
extern void centermap(short x, short y);
extern short Rand(short max);
extern void delay(short ticks);
extern short checkdemo(void);
extern void savechar(short who, short mode);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void DialogStr(short item, char *s);
extern void stub_140_seg09(void);
extern void scratch(short id);

short allocbuffers(void);
void drawparty();
void updatepartyselect(void);
void centeronwho();
void memout(void);
short checksave(short kind, short who);
short checkstat(short stat, short who);
void initbuffers(void);
void drawline(void);
void quitgame(void);
void makepath(char *sub);
void saveback(void);
void restoreback(void);
short openscenario();
void quiet(short id);
void sound(short id);

#include "GWorldInit.c"
#include "main_seg12.c"
#include "partyselect_seg12.c"
#include "centeronwho.c"
#include "misc_seg12.c"
#include "files_seg12.c"
#include "checkstat.c"
#include "GWorldInit_seg12.c"
#include "quitgame.c"
#include "makepath.c"
#include "saveback.c"
#include "openscenario.c"
#include "quiet.c"
