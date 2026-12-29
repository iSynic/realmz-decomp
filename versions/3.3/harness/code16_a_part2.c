/*
 * Realmz 3.3 CODE 16 Part A2 (Segment 16, Function 2)
 *
 * Functions:
 *   2: encounter2 (0xA0100C06, 5114 B)
 */

#include "realmz_globals.h"
#include <ctype.h>

/* 118-byte (0x76) Thief encounter record */
typedef struct {
	char type[10];
	char modifer[8];
	char codes[8];
	char codef[8];
	short texts[8];
	short textf[8];
	short sounds[8];
	short soundf[8];
	short spell;
	short lowdamage;
	short highdamage;
	short tumblers;
	short prompt[3];
	short sound[3];
} ThiefRecord;

/* 160-byte (0xA0) Complex encounter record */
typedef struct {
	char pad0[4];
	char choiceresult;
	char wordresult;
	char group[8];
	short spellid[10];
	char spellresult[10];
	short itemid[5];
	char itemresult[5];
	char canbackout;
	char hasthief;
	char pad3d[2];
	char thiefsuccess;
	char pad40[2];
	short prompt;
	char tail[0x5C];
} Enc2Record;

typedef struct {
	char sound2;           /* +0x00 */
	char pad01;            /* +0x01 */
	char targettype;       /* +0x02 */
	char pad03;            /* +0x03 */
	char special;          /* +0x04 */
	char pad05;            /* +0x05 */
	char caste;            /* +0x06 */
	char pad07[23];
} SpellInfo33;

typedef struct {
	unsigned char hd;
	unsigned char bonus;
	char dx;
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
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	short f_a4;
	short f_a6;
	short f_a8;
	char monname[40];
} MonsterRecord33;

typedef struct {
	short pad0;
	char pad2;
	char percent;
	short pad4[2];
	short codes1[8];
	short codes2[8];
} DoorRecord33;

typedef struct {
	short day;
	short pad02;
	short chance;
	short pad06;
	short f08;
	short f0a;
	short f0c;
	short f0e;
	short f10;
	short f12;
	short pad14[10];
} TimeEncRecord33;

#define thief      (*(ThiefRecord *)treasure_buf)
#define enc2       (*(Enc2Record *)enc2_buf)
#define spellinfo2 (*(SpellInfo33 *)spellinfo)

extern short defaultfont;
extern short GlobalTop, GlobalLeft;
extern short inspell33;
extern short scribing33;
extern char encountflag;
extern short itemused;
extern short actiontaken[8];
extern char gotword[80];
extern char track[10];
extern long freemem;
extern PixPatHandle backpat;
extern GrafPtr thePort;
extern MenuHandle gScenMenu;
extern MenuHandle gMenu1;
extern MenuHandle gMenu2;
extern Handle gMenuBar;
extern long startinfo[5];
extern char needupdate_flag;
extern short booty_items[20];
extern DoorRecord33 door_buf;
extern DoorRecord33 doors[4];
extern TimeEncRecord33 timeenc;
extern short tyme_day;
extern char questflags[130];
extern MonsterRecord33 temp_mon;
extern MonsterRecord33 npc[2];
extern short numnpc;

extern short thiefenc(void);
extern void scratch(short code);
extern void sound(short id);
extern void in_func(void);
extern void textbox(short a, short b, short c1, short d, short e);
extern void pict(short id, Rect r);
extern void ploticon3(short id, Rect r);
extern void centerpict(void);
extern void updatemain(short a, short b);
extern void delay(short ticks);
extern short checkfortype(short ch, short typ, short flag);
extern void getword(void);
extern void saveland(long lvl);
extern void loadland(long lvl, short mode);
extern void makepath(char *name);
extern void drawstr(unsigned char *s, short x, short y, short snd, short flag);
extern void booty(short mode);
extern void runencounter(long a, long b, short typ, short id, short e);
extern void updatenpcs(void);
extern short castspell(void);
extern void updatecontrols(void);
extern void updatecharshort(short ch);
extern void cleartarget(void);
extern void loadspell2(short id);
extern void loadspell3(short id);
extern void resolvespell(void);
extern void tickcheck(void);
extern short getscroll(void);
extern short items_func(void);
extern short actionpicker(void);
extern void updatefat(short a, short b, short c1);
extern short Rand(short n);
extern short randrange(short lo, short hi);
extern void heal(short ch, short amt, short flag);
extern char *stub_PtoCstr(unsigned char *s);
extern unsigned char *stub_CtoPstr(char *s);
extern pascal void stub_StringToNum(Str255 s, long *num);
#define PtoCstr stub_PtoCstr
#define CtoPstr stub_CtoPstr
#define StringToNum stub_StringToNum

#include "encounters.c"
