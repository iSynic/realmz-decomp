/*
 * Cross-segment stubs, globals, and entry point for Realmz 2.0.4 CODE 7 Part C
 * (newcharacter, newland).
 */

#include "realmz_globals.h"

DialogPtr gCurrent, gGeneration;
WindowPtr mainwin, look;
short t, tt, temp, tempid, itemType, itemHit, tempselection;
Handle itemHandle;
Rect itemRect, buttonrect, icon, gScreenRect;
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
short mon_group;
long door_loc;
char track[60];
short treasure_data[24];
long gold_bonus;
short dam_type, temple_id;
PicHandle pic_handle;
char map_known[20];
char quest_flag[128];
short rand_tiles[20];
short rand_xy[20][2];
short rand_rect[20][4];
short shop_inflation;
char party_fled, in_enc2, no_moveback, dung_dark, dung_torch, dung_light, dung_dir;
char spell_bonus, spell_flag, quest_val, reg_ok;
long dungx, dungy, reg_num, reg_a, reg_b;
Str255 reg_str, scen_name;
MenuHandle scen_menu;
short scen_item;
short ctd3_rec[20];
short gCurTime;

pascal void stub_GetIndString(Str255 theString, short strListID, short index);
pascal void stub_GetIndString(Str255 theString, short strListID, short index) { (void)theString; (void)strListID; (void)index; }
char *stub_PtoCstr(unsigned char *s);
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
pascal void stub_StringToNum(Str255 theString, long *theNum);
pascal void stub_StringToNum(Str255 theString, long *theNum) { (void)theString; (void)theNum; }

void getexp();
short Rand(short max);
short randrange(short low, short high);
void strength(short caste, short st);
void addspells(short a, short b);
void updatespec(short caste, short mode);
void levelup(short who, short mode);
void ShowStats(void);
void downbutton(short mode);
void showspecial(void);
void DialogStr(short item, Str255 str);
void sound(short id);
void ploticon3(short id, Rect r);
void pict(short id, Rect r);
void plotportrait(short id, Rect r, short caste);
void movecalc();
void loaddoor(short id);
void textmsg(short a, short b, short c, short d);
void loadextracode(short id);
short combatsetup(short a, short b);
void booty(short mode);
void loadland(long lvl, short mode);
void updatemain(short a, short b);
char question2(short a, short b);
short moveparty();
void scratch(short err);
void loadlog(short id);
void saveland(long lvl);
void loaddoor2(long lvl, short id);
void getfilename(char *name);
void centerpict(void);
void pickchar(short a, short b, short c);
void takedamage(short who, short amt, short mode);
void loadspell(short id);
void resolvespell(void);
short checkforitem(short id, short a, short b);
void removeitem(short who, short slot, short a, short b);
void wear(short who, short slot, short mode);
void dropitem(short who, short id, short slot, short mode);
void loaditem(short id);
void flashmessage(char *msg, short x, short y, short a, short b);
void loadpixmap(void);
void updatecontrols(void);
char checkforsecret(short id, short mode);
char enc1_dialog(short id, short mode);
char enc2_dialog(short id, short step);
short threed(long lvl, short x, short y, short dir, short mode);
void in(void);
void savelog(short mode, char *s);
void updatepictbox(short who, short mode);
void save_0b38(short id, short mode);
void delay(short ticks);
void warn(short id);
void getreginput(void);
void check_reg_override(long val);
short check_registered(void);
void update_light(short mode);
void draw_dungeon(long x, long y);
void update_cond1(short who);
void update_cond2(short who, short cond, short mode);
short check_52_4(short val, short who);
short check_52_5(short val, short who);

