/*
 * Realmz 2.0.4 - CODE 10 Part A (Functions 0-6: 0x0004..0x1F6E).
 *
 * showresults, showspellinfo, spellinfoupdate, ShowStats, showtargets_10,
 * spelllist, spelleffect.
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
	char type0;
	char type1;
	char pad2a_0[8];
	char attacks[6][4];
	char pad2a_post[2];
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
	char pad6[46];
} MonsterRecord204;

extern MonsterRecord204 monster204[];
extern MonsterRecord204 monpick204;
extern short incombat204;
extern short inspell204;
extern short defaultfont;
#define monster monster204
#define monpick monpick204
#define incombat incombat204
#define inspell inspell204

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *dst, char *src, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern GrafPtr thePort;
extern Rect spellrect2;
extern Rect bigspellrect;
extern Rect bodyrect;
extern Rect infosmall;
extern Rect lookrect;
extern BitMap gmaps;
extern short itemused;
extern short damage, specdamage, oldspeed;
extern short winx, winy;
extern short canundo;
extern short poisoned, regenerate;
extern char behind, attackloop, rotate;
extern char target[20][2];
extern PixPatHandle greyppat;
extern char fumble_disabled;

extern void string(short val);
extern short Rand(short max);
extern short randrange(short a, short b);
extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern void fastplot(short tile, Rect r, short a, short b, short c);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void delay(short ticks);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void updatecontrols(void);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);
extern void centeronwho(short who);
extern void showresult(short target, short iconid, short val);
extern void plotportrait(short id, Rect r, short caste);
extern void downbutton();
extern void upbutton();

void showresults(short tar, short special, short from);
void showspellinfo(void);
void spellinfoupdate(void);
void ShowStats(void);
void showtargets_10();
void spelllist();
short spelleffect(short t);

#include "showresults_seg10.c"
#include "showspellinfo.c"
#include "showstats.c"
#include "showtargets_seg10.c"
#include "spelllist.c"
#include "spelleffect.c"
