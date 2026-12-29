/*
 * Realmz 1.2.2 — CODE 5 Unit A, Part 1 (0xA0050004..0xA005199A, 10 functions).
 *
 * Thief/simple/complex encounters, tile fast-blitting, save-game file prep,
 * range flash, door record I/O, and floating flashmessage banner.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

typedef struct {
	long doorid;
	char landid;
	char landx, landy;
	char percent;
	short code[8];
	short id[8];
} DoorRecord;

typedef struct {
	Boolean type[10];
	char modifer[8], codes[8], codef[8];
	short texts[8], textf[8], sounds[8], soundf[8];
	short spell, lowdamage, highdamage, tumblers;
	short prompt[3], sound[3];
} ThiefRecord;

typedef struct {
	char code[4][8];
	short id[4][8];
	char choiceresult[4];
	Boolean canbackout;
	char maxtimes;
	char castesuccess;
	short prompt;
} EncRecord;

typedef struct {
	char code[4][8];
	short id[4][8];
	char choiceresult;
	char wordresult;
	char group[8];
	short spellid[10];
	char spellresult[10];
	short itemid[5];
	char itemresult[5];
	Boolean canbackout;
	Boolean hasthief;
	char maxtimes, castesuccess, thiefsuccess, thieffail;
	short prompt;
} Enc2Record;

#define thief (*(ThiefRecord *)treasure_buf)
#define enc   (*(EncRecord *)enc_buf)
#define enc2  (*(Enc2Record *)enc2_buf)

extern DoorRecord infodoor;
extern BitMap **gbuff;
extern Rect infosmall;
extern char lastgame;
extern PicHandle on, non, gen;
extern char putup;
extern DialogPtr flashwindow;
extern char track[8];
extern char encountflag;
extern char gotword[256];

extern void scratch(void);
extern void sound(short id);
extern void delay(short ticks);
extern void pict(short id, Rect r);
extern void string(short val);
extern void getfilename(char *name);
extern short checkrange(short who, short x, short y);
extern short Rand(short max);
extern short randrange(short lo, short hi);
extern void ploticon3(short id, Rect r);
extern void updatemain(short a, short b);
extern void centerpict(void);
extern void viewcharacter(short who, short mode);
extern void in_func(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void textbox(short a, short b, short c, short d, short e);
extern void plotportrait(short id, Rect r, short caste, short mode);
extern short picklock(short who, short type);
extern void loadspell2(short id);
extern void resolvespell(void);
extern short checkfortype(short who, short type, short mode);
extern short spelllist(short mode);
extern short items_func(short mode);
extern void heal(short who, short amt, short mode);
extern short getscroll(void);
extern void getword(void);

#include "encounters.c"
#include "fastplot.c"
#include "fileprep.c"
#include "flashrange-loaddoor.c"
#include "flashmessage.c"
