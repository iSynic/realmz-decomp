/*
 * Realmz 3.3 -- CODE 3 Unit B (0x29B0..0x4B37, 10 functions).
 */

#include "realmz_globals.h"

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[10];      /* +0x0C .. +0x15 */
	char attacks[6][4];    /* +0x16 .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short pad64[2];        /* +0x64 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4_a;           /* +0x75 */
	char pad4_b;           /* +0x76 */
	char pad4_c;           /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char pad6[45];         /* +0xA5 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord33;

typedef struct {
	short pad0;
	char caste;
	char pad3;
	char level;
	char pad5;
	char num;
	char power;
} QuickSpellSlot;

extern MonsterRecord33 monster33[];
#define monster monster33

extern double sqrt(double x);
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern char tarindex;
extern short flashflag, reply_s, incombat_s, inspell_s, first_s;
extern short shop_s, skip_s, tile_flag_s;
extern unsigned char quickslot_b;
extern char quickcast_flag, inbank, cur_mode, party_pict, in_horse;
extern char castcaste, castlevel, castnum, spell_allow_camp;
extern short spell_cost;
extern char last_spell[10][2];
extern short last_power[10];
extern QuickSpellSlot quickspells[10][10];
extern char select[10];
extern long bankmoney[3];
extern char explored[90][90];
extern Rect lookrect, chr, dark_src_rect;
extern BitMap **gbuff1, **gbuff2;
extern BitMap **gdarkPixels;
extern BitMap maskbits;
extern PixPatHandle gBackPixPat;
extern long floorx, floory;
extern char inboat, cl, cr, displaytag;
extern WindowPtr otherwin_a43c;
extern ControlHandle theControl;
extern ControlHandle rightarrow, leftarrow, shopitemsvert, charitemsvert;
extern ControlHandle rightcharacter, leftcharacter, charmainbut, movelook, shopctl_f17e;
extern ControlHandle btn_a3ac, btn_a3bc, btn_a3c0, btn_a3c4, btn_a3cc, btn_a3d0;
extern ControlHandle btn_a3e4, btn_a3e8, btn_a3ec, btn_a3f0;
extern char monsterup, deltay, behind, attackloop;
extern char keypad_flag_a947, keypad_flag_a89f;
extern char dung_flag_95d4, dung_flag_98c8, secret_abort_98c9, party_icon_9927;
extern char flag_5105;
extern short ttt, key;
extern char trace[3][110];
extern short enemy[12];
extern short item_weight, item_drop;

extern void centerfield(short x, short y);
extern void sound(short id);
extern void helper_2c2(short who, short a, short b);
extern void helper_2aa(short who);
extern void helper_15a(void);
extern short confirm(short id);
extern void swapmoney(void);
extern void helper_152(long mask);
extern void loaditem(short id);
extern void removeitem(short who, short id, short slot, short mode);
extern void pict(short id, Rect r);
extern void updatewalls(long x, long y);
extern void helper_220_seg17(short a);
extern void helper_114_seg08(short a, short b);
extern void helper_113_seg08(short portrait, Rect r, short caste);
extern void xy(short mode);
extern void fastplot(short id, Rect r, short mode, short buf, short extra);
extern void ploticon3(short id, Rect r);
extern void Display(short mode);
extern short attack(short who, short tar);
extern short attack2(short who, short tar, short loop);
extern short Rand(short max);
extern void timeclick(short ticks, short flag);
extern void flashmessage(Str255 msg, short x, short y, short delay);
extern void helper_217_seg12(void);
extern void helper_273_seg15(long x, long y);
extern void show_shop_name_pos(short mode, short flag);
extern void loadspell(short id);
extern void helper_147_seg10(short a, short b);

void centerpict(void);
short nexttarget();
void change(short play, short mode);
short checkforenemy();
short checkforsecret();
short checkfortype();
char checkkeypad(short opt_mode);
short checkmoney(void);
Boolean checkrange(short body, short targetx, short targety);
short checkforitem(short id, short use, short who);

#include "centerpict.c"
#include "change.c"
#include "checkforenemy.c"
#include "checkforsecret.c"
#include "checkfortype.c"
#include "checkkeypad.c"
#include "checkmoneypool.c"
#include "checkrange-checkforitem.c"
