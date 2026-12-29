/*
 * Realmz 3.3 -- CODE 7 Part B (newland @ 0xA0071DB6, 16,680B).
 *
 * Expanded from Realmz 2.0.4 newland (10,708B) with:
 * - mode == -1 (combat/spell script), mode == 2 (CE1), mode == 3 (CE2)
 * - 5th parameter flag2 for combat script targeting
 * - New opcodes: 55-56 (condition check, combat w/ flee/loss), 81-91 (all-cond,
 *   clerical toggle, reg check, random branch, party check, NPC check/remove/add,
 *   XP deduct, strip items), 100/103/104/106/107, 121-127 (combat triggers,
 *   disarm, rally, summon, monster-alive check).
 *
 * Split via #include "code07_b_part1.h" and #include "code07_b_part2.h" to stay
 * well under THINK C 5.0.1's 32 KB per-file editor/compiler limit.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString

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

typedef struct {
	unsigned char hd;    /* +0x00 */
	unsigned char hp_base; /* +0x01 */
	char pad02;          /* +0x02 */
	unsigned char pict;  /* +0x03 */
	char pad04;          /* +0x04 */
	char ac;             /* +0x05 */
	char dmg_bonus;      /* +0x06 */
	char pad07;          /* +0x07 */
	char traiter;        /* +0x08 */
	char size;           /* +0x09 */
	char pad0a;          /* +0x0A */
	char type1;          /* +0x0B */
	char pad0c[3];       /* +0x0C .. +0x0E */
	char flag0f;         /* +0x0F */
	char pad10[27];      /* +0x10 .. +0x2A */
	char cond2b;         /* +0x2B */
	char pad2c[2];       /* +0x2C .. +0x2D */
	char save[6];        /* +0x2E .. +0x33 */
	char pad34[32];      /* +0x34 .. +0x53 */
	short items[6];      /* +0x54 .. +0x5F */
	short weapon;        /* +0x60 .. +0x61 */
	short f62;           /* +0x62 .. +0x63 */
	short f64;           /* +0x64 .. +0x65 */
	short f66;           /* +0x66 .. +0x67 */
	short stamina;       /* +0x68 .. +0x69 */
	short staminamax;    /* +0x6A .. +0x6B */
	short f6c;           /* +0x6C .. +0x6D */
	short f6e;           /* +0x6E .. +0x6F */
	short f70;           /* +0x70 .. +0x71 */
	short f72;           /* +0x72 .. +0x73 */
	char target;         /* +0x74 */
	char pad75[5];       /* +0x75 .. +0x79 */
	char condition[40];  /* +0x7A .. +0xA1 */
	char lr;             /* +0xA2 */
	char pad_a3;         /* +0xA3 */
	char pad_a4[4];      /* +0xA4 .. +0xA7 */
	short f_a8;          /* +0xA8 .. +0xA9 */
	char pad_aa[40];     /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRec33;

typedef struct {
	short align;         /* +0x00 */
	short pad02[2];      /* +0x02 .. +0x05 */
	short x;             /* +0x06 */
	short pad08;         /* +0x08 */
	short y;             /* +0x0A */
	short pad0c;         /* +0x0C */
} CombatSlot33;

extern DoorRec curdoor;
extern DoorRec doorlist[100];
extern short curdoor_idx;
extern Enc1Rec enc1;
extern Enc2Rec enc2;
extern short extracode[5];
extern char enc_mode, enc_left;
extern short mon_group;
extern long door_loc;
extern char track[110];
extern char deltay;
extern char lastdeltax, lastdeltay;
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
extern long dungx, dungy;
extern short ctd3_rec[20];
extern short gCurTime;
extern short incombat_w;
extern short nummon_w;
extern MenuHandle maps_menu;
extern char savemoneyflag;
extern char party_lost;
extern char clerical_ok;
extern short numnpcs;
extern MonsterRec33 npc[6];
extern MonsterRec33 monster33[100];
extern MonsterRec33 tempmon;
extern char md_suffix;
extern short difficulty;
extern char flag_51a8;
extern char flag_07cc;
extern char land_look_idx;
extern short round_trigger;
extern short combat_round;
extern short spell_active_flag;
extern char caster_flag;
extern char disarm_ok;
extern char active_mon;
extern char active_target;
extern char mon_target_idx;
extern char summon_side;
extern char summon_src;
extern char summon_mode;
extern CombatSlot33 combat_slot[20];
extern unsigned char f70f_solid;
extern short dropped_items[20];
extern short dropped_cnt;
extern char mon_alive_cnt;
extern short booty_extra;
extern char q33[110];
extern char mon_turn_idx;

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
extern void getfilename(char *name);
extern void centerpict(void);
extern void pickchar(short a, short b, short c);
extern void takedamage(short who, short amt, short mode);
extern void loadspell(short id);
extern void resolvespell(void);
extern void resolvespell_combat(short a, short b, short c);
extern short checkforitem(short id, short a, short b);
extern short removeitem(short who, short slot, short a, short b);
extern void wear(short who, short slot, short mode);
extern void dropitem(short who, short id, short slot, short mode);
extern void loaditem(short id);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void loadpixmap(void);
extern short Rand(short max);
extern void updatecontrols(void);
extern char checkforsecret(short id, short mode);
extern char enc1_dialog(short id, short mode);
extern char enc2_dialog(void);
extern short threed(long lvl, short x, short y, short dir);
extern void in(void);
extern void savelog(short mode, char *s);
extern void updatepictbox(short who, short mode);
extern void save_0b38(short id, short mode);
extern void delay(short ticks);
extern void warn(short id);
extern short check_registered(void);
extern short register_scenario(short mode);
extern void update_light(short mode);
extern void draw_dungeon(long x, long y);
extern void update_cond1(short who);
extern void update_cond2(short who, short cond, short mode);
extern short check_52_4(short val, short who);
extern short check_52_5(short val, short who);
extern void update_npcs(void);
extern short lookup_mon_weapon(short id, short mode);
extern void strip_done(short mode);
extern void kill_monster_33(short who);
extern void disarm_update(short who);
extern void init_summon_mon(short align);
extern void placemonster(short x, short y, short who);
extern void bodyfield(short who);
extern void pict(short id, Rect r);

short newland(long px, long py, short mode, short flag, short flag2);

#include "newland.c"
