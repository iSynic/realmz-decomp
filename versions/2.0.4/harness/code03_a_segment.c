/*
 * Realmz 2.0.4 — CODE 3 Unit A (0x0004..0x2119, 4 functions).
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

extern MonsterRecord204 monster204[];
#define monster monster204

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern unsigned char f70e_a, f70f_b;
extern char encountflag;
extern Rect backrect;
extern BitMap **gbuff1;
extern char blankround;
extern char showcast;
extern short inspell_s, incombat_s, scribing_s;
extern short winx_a4c8, winy_a4c6;
extern char cast_count_a49b, mute_a4a7, showspellhelp_a4a8;
extern Point point;
extern short curControlValue;
extern short loop_g;
extern char monsterup;
extern char target_g[20][2];
extern char track[60];
extern char defaultspell;
extern char lastcaste;
extern char lastspell[6][2];

extern short check_43a(short tile, short a, short b);
extern void loadspell(short caste, short lvl, short num);
extern void upbutton(short flag);
extern void downbutton(short flag);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void bodyground(short who, ...);
extern void showque(void);
extern void drawbody(short who, short a, short b);
extern void showtargets(short mode);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void center_who(short who);
extern void sound(short id);
extern void fastplot(short tile, Rect r, short a, short b);
extern void resolvespell(void);
extern void spelltargets(short lp, short m);
extern void in_func(long n);
extern void out_func(void);
extern void helper_217_seg12(short idx);
extern void helper_113_seg08(short portrait, Rect r, short caste);
extern short cancast(short who);
extern void warn(short id);
extern void spellinfoupdate(void);

short castspell(void);
void showspelllist(void);
void centerpict();
void centerfield();

#include "castspell.c"
#include "showspelllist.c"
#include "centerpict.c"
#include "centerfield.c"
