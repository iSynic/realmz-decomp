/*
 * Realmz 2.0.4 - CODE 10 Part A (Functions 7-10: 0x1F6E..0x4296).
 *
 * Spellselect, spelltargets, swap, takegold.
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
	char pad2a_post;
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	char pad2b[20];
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
	char pad6_a5[3];
	short maxsp_33;
	char pad6[40];
} MonsterRecord204;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	char powerlevel;
	char rotate;
	char phase;
	char castlevel;
} SpellField204;

extern MonsterRecord204 monster204[];
extern MonsterRecord204 monpick204;
extern SpellField204 spellfield204[60];
extern char area_data[20][7][7];
extern short incombat204;
extern short inspell204;
extern short nummon204;
#define monster monster204
#define monpick monpick204
#define spellfield spellfield204
#define incombat incombat204
#define inspell inspell204
#define nummon nummon204

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern GrafPtr thePort;
extern Rect charselectrect;
extern short whichchar;
extern short damage;
extern short adjdam;
extern short duration;
extern short howhard;
extern char monsterup;
extern short loop;
extern short winx, winy;
extern float diffmult;
extern char target[20][2];
extern char track[110];
extern PixPatHandle greyppat;
extern char swap_pending_flag;
extern long swap_pending[3];
extern char fumble_disabled;
extern char alt_md_num;
extern short fumble_loop;
extern short dropped_count;
extern short dropped_items[20];
extern short checksave(short who);
extern void dropitem(short id, short mode);
extern void savechar(short who, short mode);
extern char numenemy;
extern char rotate;
extern char numsound;
extern char nosound;

extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);
extern void loaditem(short id);
extern void getfilename(char *name);
extern void scratch(short id);
extern short Rand(short max);
extern void killchar(short who, short mode);
extern void warn(short id);
extern short removeitem(short who, short slot, short a, short b);
extern short randrange(short a, short b);
extern short combatsetup(short a, short b);
extern void placemonster(short x, short y, short idx);
extern void showresults();
extern void centerfield(short x, short y);
extern void resolvespell(void);
extern void updatemoney(short mode);
extern void pool(void);
extern void share(void);
extern void movecalc(short who);
extern void spelleffect(short who);
extern void stopsound(short ch);
extern void plotportrait(short id, Rect r, short caste);

short Spellselect(short who, short special);
short spelltargets(short tnum, short who, short mode, short bypass);
short swap(void);
short takegold(unsigned short gold, short type);
void downbutton();
void upbutton();

#include "spellselect.c"
#include "spelltargets.c"
#include "swap.c"
#include "takegold.c"
#include "misc.c"
#include "tickcheck.c-updatetorch.c"
