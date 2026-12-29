/*
 * Realmz 3.3 CODE 16 Part A1 (Segment 16, Functions 0..1)
 *
 * Functions:
 *   0: thiefenc  (0xA0100004, 2432 B)
 *   1: encounter (0xA0100984,  642 B)
 */

#include "realmz_globals.h"

/* 118-byte (0x76) Thief encounter record */
typedef struct {
	char type[10];         /* +0x00 .. +0x09 */
	char modifer[8];       /* +0x0A .. +0x11 */
	char codes[8];         /* +0x12 .. +0x19 */
	char codef[8];         /* +0x1A .. +0x21 */
	short texts[8];        /* +0x22 .. +0x31 */
	short textf[8];        /* +0x32 .. +0x41 */
	short sounds[8];       /* +0x42 .. +0x51 */
	short soundf[8];       /* +0x52 .. +0x61 */
	short spell;           /* +0x62 .. +0x63 */
	short lowdamage;       /* +0x64 .. +0x65 */
	short highdamage;      /* +0x66 .. +0x67 */
	short tumblers;        /* +0x68 .. +0x69 */
	short prompt[3];       /* +0x6A .. +0x6F */
	short sound[3];        /* +0x70 .. +0x75 */
} ThiefRecord;

/* 106-byte (0x6A) Simple encounter record */
typedef struct {
	char pad[0x60];        /* +0x00 .. +0x5F */
	char choiceresult[4];  /* +0x60 .. +0x63 */
	char canbackout;       /* +0x64 */
	char pad65[3];         /* +0x65 .. +0x67 */
	short prompt;          /* +0x68 .. +0x69 */
} EncRecord;

/* 160-byte (0xA0) Complex encounter record */
typedef struct {
	char pad0[4];          /* +0x00 .. +0x03 */
	char choiceresult;     /* +0x04 */
	char wordresult;       /* +0x05 */
	char group[8];         /* +0x06 .. +0x0D */
	short spellid[10];     /* +0x0E .. +0x21 */
	char spellresult[10];  /* +0x22 .. +0x2B */
	short itemid[5];       /* +0x2C .. +0x35 */
	char itemresult[5];    /* +0x36 .. +0x3A */
	char canbackout;       /* +0x3B */
	char hasthief;         /* +0x3C */
	char pad3d[2];         /* +0x3D .. +0x3E */
	char thiefsuccess;     /* +0x3F */
	char pad40[2];         /* +0x40 .. +0x41 */
	short prompt;          /* +0x42 .. +0x43 */
	char tail[0x5C];       /* +0x44 .. +0x9F */
} Enc2Record;

#define thief (*(ThiefRecord *)treasure_buf)
#define enc   (*(EncRecord *)enc_buf)
#define enc2  (*(Enc2Record *)enc2_buf)

extern short defaultfont;
extern short GlobalTop, GlobalLeft;
extern char needdungeonupdate;
extern short reply33;
extern long freemem;
extern char track[10];
extern PixPatHandle backpat;
extern GrafPtr thePort;

extern void scratch(short code);
extern void sound(short id);
extern void in_func(void);
extern void textbox(short a, short b, short c1, short d, short e);
extern void DialogStr(short itemno, unsigned char *s);
extern void DialogNum(short itemno, short num);
extern void pict(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void upbutton(short flag);
extern void downbutton(short flag);
extern short Rand(short n);
extern short picklock(short ch, short type);
extern short randrange(short lo, short hi);
extern void heal(short ch, short amt, short flag);
extern void loadspell2(short id);
extern void resolvespell(void);
extern void ploticon3(short id, Rect r);
extern void centerpict(void);
extern void viewcharacter(short ch, short mode);
extern void updatemain(short a, short b);
extern void delay(short ticks);
extern char *stub_PtoCstr(unsigned char *s);
extern unsigned char *stub_CtoPstr(char *s);
extern pascal void stub_GetIndString(Str255 s, short listID, short index);
#define PtoCstr stub_PtoCstr
#define CtoPstr stub_CtoPstr
#define GetIndString stub_GetIndString

#include "encounters_seg16.c"
