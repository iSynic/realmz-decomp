/*
 * Cross-segment stubs, globals, and entry point for CODE 7 Part B
 * (moveicon, newcharacter, newland, movecalc).
 */

#include "realmz_globals.h"

DialogPtr gCurrent, gGeneration;
WindowPtr mainwin, look;
short t, tt, temp, tempid, itemType, itemHit, tempselection;
Handle itemHandle;
Rect itemRect, buttonrect, icon;
Str255 tempstr;
CharRecord characterl, characterr;
CharRecord c[2];
MonsterRecord monster[2];
ItemRecord item;
MapRecord themap;
RandLevelRecord randlevel;
BitMap **gbuff2;
BitMap screenBits;
RGBColor greycolor, cyancolor, greencolor;
CCrsrHandle sword, stopcursor;
EventRecord gTheEvent;
Point point;
long moneypool[3];
char logloaded;
ControlHandle gCurCtrl, charitemsvert, gRightCtrl;
short curControlValue, gshopitem, shopselection, shopindex, leftscroll;
short shop_items[1000];
char shop_counts[1000];
char identified;
char cl, cr;
char skip_flag, ischar, shopequip, shopdir, updateshop_flag, drawright_flag;
short shop_step, shop_mode;
short damage;
char indung, charnum, lastpix, reply, incombat, powerlevel, needupdate;
unsigned char nummon;
char currentlog, templeavail, deltax, deltay;
long landlevel, dunglevel, lookx, looky, partyx, partyy, templong;
Rect textrect, backrect;
char filename[256];
short field[90][90];
short partycondition[20];
char str_buf[9][256];

typedef struct {
	long loc;
	char level, x, y, pct;
	short op[8];
	short val[8];
} DoorRec;
typedef struct {
	char op[4][8];
	short val[4][8];
	char opt[5];
	char maxchoice;
	char pad[4];
} Enc1Rec;
typedef struct {
	char op[4][8];
	short val[4][8];
	char pad[57];
	char maxchoice;
	char pad2[6];
} Enc2Rec;

DoorRec curdoor;
DoorRec doorlist[4];
short curdoor_idx;
Enc1Rec enc1;
Enc2Rec enc2;
short extracode[5];
char enc_mode, enc_left;
short day_a, day_b, day_enc1, day_enc2;
short mon_group;
long door_loc;
char track[60];
short treasure_data[24];
short gold_bonus, dam_type, temple_id;
PicHandle pic_handle;
char map_known[20];
char quest_flag[128];
short rand_tiles[20];
short rand_xy[20][2];
short shop_inflation;

pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }

void loaditem(short id);
void itemcost(void);
void string(short number);
short getselection(short id);
void sound(short id);
void ploticon3(short id, Rect r);
void showiteminfo(short id, short ident, short charge);
void Showitems(short mode);
void warn(short id);
short twixt(short val, short left, short right);
void drawitemicon(short id);
void showcharge2(short ch);
void updateshopscroll(short code);
void updatemoney(void);
void redrawshop(short mode);
void refreshshop(void);
void refreshright(void);
void getexp();
short Rand(short max);
short randrange(short low, short high);
void strength(short caste, short st);
void addspells(short a, short b);
void updatespec(short caste, short mode);
void levelup(short who, short mode);
void ShowStats(void);
void downbutton(short mode);
void showpartyinfo(short who, short a, short b);
void upbutton(short mode);
void showspecial(void);
void DialogStr(short item, Str255 str);
void loaddoor(short id);
void textmsg(short a, short b, short c, short d);
void loadextracode(short id);
void combatsetup(short a, short b);
void booty(short mode);
void loadland(long lvl, short mode);
void updatemain(short a, short b);
char question2(short a, short b);
void moveparty();
void scratch(void);
void loadlog(short id);
void saveland(long lvl);
void loaddoor2(long lvl, short id);
void getfilename(char *name);
void centerpict(short mode);
void pickchar(short a, short b, short c);
void takedamage(short who, short amt, short mode);
void loadspell(short id);
void resolvespell(void);
short checkforitem(short id, short a, short b);
void removeitem(short who, short slot, short a, short b);
void wear(short who, short slot, short mode);
void dropitem(short who, short id, short slot, short mode);
void flashmessage(char *msg, short x, short y, short a, short b);
void loadpixmap(void);
void updatecontrols(void);
char checkforsecret(short id);
char enc1_dialog(short id, short mode);
char enc2_dialog(short id, short step);
short threed(long lvl, short x, short y, short dir, short mode);
void in(void);
void savelog(short mode, char *s);
void updatepictbox(short who, short mode);
void save_0b38(short id, short mode);
void delay(short ticks);

