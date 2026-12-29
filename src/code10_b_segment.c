/*
 * Realmz 1.2.2 — CODE 10 Part B (part 1: 0x2D8E..0x4609, 4 functions).
 *
 * Temple healing/resurrection dialog (temple), text message box display
 * (textbox), game clock & random encounter tick (timeclick), and 2D dungeon
 * exploration loop (threed).
 */

#include <time.h>
#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

typedef struct {
	short day;
	short door;
	short pad[4];
} TimeEncRecord;

typedef struct {
	Rect randrect[20];            /* +0x000 .. +0x09F */
	short percent[20];            /* +0x0A0 .. +0x0C7 */
	short battlerange[20][2];     /* +0x0C8 .. +0x117 */
	short randdoor[20][3];        /* +0x118 .. +0x18F */
	short randdoorpercent[20][3]; /* +0x190 .. +0x207 */
	char landlook;                /* +0x208 */
	char pad209[3];               /* +0x209 .. +0x20B */
	char only[20];                /* +0x20C .. +0x21F */
	char option[20];              /* +0x220 .. +0x233 */
	short sound[20];              /* +0x234 .. +0x25B */
	short text[20];               /* +0x25C .. +0x283 */
} RandLevelFull;

extern DialogPtr gCurrent;
extern WindowPtr mainwin, look;
extern Str255 tempstr;
extern CharRecord characterl;
extern CharRecord c[2];
extern EventRecord gTheEvent;
extern short templecost;
extern Rect textrect, backrect;
extern short stringindex;
extern char deltay;
extern long floorx, floory;
extern char head;
extern TimeEncRecord dotime;
extern char reply;
extern short battlenum;
extern char curdir, lastdir;
extern short key;
extern Point point;
extern char suspended;
extern short thePart;
extern long menuChoice;
extern char commandkey;
extern ControlHandle gCurCtrl;
extern char stepdx, stepdy;

extern void in(void);
extern void sound(short id);
extern void DialogNum(short item, short val);
extern void DialogNumLong(short item, long val);
extern void DialogStr(short item, Str255 str);
extern void pict(short id, Rect r);
extern void ploticon3(short id, Rect r);
extern short Rand(short max);
extern short randrange(short lo, short hi);
extern void heal(short who, short amt, short mode);
extern void warn(short id);
extern void updatemain(short a, short b);
extern void viewcharacter(short who, short mode);
extern short question(short id);
extern void pool(void);
extern void share(void);
extern short showcondition(short a, short b, short c);
extern void getfilename(char *name);
extern void scratch(void);
extern void delay(short ticks);
extern void reduce(void);
extern void updatefat(short a, short b, short c);
extern void updatecharshort(short who, short mode);
extern short checkforitem(short id, short a, short b);
extern void string(short val);
extern void saveland(long lvl);
extern void moveparty(short mode);
extern void updatecontrols(void);
extern short newland(long x, long y, short a, short b);
extern short question2(short a, short b);
extern void combat(short surprise, short indoor);
extern void booty(short mode);
extern void loadland(long lvl, short mode);
extern short checkforsecret(short mode);
extern void HandleMenuChoice(short mode);
extern void buttonchoice(void);
extern void check_067_seg03(void);

extern void downbutton();
extern void upbutton();
extern void ShowStats(void);
extern void spelllist(short who, short special);
extern void swap(void);
extern void tickcheck(void);
extern void updatewalls(long x, long y);

void temple(void);
void textbox(short cls, short index, short click, short different, Rect newrect);
void timeclick();
void threed();

