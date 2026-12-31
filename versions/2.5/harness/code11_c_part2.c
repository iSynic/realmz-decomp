/*
 * Realmz 3.3 - CODE 11 Part C2 (0xA00B4620..0xA00B58C7, 4 functions).
 * Special ability initializer/level-up, spell target HUD, character viewer, and wear.
 */

#include "realmz_globals.h"

#define incombat incombat_33
#define reply reply_33
extern short incombat_33;
extern short reply_33;

extern PixPatHandle greypat;
extern char allowdup;
extern char reducesound;
extern short GlobalLeft;
extern short GlobalTop;
extern short holdval;
extern char gotword[256];

extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum

extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void pict(short id, Rect r);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void movecalc(short mon);
extern void string(short val);
extern void checkrange(short mon, short x, short y);
extern short checkforitem(short id, short mode, short who);
extern void sound(short id);
extern void ShowStats(void);
extern short showcondition(short a, short b, short mode);
extern void showspecial(void);
extern short Rand(short max);
extern void loaditem(short id);
extern void warn(short id);
extern void calcw(short who);
extern void flashmessage(unsigned char *msg, short x, short y, short a, short b);
extern void getnumber(void);
extern void savecharacter(short who, short mode);

void updatespec(short caste, short mode);
void updatespell();
void viewcharacter();
short wear();

#include "updatespec.c"
#include "updatespell.c"
#include "viewcharacter.c"
#include "wear.c"
