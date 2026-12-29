/*
 * Realmz 2.0.4 — CODE 10 Part B (part 1: 0x4296..0x647B, 6 functions).
 *
 * Temple healing/resurrection dialog (temple), text message box display
 * (textbox), game clock & random encounter tick (timeclick), 2D/3D dungeon
 * wall rendering (updatewalls, plotwall), and dungeon exploration loop (threed).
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
	short increment;
	short percent;
	short door;
	short reclevel;
	short recrect;
	short recx;
	short recy;
	short recitem;
	short recquest;
	short stuff[10];
} TimeEnc204;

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

extern DialogPtr gCurrent, templewindow, dummy;
extern WindowPtr mainwin, look, gWindow;
extern Str255 tempstr;
extern CharRecord characterl;
extern CharRecord c[2];
extern EventRecord gTheEvent;
extern short templecost;
extern Rect textrect, backrect, box;
extern Rect tiny[20];
extern short stringindex;
extern char deltay;
extern long floorx, floory;
extern char head;
extern TimeEnc204 dotime204;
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
extern short textfont204;
extern char use3d;
extern short dung3d_mode;
extern BitMap **gbuff3d;
extern char reducesound;
extern short GlobalLeft, GlobalTop;
extern char quest[100];
extern char revertgame;
extern char needdungeonupdate;
extern char multiview;
extern ControlHandle tradebut, shopbut, itemsbut, swapbut, viewspellsbut;
extern ControlHandle overviewbut, campbut, castspellsbut, barbut, rest;
extern char shopavail;
extern CCrsrHandle nokeys;
extern char reRender;
extern PixPatHandle grey_ppat;
extern char swap_pending_flag;
extern long swap_pending[3];
extern char alt_cursor_flag;
extern char rand_enabled;
extern short numnpcs;
typedef struct {
	unsigned char hd;
	char pad01[0x63];
	short sp;
	short pad66;
	short stamina;
	short staminamax;
	char pad6c[0x3C];
	short maxsp_33;
	char pad_aa[0x28];
} NpcRecord33;
extern NpcRecord33 npc33[];
extern CCrsrHandle altcursor;
extern CCrsrHandle dir_cursor;
extern void stopmusic(short a, short b);

extern void in(void);
extern void sound(short id);
extern void DialogNum(short item, short val);
extern void DialogNumLong(short item, long val);
extern void DialogStr(short item, Str255 str);
extern void pict(short id, Rect r);
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern short Rand(short max);
extern short randrange(short lo, short hi);
extern void heal(short who, short amt, short mode);
extern void warn(short id);
extern void updatemain(short a, short b);
extern void viewcharacter(short who, short mode);
extern short question(short id);
extern void pool(void);
extern void share(void);
extern short showcondition(short a, short b, short c, short d);
extern void getfilename(char *name);
extern void scratch(short code);
extern void delay(short ticks);
extern void reduce(void);
extern void updatefat(short a, short b, short c);
extern void updatecharshort(short who, short mode);
extern short checkforitem(short id, short a, short b);
extern void string(short val);
extern void saveland(long lvl);
extern void moveparty(short mode);
extern void updatecontrols(void);
extern short newland(long x, long y, short a, short b, short c);
extern short question2(short a, short b);
extern void combat(short surprise, short indoor);
extern void booty(short mode);
extern void loadland(long lvl, short mode);
extern short checkforsecret(short mode);
extern void HandleMenuChoice(short mode);
extern short buttonchoice204(short r);
extern void check_067_seg03(void);
extern void xy(short mode);
extern void flashmessage(StringPtr s, short a, short b, short c, short d);
extern short checkfortype(short who, short t, short m);
extern void compactheap(void);

extern void downbutton();
extern short upbutton();
extern void ShowStats(void);
extern void spelllist(short who, short special);
extern void swap(void);
extern void tickcheck(void);
extern void seg17_219(void);
extern void seg17_220(short a);
extern void seg17_221(void);
extern void seg17_222(void);

short temple(void);
void textbox(short cls, short index, short click, short different, Rect newrect);
short timeclick();
void updatewalls(long x, long y);
short plotwall(short id);
short threed();

/****************************** temple (CODE 10 + 0x47E4, 2640B) ****************************/
/* Modal temple dialog for healing, curing conditions, and resurrection */
short temple(void)
{
	short cost[9] = {250, 350, 850, 200, 750, 200, 350, 550, 1500};
	short templong, conditionindex = 0;
	float tempcost;

	in();
	/* Added in 3.3: stop music and merge pending money pool */
	stopmusic(-2, 10);
	if (swap_pending_flag) {
		moneypool[0] += swap_pending[0];
		moneypool[1] += swap_pending[1];
		moneypool[2] += swap_pending[2];
		swap_pending[2] = swap_pending[1] = swap_pending[0] = 0;
	}

	for (t = 0; t < 9; t++) {
		tempcost = cost[t];
		tempcost *= templecost;
		tempcost /= 100;
		cost[t] = tempcost;
	}

	templewindow = GetNewDialog(159, 0L, (WindowPtr)-1L);
	if (!reducesound) sound(10105);
	MoveWindow(templewindow, GlobalLeft + 20, GlobalTop + 19, FALSE);
	ShowWindow(templewindow);
	SetPort(templewindow);
	BackPixPat(grey_ppat);

bigupdate:
	SelectWindow(templewindow);
	SetPort(templewindow);
	TextFont(textfont204);
	gCurrent = templewindow;
	TextFont(font);
	TextSize(14);
	TextFace(bold);
	/* Added in 3.3: erase background and redraw dialog */
	EraseRect(&thePort->portRect);
	ForeColor(yellowColor);
	DrawDialog(templewindow);

	for (t = 15; t < 24; t++) {
		GetDItem(templewindow, t, &itemType, &itemHandle, &buttonrect);
		upbutton(0);
		DialogNum(t + 31, cost[t - 15]);
	}

	for (t = 24; t < 37; t++) {
		GetDItem(templewindow, t, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
	}

update:
	SetPort(templewindow);
	ForeColor(yellowColor);
	TextSize(14);

	CtoPstr(c[charselectnew].name);
	DialogStr(65, (StringPtr)c[charselectnew].name);
	PtoCstr((StringPtr)c[charselectnew].name);

	if (c[charselectnew].stamina < c[charselectnew].staminamax)
		ForeColor(whiteColor);
	DialogNum(66, c[charselectnew].stamina);
	ForeColor(yellowColor);
	DialogNum(67, c[charselectnew].staminamax);

	DialogStr(5, "\p");
	pict(0, itemRect);
	DialogStr(14, "\p");
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);

	if (c[charselectnew].stamina < 1) {
		InsetRect(&itemRect, -9, -9);
		ploticon3(2019, itemRect);
		InsetRect(&itemRect, 9, 9);
		if (c[charselectnew].stamina < -9)
			ploticon3(2015, itemRect);
		else
			ploticon3(177, itemRect);
	}

	DialogNum(55, c[charselectnew].money[0]);
	DialogNumLong(56, moneypool[0]);

	for (t = 0; t < 5; t++)
		DialogStr(59 + t, "\p");
	for (t = 0; t < 40; t++) {
		if (c[charselectnew].condition[t]) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(59 + conditionindex++, tempstr);
			if (conditionindex == 5) break;
		}
	}
	conditionindex = 0;

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(templewindow, itemHit, &itemType, &itemHandle, &buttonrect);

		if ((itemHit > 14) && (itemHit < 24)) {
			downbutton(0);
			sound(10129);
			if (cost[itemHit - 15] < (c[charselectnew].money[0] + moneypool[0])) {
				templong = cost[itemHit - 15];
				moneypool[0] -= templong;
				if (moneypool[0] < 0) {
					c[charselectnew].money[0] += moneypool[0];
					c[charselectnew].load += moneypool[0];
					moneypool[0] = 0;
				}
				switch (itemHit) {
				case 15:
					heal(charselectnew, Rand(8), FALSE);
					break;
				case 16:
					heal(charselectnew, randrange(3, 24), FALSE);
					break;
				case 17:
					heal(charselectnew, 5000, FALSE);
					break;
				case 18:
					c[charselectnew].condition[28] = 0;
					break;
				case 19:
					c[charselectnew].condition[26] = 0;
					break;
				case 20:
					c[charselectnew].condition[9] = 0;
					break;
				case 21:
					c[charselectnew].condition[27] = 0;
					break;
				case 22:
					spelllist(charselectnew, 62);
					break;
				case 23:
					spelllist(charselectnew, 64);
					c[charselectnew].condition[25] = c[charselectnew].condition[26] = 0;
					break;
				}
				upbutton(0);
				goto update;
			} else {
				warn(49);
			}
			upbutton(0);
		}

		ForeColor(yellowColor);

		if (itemHit == 10) {
			ploticon3(129, buttonrect);
			in();
			swap();
			updatemain(FALSE, -1);
			goto bigupdate;
		}

		if (itemHit == 5) {
			ploticon3(129, buttonrect);
			viewcharacter(charselectnew, 0);
			updatemain(FALSE, -1);
			in();
			DrawDialog(templewindow);
			goto bigupdate;
		}

		if ((itemHit == 6) || (itemHit == 7)) {
			ploticon3(135, buttonrect);
			sound(141);
			charselectnew++;
			if (itemHit == 6) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			ploticon3(136, buttonrect);
			goto update;
		}

		if ((itemHit == 11) || (itemHit == 1)) {
			ploticon3(129, buttonrect);
			in();
			if ((moneypool[0]) || (moneypool[1]) || (moneypool[2])) {
				if (!swap_pending_flag) {
					if (question(6))
						swap();
					else
						moneypool[0] = moneypool[1] = moneypool[2] = 0;
				} else {
					swap_pending[0] += moneypool[0];
					swap_pending[1] += moneypool[1];
					swap_pending[2] += moneypool[2];
					moneypool[0] = moneypool[1] = moneypool[2] = 0;
				}
			}
			DisposDialog(templewindow);
			updatemain(FALSE, -1);
			intemple = FALSE;
			return (0);
		}

		if ((itemHit == 8) || (itemHit == 9)) {
			ploticon3(133, buttonrect);
			if (itemHit == 8)
				pool();
			else
				share();
			DialogNum(55, c[charselectnew].money[0]);
			DialogNumLong(56, moneypool[0]);
			ploticon3(134, buttonrect);
		}

		if (itemHit == 3) {
			downbutton(FALSE);
			if (showcondition(charselectnew, charselectnew, 1, 0) > -1) {
				characterl = c[charselectnew];
			}
			upbutton(FALSE);
			goto bigupdate;
		}

		if (itemHit == 2) {
			downbutton(FALSE);
			showcondition(charselectnew, charselectnew, 0, 0);
			upbutton(FALSE);
		}
	}
}