/****************************** textbox (CODE 10 + 0x369A, 510B) ****************************/
/* Displays a string resource or Data SD2 entry in a TextEdit box with optional click wait */
void textbox(short cls, short index, short click, short different, Rect newrect)
{
	FILE *fp;
	GrafPtr oldport;
	TEHandle messagetext;
	Rect userect;

	if (index == 0) return;

	if (cls == -1) {
		if (index < 0)
			click = 0;
		else
			click = 1;
	}

	GetPort(&oldport);

	if (different) {
		userect = newrect;
	} else {
		userect = textrect;
		SetPort(mainwin);
	}

	ForeColor(yellowColor);
	SetCCursor(sword);

	if (cls == -1) {
		GetIndString(tempstr, 3, 1);
		getfilename("Data SD2");
		if ((fp = fopen(filename, "r")) == NULL) scratch();
		fseek(fp, abs(index) * sizeof(tempstr), SEEK_SET);
		fread(tempstr, sizeof(tempstr), 1, fp);
		fclose(fp);
		stringindex = abs(index);
	} else {
		GetIndString(tempstr, 3, 1);
		GetIndString(tempstr, cls, index);
	}

	TextFont(0);
	TextSize(12);
	TextFace(0);
	messagetext = TENew(&userect, &userect);
	TESetText(tempstr, 255, messagetext);
	TESetSelect(0, 1, messagetext);
	EraseRect(&userect);
	if (!different) userect.bottom = 333;
	TEDelete(messagetext);
	if (!different) userect.bottom = 448;
	TEUpdate(&userect, messagetext);
	TEDispose(messagetext);

	if ((!inspell) && (!inbooty)) sound(5000);

	if (click) {
		SetCCursor(mouse);
		delay(15);
		FlushEvents(everyEvent, 0);
		for (;;) {
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if ((gTheEvent.what == mouseDown) || (gTheEvent.what == keyDown))
				break;
		}
		EraseRect(&userect);
		SetCCursor(sword);
	}

	FlushEvents(everyEvent, 0);
	different = 0;
	TextFace(bold);
	TextFont(font);
	SetPort(oldport);
}

/****************************** timeclick (CODE 10 + 0x3898, 1448B) ****************************/
/* Advances game clock, regenerates SP/HP, checks timed events and random encounters */
void timeclick(number, checkforrandom)
unsigned char number;
char checkforrandom;
{
	FILE *fp;
	Boolean doday = FALSE;
	GrafPtr oldport;
	short t, timeloop;
	char chunk;
	short suprise;
	char scale = 5;
	Point test;
	char s[20];
	Boolean tag = FALSE;
#define tmptr ((struct tm *)tyme)
#define rl ((RandLevelFull *)&randlevel)

	GetPort(&oldport);

	if (!number) {
		tmptr->tm_min -= scale;
		tag = TRUE;
		number++;
	}

	for (timeloop = number; timeloop > 0; timeloop--) {
		tickcheck();
		tmptr->tm_min += scale;

		if (tag) goto jump1;

		if (tmptr->tm_min >= 60) {
			if (!tag) reduce();
			tmptr->tm_min -= 60;
			tmptr->tm_hour++;
			if (timeclick) updatefat(FALSE, 2, FALSE);

			for (t = 0; t <= charnum; t++) {
				if ((c[t].spellpoints < c[t].spellpointsmax) && (c[t].stamina > 0)) {
					chunk = c[t].level / 2;
					if (chunk < 1) chunk = 1;
					c[t].spellpoints += chunk;
					if (c[t].spellpoints > c[t].spellpointsmax)
						c[t].spellpoints = c[t].spellpointsmax;
					updatecharshort(t, FALSE);
				}
			}

		jump1:
			if ((tmptr->tm_hour == 12) || (tmptr->tm_hour == 24)) {
				if (tmptr->tm_hour == 24) {
					tmptr->tm_yday++;
					for (t = 0; t <= charnum; t++)
						c[t].age++;
					tmptr->tm_hour -= 24;

					getfilename("Data TD3");
					if ((fp = fopen(filename, "r")) == NULL) scratch();
					do {
						fread(&dotime, sizeof(dotime), 1, fp);
						if (dotime.day == tmptr->tm_yday) {
							doday = TRUE;
							break;
						}
					} while (dotime.day);
					fclose(fp);
				}

				if (!tag) {
					for (t = 0; t <= charnum; t++) {
						if (c[t].stamina < c[t].staminamax) {
							chunk = c[t].level / 3;
							if (c[t].stamina > -10) {
								if (!checkforitem(877, TRUE, -1)) chunk /= 2;
								if (chunk < 1) chunk = 1;
								heal(t, chunk + c[t].condition[9], 0);
							}
						}
					}
				}
			}
		}
	}

	SetPort(mainwin);
	TextMode(0);
	TextFont(0);
	TextSize(12);
	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	MoveTo(561, 386);
	strftime(s, 20, "%I:%M %p", tmptr);
	CtoPstr(s);
	DrawString((StringPtr)s);

	MoveTo(585, 401);
	string(tmptr->tm_yday);

	SetPort(oldport);
	TextFont(font);

	if (!indung) {
		test.h = lookx + partyx + deltax;
		test.v = looky + partyy + deltay;
	} else {
		test.h = floorx;
		test.v = floory;
	}

	if (doday) {
		newland(0L, 0L, 1, dotime.door);
		return;
	}

	if ((!tag) && (checkforrandom)) {
		for (t = 19; t > -1; t--) {
			if (PtInRect(test, &rl->randrect[t])) {
				if (Rand(10000) <= rl->percent[t]) {
					for (tt = 0; tt < 3; tt++) {
						if (Rand(100) <= abs(rl->randdoorpercent[t][tt])) {
							if (rl->randdoorpercent[t][tt] > 0) {
								rl->randdoorpercent[t][tt] = 0;
								saveland(landlevel);
							}
							incamp = intemple = inshop = logloaded = currentlog = templeavail = 0;
							deltax = deltay = 0;
							moveparty(0);
							updatecontrols();
							newland(0L, 0L, 1, rl->randdoor[t][tt]);
							return;
						}
					}
					if ((!partycondition[7]) && (rl->battlerange[t][0])) {
						suprise = 0;
						if (Rand(100) < rl->option[t]) {
							sound(rl->sound[t]);
							textbox(-1, -(abs(rl->text[t])), FALSE, FALSE, textrect);
							reply = question2(0, 0);
							EraseRect(&textrect);
							if (!reply) goto optnot;
							suprise = TRUE;
						} else if (Rand(100) < 10) {
							suprise = -1;
						}
						battlenum = randrange(rl->battlerange[t][0], rl->battlerange[t][1]);
						combat(suprise, 0);
						booty(0);
						lastpix = -1;
						if (indung)
							loadland(dunglevel, TRUE);
						else
							loadland(landlevel, TRUE);
						updatemain(FALSE, 0);
					}
				}
			optnot:
				if (rl->only[t]) return;
			}
		}
	}
}

