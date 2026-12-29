/*
 * Realmz 1.2.2 — CODE 5 Unit B, Part 1 (0xA00531A8..0xA00550F4, 5 functions).
 *
 * Menu bar dispatcher, character heal/damage helper, icon picker dialog,
 * viewport bounds check, and combat turn scheduler (getup).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol

extern long menuChoice;
extern short theMenu, theItem;
extern MenuHandle gApple, gFile, gParty, gBeast, gSpeed, gSound, gScenario;
extern short oldspeed, volume, resetvolume;
extern char up, aimindex, monsterturn, monsterup;
extern char blankround, coward, canundo, cleanup, cycle, physical;
extern char infocombat, usescroll, memoryspell, nospell, didattack, poss;
extern short key_g, itemused, combatround, numenemy, maxmon;
extern short undox, undoy;
extern short damage;
extern char poisoned, regenerate;
extern char collidecheck[60];
extern DialogPtr info2;
extern char innotes;
extern short floorx, floory;
extern char lastspell[6][2];
extern char monsterset;

typedef struct {
	Str255 string;
	long id;
	Boolean isdung;
	Boolean wasdark;
	short x, y, level;
} NoteRecord;
#define note (*(NoteRecord *)note_buf)

extern void sound(short id);
extern void pict(short id, Rect r);
extern void delay(short ticks);
extern void ploticon3(short id, Rect r);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void loadland(long lvl, short mode);
extern void loaddark(short lvl);
extern void updatetorch(void);
extern void timeclick(short a, short b);
extern short selectscenario(char *name, short mode);
extern void setupnewgame(void);
extern short doreg(void);
extern void scratch(void);
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern void updatecharshort(short who, short mode);
extern void updatechar(short who, short mode);
extern void updatepictbox(short who, short flag, short mode);
extern void updatecontrols(void);
extern void updatemain(short a, short b);
extern void updatelight(short who, short mode);
extern void centerpict(void);
extern void centerstage(short a);
extern void centerfield(short fx, short fy);
extern void combatupdate2(short who);
extern void cleartarget(void);
extern void in_func(void);
extern void flashmessage(Str255 strc, short x, short y, short duration, short toplay);
extern void loaddoor2(short id);
extern void saveland(long lvl);
extern void savegame(void);
extern short loadsavedgame(void);
extern void savecharacter(short who);
extern void order(void);
extern void modify(short mode);
extern void CharacterGen(void);
extern void partyselect(short mode);
extern void beast(short id, short mode);
extern void aboutrealmz(void);
extern void showmap(short id);
extern void mainscreeninit(short a, short b);
extern void partyloss(void);
extern void killbody(short who);
extern void spelleffect(short who);
extern void booty(short mode);
extern void emptyque(void);
extern void reduce(void);
extern void collide(short who, short mode);
extern void showresults(short who, short code, short extra);
extern void movecalc(short who);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void newland(long a, long b, short c, short d, short e);
extern short Rand(short max);
extern short question(short id);
extern void warn(short id);

short inwindow();

/***************************** HandleMenuChoice (CODE 05 + 0x31A8, 3206B) ****/
/* Dispatch Apple, File, Game, Beast, Speed, Volume, Party, and Map/Notes menus. */
void HandleMenuChoice(void)
{
	CCrsrHandle edit;
	FILE *fp;
	long noteid;
	short notenum, orignoteid, accNumber, tempdx, tempdy;
	short temppartyx, temppartyy, templevel, tempdunglevel, tempdung, tempx, tempy;
	Rect mainrect;

	theMenu = HiWord(menuChoice);
	theItem = LoWord(menuChoice);
	HiliteMenu(0);

	switch (theMenu) {
	case 128: /* Apple menu */
		in_func();
		if (theItem == 1) {
			aboutrealmz();
		} else {
			GetItem(gApple, theItem, tempstr);
			accNumber = OpenDeskAcc(tempstr);
		}
		if (incombat) {
			updatemain(TRUE, 0);
			combatupdate2(charup);
			centerfield(pos[charup][0], pos[charup][1]);
			updatecontrols();
			FlushEvents(everyEvent, 0);
		} else if (FrontWindow() == look) {
			updatemain(FALSE, 0);
		} else if (FrontWindow() == background) {
			DrawDialog(background);
		}
		break;

	case 129: /* File menu */
		switch (theItem) {
		case 1: /* Play Saved Game */
			if (!loadsavedgame()) {
				DialogStr(2, "\p");
				DialogStr(3, "\p");
				return;
			}
			EnableItem(gScenario, 0);
			EnableItem(gParty, 0);
			EnableItem(gParty, 1);
			EnableItem(gParty, 2);
			EnableItem(gParty, 3);
			DisableItem(gParty, 5);
			EnableItem(gGame, 3);
			DisableItem(gGame, 1);
			EnableItem(gBeast, 0);
			EnableItem(gFile, 3);
			DisableItem(gFile, 1);
			DrawMenuBar();
			if (partycondition[0]) loaddark((partycondition[0] / 30) + 1);
			else loaddark(0);
			mainscreeninit(0, 0);
			break;
		case 3: /* Save Current Game */
			savegame();
			break;
		case 6: /* Quit Realmz */
			if (!background) {
				if (incombat) {
					if (!question(10)) return;
				} else if (question(1)) {
					savegame();
				}
			}
			if (charnum > -1) {
				for (t = 0; t <= charnum; t++) savecharacter(t);
			}
			for (t = 0; t < 60; t++) {
				if (FrontWindow() != 0L) DisposeWindow(FrontWindow());
			}
			SetSoundVol(resetvolume);
			FlushEvents(everyEvent, 0);
			ExitToShell();
			break;
		}
		break;

	case 130: /* Game / Scenario menu */
		switch (theItem) {
		case 1: /* Start New Game */
			charnum = -1;
			fat = 4;
			reply = TRUE;
			if (currentscenario < 7) currentscenario = 10;
			if (currentscenario == 10) reply = FALSE;
			GetItem(gGame, currentscenario, tempstr);
			PtoCstr(tempstr);
			strcpy(filename, (char *)tempstr);
			if (selectscenario(filename, reply)) {
				monsterset = 0;
				partyselect(0);
				SetPort(background);
				BackColor(blackColor);
				DrawDialog(background);
				if (charnum < 0) return;
				EnableItem(gBeast, 0);
				EnableItem(gScenario, 0);
				EnableItem(gParty, 0);
				EnableItem(gParty, 1);
				EnableItem(gParty, 2);
				EnableItem(gParty, 3);
				DisableItem(gParty, 5);
				EnableItem(gFile, 3);
				DisableItem(gFile, 1);
				DisableItem(gGame, 1);
				EnableItem(gGame, 3);
				DrawMenuBar();
				for (t = 0; t < 18; t++) tyme[t] = 0;
				setupnewgame();
				for (t = 0; t <= charnum; t++) {
					if (c[t].stamina < 1) killparty++;
					for (tt = 0; tt < 12; tt++) {
						lastspell[t][0] = 0;
						if (c[t].spellbook[0][tt]) lastspell[t][1] = tt;
					}
				}
				mainscreeninit(0, 0);
			}
			break;

		case 3: /* End Current Game */
			if (!incombat) {
				if (question(1)) savegame();
			} else if (!question(10)) {
				return;
			}
			for (t = 0; t <= charnum; t++) savecharacter(t);
			partyloss();
			break;

		default: /* Select Scenario */
			if (FrontWindow() != background) {
				SetPort(look);
				warn(63);
				return;
			}
			if (theItem > 5) {
				GetItem(gGame, theItem, tempstr);
				PtoCstr(tempstr);
				strcpy(filename, (char *)tempstr);
			}
			if (doreg()) {
				if (selectscenario(filename, TRUE)) {
					CheckItem(gGame, currentscenario, FALSE);
					CheckItem(gGame, theItem, TRUE);
					currentscenario = theItem;
				}
			} else {
				warn(138);
			}
			break;
		}
		break;

	case 132: /* Beastiary menu */
		in_func();
		beast(theItem, 1);
		if (charnum > -1) updatemain(FALSE, -1);
		else DrawDialog(background);
		if (incombat) {
			centerstage(0);
			combatupdate2(charup);
			updatecontrols();
		}
		break;

	case 134: /* Speed menu */
		SetItemMark(gSpeed, oldspeed, 0);
		SetItemMark(gSpeed, theItem, 19);
		oldspeed = theItem;
		delayspeed = theItem * 5 - 5;
		break;

	case 135: /* Volume menu */
		SetItemMark(gSound, volume + 2, 0);
		SetItemMark(gSound, theItem, 19);
		volume = theItem - 2;
		SetSoundVol(volume);
		sound(642);
		break;

	case 136: /* Character / Party menu */
		switch (theItem) {
		case 1:
			order();
			break;
		case 2:
			modify(1);
			break;
		case 3:
			modify(2);
			break;
		case 5:
			characterl.race = characterl.caste = characterl.gender = 0;
			CharacterGen();
			break;
		case 7:
			partyselect(1);
			updatemain(FALSE, 0);
			warn(20);
			break;
		}
		break;

	case 200: /* Scenario Maps & Notes menu */
		if (theItem > 2) {
			CheckItem(gScenario, theItem, 0);
			showmap(theItem - 4);
		} else if (theItem == 1) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);

			edit = GetCCursor(155);
			SetCCursor(edit);
			DisposCCursor(edit);
			sound(647);
			innotes = TRUE;
			info2 = GetNewDialog(164, 0L, (WindowPtr)-1L);
			SetPort(info2);
			gCurrent = info2;
			ForeColor(yellowColor);
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);

			temppartyx = partyx;
			temppartyy = partyy;
			tempdung = indung;
			templevel = landlevel;
			tempdunglevel = dunglevel;
			tempx = lookx;
			tempy = looky;
			tempdx = floorx;
			tempdy = floory;

			if (indung) {
				if ((fp = fopen(":Current:DN", "r+b")) == NULL) scratch();
				noteid = 10000L * dunglevel + floorx * 90 + floory;
			} else {
				if ((fp = fopen(":Current:WN", "r+b")) == NULL) scratch();
				noteid = 10000L * landlevel + ((lookx + partyx) * 90) + looky + partyy;
			}

			notenum = -1;
			orignoteid = -1;
			do {
				notenum++;
				orignoteid++;
				if (notenum > 500) goto newnote;
				if (!fread(&note, sizeof(NoteRecord), 1, fp)) goto newnote;
			} while (note.id != noteid);
			goto gotnote;

		newnote:
			fclose(fp);
			note.id = noteid;
			note.isdung = indung;
			note.level = indung ? dunglevel : landlevel;
			note.wasdark = (!indung && randlevel.tail_odd) ? (partycondition[0] / 30 + 1) : 0;
			note.x = indung ? floorx : (lookx + partyx);
			note.y = indung ? floory : (looky + partyy);
			if (indung) {
				if ((fp = fopen(":Current:DN", "a+b")) == NULL) scratch();
			} else {
				if ((fp = fopen(":Current:WN", "a+b")) == NULL) scratch();
			}

		gotnote:
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			SetIText(itemHandle, note.string);
			itemHit = 0;
			indung = note.isdung;
			dunglevel = landlevel = note.level;
			loadland(note.level, TRUE);
			DialogNum(6, notenum + 1);
			loaddark(note.wasdark);

			lookx = looky = 0;
			floorx = partyx = note.x;
			floory = partyy = note.y;
			SetPort(look);
			centerpict();
			SelectWindow(info2);
			SetPort(info2);

			while (itemHit != 1 && itemHit != 3) {
				FlushEvents(everyEvent, 0);
				ModalDialog(0L, &itemHit);
				if (itemHit == 4 || itemHit == 5) {
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					ploticon3(135, itemRect);
					sound(141);
					notenum += (itemHit == 5) ? 1 : -1;
					if (notenum < 0) notenum = 0;
					fseek(fp, notenum * sizeof(NoteRecord), SEEK_SET);
					if (!fread(&note, sizeof(NoteRecord), 1, fp)) {
						notenum--;
						fseek(fp, notenum * sizeof(NoteRecord), SEEK_SET);
						fread(&note, sizeof(NoteRecord), 1, fp);
					}
					ploticon3(136, itemRect);
					goto gotnote;
				}
			}

			innotes = FALSE;
			indung = tempdung;
			landlevel = templevel;
			dunglevel = tempdunglevel;
			lookx = tempx;
			looky = tempy;
			floorx = tempdx;
			floory = tempdy;
			partyx = temppartyx;
			partyy = temppartyy;

			loadland(indung ? dunglevel : landlevel, TRUE);
			if (randlevel.tail_odd) loaddark(partycondition[0] / 30 + 1);

			SetPort(info2);
			GetDItem(info2, 3, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			sound(141);

			if (notenum == orignoteid) {
				GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, note.string);
				if (indung) {
					if (StringWidth(note.string)) BitSet(&field[floory][floorx], 10);
					else BitClr(&field[floory][floorx], 10);
				} else {
					if (StringWidth(note.string)) BitSet(&field[partyx + lookx][partyy + looky], 1);
					else BitClr(&field[partyx + lookx][partyy + looky], 1);
				}
				fseek(fp, notenum * sizeof(NoteRecord), SEEK_SET);
				if (!StringWidth(note.string)) note.id = 0;
				if (!fwrite(&note, sizeof(NoteRecord), 1, fp)) scratch();
				saveland(indung ? dunglevel : landlevel);
			}

			fclose(fp);
			DisposDialog(info2);
			SetCCursor(sword);
			SetPort(look);
			mainrect.top = 321;
			mainrect.left = 0;
			mainrect.bottom = 556;
			mainrect.right = 308;
			pict(203, mainrect);
			updatetorch();
			updatecontrols();
			centerpict();
			timeclick(0, FALSE);
		}
		break;
	}
}

