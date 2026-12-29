/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 1.2.2 CODE 10 Part A (Functions 1-10: 0x0004..0x2D8E).
 */

#include "realmz_globals.h"

/* Core shared globals (compact c[2]/monster[2] to stay under 32 KB A5 limit) */
short font;
char killparty;
char charnum;
char charselectnew;
char initems;
char inswap;
char logloaded;
char templeavail;
long moneypool[3];
long fieldx, fieldy;
SpellField spellfield[20];
char filename[256];
long templong;
char needupdate;
Rect buttonrect;
WindowPtr itemswindow;
BitMap **gbuff2;
RGBColor greycolor;
RGBColor cyancolor;
PicHandle grey;
short temp, t, tt, itemType, itemHit;
Rect itemRect;
Handle itemHandle;
char powerlevel;
char gQuit;
char castcaste, castlevel, castnum;
char size;
char targetnum;
char charup;
PicHandle picLightGreen, picLightYellow, picLightRed, marker;
Rect spellrect;
char spellinfo[30];
char monpos[40][2];
char pos[10][2];
MonsterRecord monster[2];
short delayspeed;
char q[60];
char lightthresh;
CIconHandle iconhand;
DialogPtr gCurrent, gGeneration, gswap;
Boolean inspell;
char incombat;
Rect icon;
WindowPtr mainwin, look;
CharRecord characterl;
CharRecord c[2];
ItemRecord item;
unsigned char nummon;
Str255 tempstr;
short field[90][90];

/* CODE 10 Part A specific globals (not in realmz_globals.h) */
GrafPtr thePort;
Rect spellrect2;
Rect bigspellrect;
Rect bodyrect;
Rect charselectrect;
BitMap gmaps;
short itemused;
short whichchar;
short damage;
short duration;
short howhard;
char monsterup;
short loop;
float diffmult;
char target[20][2];
char track[60];
char numenemy;
char rotate;
MonsterRecord monpick;

/* Toolbox / Pascal / C string glue stubs */
char *stub_strncat(char *dst, char *src, short n);
char *stub_strncat(char *dst, char *src, short n) { (void)src; (void)n; return dst; }
pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

/* Cross-segment function stubs */
void string(short val);
void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, Str255 str);
void fastplot(short tile, Rect r, short a, short b);
void sound(short id);
void ploticon3(short id, Rect r);
void pict(short id, Rect r);
void delay(short ticks);
void updatechar(short who, short mode);
void bodyground(short who, short mode);
void drawbody(short who, short a, short b);
void loaditem(short id);
void getfilename(char *name);
void scratch(void);
short Rand(short max);
void killchar(short who);
void warn(short id);
short removeitem(short who, short slot, short a, short b);
short randrange(short a, short b);
short combatsetup(short a, short b);
void placemonster(short x, short y, short idx);
void showresults(short who, short iconid);
void centerfield(short x, short y);
void resolvespell(void);
void updatemoney(short mode);
void pool(void);
void share(void);
void movecalc(short who);

void string(short val) { (void)val; }
void DialogNumLong(short item, long val) { (void)item; (void)val; }
void DialogNum(short item, short val) { (void)item; (void)val; }
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void fastplot(short tile, Rect r, short a, short b) { (void)tile; (void)r; (void)a; (void)b; }
void sound(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void pict(short id, Rect r) { (void)id; (void)r; }
void delay(short ticks) { (void)ticks; }
void updatechar(short who, short mode) { (void)who; (void)mode; }
void bodyground(short who, short mode) { (void)who; (void)mode; }
void drawbody(short who, short a, short b) { (void)who; (void)a; (void)b; }
void loaditem(short id) { (void)id; }
void getfilename(char *name) { (void)name; }
void scratch(void) {}
short Rand(short max) { (void)max; return 0; }
void killchar(short who) { (void)who; }
void warn(short id) { (void)id; }
short removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; return 0; }
short randrange(short a, short b) { (void)a; (void)b; return 0; }
short combatsetup(short a, short b) { (void)a; (void)b; return 0; }
void placemonster(short x, short y, short idx) { (void)x; (void)y; (void)idx; }
void showresults(short who, short iconid) { (void)who; (void)iconid; }
void centerfield(short x, short y) { (void)x; (void)y; }
void resolvespell(void) {}
void updatemoney(short mode) { (void)mode; }
void pool(void) {}
void share(void) {}
void movecalc(short who) { (void)who; }

/* Forward declarations of CODE 10 Part A functions so linker keeps CODE 2 live */
extern void showspellinfo(void);
extern void ShowStats(void);
extern void showtargets_10();
extern void spelllist();
extern void spelleffect(short who);
extern void spellinfoupdate(void);
extern short Spellselect(short who, short special);
extern void spelltargets(short tnum, short who);
extern void swap(void);
extern short takegold(unsigned short gold);

int main(void)
{
	showspellinfo();
	ShowStats();
	showtargets_10(0);
	spelllist(0);
	spelleffect(0);
	spellinfoupdate();
	Spellselect(0, 0);
	spelltargets(0, 0);
	swap();
	takegold(0);
	return 0;
}
