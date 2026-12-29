/*
 * Cross-segment stubs and globals for Realmz 3.3 CODE 3 Unit A1 (3 funcs).
 */

#include "realmz_globals.h"

typedef struct {
	short caste;
	short level;
	short num;
	short power;
} QuickSpellEntry;

char killparty, charnum, charselectnew, castcaste, castlevel, castnum;
char powerlevel, charup, encountflag;
char defaultspell, lastcaste;
short inspell_s, incombat_s, scribing_s, font, t, key;
short winx_a4c8, winy_a4c6, quickmode;
unsigned char quickslot_b;
char cast_count_a49b, mute_a4a7, showspellhelp_a4a8;
long templong;
GrafPtr thePort;
short itemType, itemHit;
char select[10];
char spellinfo[30];
char track[110];
char lastspell[10][2];
short lastpower[10];
QuickSpellEntry quickspells[2][10];
DialogPtr spellwindow, gCurrent, whichDialog;
Rect itemRect, buttonrect, quickrect;
Handle itemHandle;
RGBColor greycolor, cyancolor;
PicHandle picLightGreen, picLightYellow, picLightRed;
PixPatHandle gBackPixPat;
CCrsrHandle sword;
EventRecord gTheEvent;
CharRecord c[2];
Str255 tempstr;

unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
void loadspell(short caste, short lvl, short num) { (void)caste; (void)lvl; (void)num; }
void upbutton(short flag) { (void)flag; }
void downbutton(short flag) { (void)flag; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void pict(short id, Rect r) { (void)id; (void)r; }
void sound(short id) { (void)id; }
void in_func(long n) { (void)n; }
void out_func(void) {}
void helper_218_seg12(short idx) { (void)idx; }
void helper_113_seg08(short portrait, Rect r, short caste) { (void)portrait; (void)r; (void)caste; }
short cancast(short who) { (void)who; return 1; }
void warn(short id) { (void)id; }
void spellinfoupdate(void) {}

extern short castspell(void);
extern short showspelllist(void);
extern void drawquickslot(short offset);

void main(void)
{
	castspell();
	showspelllist();
	drawquickslot(1);
}