/********************************** heal (CODE 05 + 0x3E52, 368B) ************/
/* Adjust party member stamina, handling revival, unconsciousness, and death. */
void heal(who, howmuch, show)
char who;
short howmuch;
char show;
{
	Boolean canrevive;
	Boolean dead;
	Boolean ok;

	canrevive = FALSE;
	dead = FALSE;
	ok = TRUE;
	if (show) {
		spellinfo[20] = 15;
		spelleffect(who);
	}

	if (c[who].stamina < 1) ok = FALSE;
	if (c[who].stamina < -9) dead = TRUE;
	if (c[who].stamina < 1 && !dead) canrevive = TRUE;

	if (!dead) c[who].stamina += howmuch;
	if (c[who].stamina > 0 && canrevive) killparty--;
	if (c[who].stamina > c[who].staminamax) c[who].stamina = c[who].staminamax;

	if (c[who].stamina < -9 && !dead && !ok) {
		updatecharshort(who, TRUE);
		sound(132);
	}

	if (c[who].stamina < 1 && ok) {
		show = FALSE;
		killbody(who);
		if (!incombat) centerpict();
	} else if (c[who].stamina > 0 && !ok) {
		updatecharshort(who, TRUE);
	} else {
		updatecharshort(who, FALSE);
	}

	if (killparty > charnum) partyloss();
	if (initems) select[who] = -1;
}

