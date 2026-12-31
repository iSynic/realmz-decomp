/*
 * Realmz 2.0.4 — CODE 8 part 1 (0xA0080004..0xA00828FB).
 */

#define initems _old_initems
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#define SpellField _old_SpellField
#define spellfield _old_spellfield
#include "realmz_globals.h"
#undef initems
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef MonsterRecord
#undef monster
#undef SpellField
#undef spellfield

extern short gStop, incombat, inspell, reply;
extern unsigned char initems;

/* 210-byte (0xD2) monster record in Realmz 2.0.4 */
typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short underneath[2][2];
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[46];
} MonsterRecord;

/* 20-byte (0x14) active spell field record in Realmz 2.0.4 */
typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	short pad10;
	char active2;
	char pad13;
} SpellField;

extern MonsterRecord monster[];
extern SpellField spellfield[];

extern pascal OSErr stub_GetFInfo(Str255 name, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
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
extern short identified;
extern MenuHandle gParty, gBeast, gFile;
extern DialogPtr party;
extern long reclevel, maxlevel;
extern short howhard;
extern float hardpercent;
extern PicHandle picLightGreen, picLightYellow;
extern RGBColor greycolor;
extern GrafPtr thePort;
extern short GlobalLeft, GlobalTop;
extern char showcaste;
extern char numenemy;
extern char demo;
extern char needdungeonupdate;
extern short thief_tumblers;
extern char thief_mod[6];
extern FInfo fileinfo;

extern void scratch(short err);
extern void movecalc(short who);
extern void sound(short id);
extern void loaditem(short id);
extern short getitemstr(short id);
extern void string(short n);
extern void delay(short t);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern void upbutton(short mode);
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
extern void savecharacter(short who, short mode);
extern short GetDialogNum(short item);
extern void updatechar(short who, short mode);
extern short Rand(short range);
extern short yesno(short id);

void number(void);
void partyselect(short mode);
void partyloss(short mode);
void placemonster();
void ploticon(short id);
void ploticon3(short id, Rect r);
void plotitem(short id, short showcurse);
void plotportrait();
void updateport(void);
void addcharlist(char *name, short race);
void deletechar();
void poolmoney(void);
void pickportrait(short mode);
short picklock(short who, short type);

#include "number.c"
#include "partyselect_seg08.c"
#include "partyloss.c"
#include "placemonster.c"
#include "ploticon.c"
#include "addcharlist.c"
#include "pool.c"
#include "portrait-picklock.c"