void getexp(a, b, d) char a, b, d; { (void)a; (void)b; (void)d; }
short Rand(short max) { return max; }
short randrange(short low, short high) { (void)high; return low; }
void strength(short caste, short st) { (void)caste; (void)st; }
void addspells(short a, short b) { (void)a; (void)b; }
void updatespec(short caste, short mode) { (void)caste; (void)mode; }
void levelup(short who, short mode) { (void)who; (void)mode; }
void ShowStats(void) {}
void downbutton(short mode) { (void)mode; }
void showspecial(void) {}
void DialogStr(short item, Str255 str) { (void)item; (void)str; }
void sound(short id) { (void)id; }
void ploticon3(short id, Rect r) { (void)id; (void)r; }
void pict(short id, Rect r) { (void)id; (void)r; }
void plotportrait(short id, Rect r, short caste) { (void)id; (void)r; (void)caste; }
void movecalc(f) char f; { (void)f; }
void loaddoor(short id) { (void)id; }
void textmsg(short a, short b, short c, short d) { (void)a; (void)b; (void)c; (void)d; }
void loadextracode(short id) { (void)id; }
short combatsetup(short a, short b) { (void)a; (void)b; return 0; }
void booty(short mode) { (void)mode; }
void loadland(long lvl, short mode) { (void)lvl; (void)mode; }
void updatemain(short a, short b) { (void)a; (void)b; }
char question2(short a, short b) { (void)a; (void)b; return 0; }
short moveparty(f) char f; { (void)f; return 0; }
void scratch(short err) { (void)err; }
void loadlog(short id) { (void)id; }
void saveland(long lvl) { (void)lvl; }
void loaddoor2(long lvl, short id) { (void)lvl; (void)id; }
void getfilename(char *name) { (void)name; }
void centerpict(void) {}
void pickchar(short a, short b, short c) { (void)a; (void)b; (void)c; }
void takedamage(short who, short amt, short mode) { (void)who; (void)amt; (void)mode; }
void loadspell(short id) { (void)id; }
void resolvespell(void) {}
short checkforitem(short id, short a, short b) { (void)id; (void)a; (void)b; return 0; }
void removeitem(short who, short slot, short a, short b) { (void)who; (void)slot; (void)a; (void)b; }
void wear(short who, short slot, short mode) { (void)who; (void)slot; (void)mode; }
void dropitem(short who, short id, short slot, short mode) { (void)who; (void)id; (void)slot; (void)mode; }
void loaditem(short id) { (void)id; }
void flashmessage(char *msg, short x, short y, short a, short b) { (void)msg; (void)x; (void)y; (void)a; (void)b; }
void loadpixmap(void) {}
void updatecontrols(void) {}
char checkforsecret(short id, short mode) { (void)id; (void)mode; return 0; }
char enc1_dialog(short id, short mode) { (void)id; (void)mode; return 0; }
char enc2_dialog(short id, short step) { (void)id; (void)step; return 0; }
short threed(long lvl, short x, short y, short dir, short mode) { (void)lvl; (void)x; (void)y; (void)dir; (void)mode; return 0; }
void in(void) {}
void savelog(short mode, char *s) { (void)mode; (void)s; }
void updatepictbox(short who, short mode) { (void)who; (void)mode; }
void save_0b38(short id, short mode) { (void)id; (void)mode; }
void delay(short ticks) { (void)ticks; }
void warn(short id) { (void)id; }
void getreginput(void) {}
void check_reg_override(long val) { (void)val; }
short check_registered(void) { return 1; }
void update_light(short mode) { (void)mode; }
void draw_dungeon(long x, long y) { (void)x; (void)y; }
void update_cond1(short who) { (void)who; }
void update_cond2(short who, short cond, short mode) { (void)who; (void)cond; (void)mode; }
short check_52_4(short val, short who) { (void)val; (void)who; return 0; }
short check_52_5(short val, short who) { (void)val; (void)who; return 0; }

extern void newcharacter(register short level);
extern short newland(long px, long py, short mode, short flag);

void main(void)
{
	newcharacter(1);
	newland(0L, 0L, 0, 0);
}
