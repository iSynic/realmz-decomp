/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3
 * for Realmz 3.3 CODE 16 Part A1 (Functions 0..2: thiefenc, encounter, encounter2).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) Monster/NPC record (v2.0.4/3.3) */
typedef struct {
	unsigned char hd;          /* +0x00 */
	unsigned char bonus;       /* +0x01 */
	char dx;                   /* +0x02 */
	unsigned char pict;        /* +0x03 */
	char pad0_4[4];            /* +0x04 .. +0x07 */
	char traiter;              /* +0x08 */
	char size;                 /* +0x09 */
	char pad1;                 /* +0x0A */
	char type1;                /* +0x0B */
	char pad2a_0[10];          /* +0x0C .. +0x15 */
	char attacks[6][4];        /* +0x16 .. +0x2D */
	char save[6];              /* +0x2E .. +0x33 */
	char immune[6];            /* +0x34 .. +0x39 */
	char pad2b[26];            /* +0x3A .. +0x53 */
	short items[6];            /* +0x54 .. +0x5F */
	short weapon;              /* +0x60 .. +0x61 */
	short f62;                 /* +0x62 .. +0x63 */
	short pad64[2];            /* +0x64 .. +0x67 (f64 = maxsp/icon) */
	short stamina;             /* +0x68 */
	short staminamax;          /* +0x6A */
	short f6c;                 /* +0x6C */
	short f6e;                 /* +0x6E */
	short f70;                 /* +0x70 */
	short f72;                 /* +0x72 */
	char target;               /* +0x74 */
	char pad4_a;               /* +0x75 */
	char pad4_b;               /* +0x76 */
	char pad4_c;               /* +0x77 */
	char movement;             /* +0x78 */
	char pad5;                 /* +0x79 */
	char condition[40];        /* +0x7A .. +0xA1 */
	char lr;                   /* +0xA2 */
	char pad6_odd;             /* +0xA3 */
	short f_a4;                /* +0xA4 */
	short f_a6;                /* +0xA6 */
	short f_a8;                /* +0xA8 */
	char monname[40];          /* +0xAA .. +0xD1 */
} MonsterRecord33;

/* 40-byte (0x28) Door/Area record */
typedef struct {
	short pad0;                /* +0x00 */
	char pad2;                 /* +0x02 */
	char percent;              /* +0x03 */
	short pad4[2];             /* +0x04 .. +0x07 */
	short codes1[8];           /* +0x08 .. +0x17 */
	short codes2[8];           /* +0x18 .. +0x27 */
} DoorRecord33;

/* 40-byte (0x28) Time Encounter record */
typedef struct {
	short day;                 /* +0x00 */
	short pad02;               /* +0x02 */
	short chance;              /* +0x04 */
	short pad06;               /* +0x06 */
	short f08;                 /* +0x08 */
	short f0a;                 /* +0x0A */
	short f0c;                 /* +0x0C */
	short f0e;                 /* +0x0E */
	short f10;                 /* +0x10 */
	short f12;                 /* +0x12 */
	short pad14[10];           /* +0x14 .. +0x27 */
} TimeEncRecord33;

/* Compact global definitions (under THINK C 5.0.1 32 KB data limit) */
short font;
short defaultfont;
char charnum;
char indung;
short currentscenario;
short temp;
short t;
short tt;
short itemType;
short itemHit;
Rect itemRect;
Handle itemHandle;
Rect buttonrect;
Rect textrect;
char charselectnew;
short reply33;
short inspell33;
short scribing33;
char powerlevel;
char castcaste;
char castlevel;
char castnum;
CCrsrHandle sword;
DialogPtr gCurrent;
CharRecord c[2];
ItemRecord item;
Str255 tempstr;
char filename[256];
long lookx, looky, partyx, partyy;
long dunglevel, landlevel;
long freemem;
short field[90][90];
char treasure_buf[0x76];
char enc_buf[0x6A];
char str_buf[9][256];
char enc2_buf[0xA0];
char spellinfo[30];
char track[10];
short GlobalTop;
short GlobalLeft;
char needdungeonupdate;
char encountflag;
short itemused;
short actiontaken[8];
char gotword[80];
PixPatHandle backpat;
GrafPtr thePort;
MenuHandle gScenMenu;
MenuHandle gMenu1;
MenuHandle gMenu2;
Handle gMenuBar;
long startinfo[5];
char needupdate_flag;
short booty_items[20];
DoorRecord33 door_buf;
DoorRecord33 doors[4];
TimeEncRecord33 timeenc;
short tyme_day;
char questflags[130];
MonsterRecord33 temp_mon;
MonsterRecord33 npc[2];
short numnpc;

/* Cross-segment stubs */
void scratch(short code) { (void)code; }
void sound(short id) { (void)id; }
void in_func(void) {}
void textbox(short a, short b, short c1, short d, short e) { (void)a; (void)b; (void)c1; (void)d; (void)e; }
void DialogStr(short itemno, unsigned char *s) { (void)itemno; (void)s; }
void DialogNum(short itemno, short num) { (void)itemno; (void)num; }
void pict(short id, Rect r) { (void)id; (void)r; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void upbutton(short flag) { (void)flag; }
void downbutton(short flag) { (void)flag; }
short Rand(short n) { return n; }
short picklock(short ch, short type) { (void)ch; (void)type; return 0; }
short randrange(short lo, short hi) { (void)lo; (void)hi; return 0; }
void heal(short ch, short amt, short flag) { (void)ch; (void)amt; (void)flag; }
void loadspell2(short id) { (void)id; }
void loadspell3(short id) { (void)id; }
void resolvespell(void) {}
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void centerpict(void) {}
void viewcharacter(short ch, short mode) { (void)ch; (void)mode; }
void updatemain(short a, short b) { (void)a; (void)b; }
void delay(short ticks) { (void)ticks; }
short checkfortype(short ch, short typ, short flag) { (void)ch; (void)typ; (void)flag; return 0; }
void getword(void) {}
void saveland(long lvl) { (void)lvl; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
void makepath(char *name) { (void)name; }
void drawstr(unsigned char *s, short x, short y, short snd, short flag) { (void)s; (void)x; (void)y; (void)snd; (void)flag; }
void booty(short mode) { (void)mode; }
void runencounter(long a, long b, short typ, short id, short e) { (void)a; (void)b; (void)typ; (void)id; (void)e; }
void updatenpcs(void) {}
short castspell(void) { return 0; }
void updatecontrols(void) {}
void updatecharshort(short ch) { (void)ch; }
void cleartarget(void) {}
void tickcheck(void) {}
short getscroll(void) { return 0; }
short items_func(void) { return 0; }
short actionpicker(void) { return 0; }
void updatefat(short a, short b, short c1) { (void)a; (void)b; (void)c1; }
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
pascal void stub_GetIndString(Str255 s, short listID, short index) { (void)s; (void)listID; (void)index; }
pascal void stub_StringToNum(Str255 s, long *num) { (void)s; (void)num; }

/* Entry point referencing all CODE 16 Part A1 functions */
extern short thiefenc(void);
extern short encounter(short id, short mode);
extern short encounter2(void);

void main(void)
{
	thiefenc();
	encounter(0, 1);
	encounter2();
}