/****************************** iconselect (CODE 05 + 0x3FC2, 528B) **********/
/* Character icon browser dialog (DLOG 146, CIcon IDs 9000..9070). */
void iconselect(void)
{
	GrafPtr oldport;
	DialogPtr win;
	short curicon;

	GetPort(&oldport);
	ParamText("\pSelect a character icon.", "\p", "\p", "\p");
	win = GetNewDialog(146, 0L, (WindowPtr)-1L);
	SetPort(win);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);

	GetDItem(win, 8, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	curicon = characterl.iconid;
	ploticon3(curicon, itemRect);

	gStop = FALSE;
	while (gStop == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit < 3) {
			gStop = TRUE;
			GetDItem(win, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
		}
		if (itemHit > 3) {
			ploticon3(135, buttonrect);
			sound(130);
			iconhand = 0L;
			while (iconhand == 0L) {
				if (itemHit == 4) curicon--;
				if (itemHit == 5) curicon++;
				if (curicon > 9070) curicon = 9000;
				if (curicon < 9000) curicon = 9070;
				iconhand = GetCIcon(curicon);
			}
			characterl.iconid = curicon;
			GetDItem(win, 8, &itemType, &itemHandle, &itemRect);
			EraseRect(&itemRect);
			if (iconhand) {
				PlotCIcon(&itemRect, iconhand);
				DisposeCIcon(iconhand);
			}
			ploticon3(136, buttonrect);
		}
	}

	sound(6001);
	DisposDialog(win);
	SetPort(oldport);
}

