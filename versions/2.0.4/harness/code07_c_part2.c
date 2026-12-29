/*
 * Realmz 2.0.4 -- CODE 7 Part C2 (newland @ 0xA0074E2C).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum

typedef struct {
	long loc;            /* +0x00 */
	char level;          /* +0x04 */
	char x;              /* +0x05 */
	char y;              /* +0x06 */
	char pct;            /* +0x07 */
	short op[8];         /* +0x08 */
	short val[8];        /* +0x18 */
} DoorRec;

typedef struct {
	char op[4][8];       /* +0x00 */
	short val[4][8];     /* +0x20 */
	char opt[5];         /* +0x60 */
	char maxchoice;      /* +0x65 */
	char pad[4];         /* +0x66 */
} Enc1Rec;

typedef struct {
	char op[4][8];       /* +0x00 */
	short val[4][8];     /* +0x20 */
	char pad[57];        /* +0x60 */
	char maxchoice;      /* +0x99 */
	char pad2[6];        /* +0x9A */
} Enc2Rec;

extern DoorRec curdoor;
extern DoorRec doorlist[100];
extern short curdoor_idx;
extern Enc1Rec enc1;
extern Enc2Rec enc2;
extern short extracode[5];
extern char enc_mode, enc_left;
extern short mon_group;
extern long door_loc;
extern char track[60];
extern char deltay;
extern short treasure_data[24];
extern long gold_bonus;
extern short dam_type, temple_id;
extern PicHandle pic_handle;
extern Rect backrect;
extern char map_known[20];
extern char quest_flag[128];
extern short rand_tiles[20];
extern short rand_xy[20][2];
extern short rand_rect[20][4];
extern short shop_inflation;
extern short shop_items[1000];
extern char shop_counts[1000];
extern ControlHandle gCurCtrl;
extern char party_fled, in_enc2, no_moveback, dung_dark, dung_torch, dung_light, dung_dir;
extern char spell_bonus, spell_flag, quest_val, reg_ok;
extern long dungx, dungy, reg_num, reg_a, reg_b;
extern Str255 reg_str, scen_name;
extern MenuHandle scen_menu;
extern short scen_item;
extern short ctd3_rec[20];
extern short gCurTime;

extern void loaddoor(short id);
extern void textmsg(short a, short b, short c, short d);
extern void loadextracode(short id);
extern void sound(short id);
extern short randrange(short low, short high);
extern short combatsetup(short a, short b);
extern void booty(short mode);
extern void loadland(long lvl, short mode);
extern void updatemain(short a, short b);
extern char question2(short a, short b);
extern short moveparty();
extern void scratch(short err);
extern void loadlog(short id);
extern void saveland(long lvl);
extern void loaddoor2(long lvl, short id);
extern void getfilename(char *name);
extern void centerpict(void);
extern void pickchar(short a, short b, short c);
extern void takedamage(short who, short amt, short mode);
extern void loadspell(short id);
extern void resolvespell(void);
extern short checkforitem(short id, short a, short b);
extern void removeitem(short who, short slot, short a, short b);
extern void wear(short who, short slot, short mode);
extern void dropitem(short who, short id, short slot, short mode);
extern void loaditem(short id);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void loadpixmap(void);
extern short Rand(short max);
extern void updatecontrols(void);
extern char checkforsecret(short id, short mode);
extern char enc1_dialog(short id, short mode);
extern char enc2_dialog(short id, short step);
extern short threed(long lvl, short x, short y, short dir, short mode);
extern void in(void);
extern void savelog(short mode, char *s);
extern void updatepictbox(short who, short mode);
extern void save_0b38(short id, short mode);
extern void delay(short ticks);
extern void warn(short id);
extern void getreginput(void);
extern void check_reg_override(long val);
extern short check_registered(void);
extern void update_light(short mode);
extern void draw_dungeon(long x, long y);
extern void update_cond1(short who);
extern void update_cond2(short who, short cond, short mode);
extern short check_52_4(short val, short who);
extern short check_52_5(short val, short who);

short newland(long px, long py, short mode, short flag);

#include "newland.c"
