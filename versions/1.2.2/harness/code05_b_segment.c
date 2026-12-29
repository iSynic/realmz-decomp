/*
 * Realmz 1.2.2 — CODE 5 Unit B, Part 1 (0xA00531A8..0xA00550F4, 5 functions).
 *
 * Menu bar dispatcher, character heal/damage helper, icon picker dialog,
 * viewport bounds check, and combat turn scheduler (getup).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol

extern long menuChoice;
extern short theMenu, theItem;
extern MenuHandle gApple, gFile, gParty, gBeast, gSpeed, gSound, gScenario;
extern short oldspeed, volume, resetvolume;
extern char up, aimindex, monsterturn, monsterup;
extern char blankround, coward, canundo, cleanup, cycle, physical;
extern char infocombat, usescroll, memoryspell, nospell, didattack, poss;
extern short key_g, itemused, combatround, numenemy, maxmon;
extern short undox, undoy;
extern short damage;
extern char poisoned, regenerate;
extern char collidecheck[60];
extern DialogPtr info2;
extern char innotes;
extern short floorx, floory;
extern char lastspell[6][2];
extern char monsterset;

typedef struct {
	Str255 string;
	long id;
	Boolean isdung;
	Boolean wasdark;
	short x, y, level;
} NoteRecord;
#define note (*(NoteRecord *)note_buf)

extern void sound(short id);
extern void pict(short id, Rect r);
extern void delay(short ticks);
extern void ploticon3(short id, Rect r);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void loadland(long lvl, short mode);
extern void loaddark(short lvl);
extern void updatetorch(void);
extern void timeclick(short a, short b);
extern short selectscenario(char *name, short mode);
extern void setupnewgame(void);
extern short doreg(void);
extern void scratch(void);
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern void updatecharshort(short who, short mode);
extern void updatechar(short who, short mode);
extern void updatepictbox(short who, short flag, short mode);
extern void updatecontrols(void);
extern void updatemain(short a, short b);
extern void updatelight(short who, short mode);
extern void centerpict(void);
extern void centerstage(short a);
extern void centerfield(short fx, short fy);
extern void combatupdate2(short who);
extern void cleartarget(void);
extern void in_func(void);
extern void flashmessage(Str255 strc, short x, short y, short duration, short toplay);
extern void loaddoor2(short id);
extern void saveland(long lvl);
extern void savegame(void);
extern short loadsavedgame(void);
extern void savecharacter(short who);
extern void order(void);
extern void modify(short mode);
extern void CharacterGen(void);
extern void partyselect(short mode);
extern void beast(short id, short mode);
extern void aboutrealmz(void);
extern void showmap(short id);
extern void mainscreeninit(short a, short b);
extern void partyloss(void);
extern void killbody(short who);
extern void spelleffect(short who);
extern void booty(short mode);
extern void emptyque(void);
extern void reduce(void);
extern void collide(short who, short mode);
extern void showresults(short who, short code, short extra);
extern void movecalc(short who);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void newland(long a, long b, short c, short d, short e);
extern short Rand(short max);
extern short question(short id);
extern void warn(short id);

short inwindow();

#include "handlemenuchoice.c"
#include "heal.c"
#include "partyselect.c"
#include "inwindow.c"
#include "getup.c"
