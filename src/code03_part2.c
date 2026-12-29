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
extern void helper_2aa(short who);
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
extern void viewcharacter(short who);
extern void HandleMenuChoice(short mode);
extern void combataction(void);
extern short checkcombatend(short who);
extern void checkkeypad(void);
extern void nexttarget();
extern void getchoice(short a, short b, short c);
extern void showrange(void);

void combat(short suprise, short mode);

/****************************** combat (CODE 3 + 0x1D4A, 6110B) ******************************/
/* Main tactical combat loop: load battle data, run monster AI and player event dispatch. */
void combat(short suprise, short mode)
{
	FILE *fp;
	WindowPtr whichWindow;
	Rect holdrect;
	short temp;
	char pass = 0;
	char spellloop, targetindex, targetsleft, pick, spellpick;
	Boolean didcast;

	/********** disable menus and load battle encounter record **********/
	DisableItem(gSpellMenu, 0);
	DisableItem(gPartyMenu, 0);
	DrawMenuBar();
	blankround = 0;
	encountflag = 0;

	getfilename("Data BD");
	fp = fopen(filename, "rb");
	if (fp == NULL) scratch();
	fseek(fp, battlenum * 0x15aL, 0);
	fread(&battle, 0x15a, 1, fp);
	fclose(fp);

	if (battle.messagebefore) textbox(-1, battle.messagebefore, 0, 0, 0);
	textbox(3, 53, 0, 0, 0);
	incombat = combatround = 1;

	for (t = 0; t <= charnum; t++) {
		if (c[t].stamina < 1) updatepictbox(t, 1);
	}

	switch (suprise) {
		case 1:
			flashmessage5("You have suprise on your side!            You move first.  (Click Mouse)", 30, 100, -1, 6001);
			break;
		case -1:
			flashmessage5("They have suprised you!                   They move first. (Click Mouse)", 30, 100, -1, 6001);
			break;
	}

	if (!indung) saveland(landlevel);
	else saveland(dunglevel);

	switch (randlevel.landlook) {
		case 3: loadpixmap(2); break;
		default: loadpixmap(1); break;
	}

	sound(10049);
	updatefat(0, 0, 1);
	combatmap();
	combatsetup(0, suprise, mode);

	/********** main combat turn loop **********/
	while (incombat) {
		if (killmon == numenemy) {
			incombat = 0;
			loadland(landlevel, 1);
			return;
		}

		GetMouse(&point);
		key = 0;
		if (!suspended) {
			if (!PtInRect(point, &lookrect)) {
				SetCCursor(sword);
				lastdir = 20;
			} else {
				updatearrow(0);
			}
		}

		/********** monster AI turn **********/
		if (monsterturn) {
			didcast = false;
			monster[monsterup].pad4_a = 1;
			if (monster[monsterup].condition[0]) goto startmove;

			if (Rand(100) <= monster[monsterup].attacks[5][2]) {
				if (!checkforenemy(1)) {
					monster[monsterup].weapon = monster[monsterup].items[1];
					loaditem(monster[monsterup].weapon);
					loadspell2(item.sp2);
					goto missle;
				} else {
					monster[monsterup].weapon = monster[monsterup].items[0];
				}
			}

			if (monster[monsterup].pad4_c) goto domove;
			if (Rand(100) > monster[monsterup].attacks[4][3]) goto domove;
			if (monster[monsterup].condition[5]) goto domove;
			if (monster[monsterup].condition[39]) goto domove;
			if (monster[monsterup].condition[2]) goto domove;
			if (monster[monsterup].condition[0]) goto domove;

tryspell:
			for (spellloop = 0; spellloop < monster[monsterup].pad2a_0[7]; spellloop++) {
				for (t = 0; t < 30; t++) {
					spellpick = randrange(0, 9);
					if (*(short *)(monster[monsterup].pad2b + 6 + spellpick * 2) > 1100) goto good;
				}
				goto nospell;

good:
				loadspell2(*(short *)(monster[monsterup].pad2b + 6 + spellpick * 2));
				for (t = 0; t <= nummon + charnum; t++) track[t] = 0;

				if (spellinfo[23] == 9) {
					for (t = 0; t <= charnum; t++) {
						if (monster[monsterup].traiter == c[t].traiter && c[t].inbattle) track[t] = 1;
					}
					for (t = 0; t < nummon; t++) {
						if (monster[monsterup].traiter == monster[t].traiter && monster[t].stamina > 0) track[t + 10] = 1;
					}
					inspell = true;
					helper_2aa(monsterup + 10);
					showspellinfo();
					monster[monsterup].pad4_a = 0;
					*(short *)(monster[monsterup].pad2b + 6 + spellpick * 2) = 0;
					resolvespell();
				} else if (spellinfo[23] == 10) {
					for (t = 0; t <= charnum; t++) {
						if (monster[monsterup].traiter != c[t].traiter && c[t].inbattle) track[t] = 1;
					}
					for (t = 0; t < nummon; t++) {
						if (monster[monsterup].traiter != monster[t].traiter && monster[t].stamina > 0) track[t + 10] = 1;
					}
					inspell = true;
					helper_2aa(monsterup + 10);
					showspellinfo();
					monster[monsterup].pad4_a = 0;
					*(short *)(monster[monsterup].pad2b + 6 + spellpick * 2) = 0;
					resolvespell();
				} else {
missle:
					targetindex = 0;
					cleartarget();
					powerlevel = Rand(7);
					spellrange = abs(spellinfo[0] + spellinfo[1] * powerlevel);
					targetsleft = getrange(monsterup + 10, monster[monsterup].traiter, spellinfo[8]);
					if (!targetsleft) {
alloutofrange:
						monstercasting++;
						break;
					}
					if (!spellinfo[23]) powerlevel = Rand(targetsleft);
					if (powerlevel > 7) powerlevel = 7;

					while (spellinfo[10] * powerlevel > monster[monsterup].pad64[0]) {
						powerlevel--;
						if (!powerlevel) goto alloutofrange;
					}
					targetnum = powerlevel;
					if (spellinfo[23] > 0) targetnum = 1;
					targetsleft = targetnum;

					if (monster[monsterup].size) spellrange++;
					if (monster[monsterup].size == 3) spellrange++;

					if (spellinfo[23] > 1 && range[61] < spellrange) {
						for (t = 0; t < 100; t++) {
							temp = Rand(10 + nummon) - 1;
							if (range[temp] <= spellrange) goto gotaoe;
						}
						goto alloutofrange;
gotaoe:
						if (temp < 9) {
							target[0][0] = pos[temp][0] + fieldx;
							target[0][1] = pos[temp][1] + fieldy;
						} else {
							target[0][0] = monpos[temp - 10][0] + fieldx;
							target[0][1] = monpos[temp - 10][1] + fieldy;
						}
					} else {
						if (spellinfo[23] > 1 || range[61] > spellrange) goto alloutofrange;
						targetnum = 0;
						while (targetsleft) {
							while (++pass < 101) {
								pick = Rand(10 + nummon) - 1;
								if (range[pick] <= spellrange) {
									for (t = 0; t < 7; t++) {
										if (pick == target[t][0]) goto duppick;
									}
									target[targetindex][0] = pick;
									if (pick < 9) target[targetindex][1] = 1;
									else target[targetindex][1] = 2;
									targetindex++;
									targetsleft--;
									targetnum++;
									goto nexttar;
								}
duppick:
								;
							}
							pass = 0;
							if (!targetnum) goto alloutofrange;
							break;
nexttar:
							;
						}
					}

					monster[monsterup].pad4_a = 0;
					monster[monsterup].movement = 0;
					monster[monsterup].pad64[0] -= spellinfo[10] * powerlevel;
					inspell = true;
					helper_2aa(monsterup + 10);
					if (spellinfo[27] == 9) {
						tomissle(monsterup + 10, target[0][0]);
						powerlevel = 1;
					} else {
						*(short *)(monster[monsterup].pad2b + 6 + spellpick * 2) = 0;
					}
					showtargets(0);
					showspellinfo();
					castspell(targetnum, monsterup + 10);
				}
				didcast = true;
			}

nospell:
			cleartarget();
			if (!didcast) {
domove:
				if (!monster[monsterup].condition[0]) checkforenemy(0);
startmove:
				while (monster[monsterup].movement > 0) {
					if (monster[monsterup].target == -1 ||
					    (monster[monsterup].target < 9 && (!c[monster[monsterup].target].inbattle || monster[monsterup].traiter == c[monster[monsterup].target].traiter)) ||
					    (monster[monsterup].target > 9 && (monster[monster[monsterup].target - 10].stamina < 1 || monster[monsterup].traiter == monster[monster[monsterup].target - 10].traiter))) {
picktarget:
						temp = Rand(10 + nummon) - 1;
						if (temp > charnum && temp < 10) goto picktarget;
						if (temp > 9) {
							if (monster[monsterup].traiter != monster[temp - 10].traiter && monster[temp - 10].stamina > 0) goto gottarget;
							goto picktarget;
						}
						if (monster[monsterup].traiter == c[temp].traiter || !c[temp].inbattle) goto picktarget;
gottarget:
						monster[monsterup].target = temp;
					}
					if (!movemonster()) {
						checkforenemy(0);
						if (monstercasting > 1 || !monster[monsterup].attacks[4][3] || monstercastblock) goto endmonturn;
						monstercasting += 2;
						monster[monsterup].movement = 0;
						goto tryspell;
					}
					if (!monster[monsterup].condition[0]) checkforenemy(0);
					combatinfo(q[lightthresh]);
				}
				if (monster[monsterup].condition[0]) checkforenemy(0);
				if (monstercasting > 1 || !monster[monsterup].attacks[4][3] || monstercastblock) goto endmonturn;
				monster[monsterup].movement = 0;
				goto tryspell;
			}
endmonturn:
			getup(0);
		}

		/********** player event loop **********/
		if ((!combat_flag_2242 && !c[charup].condition[25]) || q[lightthresh] > 8) {
			for (;;) {
				WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
				if (BitAnd(gTheEvent.modifiers, 0x0400)) warn(21);

				switch (gTheEvent.what) {
					case 15:
						if ((gTheEvent.message >> 24) == 1) {
							if (!suspended) {
								suspended = 1;
							} else {
								sound(20003);
								suspended = 0;
								updatemain(0, 1);
								helper_2aa(charup);
								centermap(pos[charup][0], pos[charup][1]);
								updatecontrols();
								FlushEvents(everyEvent, 0);
							}
						}
						goto loopend;

					case mouseDown:
						if (gTheEvent.modifiers == 0x100) {
							buttonrect.top = 366;
							buttonrect.left = 364;
							buttonrect.bottom = 384;
							buttonrect.right = 466;
							downbutton(1);
							viewcharacter(charup);
							upbutton1(1);
							break;
						}
						thePart = FindWindow(gTheEvent.where, &whichWindow);
						switch (thePart) {
							case inMenuBar:
								menuChoice = MenuSelect(gTheEvent.where);
								HandleMenuChoice(0);
								break;
							case inContent:
								if (q[lightthresh] < 9) {
									point = gTheEvent.where;
									GlobalToLocal(&point);
									thePart = FindControl(gTheEvent.where, mainwin, &theControl);
									if (PtInRect(gTheEvent.where, &combatbtnrect)) {
										key = 0;
										buttonrect.top = 333;
										buttonrect.bottom = buttonrect.top + 50;
										buttonrect.left = 526;
										buttonrect.right = buttonrect.left + 33;
										if (PtInRect(point, &buttonrect)) theControl = castspellsbut;

										buttonrect.top = 326;
										buttonrect.bottom = buttonrect.top + 18;
										buttonrect.left = 364;
										buttonrect.right = buttonrect.left + 49;
										if (PtInRect(point, &buttonrect)) key = 0x0567;

										buttonrect.left = 470;
										buttonrect.right = buttonrect.left + 50;
										if (PtInRect(point, &buttonrect)) key = 0x0366;

										buttonrect.left = 417;
										buttonrect.right = buttonrect.left + 49;
										if (PtInRect(point, &buttonrect)) key = 0x0264;

										buttonrect.top = 346;
										buttonrect.bottom = buttonrect.top + 18;
										buttonrect.left = 364;
										buttonrect.right = buttonrect.left + 102;
										if (PtInRect(point, &buttonrect)) key = 0x0f72;

										buttonrect.top = 386;
										buttonrect.bottom = buttonrect.top + 18;
										buttonrect.left = 428;
										buttonrect.right = buttonrect.left + 38;
										if (PtInRect(point, &buttonrect)) key = 0x2d6e;

										buttonrect.top = 386;
										buttonrect.bottom = buttonrect.top + 18;
										buttonrect.left = 364;
										buttonrect.right = buttonrect.left + 60;
										if (PtInRect(point, &buttonrect)) key = 0x0b62;

										buttonrect.left = 470;
										buttonrect.right = buttonrect.left + 50;
										if (PtInRect(point, &buttonrect)) key = 0x2370;

										buttonrect.top = 366;
										buttonrect.bottom = buttonrect.top + 18;
										if (PtInRect(point, &buttonrect)) key = 0x0863;

										if (key) goto gotkey;
									}
									goto doaction;
								}
								break;
						}
						goto loopend;

					case keyDown:
					case autoKey:
						if (BitAnd(gTheEvent.modifiers, cmdKey)) {
							menuChoice = MenuKey((char)BitAnd(gTheEvent.message, charCodeMask));
							HandleMenuChoice(0);
						}
						theControl = 0L;
						key = gTheEvent.message;
						checkkeypad();
						SetPort(look);
gotkey:
						switch (key) {
							case 0x0567:
								buttonrect.top = 326;
								buttonrect.left = 364;
								buttonrect.bottom = 344;
								buttonrect.right = 413;
								sound(10121);
								downbutton(1);
								c[charup].pad1b = 1;
								getup(0);
								break;
							case 0x0b62:
								buttonrect.top = 386;
								buttonrect.left = 364;
								buttonrect.bottom = 404;
								buttonrect.right = 424;
								downbutton(1);
								flashmessage5("Select character to bandage.", 30, 100, -1, 10105);
								SetPort(mainwin);
								getchoice(0, 0, 1);
								SetPort(look);
								flashmessage5("", 30, 100, -1, 0);
								SetPort(mainwin);
								for (t = 0; t <= charnum; t++) {
									if (track[t]) {
										c[t].bleeding = 0;
										updatepictbox(t, 1);
									}
								}
								getup(0);
								break;
							case 0x0f72:
								buttonrect.top = 346;
								buttonrect.left = 364;
								buttonrect.bottom = 364;
								buttonrect.right = 466;
								downbutton(1);
								showrange();
								centermap(5, 5);
								FlushEvents(everyEvent, 0);
								upbutton1(1);
								goto backfromrange;
							case 0x0264:
								if (c[charup].pad3d == c[charup].movementmax) {
									buttonrect.top = 326;
									buttonrect.left = 417;
									buttonrect.bottom = 344;
									buttonrect.right = 466;
									downbutton(1);
									delaywho = q[lightthresh];
									for (ttt = lightthresh; ttt < 56; ttt++) {
										q[ttt] = q[ttt + 1];
										if (q[ttt] < 9) c[q[ttt]].position--;
									}
									c[delaywho].position = 56;
									lightthresh--;
									getup(1);
								} else {
									warn(59);
									SetPort(mainwin);
									RGBBackColor(&greycolor);
								}
								break;
							case 0x0173:
								buttonrect.top = 346;
								buttonrect.left = 470;
								buttonrect.bottom = 364;
								buttonrect.right = 520;
								downbutton(1);
								centermap(point.h / 32, point.v / 32);
								upbutton1(1);
								break;
							case 0x2d6e:
								buttonrect.top = 386;
								buttonrect.left = 428;
								buttonrect.bottom = 404;
								buttonrect.right = 466;
								downbutton(1);
								holdrect = buttonrect;
								nexttarget(1);
								buttonrect = holdrect;
								upbutton1(1);
								break;
							case 0x2370:
								buttonrect.top = 386;
								buttonrect.left = 470;
								buttonrect.bottom = 404;
								buttonrect.right = 520;
								downbutton(1);
								nexttarget(-1);
								buttonrect.top = 386;
								buttonrect.left = 470;
								buttonrect.bottom = 404;
								buttonrect.right = 520;
								upbutton1(1);
								break;
							case 0x0863:
								buttonrect.top = 366;
								buttonrect.left = 470;
								buttonrect.bottom = 384;
								buttonrect.right = 520;
								sound(147);
								downbutton(1);
								tarindex = lightthresh;
								nexttarget(0);
								buttonrect.top = 366;
								buttonrect.left = 470;
								buttonrect.bottom = 384;
								buttonrect.right = 520;
								upbutton1(1);
								break;
							case 0x0366:
								buttonrect.top = 326;
								buttonrect.left = 470;
								buttonrect.bottom = 344;
								buttonrect.right = 520;
								downbutton(1);
								c[charup].pad1b = 0;
								c[charup].pad3d = 0;
								getup(0);
								break;
						}
						if (theControl && q[lightthresh] < 9) {
							combataction();
							if (c[charup].pad3b_odd < 2) getup(0);
						}
						goto loopend;

					default:
						goto loopend;
				}
backfromrange:
				;
			}
		}

doaction:
		combataction();
		if (!incombat) return;
		if (c[charup].pad3b_odd < 2) {
			getup(0);
		} else {
			if (!checkcombatend(charup)) nexttarget(0);
		}
loopend:
		;
	}
}
