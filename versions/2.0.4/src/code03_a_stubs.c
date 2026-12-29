/*
 * Cross-segment stubs and globals for Realmz 2.0.4 CODE 3 Unit A (4 funcs).
 */

#include "realmz_globals.h"

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6[45];
} MonsterRecord204;

char killparty, charnum, charselectnew, scribing, castcaste, castlevel, castnum;
char powerlevel, charup, lightthresh, incombat, encountflag;
char blankround, showcast, monsterup, defaultspell, lastcaste;
unsigned char nummon, f70e_a, f70f_b;
Boolean inspell;
short inspell_s, incombat_s, scribing_s, font, t;
short winx_a4c8, winy_a4c6;
char cast_count_a49b, mute_a4a7, showspellhelp_a4a8;
long templong;
GrafPtr thePort;
Point point;
short temp, itemType, itemHit, delayspeed, curControlValue, loop_g;
long fieldx, fieldy;
char select[10];
char spellinfo[30];
char pos[10][2];
char monpos[40][2];
char q[60];
char track[60];
char target_g[20][2];
char lastspell[6][2];
WindowPtr mainwin, look;
DialogPtr spellwindow, gCurrent;
Rect itemRect, buttonrect, spellrect, icon, backrect;
Handle itemHandle;
PixMapHandle gthePixels;
BitMap **gbuff1;
RGBColor greycolor, cyancolor;
PicHandle picLightGreen, picLightYellow, picLightRed;
CCrsrHandle sword;
CharRecord c[2];
MonsterRecord204 monster204[2];
Str255 tempstr;
short field[90][90];

unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
short check_43a(short tile, short a, short b) { (void)tile; (void)a; (void)b; return 0; }
void loadspell(short caste, short lvl, short num) { (void)caste; (void)lvl; (void)num; }
void upbutton(short flag) { (void)flag; }
void downbutton(short flag) { (void)flag; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void bodyground(short who, ...) { (void)who; }
void showque(void) {}
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }
void showtargets(short mode) { (void)mode; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void pict(short id, Rect r) { (void)id; (void)r; }
void center_who(short who) { (void)who; }
void sound(short id) { (void)id; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void resolvespell(void) {}
void spelltargets(short lp, short m) { (void)lp; (void)m; }
void in_func(long n) { (void)n; }
void out_func(void) {}
void helper_217_seg12(short idx) { (void)idx; }
void helper_113_seg08(short portrait, Rect r, short caste) { (void)portrait; (void)r; (void)caste; }
short cancast(short who) { (void)who; return 1; }
void warn(short id) { (void)id; }
void spellinfoupdate(void) {}

extern short castspell(void);
extern void showspelllist(void);
extern void centerpict();
extern void centerfield();

void main(void)
{
	castspell();
	showspelllist();
	centerpict(1, 0);
	centerfield(5, 5);
}
