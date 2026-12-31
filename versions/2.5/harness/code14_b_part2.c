/*
 * Realmz 3.3 CODE 14 Part B (Segment 2):
 *   preferences (0x3CF0..0x4873, 2,948 bytes)
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString

extern WindowPtr gWindow;
extern WindowPtr mat;
extern WindowPtr screen;
extern MenuHandle prefer;
extern PixPatHandle base;
extern Rect backrect;
extern short defaultfont;
extern short width, depth;
extern short incombat33;
extern Boolean needdungeonupdate;

extern char defaultspell;
extern char showcast;
extern char usehashmarks;
extern char horseicon;
extern char dropitemprotection;
extern char forgettreasure;
extern char fasttrade;
extern char autocash;
extern char autojoin;
extern char autoid;
extern char usedefaultfont;
extern char colormenus;
extern char showcaste;
extern char reducesound33;
extern char showdescript;
extern char quickshow;
extern char hidedesktop;
extern char manualbandage;
extern char showbleedmessage;
extern char shownextroundmessage;
extern char auto256;
extern char iteminfo;
extern char autoweapswitch;
extern char nomusic;
extern char usenpc;
extern char castonfriends;
extern char allowfumble;
extern char allowunique;
extern char autonote;

extern void in(void);
extern void DialogStr(short item, StringPtr str);
extern void ploticon3(short id, Rect r);
extern void sound(short id);
extern void savepref(void);
extern void updatemain(short a, short b);
extern short doreg(void);
extern void warn(short id);
extern void iconpicture(short mode);

void preferences(void);

#include "preferences.c"
