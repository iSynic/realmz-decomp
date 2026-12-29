/*
 * Realmz 2.0.4 — CODE 5 Unit B, Part 2 (0xA00535F8..0xA0055448, 4 functions).
 *
 * Menu bar dispatcher (HandleMenuChoice), character heal helper (heal),
 * combat icon picker (iconselect), and viewport bounds check (inwindow).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern long menuChoice;
extern short theMenu, theItem;
extern MenuHandle gApple, gFile, gParty, gBeast, gSpeed, gSound, gScenario;
extern short oldspeed, volume, resetvolume;
extern short lastshown;
extern short incombat204, inspell204, gStop204, reply204;
extern char reducesound, needdungeonupdate, revertgame, viewtype;
extern char journalindex2;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern char pref[40];
extern long freemem;
extern DialogPtr info2;
extern char innotes;
extern long floorx204, floory204;
extern char lastspell[6][2];
extern PicHandle pic203;
extern WindowPtr screen;

typedef struct {
	Str255 string;         /* +0x00 .. +0xFF */
	long id;               /* +0x100 .. +0x103 */
	Boolean isdung;        /* +0x104 */
	unsigned char wasdark; /* +0x105 */
	short x;               /* +0x106 */
	short y;               /* +0x108 */
	short level;           /* +0x10A */
} NoteRecord204;           /* 0x10C = 268 bytes */

extern NoteRecord204 note204;

typedef struct {
	short sec, min, hour, mday, mon, year, wday, yday, isdst;
} Tyme204;
extern Tyme204 tyme204;

extern void sound(short id);
extern void pict(short id, Rect r);
extern void delay(short ticks);
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void loadland(long lvl, short mode);
extern void loaddark(short lvl);
extern void updatetorch(void);
extern void timeclick(short a, short b);
extern short selectscenario(char *name, short mode);
extern void setupnewgame(void);
extern short doreg(void);
extern void scratch(short code);
extern void updatecharshort(short who, short mode);
extern void updatecontrols(void);
extern void updatemain(short a, short b);
extern void UpdateWindow(short flag);
extern void centerpict(void);
extern void centerstage(short a);
extern void centerfield(short fx, short fy);
extern void combatupdate2(short who);
extern void drawline(void);
extern void in_func(void);
extern void out_func(void);
extern void preference(void);
extern void saveland(long lvl);
extern void savegame(short mode);
extern short loadsavedgame(void);
extern void savecharacter(short who, short mode);
extern void quitrealmz(void);
extern void order(void);
extern void modify(short mode);
extern void CharacterGen(void);
extern void partyselect(short mode);
extern void beast(short id, short mode);
extern void aboutrealmz(void);
extern void showmap(short id);
extern void mainscreeninit(short a);
extern void partyloss(short mode);
extern void killbody(short who);
extern void spelleffect(short who);
extern short question(short id);
extern void warn(short id);

extern char gotword[256];
extern PicHandle on, non, gen;

#include "getword-gender.c"
#include "handlemenuchoice.c"
#include "heal.c"
#include "partyselect.c"
#include "inwindow.c"
