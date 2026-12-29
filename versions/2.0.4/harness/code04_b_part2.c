/*
 * Realmz 2.0.4 - CODE 4 Part B, File 2 (3 functions)
 *
 * Functions:
 *   thiefenc   (0xA004638A, 2458 B)
 *   encounter  (0xA0046D24,  614 B)
 *   encounter2 (0xA0046F8A, 2596 B)
 */

#include <ctype.h>
#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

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

typedef struct {
	char sound2;       /* +0x00 */
	char targettype;   /* +0x01 */
	char pad02;        /* +0x02 */
	char special;      /* +0x03 */
	char pad04[26];
} SpellInfo204;

#define thief (*(ThiefRecord *)treasure_buf)
#define enc   (*(EncRecord *)enc_buf)
#define enc2  (*(Enc2Record *)enc2_buf)
#define spellinfo2 (*(SpellInfo204 *)spellinfo)

extern short defaultfont;
extern short reply204;
#define reply reply204
extern short inspell204;
#define inspell inspell204
extern short scribing204;
#define scribing scribing204
extern short GlobalLeft, GlobalTop;
extern char needdungeonupdate;
extern long freemem;
extern char track[10];
extern char encountflag;
extern char gotword[256];
extern short itemused;
extern short actiontaken[8];
extern long y;

/* Intra-segment forward declarations */
extern void delay(short timedelay);

/* Cross-segment prototypes */
extern void scratch(short code);
extern void sound(short id);
extern void pict(short id, Rect r);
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
extern void plotportrait(short id, Rect r, short caste);
extern short picklock(short who, short type);
extern void loadspell2(short id);
extern void resolvespell(void);
extern short checkfortype(short who, short type, short mode);
extern void heal(short who, short amt, short mode);
extern short getscroll(void);
extern void getword(void);
extern short castspell(void);
extern void updatecontrols(void);
extern void updatecharshort(short who);
extern void cleartarget(void);
extern void tickcheck(void);
extern short items_func(void);
extern short actionpicker(short mode);
extern void updatefat(short a, short b, short c);
extern void saveland(long lvl);
extern void loadland(long lvl, short mode);

#include "encounters.c"
