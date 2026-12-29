/*
 * Realmz 1.2.2 -- CODE 7 Part B1 (moveicon @ 0xA0071180, newcharacter @ 0xA0072D1C).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern ControlHandle gCurCtrl, charitemsvert, gRightCtrl;
extern short curControlValue, gshopitem, shopselection, shopindex, leftscroll;
extern short shop_items[1000];
extern char shop_counts[1000];
extern char identified;
extern char cl, cr;
extern char skip_flag, ischar, shopequip, shopdir, updateshop_flag, drawright_flag;
extern short shop_step;
extern short shop_mode;
extern RGBColor greencolor;
extern CCrsrHandle stopcursor;
extern short damage;

extern void loaditem(short id);
extern void itemcost(void);
extern void string(short number);
extern short getselection(short id);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void showiteminfo(short id, short ident, short charge);
extern void Showitems(short mode);
extern void warn(short id);
extern short twixt(short val, short left, short right);
extern void movecalc();
extern void drawitemicon(short id);
extern void showcharge2(short ch);
extern void updateshopscroll(short code);
extern void updatemoney(void);
extern void redrawshop(short mode);
extern void refreshshop(void);
extern void refreshright(void);

extern void getexp();
extern short Rand(short max);
extern short randrange(short low, short high);
extern void strength(short caste, short st);
extern void addspells(short a, short b);
extern void updatespec(short caste, short mode);
extern void levelup(short who, short mode);
extern void ShowStats(void);
extern void downbutton(short mode);
extern void showpartyinfo(short who, short a, short b);
extern void upbutton(short mode);
extern void showspecial(void);
extern void DialogStr(short item, Str255 str);

void moveicon(void);
void newcharacter(short level);

#include "moveicon.c"
#include "newcharacter.c"
