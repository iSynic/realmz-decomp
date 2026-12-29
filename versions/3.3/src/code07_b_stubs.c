/*
 * Cross-segment stubs, globals, and entry point for Realmz 3.3 CODE 7 Part B (newland).
 * Kept well under THINK C 5.0.1's 32 KB global data limit.
 */

#include "realmz_globals.h"

WindowPtr mainwin, look;
short itemType, itemHit;
Rect itemRect, textrect, backrect;
Str255 tempstr;
CharRecord c[2];
ItemRecord item;
RGBColor greycolor;
Point point;
ControlHandle gCurCtrl;
char indung, charnum, charselectnew, lastpix, reply, powerlevel, needupdate;
char currentlog, templeavail, deltax, deltay, size, spellx, spelly;
char lastdeltax, lastdeltay;
long landlevel, dunglevel, lookx, looky, partyx, partyy, fieldx, fieldy, templong;
char filename[256];
short field[90][90];
short partycondition[20];
char str_buf[9][256];
char monpos[40][2];
char pos[10][2];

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
typedef struct {
	unsigned char hd, hp_base;
	char pad02;
	unsigned char pict;
	char pad04, ac, dmg_bonus, pad07, traiter, size, pad0a, type1;
	char pad0c[3], flag0f, pad10[27], cond2b, pad2c[2], save[6], pad34[32];
	short items[6], weapon, f62, f64, f66, stamina, staminamax, f6c, f6e, f70, f72;
	char target, pad75[5], condition[40], lr, pad_a3, pad_a4[4];
	short f_a8;
	char pad_aa[40];
} MonsterRec33;
typedef struct {
	short align, pad02[2], x, pad08, y, pad0c;
} CombatSlot33;

DoorRec curdoor;
DoorRec doorlist[4];
short curdoor_idx;
Enc1Rec enc1;
Enc2Rec enc2;
short extracode[5];
char enc_mode, enc_left;
short mon_group;
long door_loc;
char track[110];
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
short shop_items[1000];
char shop_counts[1000];
char party_fled, in_enc2, no_moveback, dung_dark, dung_torch, dung_light, dung_dir;
char spell_bonus, spell_flag, quest_val, reg_ok;
long dungx, dungy;
short ctd3_rec[20];
short gCurTime;
short incombat_w;
short nummon_w;
MenuHandle maps_menu;
char savemoneyflag;
char party_lost;
char clerical_ok;
short numnpcs;
MonsterRec33 npc[2];
MonsterRec33 monster33[2];
MonsterRec33 tempmon;
char md_suffix;
short difficulty;
char flag_51a8;
char flag_07cc;
char land_look_idx;
short round_trigger;
short combat_round;
short spell_active_flag;
char caster_flag;
char disarm_ok;
char active_mon;
char active_target;
char mon_target_idx;
char summon_side;
char summon_src;
char summon_mode;
CombatSlot33 combat_slot[2];
unsigned char f70f_solid;
short dropped_items[20];
short dropped_cnt;
char mon_alive_cnt;
short booty_extra;
char q33[110];
char mon_turn_idx;

pascal void stub_GetIndString(Str255 theString, short strListID, short index) {}
char *stub_PtoCstr(unsigned char *s) { return (char *)s; }
pascal void stub_NumToString(long theNum, Str255 theString) {}

void loaddoor(short id) {}
void textmsg(short a, short b, short c, short d) {}
void loadextracode(short id) {}
void sound(short id) {}
short randrange(short low, short high) { return low; }
short combatsetup(short a, short b) { return 0; }
void booty(short mode) {}
void loadland(long lvl, short mode) {}
void updatemain(short a, short b) {}
char question2(short a, short b) { return 0; }
short moveparty(f) char f; { return 0; }
void scratch(short err) {}
void loadlog(short id) {}
void saveland(long lvl) {}
void getfilename(char *name) {}
void centerpict(void) {}
void pickchar(short a, short b, short c) {}
void takedamage(short who, short amt, short mode) {}
void loadspell(short id) {}
void resolvespell(void) {}
void resolvespell_combat(short a, short b, short c) {}
short checkforitem(short id, short a, short b) { return 0; }
short removeitem(short who, short slot, short a, short b) { return 0; }
void wear(short who, short slot, short mode) {}
void dropitem(short who, short id, short slot, short mode) {}
void loaditem(short id) {}
void flashmessage(char *msg, short x, short y, short a, short b) {}
void loadpixmap(void) {}
short Rand(short max) { return max; }
void updatecontrols(void) {}
char checkforsecret(short id, short mode) { return 0; }
char enc1_dialog(short id, short mode) { return 0; }
char enc2_dialog(void) { return 0; }
short threed(long lvl, short x, short y, short dir) { return 0; }
void in(void) {}
void savelog(short mode, char *s) {}
void updatepictbox(short who, short mode) {}
void save_0b38(short id, short mode) {}
void delay(short ticks) {}
void warn(short id) {}
short check_registered(void) { return 1; }
short register_scenario(short mode) { return 1; }
void update_light(short mode) {}
void draw_dungeon(long x, long y) {}
void update_cond1(short who) {}
void update_cond2(short who, short cond, short mode) {}
short check_52_4(short val, short who) { return 0; }
short check_52_5(short val, short who) { return 0; }
void update_npcs(void) {}
short lookup_mon_weapon(short id, short mode) { return 0; }
void strip_done(short mode) {}
void kill_monster_33(short who) {}
void disarm_update(short who) {}
void init_summon_mon(short align) {}
void placemonster(short x, short y, short who) {}
void bodyfield(short who) {}
void pict(short id, Rect r) {}

extern short newland(long px, long py, short mode, short flag, short flag2);

void main(void)
{
	newland(0L, 0L, 0, 0, 0);
}
