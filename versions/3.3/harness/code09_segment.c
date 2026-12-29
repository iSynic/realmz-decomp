/*
 * Realmz 2.0.4 — CODE 9 (0xA0090000, 15,048 bytes, 27 functions) decompilation target.
 *
 * Save/load helpers, shop event loop, dialog value helpers, popup monster
 * inspector, combat result overlays, spell-field rendering, and target lines.
 * Companion file code09_part2.c holds initscenario, shareware, showpartyinfo, and warn.
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) monster record in Realmz 2.0.4 */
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
	char pad6[6];          /* +0xA4 .. +0xA9 */
	char name[40];         /* +0xAA .. +0xD1 */
} MonsterRecord204;

extern MonsterRecord204 monster204[];

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern char note_buf204[0x10C];
extern char dotime_buf[0x28];
extern char extra_save_a9d2[10];
extern char rec1_0b38[0x6A];
extern char rec2_0b38[0xA0];
extern unsigned char f70e_a, f70f_b;
extern unsigned char f712_a, f712_b, f714_a, f714_b, f716_a, f716_b, f718_a, f718_b;
extern char f721_off;
extern char flag_e74c, flag_e74d;
extern char *buf_ed1c;
extern char swapchar;
extern char orderlist[10];
extern Rect maprect, resultrect;
extern char cl, cr, flag_2240;
extern Handle gShopMenuBar;
extern short font2, var_20ee;
extern ControlHandle gCurCtrl, ctrl_f17e;
extern ControlHandle ctrl_2182, ctrl_2186, ctrl_21be, ctrl_21c2, ctrl_217a, ctrl_217e;
extern ControlHandle ctrl_213a, ctrl_213e, ctrl_2146, ctrl_2142, ctrl_21ba, ctrl_2192, ctrl_21b6;
extern ControlHandle ctrl_214e, ctrl_2152, ctrl_2156, ctrl_215e, ctrl_215a;
extern short leftshift, topshift;
extern char soundoff, numhandles_a49b;
extern short didattack;
extern WindowPtr mat;
extern DialogPtr dummy_dlg;
extern short thePart;
extern long menuChoice;
extern char hide;
extern char seen[2][90];
extern Rect charrects[2][10];
extern char flag_5198;
extern long pool_add[3];
extern long regnum;
extern char flag_3c71, flag_50e5, flag_07c1;
extern short var_56a6[2];
extern char var_5196[0x1e], var_51ba[4], var_07d8[0x28], var_3560[6], var_081c[4], var_41da[0x28];
extern long regserial;
extern char spellmask[2][7][7];
extern PixPatHandle backpat, whitepat;
extern void scratch2(short code);
extern short checkscenario_file(char *name, short mode);
extern void showitemstats(void);
extern void GetVInfo_glue(short vref, char *volname, short *vref2, long *freebytes);
extern short getselection(short id);

extern void scratch(short code);
extern short check_43a(short who, short a, short b);
extern void string(short val);
extern void sound(short id);
extern void textmsg(short a, short b, short c, short d);
extern void getorder(short a, short b, short c);
extern void drawparty(short mode);
extern void updatecontrols(void);
extern void movecalc(short who);
extern void ploticon3(short id, Rect r);
extern void loaditem(short id);
extern short getitemstr(short id);
extern void fastplot(short tile, Rect r, short a, short b);
extern void drawbody(short who, short a, short b);
extern void compactitems(short who);
extern void pict(short id, Rect r);
extern void change(short play, short mode);
extern void savelog(short mode, char *s);
extern short fileprep(short mode);
extern void centerpict(short mode);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void setfiletype(char *name, char *type);
extern void loadland(long lvl, short mode);
extern void dispose_handle_idx(short idx);
extern short shop_choice(short key);
extern void stub_badmount(Point pt, long msg);
#define DIBadMount stub_badmount
extern void warn(short str);

void savegame(short mode);
short saveland(long num);
short direction();
void order(void);
void save_0b38(short id, short mode);
short shoploop(short mode);
void dividemoney(void);
short Rand(short max);
void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, Str255 str);
short seg09_15ae(short who);
void scatter();
short checkdemo(void);
short checkscenarios(void);
void showcharge2(short ch, short ident);
void showmoninfo();
void showresult(short target, short iconid, short val);
void seg09_2396(short id);
void openshop(short mode);
void showspecial(void);
void drawspellfields(void);
void showtargets(void);

#include "save-direction-order.c"
#include "shoploop.c"
#include "save-direction-order_seg09.c"
#include "share-movecost-dialog_seg09.c"
#include "warn_seg09.c"
#include "checkscenarios.c"
#include "showcharge.c"
#include "showresults_seg09.c"
#include "saveshop.c"
#include "showitems-showspecial.c"
#include "showtargets.c"
