/*
 * Realmz 3.3 -- CODE 8 Part A2 (0xA0081744 .. 0xA0082DD7).
 *
 * partyselect.
 */

#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#include "realmz_globals.h"
#undef gStop
#undef incombat
#undef inspell
#undef reply

extern short gStop, incombat, inspell, reply;

extern pascal OSErr stub_GetFInfo(Str255 name, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *d, char *s, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern DialogPtr party;
extern long reclevel, maxlevel;
extern short howhard;
extern char speedmode;
extern float hardpercent;
extern PicHandle picLightGreen, picLightYellow;
extern RGBColor greycolor;
extern PixPatHandle gBackPat;
extern short GlobalLeft, GlobalTop;
extern GrafPtr thePort;
extern char demo;
extern char needdungeonupdate;
extern FInfo fileinfo;

extern void scratch(short err);
extern void sound(short id);
extern void loaditem(short id);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern short doreg(void);
extern void pict(short id, Rect r);
extern void shortupdate(short mode);
extern void DialogNum(short item, short num);
extern void DialogNumLong(short item, long num);
extern void DialogStr(short item, Str255 str);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern void viewcharacter(short who, short mode);
extern void savecharacter(short who, short mode);
extern short GetDialogNum(short item);
extern void updatechar(short who, short mode);
extern short yesno(short id);
extern void ploticon3(short id, Rect r);
extern void addcharlist(char *name, short level);
extern void deletechar(char *name, short mode);
extern void setfiletype(char *path, char *type);
extern void saveprefs(void);

void partyselect(short mode);

#include "partyselect_seg08.c"
