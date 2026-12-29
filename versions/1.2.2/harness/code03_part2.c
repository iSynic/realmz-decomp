/*
 * Realmz 1.2.2 — CODE 3 (0xA0030000, 13,856 bytes) decompilation target (Part 2: combat).
 */

#include "realmz_globals.h"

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
extern char monsterturn;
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
extern ControlHandle castspellsbut;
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
extern short checkforenemy();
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
extern void castspell(short num, short who);
extern short movemonster(void);
extern void combatinfo(short who);
extern void getup(short flag);
extern void warn(short id);
extern void updatemain(short a, short b);
extern void centermap(short x, short y);
extern void updatecontrols(void);
extern void downbutton(short mode);
extern void upbutton1(short mode);
extern void upbutton(void);
extern void updatespell(short force);
extern void number(void);
extern void pict(short id, Rect r);
extern Rect errrect;
extern void viewcharacter(short who);
extern void HandleMenuChoice(short mode);
extern void combataction(void);
extern short checkcombatend(short who);
extern void checkkeypad(void);
extern void nexttarget();
extern void getchoice(short a, short b, short c);
extern void showrange(void);

void combaterror();
void combat(short suprise, short mode);

#include "combaterrors.c"
#include "combat.c"
