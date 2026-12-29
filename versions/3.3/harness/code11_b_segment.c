/*
 * Realmz 3.3 - CODE 11 Part B (0xA00B255A..0xA00B2F99, 14 functions).
 * Shop gold/text helpers, party redraw/selection, viewport centering,
 * saving throws, attribute checks, targeting line, quit cleanup, and scenario open.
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
} Monster33;

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
pascal OSErr SetDepth33(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth33
pascal void DisposeGWorld33(Ptr offscreenGWorld)
	= {0x203C, 0x0004, 0x0004, 0xAB1D};
#define DisposeGWorld DisposeGWorld33

extern Monster33 mon33[];
extern short inspell_33;
extern PixPatHandle greypat;
extern PixPatHandle whitepat;
extern RGBColor shopcolor;
extern char partyflag;
extern char partyflag_2;
extern char monpos_flag;
extern char drawline_flag;
extern char linex, liney;
extern char spell_e18, spell_e1b, spell_e1c, caster_d58;
extern short save_bonus_flag;
extern char currentDepth;
extern char back_saved;
extern char flag_e700;
extern char music_active, music_disabled, fastquit, no_gamma;
extern short origvol, gScenRes;
extern BitMap **gbuff1;
extern BitMap linebm;
extern Rect backrect, liner1, liner2;
extern GDHandle gMainDevice;
extern Ptr gw1, gw2, gw3, gw4, gw5;
extern char basepath[64];

extern void string(short val);
extern void helper_44a(void);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void warn(short id);
extern short inview(short coord, short a, short b);
extern void centermap(short x, short y);
extern short Rand(short max);
extern void delay(short ticks);
extern void sound(short id);
extern void savechar(short who);
extern short checkdemo(void);
extern void DialogStr(short item, char *s);
extern void stub_118_seg09(void);
extern void stub_264_seg14(void);
extern void stub_310_seg16(void);
extern void stub_316_seg16(void);
extern void stub_314_seg16(void);
extern void stub_311_seg16(void);
extern void stub_304_seg16(short a, short b);
extern short ansi_gama_setup(void);
extern void ansi_gama_dispose(void);

void showgold(void);
void cleargoldboxes(short mode);
void clearshoptext(short side);
void drawparty();
void updatepartyselect(void);
void centeronwho();
short checksave(short kind, short who);
short checkstat(short stat, short who);
short drawline(void);
void quitgame(void);
void makepath(char *sub);
short saveback(void);
short restoreback(void);
short openscenario();

#include "showgold.c"
#include "cleargoldboxes.c"
#include "clearshoptext.c"
#include "drawparty.c"
#include "partyselect_seg11.c"
#include "centeronwho.c"
#include "files_seg11.c"
#include "checkstat.c"
#include "GWorldInit.c"
#include "quitgame.c"
#include "makepath.c"
#include "GWorldInit_seg11.c"
#include "openscenario.c"