/****************************** textbox (CODE 10 + 0x4C28, 646B) ****************************/
/* Displays a string resource or Data SD2 entry in a TextEdit box with optional click wait */
void textbox(short cls, short index, short click, short different, Rect newrect)
{
	FILE *fp = NULL;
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
		if ((fp = fopen(filename, "r")) == NULL) scratch(200);
		fseek(fp, abs(index) * sizeof(tempstr), SEEK_SET);
		fread(tempstr, sizeof(tempstr), 1, fp);
		fclose(fp);
		stringindex = abs(index);
	} else {
		GetIndString(tempstr, 3, 1);
		GetIndString(tempstr, cls, index);
	}

	TextFont(textfont204);
	TextSize(12);
	TextFace(0);
	/* Added in 3.3: TextMode(1) and BackPixPat(grey_ppat) */
	TextMode(1);
	BackPixPat(grey_ppat);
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
		if (!alt_cursor_flag)
			SetCCursor(mouse);
		else
			SetCCursor(altcursor);
		delay(10);
		gTheEvent.what = gTheEvent.modifiers = 0;
		FlushEvents(everyEvent, 0);
		for (;;) {
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if ((gTheEvent.what == mouseDown) || (gTheEvent.what == keyDown))
				break;
		}
		if (BitAnd(gTheEvent.modifiers, cmdKey) && (gTheEvent.message == 0x21174L)) {
			if ((fp = fopen(":Current:Journal", "a+b")) != NULL) {
				fwrite(tempstr, sizeof(tempstr), 1, fp);
				fclose(fp);
				flashmessage("\pNote Taken.", 30, 355, 20, 145);
			}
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

/****************************** timeclick (CODE 10 + 0x54D0, 2358B) ****************************/
/* Advances game clock, regenerates SP/HP, checks timed events and random encounters */
short timeclick(number, checkforrandom)
unsigned char number;
char checkforrandom;
{
	FILE *fp = NULL;
	Boolean doday = FALSE;
	GrafPtr oldport;
	short t, timeloop, timeindex;
	char chunk;
	short suprise;
	char scale = 5;
	Point test;
	char s[20];
	Boolean tag = FALSE;
#define tmptr ((struct tm *)tyme)
#define rl ((RandLevelFull *)&randlevel)

	/* Added in 3.3: scale = 1 when lastpix == 4 */
	if (lastpix == 4)
		scale = 1;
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
			if (timeclick) updatefat(FALSE, 1, FALSE);

			for (t = 0; t <= charnum; t++) {
				if ((c[t].spellpoints < c[t].spellpointsmax) && (c[t].stamina > 0) && (!c[t].condition[25])) {
					chunk = c[t].level / 2;
					if (chunk < 1) chunk = 1;
					c[t].spellpoints += chunk;
					if (c[t].spellpoints > c[t].spellpointsmax)
						c[t].spellpoints = c[t].spellpointsmax;
					updatecharshort(t, FALSE);
				}
			}
			/* Added in 3.3: regenerate NPC spell points */
			for (t = 0; t < numnpcs; t++) {
				if (npc33[t].sp < npc33[t].maxsp_33) {
					chunk = npc33[t].hd / 2;
					if (!chunk) chunk = 1;
					npc33[t].sp += chunk;
					if (npc33[t].sp > npc33[t].maxsp_33)
						npc33[t].sp = npc33[t].maxsp_33;
				}
			}

		jump1:
			if ((tmptr->tm_hour == 12) || (tmptr->tm_hour == 24)) {
				if (tmptr->tm_hour == 24) {
					tmptr->tm_yday++;
					tmptr->tm_hour -= 24;
					timeindex = -1;

					if ((fp = fopen(":Data Files:CTD3", "r+b")) == NULL) scratch(201);
					fseek(fp, (timeindex + 1) * sizeof(dotime204), SEEK_SET);
					doday = FALSE;
					do {
						fread(&dotime204, sizeof(dotime204), 1, fp);
						timeindex++;
						if (dotime204.day == tmptr->tm_yday) {
							dotime204.day += dotime204.increment;
							if (Rand(100) > dotime204.percent) break;
							if ((dotime204.recitem > 0) && (!checkforitem(dotime204.recitem, 0, -1))) break;
							if ((dotime204.recquest > -1) && (!quest[dotime204.recquest])) break;
							if (dotime204.stuff[0] > 0) {
								if (((dotime204.stuff[0] == 1) && (landlevel == dotime204.reclevel) && (!indung)) ||
								    ((dotime204.stuff[0] == 2) && (dunglevel == dotime204.reclevel) && (indung))) {
									doday = TRUE;
									if (dotime204.stuff[0] == 1) {
										test.h = lookx + partyx + deltax;
										test.v = looky + partyy + deltay;
									} else {
										test.h = floorx;
										test.v = floory;
									}
									if (dotime204.recrect > -1) {
										if (!PtInRect(test, &rl->randrect[dotime204.recrect])) doday = FALSE;
									}
									if (dotime204.recx > -1) {
										if (test.h != dotime204.recx) doday = FALSE;
									}
									if (dotime204.recx > -1) {
										if (test.v != dotime204.recy) doday = FALSE;
									}
									if (doday) break;
								}
							} else {
								doday = TRUE;
								break;
							}
						}
					} while (dotime204.day);
					fseek(fp, timeindex * sizeof(dotime204), SEEK_SET);
					fwrite(&dotime204, sizeof(dotime204), 1, fp);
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
					/* Added in 3.3: heal NPCs every 12 hours */
					for (t = 0; t < numnpcs; t++) {
						if (npc33[t].stamina < npc33[t].staminamax) {
							npc33[t].stamina += npc33[t].hd / 4 + 1;
							if (npc33[t].stamina > npc33[t].staminamax)
								npc33[t].stamina = npc33[t].staminamax;
						}
					}
				}
			}
		}
	}

	SetPort(mainwin);
	/* Changed in 3.3: BackPixPat and EraseRect before drawing clock/day */
	BackPixPat(grey_ppat);
	itemRect.top = 375;
	itemRect.bottom = 389;
	itemRect.left = 560;
	itemRect.right = 630;
	EraseRect(&itemRect);
	TextMode(1);
	TextFont(textfont204);
	TextSize(12);
	TextFace(bold);
	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	MoveTo(561, 386);
	strftime(s, 20, "%I:%M %p", tmptr);
	CtoPstr(s);
	DrawString((StringPtr)s);

	itemRect.top = 390;
	itemRect.bottom = 404;
	itemRect.left = 585;
	itemRect.right = 623;
	EraseRect(&itemRect);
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
		newland(0L, 0L, 1, dotime204.door, 0);
		return (0);
	}

	if ((!tag) && (checkforrandom)) {
		for (t = 19; t > -1; t--) {
			if (PtInRect(test, &rl->randrect[t])) {
				if (Rand(10000) <= rl->percent[t]) {
					for (tt = 0; tt < 3; tt++) {
						if (Rand(100) <= abs(rl->randdoorpercent[t][tt])) {
							if (rl->randdoorpercent[t][tt] > 0) {
								rl->randdoorpercent[t][tt] = 0;
								if (indung)
									saveland(dunglevel);
								else
									saveland(landlevel);
							}
							incamp = intemple = inshop = logloaded = currentlog = templeavail = 0;
							deltax = deltay = 0;
							moveparty(0);
							updatecontrols();
							reply = newland(0L, 0L, 1, rl->randdoor[t][tt], 0);
							return (reply);
						}
					}
					if ((!partycondition[7]) && (rand_enabled) && (rl->battlerange[t][0])) {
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
						if (revertgame) return (0);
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
				if (rl->only[t]) return (0);
			}
		}
	}
	return (0);
}

/****************************** updatewalls (CODE 10 + 0x5628, 512B) ****************************/
/* Renders the 20x20 2D dungeon wall grid or 3D raycast view into look window */
void updatewalls(long x, long y)
{
	long t, tt;
	Rect srcr, dstr;

	if (use3d == 1) {
		FrontWindow();
		if (dung3d_mode == 0) {
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			seg17_221();
			seg17_222();
			SetRect(&srcr, 0, 0, 256, 192);
			SetRect(&dstr, 32, 30, 288, 222);
			CopyBits(*gbuff3d, &thePort->portBits, &srcr, &dstr, 0, 0L);
			seg17_219();
		} else {
			seg17_220(0);
		}
	} else {
		SetPort(look);
		if (FrontWindow() != look)
			SelectWindow(look);
		CopyBits(*gthePixels, *gbuff2, &tiny[15], &backrect, 0, 0L);

		box.top = -16;
		box.bottom = 0;

		for (t = y; t < y + 20; t++) {
			box.top += 16;
			box.bottom += 16;
			box.left = -16;
			box.right = 0;
			for (tt = x; tt < x + 20; tt++) {
				box.left += 16;
				box.right += 16;
				if ((t > -1) && (t < 90) && (tt > -1) && (tt < 90))
					plotwall(field[t][tt]);
			}
		}

		if (!editon) {
			box.top = box.left = 160;
			box.right = box.bottom = 176;
			CopyBits(*gthePixels, *gbuff2, &tiny[head + 15], &box, 36, 0L);
		}

		CopyBits(*gbuff2, &thePort->portBits, &backrect, &backrect, 0, 0L);
	}
	xy(0);
}

/****************************** plotwall (CODE 10 + 0x6006, 124B) ****************************/
/* Composites bit-flagged wall/door tiles from gthePixels onto gbuff2 at box */
short plotwall(short id)
{
	register char t;
	char stop = 7;

	if (!editon) {
		if (BitTst(&id, 8)) return (0);
	} else {
		stop += 5;
	}

	for (t = 0; t < stop; t++) {
		if (BitTst(&id, 15 - t))
			CopyBits(*gthePixels, *gbuff2, &tiny[t], &box, 36, 0L);
	}
	return (0);
}

/****************************** threed (CODE 10 + 0x6082, 3766B) ****************************/
/* Main 2D/3D dungeon exploration event loop handling movement, walls, and controls */
short threed(id, gox, goy, dir)
long id;
short gox, goy;
char dir;
{
	long checktime;
	short wall, curs_id, old_curs = 20;
	Boolean forward = FALSE, skiptime = TRUE;
	Boolean bringbacktag, goodkey;
	char rep = FALSE;
	WindowPtr whichWindow;

	editon = bringbacktag = needdungeonupdate = 0;
	indung = TRUE;
	seg17_220(FALSE);

	if (id >= 0) {
		loadland(id, TRUE);
		curdir = 0;
		lastdir = -1;
		floorx = gox;
		floory = goy;
		head = dir;
	}

update:
	for (t = -1; t < 2; t++) {
		for (tt = -1; tt < 2; tt++) {
			BitClr(&field[t + floory][tt + floorx], 8);
		}
	}

move:
	checktime = TickCount();
	updatewalls(floorx - 10, floory - 10);

	if (!skiptime) {
		if (checkforsecret(FALSE))
			updatewalls(floorx - 10, floory - 10);
	}

	if (bringbacktag) goto bringback;

	if (!skiptime) sound(10118);

	for (;;) {
	startover:
		key = goodkey = skiptime = forward = 0;

		if (BitAnd(gTheEvent.modifiers, alphaLock))
			warn(21);

		SystemTask();
		GetNextEvent(everyEvent, &gTheEvent);

		if (IsDialogEvent(&gTheEvent)) {
			DialogSelect(&gTheEvent, &dummy, &itemHit);
			continue;
		}

		point = gTheEvent.where;
		GlobalToLocal(&point);

		if (!suspended) {
			if (!PtInRect(point, &backrect)) {
				SetCCursor(sword);
				lastdir = 20;
			} else {
				SetCCursor(nokeys);
			}
		}

		tickcheck();

		switch (gTheEvent.what) {
		case updateEvt:
			BeginUpdate(mainwin);
			EndUpdate(mainwin);
			BeginUpdate(look);
			EndUpdate(look);
			BeginUpdate(gWindow);
			EndUpdate(gWindow);
			break;

		case 15:
			if ((gTheEvent.message >> 24) == 1) {
				if (suspended) {
					compactheap();
					needdungeonupdate = TRUE;
					suspended = FALSE;
					updatemain(FALSE, 0);
					FlushEvents(everyEvent, 0);
				} else {
					suspended = TRUE;
				}
			}
			break;

		case mouseDown:
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart) {
			case inMenuBar:
				compactheap();
				menuChoice = MenuSelect(gTheEvent.where);
			gomenu:
				HandleMenuChoice(0);
				skiptime = TRUE;
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				SetPort(mainwin);
				if (revertgame) return (0);
				if (!indung) return (0);
				goto update;

			case inSysWindow:
				SystemClick(&gTheEvent, whichWindow);
				break;

			case inContent:
				point = gTheEvent.where;
				GlobalToLocal(&point);
				if (PtInRect(point, &backrect)) {
					/* Changed in 3.3: mouse click movement in 3D/2D view */
					if (use3d == 1) {
						SetRect(&itemRect, 80, 0, 240, 160);
						if (PtInRect(point, &itemRect)) curs_id = 165;
						SetRect(&itemRect, 80, 160, 240, 320);
						if (PtInRect(point, &itemRect)) curs_id = 166;
						SetRect(&itemRect, 0, 0, 80, 320);
						if (PtInRect(point, &itemRect)) curs_id = 167;
						SetRect(&itemRect, 240, 0, 320, 320);
						if (PtInRect(point, &itemRect)) curs_id = 168;
					} else {
						curs_id = 142;
						if ((point.v <= point.h) && (point.h <= 320 - point.v)) curs_id = 139;
						if ((point.h <= point.v) && (point.v <= 320 - point.h)) curs_id = 141;
						if ((320 - point.h <= point.v) && (point.h <= point.v)) curs_id = 145;
						if ((320 - point.v <= point.h) && (point.v <= point.h)) curs_id = 143;
					}
					if (old_curs != curs_id) {
						dir_cursor = GetCCursor(curs_id);
						SetCCursor(dir_cursor);
						DisposCCursor(dir_cursor);
						old_curs = curs_id;
					}
					stepdx = stepdy = 0;
					gCurCtrl = 0L;
					if (curs_id == 165) {
						reRender = forward = TRUE;
						switch (head) {
						case 1: stepdy = -1; break;
						case 2: stepdx = 1; break;
						case 3: stepdy = 1; break;
						case 4: stepdx = -1; break;
						}
					} else if (curs_id == 166) {
						reRender = TRUE;
						switch (head) {
						case 1: stepdy = 1; break;
						case 2: stepdx = -1; break;
						case 3: stepdy = -1; break;
						case 4: stepdx = 1; break;
						}
					} else if (curs_id == 167) {
						head--;
						reRender = TRUE;
					} else if (curs_id == 168) {
						head++;
						reRender = TRUE;
					} else if (curs_id == 139) {
						stepdy = -1;
					} else if (curs_id == 145) {
						stepdy = 1;
					} else if (curs_id == 141) {
						stepdx = -1;
					} else if (curs_id == 143) {
						stepdx = 1;
					}
					if (head > 4) head = 1;
					if (head < 1) head = 4;
					goto makemove;
				} else {
					thePart = FindControl(point, mainwin, &gCurCtrl);
					rep = FALSE;
				goback:
					rep = buttonchoice204(rep);
					if (revertgame) return (0);
					if ((gCurCtrl == tradebut) && (charnum)) seg17_220(FALSE);
					if (gCurCtrl == shopbut) seg17_220(FALSE);
					if (gCurCtrl == itemsbut) seg17_220(FALSE);
					if (gCurCtrl == swapbut) seg17_220(FALSE);
					if (!indung) return (0);
					switch (rep) {
					case -2:
						if (shopavail) gCurCtrl = shopbut;
						else gCurCtrl = tradebut;
						goto goback;
					case -1:
						gCurCtrl = itemsbut;
						goto goback;
					case -3:
						updatemain(FALSE, -1);
						break;
					}
					FlushEvents(everyEvent, 0);
					skiptime = TRUE;
					SetPort(look);
					ForeColor(blackColor);
					BackColor(whiteColor);
					SetPort(mainwin);
					goto update;
				}
				break;
			}
			break;

		case autoKey:
		case keyDown:
			ObscureCursor();
			key = gTheEvent.message;
			FlushEvents(everyEvent, 0);
			if (BitAnd(gTheEvent.modifiers, cmdKey)) {
				commandkey = BitAnd(gTheEvent.message, charCodeMask);
				menuChoice = MenuKey(commandkey);
				goto gomenu;
			}
			stepdx = stepdy = 0;
			gCurCtrl = 0L;

			switch (key) {
			case 0x3120:
				if ((multiview) || (partycondition[4])) {
					use3d *= -1;
					if (use3d == 1) {
						seg17_220(FALSE);
						goto startover;
					} else {
						SelectWindow(look);
					}
				} else {
					warn(95);
					updatewalls(floorx - 10, floory - 10);
				}
				goto update;

			case 0x2370:
				if ((!inspell) && (checkfortype(charselectnew, 13, TRUE)))
					gCurCtrl = viewspellsbut;
				break;
			case 0x286b:
				if ((!inspell) && (checkfortype(charselectnew, 13, TRUE))) {
					if ((incamp) && (c[charselectnew].stamina > 0))
						gCurCtrl = overviewbut;
				}
				break;
			case 0x0863:
				gCurCtrl = campbut;
				break;
			case 0x2269:
				gCurCtrl = itemsbut;
				break;
			case 0x2e6d:
				gCurCtrl = swapbut;
				break;
			case 0x0173:
				gCurCtrl = castspellsbut;
				break;
			case 0x1174:
				if (charnum) gCurCtrl = tradebut;
				break;
			case 0x0468:
				gCurCtrl = barbut;
				break;
			case 0x0f72:
				if (incamp == TRUE) gCurCtrl = rest;
				break;
			case 0x0e65:
				if ((!incamp) && (!shopavail) && (!templeavail))
					gCurCtrl = shopbut;
				break;
			case 0x0061:
				if (!incamp) gCurCtrl = overviewbut;
				break;
			case 0x0567:
				if ((!incamp) && ((shopavail) || (templeavail)))
					gCurCtrl = shopbut;
				break;

			case 0x5b38:
			case 0x7e1e:
				reRender = forward = TRUE;
				switch (head) {
				case 1: stepdy = -1; break;
				case 2: stepdx = 1; break;
				case 3: stepdy = 1; break;
				case 4: stepdx = -1; break;
				}
				break;

			case 0x5432:
			case 0x7d1f:
				reRender = TRUE;
				switch (head) {
				case 1: stepdy = 1; break;
				case 2: stepdx = -1; break;
				case 3: stepdy = -1; break;
				case 4: stepdx = 1; break;
				}
				break;

			case 0x5836:
			case 0x7c1d:
				head++;
				reRender = TRUE;
				break;

			case 0x5634:
			case 0x7b1c:
				head--;
				reRender = TRUE;
				break;
			}

			if (head > 4) head = 1;
			if (head < 1) head = 4;
			if (gCurCtrl != 0L) goto goback;

		makemove:
			if ((!stepdx) && (!stepdy)) goto update;
			if (fat > 134) {
				warn(54);
				goto startover;
			}
			check_067_seg03();
			goodkey = TRUE;
			if ((incamp) || (templeavail) || (shopavail)) {
				incamp = templeavail = shopavail = inshop = currentlog = 0;
				updatecontrols();
				if (!skiptime) timeclick(2, 1);
				if (revertgame) return (0);
				if (!indung) return (0);
			}
			wall = field[floory + stepdy][floorx + stepdx];
			if ((wall) && (!BitTst(&wall, 14)) && (!BitTst(&wall, 13))) {
				if ((BitTst(&wall, 8 - head)) && (forward)) {
					sound(85);
					BitSet(&field[floory + stepdy][floorx + stepdx], 9);
					goto check1;
				}
				if (BitAnd(wall, 3840)) {
					flashmessage("\pSomething prevents you from passing through in that direction.", 30, 375, 0, 5000);
				}
				if ((BitTst(&wall, 10)) || (BitTst(&wall, 3))) goto check1;
				if (!BitTst(&wall, 15)) goto check1;
				sound(10121);
			} else {
			check1:
				if (!skiptime) timeclick(1, 1);
				if (revertgame) return (0);
				if (!indung) return (0);
				if (BitAnd(wall, 6)) {
					if ((!BitTst(&wall, 2)) && (Rand(10) < 4))
						sound(134);
				}
				floorx += stepdx;
				floory += stepdy;
			}

			while (TickCount() < checktime + 15) ;
			key = 0;
			if (BitTst(&wall, 3)) {
				bringbacktag = TRUE;
				goto move;
			bringback:
				bringbacktag = FALSE;
				if (newland(floorx, floory, 0, 0, 0)) {
					if (revertgame) return (0);
					if (!indung) return (0);
					stepdx = -stepdx;
					stepdy = -stepdy;
					if (needdungeonupdate) seg17_220(FALSE);
					goto makemove;
				}
				if (revertgame) return (0);
				if (needdungeonupdate) seg17_220(FALSE);
				if (!indung) return (0);
			}
			if (goodkey) goto update;
			break;
		}
	}
	return (0);
}
