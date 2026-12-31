/*
 * Realmz 2.0.4 — CODE 3 Unit D (0x512C..0x7193, 1 function: combat).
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
} MonsterRecord204;

extern MonsterRecord204 monster204[];
#define monster monster204

typedef struct {
	char data[0x154];      /* +0x000 .. +0x153 */
	short messagebefore;   /* +0x154 .. +0x155 */
	short pad156;          /* +0x156 .. +0x157 */
	short pad158;          /* +0x158 .. +0x159 */
} BattleRecord;

extern char monsterup;
extern char tarindex;
extern char blankround;
extern char encountflag;
extern short battlenum;
extern BattleRecord battle;
extern char combatround;
extern char numenemy;
extern char suspended;
extern char combat_abort_98c9;
extern short incombat_s, inspell_s, monsterturn_s, has_action_99b8;
extern char track[60];
extern char range[62];
extern char target[40][2];
extern char monstercasting;
extern char monstercastblock;
extern char combat_flag_2242;
extern short thePart;
extern long menuChoice;
extern short key;
extern Rect lookrect;
extern Rect combatbtnrect;
extern ControlHandle theControl;
extern ControlHandle castspellsbut, btn_a3cc, btn_a3e4, btn_a3e8;
extern MenuHandle gPartyMenu;
extern short ttt;
extern char delaywho;

extern void getfilename(char *name);
extern void scratch(void);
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
extern short randrange(short lo, short hi);
extern void combatupdate2(short who);
extern void showspellinfo(void);
extern void resolvespell(void);
extern void cleartarget(void);
extern short getrange(short who, short traiter, short cannot);
extern void tomissle(short who, short tar);
extern void showtargets(short mode);
extern void castspell_anim(short num, short who);
extern short movemonster(void);
extern void combatinfo(short who);
extern void getup(short flag);
extern void warn(short id);
extern void updatemain(short a, short b);
extern void centerfield(short x, short y);
extern void updatecontrols(void);
extern void downbutton(short mode);
extern void upbutton1(short mode);
extern void viewcharacter(short who);
extern void HandleMenuChoice(short mode);
extern void combataction(void);
extern short checkcombatend(short who);
extern void checkkeypad(void);
extern void nexttarget(short dir);
extern void getchoice(short a, short b, short c);
extern void showrange(void);
extern void usecombatitem(short who);

void combat(short suprise, short mode);

#include "combat.c"