void loaditem(short id) { (void)id; }
void itemcost(void) {}
void string(short number) { (void)number; }
short getselection(short id) { return id; }
void sound(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void showiteminfo(short id, short ident, short charge) { (void)id; (void)ident; (void)charge; }
void Showitems(short mode) { (void)mode; }
void warn(short id) { (void)id; }
short twixt(short val, short left, short right) { (void)val; (void)left; (void)right; return 0; }
void drawitemicon(short id) { (void)id; }
void showcharge2(short ch) { (void)ch; }
void updateshopscroll(short code) { (void)code; }
void updatemoney(void) {}
void redrawshop(short mode) { (void)mode; }
void refreshshop(void) {}
void refreshright(void) {}
void getexp(a, b, d) char a, b, d; { (void)a; (void)b; (void)d; }
short Rand(short max) { return max; }
short randrange(short low, short high) { (void)high; return low; }
void strength(short caste, short st) { (void)caste; (void)st; }
void addspells(short a, short b) { (void)a; (void)b; }
void updatespec(short caste, short mode) { (void)caste; (void)mode; }
void levelup(short who, short mode) { (void)who; (void)mode; }
void ShowStats(void) {}
void downbutton(short mode) { (void)mode; }
void showpartyinfo(short who, short a, short b) { (void)who; (void)a; (void)b; }
void upbutton(short mode) { (void)mode; }
void showspecial(void) {}
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void loaddoor(short id) { (void)id; }
void textmsg(short a, short b, short c, short d) { (void)a; (void)b; (void)c; (void)d; }
void loadextracode(short id) { (void)id; }
void combatsetup(short a, short b) { (void)a; (void)b; }
void booty(short mode) { (void)mode; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
void updatemain(short a, short b) { (void)a; (void)b; }
char question2(short a, short b) { (void)a; (void)b; return 0; }
void moveparty(f) char f; { (void)f; }
void scratch(void) {}
void loadlog(short id) { (void)id; }
void saveland(long lvl) { (void)lvl; }
void loaddoor2(long lvl, short id) { (void)lvl; (void)id; }
void getfilename(char *name) { (void)name; }
void centerpict(short mode) { (void)mode; }
void pickchar(short a, short b, short c) { (void)a; (void)b; (void)c; }
void takedamage(short who, short amt, short mode) { (void)who; (void)amt; (void)mode; }
void loadspell(short id) { (void)id; }
void resolvespell(void) {}
short checkforitem(short id, short a, short b) { (void)id; (void)a; (void)b; return 0; }
void removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; }
void wear(short who, short slot, short mode) { (void)who; (void)slot; (void)mode; }
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void loadpixmap(void) {}
void updatecontrols(void) {}
char checkforsecret(short id) { (void)id; return 0; }
char enc1_dialog(short id, short mode) { (void)id; (void)mode; return 0; }
char enc2_dialog(short id, short step) { (void)id; (void)step; return 0; }
short threed(long lvl, short x, short y, short dir, short mode) { (void)lvl; (void)x; (void)y; (void)dir; (void)mode; return 0; }
void in(void) {}
void savelog(short mode, char *s) { (void)mode; (void)s; }
void updatepictbox(short who, short mode) { (void)who; (void)mode; }
void save_0b38(short id, short mode) { (void)id; (void)mode; }
void delay(short ticks) { (void)ticks; }

extern void moveicon(void);
extern void newcharacter(short level);
extern short newland(long px, long py, short mode, short flag);
extern void movecalc();

void main(void)
{
	moveicon();
	newcharacter(1);
	newland(0L, 0L, 0, 0);
	movecalc(0);
}
