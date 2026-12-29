/*
 * Realmz 1.2.2 — CODE 8 (0xA0080000, 14,638 bytes) decompilation target.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *d, char *s, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern unsigned char identified;
extern MenuHandle gParty, gBeast, gFile;
extern DialogPtr party;
extern long reclevel, maxlevel;
extern short howhard;
extern float hardpercent;
extern PicHandle picLightGreen, picLightYellow;
extern RGBColor greycolor;

extern void scratch(void);
extern void movecalc(short who);
extern void sound(short id);
extern void loaditem(short id);
extern short getitemstr(short id);
extern void saveback(void);
extern void restoreback(void);
extern void delay(short t);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern void updatechar3(short a, short b, short c);
extern void cleartarget(void);
extern void MainLoop(void);
extern short doreg(void);
extern void pict(short id, Rect r);
extern void shortupdate(short mode);
extern void DialogNum(short item, short num);
extern void DialogNumLong(short item, long num);
extern void DialogStr(short item, Str255 str);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void getword(void);
extern void warn(short id);
extern void viewcharacter(short who, short mode);
extern void savecharacter(short who);
extern short GetDialogNum(short item);
extern void updatechar(short who, short mode);

void partyselect(short mode);
void partyloss(void);
void placemonster();
void addcharlist(char *name, short race);
void deletechar();
void poolmoney(void);
void pickportrait(void);
short yesno(short id);
short choice2(short id1, short id2);
extern void ploticon3(short id, Rect r);

#include "partyselect_seg08.c"
#include "partyloss.c"
#include "placemonster.c"
#include "addcharlist.c"
#include "pool.c"
#include "portrait-picklock_seg08.c"
#include "question.c"
