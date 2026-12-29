/*
 * Realmz 3.3 -- CODE 3 Unit A1 (0x0004..0x1CFF, 3 functions: castspell, showspelllist, drawquickslot).
 */

#include "realmz_globals.h"

typedef struct {
	short caste;
	short level;
	short num;
	short power;
} QuickSpellEntry;

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern char encountflag;
extern short inspell_s, incombat_s, scribing_s;
extern short winx_a4c8, winy_a4c6, key;
extern short quickmode;
extern unsigned char quickslot_b;
extern Rect quickrect;
extern char cast_count_a49b, mute_a4a7, showspellhelp_a4a8;
extern char track[110];
extern char defaultspell, lastcaste;
extern char lastspell[10][2];
extern short lastpower[10];
extern QuickSpellEntry quickspells[10][10];
extern PixPatHandle gBackPixPat;
extern EventRecord gTheEvent;
extern DialogPtr whichDialog;

extern void loadspell(short caste, short lvl, short num);
extern void upbutton(short flag);
extern void downbutton(short flag);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void sound(short id);
extern void in_func(long n);
extern void out_func(void);
extern void helper_218_seg12(short idx);
extern void helper_113_seg08(short portrait, Rect r, short caste);
extern short cancast(short who);
extern void warn(short id);
extern void spellinfoupdate(void);

short castspell(void);
short showspelllist(void);
void drawquickslot(short offset);

#include "castspell.c"
#include "showspelllist.c"
#include "drawquickslot.c"
