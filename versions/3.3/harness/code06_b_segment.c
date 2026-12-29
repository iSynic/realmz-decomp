/*
 * Realmz 3.3 -- CODE 06 Unit B part 1 (killbody, levelup, loadsavedgame).
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_b_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) Realmz 3.3 monster record */
typedef struct {
	char pad0[3];          /* +0x00 .. +0x02 */
	unsigned char pict;    /* +0x03 */
	char pad0b[4];         /* +0x04 .. +0x07 */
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
	char pad_a2[4];        /* +0xA2 .. +0xA5 */
	short deathevent;      /* +0xA6 */
	char tail[0x2A];       /* +0xA8 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord33;

/* 14-byte (0x0E) deferred death-event entry added in 3.3 */
typedef struct {
	unsigned short pict;   /* +0x00 */
	short traiter;         /* +0x02 */
	short eventid;         /* +0x04 */
	long x;                /* +0x06 */
	long y;                /* +0x0A */
} DeathQueueEntry;

extern MonsterRecord33 monster33[];
extern short incombat_w;
extern short nummon_w;
extern short numenemy_w;
extern char numenemy;
extern short GlobalLeft;
extern short GlobalTop;
extern RGBColor greencolor;
extern char viewtype;
extern char extra_save33[30];
extern char save_extra2[];
extern short save_extra3[2];
extern char save_flag_c1;
extern short save_opts[20];
extern char char_extra6[6];
extern short char_extra_1e0[];
extern char save_buf_3000[];
extern char reg_flag;
extern char reg_name_buf[40];
extern char reg_name_cur[40];
extern char reg_override;
extern long reg_serial;
extern MenuHandle gOptionsMenu;
extern char ctd3_buf[0x28];
extern char note_buf33[0x10C];
extern char landmap[];
extern char lowdisk;
extern PixPatHandle gBackPat;
extern short deathq_count;
extern DeathQueueEntry deathq[10];
extern char indeathevent;
extern short deathq_mon;
extern short deathq_flag;
extern short saved_a[8];
extern short saved_b[8];
extern short q_idx;
extern short inspell_w;
extern char party_fled;
extern unsigned char scenario_title[];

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
extern void pict(short id, Rect r);
extern void loaddoor2(short id);
extern void stub_seg07_080(short a, short b, short c, short d, short e, short f, short g);
extern void stub_seg05_044(short who);
extern void stub_seg05_061(short a);
extern short Rand(short n);
extern short randrange(short a, short b);
extern void addspells(short caste, short level);
extern void plotportrait(short id, Rect r, short caste);
extern void updatespec(short caste, short mode);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, char *str);
extern short fileprep(short mode);
extern void warn(short id);
extern void centerpict(void);
extern void stub_seg03_021(short a, short b);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern short checkdemo(void);
extern short checksave(char *s, short mode);
extern void stub_seg11_174(short v);
extern void scratch(short err);
extern void stub_seg11_207(short v);
extern void stub_seg09_2396(short v);
extern void loadland();
extern void loadlog(short id);
extern void stub_seg11_160(short v);
extern void setspellsmenu(void);
extern void stub_seg15_303(void);
extern short stub_seg02_017(short a);
extern void stub_seg02_016(void);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString
extern pascal short _GetVInfo(short drvNum, StringPtr volName, short *vRefNum, long *freeBytes);
#define GetVInfo _GetVInfo

void killbody(short mon, short defer_idx);
short levelup();
short loadsavedgame(void);

#include "killbody.c"
#include "levelup.c"
#include "loadsavedgame_seg06.c"
