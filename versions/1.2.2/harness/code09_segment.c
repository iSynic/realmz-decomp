/*
 * Realmz 1.2.2 — CODE 9 (0xA0090000, 13,258 bytes) decompilation target.
 *
 * Save/load helpers, scenario initialization, shop window setup,
 * dialog value helpers, popup party/monster inspectors, combat result
 * overlays, spell-field rendering, and target-line display.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern char rec1_0b38[0x6A];
extern char rec2_0b38[0xA0];
extern unsigned char f70e_a, f70f_b;
extern unsigned char f712_a, f712_b, f714_a, f714_b, f716_a, f716_b, f718_a, f718_b, f71a_a, f71a_b;
extern char f721_off;
extern char flag_e74c, flag_e74d;
extern char *buf_ed1c;
extern char swapchar;
extern char orderlist[10];
extern Rect maprect, resultrect;
extern char cl, cr, flag_2240;
extern Handle gShopMenuBar;
extern short var_20ee;
extern ControlHandle gCurCtrl;
extern ControlHandle ctrl_2182, ctrl_2186, ctrl_21be, ctrl_21c2, ctrl_217a, ctrl_217e;
extern ControlHandle ctrl_213a, ctrl_213e, ctrl_2146, ctrl_2142, ctrl_21ba, ctrl_2192, ctrl_21b6;
extern ControlHandle ctrl_214e, ctrl_2152, ctrl_2156, ctrl_215e, ctrl_215a;
extern MenuHandle gMenu2216;
extern char flag_3343;
extern char map_e808[10], map_e812[10];
extern char lastspell[6][2];
extern long reclevel[5];
extern char quest[128];

extern void scratch(void);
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
extern void stub_seg04_084(short who, short a, short b);
extern void stub_2b2(short who);
extern void pict(short id, Rect r);
extern void stub_222(long v);
extern short removeitem(short who, short slot, short a, short b);
extern short wear(short who, short slot, short mode);
extern void updatecharshort(short who, short mode);
extern void stub_2aa(short who);
extern void stub_0aa(short who);
extern void savelog(short mode, char *s);
extern short fileprep(short mode);
extern void centerpict(short mode);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void setfiletype(char *name, char *type);
extern void loadland(long lvl, short mode);
extern void loadpixmap(void);
extern void getfilename(char *name);
extern void stub_seg15_048(short v);

void savegame(void);
void saveland(long num);
short direction();
void order(void);
void save_0b38(short id, short mode);
void initscenario(void);
void dividemoney(void);
short Rand(short max);
void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, Str255 str);
short seg09_15ae(short who);
void scatter();
void showcharge();
void showcharge2(short ch);
short showpartyinfo();
void showmoninfo();
void showresult(short target, short iconid, short val);
void seg09_2396(short id);
void openshop();
void showspecial(void);
void drawspellfields(void);
void showtargets(void);

#include "save-direction-order.c"
#include "setupnewgame.c"
#include "save-direction-order_seg09.c"
#include "share-movecost-dialog_seg09.c"
#include "showcharge.c"
#include "showresults_seg09.c"
#include "saveshop.c"
#include "showitems-showspecial.c"
#include "showtargets.c"