/****************************** threed (CODE 10 + 0x3E40, 1946B) ****************************/
/* Main 2D dungeon exploration event loop handling movement, walls, and controls */
void threed(id, gox, goy, dir)
long id;
short gox, goy;
char dir;
{
	long checktime;
	short wall;
	Boolean skiptime = TRUE;
	Boolean holddown = FALSE;
	Boolean bringbacktag;
	char moved;
	WindowPtr whichWindow;
	CCrsrHandle curs;

	editon = bringbacktag = 0;
	indung = TRUE;

	if (id >= 0) {
		loadland(id, TRUE);
		curdir = 0;
		lastdir = -1;
		floorx = gox;
		floory = goy;
		head = dir;
	}

update:
	SetPort(mainwin);

	for (;;) {
		for (t = -1; t < 2; t++) {
			for (tt = -1; tt < 2; tt++) {
				BitClr(&field[t + floory][tt + floorx], 8);
			}
		}

		checktime = TickCount();
		updatewalls(floorx - 10, floory - 10);

		if (!skiptime) {
			if (checkforsecret(FALSE))
				updatewalls(floorx - 10, floory - 10);
		}

		if (bringbacktag) goto bringback;

		if (!skiptime) sound(10118);

	startover:
		for (;;) {
			key = moved = skiptime = 0;
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			point = gTheEvent.where;
			GlobalToLocal(&point);

			if (!suspended) {
				if (!PtInRect(point, &backrect)) {
					SetCCursor(sword);
					lastdir = 20;
				} else {
					curdir = 0;
					if (point.v > 152) curdir = 3;
					if (point.v > 168) curdir += 3;
					if (point.h > 158) curdir += 1;
					if (point.h > 168) curdir += 1;
					if (curdir == 0) {
						if (point.v < point.h)
							curdir = 1;
						else
							curdir = 3;
					}
					if (curdir == 2) {
						if (point.h < abs(point.v - 320))
							curdir = 1;
						else
							curdir = 5;
					}
					if (curdir == 6) {
						if (point.h < abs(point.v - 320))
							curdir = 3;
						else
							curdir = 7;
					}
					if (curdir == 8) {
						if (point.v < point.h)
							curdir = 5;
						else
							curdir = 7;
					}
					if (curdir != lastdir) {
						curs = GetCCursor(curdir + 138);
						SetCCursor(curs);
						DisposCCursor(curs);
						lastdir = curdir;
					}
				}
			}

			tickcheck();

			if (BitAnd(gTheEvent.modifiers, alphaLock))
				warn(21);

			if (Button() && holddown)
				goto mousecontent;

			holddown = FALSE;

			switch (gTheEvent.what) {
			case mouseDown:
				thePart = FindWindow(gTheEvent.where, &whichWindow);
				if (thePart == inMenuBar) {
					menuChoice = MenuSelect(gTheEvent.where);
				gomenu:
					HandleMenuChoice(0);
					skiptime = TRUE;
					SetPort(look);
					ForeColor(blackColor);
					BackColor(whiteColor);
					SetPort(mainwin);
					if (!indung) return;
					goto update;
				}
				if (thePart == inContent)
					goto mousecontent;
				break;

			case keyDown:
			case autoKey:
				key = gTheEvent.message;
				FlushEvents(everyEvent, 0);
				if (BitAnd(gTheEvent.modifiers, cmdKey)) {
					commandkey = BitAnd(gTheEvent.message, charCodeMask);
					menuChoice = MenuKey(commandkey);
					goto gomenu;
				}
				switch (key) {
				case 0x5b38:
				case 0x7e1e:
					goto dir_up;
				case 0x5634:
				case 0x7b1c:
					goto dir_left;
				case 0x5836:
				case 0x7c1d:
					goto dir_right;
				case 0x5432:
				case 0x7d1f:
					goto dir_down;
				}
				goto domove;

			case 15:
				if ((gTheEvent.message >> 24) == 1) {
					if (suspended) {
						sound(20003);
						suspended = FALSE;
						updatemain(FALSE, 0);
						FlushEvents(everyEvent, 0);
					} else {
						suspended = TRUE;
					}
				}
				break;
			}
		}

	mousecontent:
		holddown = TRUE;
		point = gTheEvent.where;
		GlobalToLocal(&point);
		if (!PtInRect(point, &backrect)) {
			thePart = FindControl(point, mainwin, &gCurCtrl);
			buttonchoice();
			FlushEvents(everyEvent, 0);
			skiptime = TRUE;
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			SetPort(mainwin);
			goto update;
		}

		switch (curdir) {
		case 1:
		dir_up:
			head = 1;
			stepdx = 0;
			stepdy = -1;
			break;
		case 3:
		dir_left:
			head = 4;
			stepdx = -1;
			stepdy = 0;
			break;
		case 5:
		dir_right:
			head = 2;
			stepdx = 1;
			stepdy = 0;
			break;
		case 7:
		dir_down:
			head = 3;
			stepdx = 0;
			stepdy = 1;
			break;
		default:
			goto startover;
		}

	domove:
		if (fat > 134) {
			warn(54);
			goto startover;
		}
		check_067_seg03();
		moved = 1;

		if ((incamp) || (templeavail) || (logloaded)) {
			incamp = templeavail = logloaded = inshop = currentlog = 0;
			updatecontrols();
			if (!skiptime) timeclick(2, 1);
		}

		wall = field[floory + stepdy][floorx + stepdx];
		if ((wall == 0) || BitTst(&wall, 14) || BitTst(&wall, 13)) {
		canstep:
			if (!skiptime) timeclick(1, 1);
			if (BitTst(&wall, 14) || BitTst(&wall, 13)) {
				if (Rand(10) < 4) sound(134);
			}
			floorx += stepdx;
			floory += stepdy;
		} else if (BitTst(&wall, 8 - head)) {
			sound(85);
			BitSet(&field[floory + stepdy][floorx + stepdx], 9);
			goto canstep;
		} else if (BitTst(&wall, 10) || BitTst(&wall, 3)) {
			goto canstep;
		} else {
			sound(10121);
		}

		while (TickCount() < checktime + 15) ;
		key = 0;
		if (BitTst(&wall, 3)) {
			bringbacktag = TRUE;
			continue;
		}
		goto checkmoved;

	bringback:
		bringbacktag = FALSE;
		if (newland(floorx, floory, 0, 0)) {
			stepdx = -stepdx;
			stepdy = -stepdy;
			goto domove;
		}
		if (!indung) return;

	checkmoved:
		if (!moved) goto startover;
		goto update;
	}
}
