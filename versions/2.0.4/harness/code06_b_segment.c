/*
 * Realmz 2.0.4 -- CODE 06 part 1 (iteminfo, killbody, levelup, loadsavedgame) decompilation target.
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_b_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) Realmz 2.0.4 monster record */
typedef struct {
	char pad0[8];          /* +0x00 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2[0x5C];       /* +0x0C .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4[3];          /* +0x75 .. +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char tail[0x30];       /* +0xA2 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

extern MonsterRecord204 monster204[];
extern short incombat_w;
extern short nummon_w;
extern char numenemy;
extern short GlobalLeft;
extern short GlobalTop;
extern RGBColor greencolor;
extern char viewtype;
extern char extra_save[10];
extern char reg_flag;
extern char ctd3_buf[0x28];
extern char note_buf204[0x10C];

extern void loaditem(short id);
extern short getselection(short id);
extern void textbox(short strid, short idx, short a, short b, Rect r);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, char *str);
extern void ploticon2(short id);
extern void center(short mon);
extern void updatelight(short mon, short flag);
extern void showresults(short mon, short code);
extern void bodyground(short mon, short flag);
extern void bodyfield(short mon);
extern void sound(short id);
extern void updatecharshort(short mon, short flag);
extern void delay(short t);
extern void updatecontrols(void);
extern void partyloss(short flag);
extern void spelleffect(short mon);
extern void stub_seg02_017(short a);
extern void stub_seg05_060(short a);
extern short Rand(short n);
extern short randrange(short a, short b);
extern void addspells(short caste, short level);
extern void plotportrait(short id, Rect r, short caste);
extern void updatespec(short caste, short mode);
extern void stub_seg07_104(short who, short flag);
extern short fileprep(short mode);
extern void warn(short id);
extern void centerpict(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern short checkdemo(void);
extern short checksave(char *s, short mode);
extern void stub_seg13_227(short v);
extern void scratch(short err);
extern void stub_seg11_179(char *s, short mode);
extern void stub_seg09_145(short v);
extern void loadland();
extern void loadlog(short id);
extern void stub_seg11_181(short v);
extern void setspellsmenu(void);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString

void iteminfo(short id, short ident, short charge, short flag);
void killbody(short mon);
short levelup();
short loadsavedgame(void);

#include "items_seg06.c"
#include "killbody.c"
#include "levelup.c"
#include "loadsavedgame_seg06.c"
