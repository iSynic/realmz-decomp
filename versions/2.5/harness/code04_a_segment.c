/*
 * Realmz 3.3 - CODE 4 Unit A (0x0004..0x2751, 1 function: combat, 10,062 B).
 */

#include "realmz_globals.h"

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6[45];
} MonsterRecord33;

extern MonsterRecord33 monster33[];
#define monster monster33

typedef struct {
	char data[0x154];      /* +0x000 .. +0x153 */
	short messagebefore;   /* +0x154 .. +0x155 */
	short pad156;          /* +0x156 .. +0x157 */
	short pad158;          /* +0x158 .. +0x159 */
} BattleRecord;

typedef struct {
	char pad0;
	char caste;
	char pad2;
	char level;
	char pad4;
	char num;
	char pad6;
	char power;
} QuickSpellSlot;

extern char monsterup;
extern char tarindex;
extern char blankround;
extern char encountflag;
extern short battlenum;
extern BattleRecord battle;
extern char combatround;
extern char numenemy;
extern char suspended;
extern char combat_abort;
extern short incombat_s, inspell_s, monsterturn_s, has_action;
extern short nummon_s;
extern char track[112];
extern char range[112];
extern char target[40][2];
extern short monstercasting;
extern short monstercastblock;
extern short combat_flag_auto;
extern short thePart;
extern long menuChoice;
extern short key;
extern Rect lookrect;
extern Rect combatbtnrect;
extern ControlHandle theControl;
extern ControlHandle castspellsbut, btn_a3cc, btn_a3e4, btn_a3e8;
extern ControlHandle btn_turn, btn_weapon, btn_items;
extern MenuHandle gPartyMenu;
extern short ttt;
extern char delaywho;
extern long freemem;
extern char rotate;
extern char deltay;
extern char autocombat[10];
extern ControlHandle autoctrl[10];
extern WindowPtr win_3f58, win_4052;
extern DialogPtr dlg_4bca;
extern short quickspell;
extern QuickSpellSlot quickspells[6][10];
extern char lastspell[10][2];
extern short lastpower[10];
extern char quickcast_flag;
extern char char_casted[10];
extern char prevx, prevy;
extern short prevtile[10];
extern char party_fled;
extern char fled_flag;
extern char q33[112];
extern char monpos33[100][2];

#define q q33
#define monpos monpos33
#define nummon nummon_s

extern void getfilename(char *name);
extern void scratch(short code);
extern void playmusic(short mode, short track);
extern void textbox(short a, short b, short c, short d, short e);
extern void updatepictbox(short who, short flag);
extern void flashmessage5(char *msg, short x, short y, short flag, short delay);
extern void saveland(long level);
extern void loadpixmap(short id);
extern void sound(short id);
extern void updatefat(short a, short b, short c);
extern void combatmap(void);
extern void combatsetup(short a, short suprise, short mode);
extern void loadland(long level, short mode);
extern void updatearrow(short mode);
extern short Rand(short max);
extern short checkforenemy(short code);
extern void loaditem(short id);
extern void loadspell2(short id);
extern void loadspell(short caste, short level, short num);
extern short randrange(short lo, short hi);
extern void combatupdate(short who);
extern void combatupdate2(short who);
extern void showspellinfo(void);
extern void resolvespell(void);
extern void cleartarget(void);
extern short getrange(short who, short traiter, short cannot);
extern short countaoe(short a, short b);
extern void finddxdy(short who, short tar);
extern void showtargets(short mode);
extern void castspell_anim(short num, short who);
extern short movemonster(void);
extern void combatinfo(short who);
extern void drawbody(short who, short force, short where);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void updatelight(short who, short mode);
extern void getup(short flag);
extern void warn(short id);
extern void updatemain(short a, short b);
extern void centerfield(short x, short y);
extern void updatecontrols(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void HandleMenuChoice(short mode);
extern void combatchoice(void);
extern void post_combatchoice(void);
extern short inwindow(short who);
extern void checkkeypad(short mode);
extern void nexttarget(short dir);
extern void getchoice(short a, short b, short c);
extern void showrange(void);
extern short choice2(short a, short b);
extern void checkparty(short mode);
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
extern pascal void stub_NumToString(long n, Str255 s);

#define GetIndString stub_GetIndString
#define NumToString stub_NumToString

void combat(short suprise, short mode);

#include "combat.c"