/************************* inwindow (CODE 05 + 0x41D2, 130B) *****************/
/* Return 1 if combatant (party 0..8 or monster 10+) is inside the 1..8 viewport. */
short inwindow(who)
char who;
{
	Rect window;
	Point where;

	window.top = window.left = 1;
	window.bottom = window.right = 8;

	if (who < 9) {
		where.h = pos[who][0];
		where.v = pos[who][1];
	} else {
		where.h = monpos[who - 10][0];
		where.v = monpos[who - 10][1];
	}

	if (PtInRect(where, &window)) return (1);
	else return (0);
}

/**************** getup (CODE 05 + 0x4254, 3740B) ****************************/
/* Advance combat initiative queue, tick round conditions, and activate next unit. */
void getup(short skip)
{
	short loc_t, loc_tt;
	short showbleed;

	cleartarget();
	infocombat = usescroll = memoryspell = itemused = FALSE;
	canundo = TRUE;
	cleanup = cycle = physical = FALSE;

	if (killparty > charnum) partyloss();

	reply = FALSE;
	for (loc_t = 0; loc_t <= charnum; loc_t++)
		if (c[loc_t].inbattle && !c[loc_t].traiter) reply = TRUE;
	if (!reply) {
		killmon = numenemy;
		coward = TRUE;
		booty(2);
		return;
	}

startover:
	if (!skip) {
		if (q[up] > -1) {
			if (q[up] > 9) {
				if (monster[q[up] - 10].pad4_a) showresults(q[up], -5, 0);
			} else {
				if (c[q[up]].pad1b) showresults(q[up], -5, 0);
			}
		}
	}

	nospell = didattack = poss = key_g = inspell = 0;

	if (q[up] < 9 && q[up] > -1) {
		updatelight(q[up], 1);
		if (c[q[up]].condition[25] > 0) c[q[up]].condition[25] = 0;
	}

getnew:
	up++;
	if (killmon >= numenemy) return;
	for (loc_t = 0; loc_t < 60; loc_t++) collidecheck[loc_t] = 0;

	emptyque();
	aimindex = up;

	if (up > 56) {
		combatround++;
		if (blankround++ > 8) {
			killmon = numenemy;
			coward = TRUE;
			goto getnew;
		}

		up = aimindex = 0;
		reduce();

		for (loc_t = 0; loc_t <= charnum; loc_t++) {
			updatelight(loc_t, 0);
			for (loc_tt = 0; loc_tt < 60; loc_tt++) collidecheck[loc_tt] = 0;
			if (c[loc_t].stamina > 0) collide(loc_t, FALSE);
			c[loc_t].pad1a = FALSE;
			if (c[loc_t].bleeding) {
				if (c[loc_t].stamina > -10) {
					c[loc_t].stamina--;
					if (c[loc_t].stamina < -9) {
						c[loc_t].bleeding = 0;
						updatepictbox(loc_t, 1, 0);
						sound(132);
						flashmessage("\pYour friend has bled to death!", 30, 100, 180, 10122);
					}
				}
				updatechar(loc_t, 3);
			}
		}

		for (loc_t = 0; loc_t < maxmon; loc_t++) {
			for (loc_tt = 0; loc_tt < 40; loc_tt++)
				if (monster[loc_t].condition[loc_tt] > 0) monster[loc_t].condition[loc_tt]--;
			monster[loc_t].pad4_c = FALSE;

			if (monster[loc_t].condition[10] && monster[loc_t].stamina > 0 &&
			    monster[loc_t].stamina < monster[loc_t].staminamax) {
				damage = abs(monster[loc_t].condition[10]);
				monster[loc_t].stamina += damage;
				if (monster[loc_t].stamina > monster[loc_t].staminamax)
					monster[loc_t].stamina = monster[loc_t].staminamax;
				regenerate = TRUE;
				if (damage) showresults(loc_t + 10, 0, 0);
				regenerate = FALSE;
			}

			if (monster[loc_t].condition[9] && !monster[loc_t].condition[25] &&
			    monster[loc_t].stamina > 0) {
				damage = abs(monster[loc_t].condition[9]);
				monster[loc_t].stamina -= damage;
				poisoned = TRUE;
				showresults(loc_t + 10, 0, 0);
				poisoned = FALSE;
				if (monster[loc_t].stamina < 1) killbody(loc_t + 10);
			}

			for (loc_tt = 0; loc_tt < 60; loc_tt++) collidecheck[loc_tt] = 0;
			if (monster[loc_t].stamina > 0) collide(loc_t + 10, FALSE);
			monster[loc_t].pad4_c = FALSE;
		}

		showbleed = FALSE;
		for (loc_t = 0; loc_t <= charnum; loc_t++)
			if (c[loc_t].bleeding) showbleed = TRUE;
		if (showbleed)
			flashmessage("\pYour friend is bleeding!", 30, 100, 120, 10122);
	}

	if (q[up] < 0) goto getnew;

	if (q[up] < 9) {
		if (!c[q[up]].inbattle) goto getnew;
		if (c[q[up]].condition[1]) goto getnew;
		if (c[q[up]].traiter) c[q[up]].condition[25] = poss = TRUE;
	} else if (q[up] > -1) {
		if (monster[q[up] - 10].stamina < 1) goto getnew;
		if (monster[q[up] - 10].condition[1]) goto getnew;
	}

	if (q[up] < 9 && q[up] > -1) {
		monsterturn = 0;
		charup = q[up];
		undox = pos[charup][0] + fieldx;
		undoy = pos[charup][1] + fieldy;

		if (c[charup].condition[0]) {
			if (!c[charup].condition[25]) c[charup].condition[25] = TRUE;
		}

		if (c[charup].condition[25] > -1 && c[charup].condition[29]) {
			temp = Rand(100);
			if (temp < 40) {
				if (Rand(2) == 1 && !c[charup].traiter) {
					c[charup].traiter++;
					if (!c[charup].condition[25]) c[charup].condition[25] = TRUE;
					numenemy++;
					killparty++;
				} else if (Rand(2) == 2 && c[charup].traiter) {
					c[charup].traiter = 0;
					numenemy--;
					killparty--;
				}
			} else if (temp > 60) {
				c[charup].condition[0]++;
			} else {
				c[charup].condition[1]++;
				goto getnew;
			}
		}

		movecalc(charup);
		c[charup].pad3d = c[charup].movementmax;
		combatupdate2(charup);
		updatecontrols();

		if (!inwindow(charup)) centerfield(pos[charup][0], pos[charup][1]);
		else centerfield(5, 5);
		if (!c[charup].condition[25]) sound(138);
	} else {
		monsterturn = 1;
		monsterup = q[up] - 10;

		if (monster[monsterup].condition[29]) {
			temp = Rand(100);
			if (temp < 40) {
				if (Rand(2) == 1 && !monster[monsterup].traiter) {
					monster[monsterup].traiter++;
					numenemy++;
				} else if (Rand(2) == 1 && monster[monsterup].traiter) {
					monster[monsterup].traiter = 0;
					numenemy--;
				}
			} else if (temp > 60) {
				monster[monsterup].condition[0]++;
			} else {
				monster[monsterup].condition[1]++;
				goto getnew;
			}
		}

		monster[monsterup].movement = monster[monsterup].pad0_4[0];
		monster[monsterup].movement -= monster[monsterup].condition[2];
		if (monster[monsterup].condition[6]) monster[monsterup].movement /= 2;
		if (monster[monsterup].condition[23]) monster[monsterup].movement *= 2;

		combatupdate2(q[up]);
		if (!inwindow(q[up])) centerfield(monpos[monsterup][0], monpos[monsterup][1]);
		else centerfield(5, 5);

		percent = ((float)monster[monsterup].stamina / (float)monster[monsterup].staminamax) * 100;
		if (percent < monster[monsterup].pad2b[3]) {
			monster[monsterup].stamina = 0;
			bodyground(q[up], 0);
			bodyfield(q[up]);
			if (monster[monsterup].traiter) killmon++;
			goto startover;
		}
	}

	canundo = TRUE;
	FlushEvents(everyEvent, 0);
}
