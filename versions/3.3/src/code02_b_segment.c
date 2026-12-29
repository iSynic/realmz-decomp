/*
 * Realmz 3.3 -- CODE 2b part 1 (0xA002372A..0xA0026ABF).
 *
 * updatebootymoney, booty.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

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
	char pad6[6];
	char monname[40];
} MonsterRec33;

extern MonsterRec33 monster33[];
#define MON monster33
extern short incombat_33, reply_33;
extern char blankround_33, inbooty_33;
extern short numdropped_33;
extern short dropped_items_33[20];
extern PixPatHandle myPixPat;
#define incombat incombat_33
#define blankround blankround_33
#define inbooty inbooty_33
#define reply reply_33

extern Rect backrect;
extern ControlHandle gCurCtrl;
extern MenuHandle gFile, gMenu2216;
extern Handle copywright;
extern short treasure_items[20];
extern short treasure_exp, treasure_gold, treasure_gems, treasure_jew;
extern long totalexp;
extern float hardpercent;
extern char numfoes;
extern CIconHandle showmagic;
extern short messageafter, thePart;
extern char forgettreasure;
extern RGBColor yellowcolor_33;

extern void pict(short id, Rect r);
extern void ploticon3(short id, Rect r);
extern void warn(short id);
extern short check_43a(short tile, short a, short b);
extern void sound(short id);
extern short Rand(short max);
extern void do_equip(void);
extern void textbox(short a, short b, ...);
extern void loaddark(short n);
extern short randrange(short lo, short hi);
extern void loaditem(short id);
extern void updatechar(short who, short m);
extern void updatepictbox(short who, short m);
extern void updatebooty(short who);
extern void string(short val);
extern short question(short id);
extern short levelup(short who, short m);
extern short checkdead(void);
extern void killchar(short who);
extern void getexp(short lvl, short caste, short who);
extern void Spellselect(short m);
extern void pool(void);
extern void share(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void movecalc(short who);
typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char phase;
	char pad10;
	char pad11;
	char active;
	char pad13;
} SpellField33;

extern SpellField33 spellfield33[20];
extern WindowPtr mat;
extern char hide;
extern long menuChoice;
extern short font;
extern short checkforitem(short id, short a, short b);
extern void showiteminfo(short id, short ident, short charge, short mode);

void updatebootymoney(Rect r1, Rect r2);
void booty();

/************************* updatebootymoney (CODE 2 + 0x372A, 254B) *************************/
/* Redraws gold/gems/jewelry totals and swap button in the booty window */
void updatebootymoney(r1, r2)
Rect r1, r2;
{
	register short moneytop, goldleft, gemleft, jewleft;

	SetPort(bootywindow);
	TextFont(1601);
	TextSize(10);
	TextFace(bold);
	pict(163, r1);
	RGBForeColor(&cyancolor);
	moneytop = r1.top + 14;
	goldleft = r1.left + 29;
	gemleft = r1.left + 34;
	jewleft = r1.left + 42;

	MoveTo(goldleft, moneytop);
	NumToString(moneypool[0], tempstr);
	DrawString(tempstr);

	MoveTo(gemleft, moneytop + 15);
	NumToString(moneypool[1], tempstr);
	DrawString(tempstr);

	MoveTo(jewleft, moneytop + 30);
	NumToString(moneypool[2], tempstr);
	DrawString(tempstr);

	if ((!moneypool[0]) && (!moneypool[1]) && (!moneypool[2]))
		ploticon3(2019, r2);
	else
		pict(167, r2);
}

/****************************** booty (CODE 2 + 0x3828, 12952B) *****************************/
/* Post-combat / treasure distribution window: XP, money, item list, hover info, detect magic */
void booty(mode)
short mode;
{
	FILE *fp = NULL;
	WindowPtr whichWindow;
	RGBColor tempcolor;
	char flag[6];
	float tempshare;
	short list[332];
	short element, itemid, listindex, numtreasure, a;
	long shareamount;
	char make = 1;
	char dropped_flag = 0;
	Rect selrect, scroll_r, ic, temprect, moneyicon;
	Rect hoverrect, itemsarea, msgrect, msgbox;
	ControlHandle charb, downarrow, uparrow, done, detect, swapb, shareb, poolb;
	short leftindex, downindex, bootyitemindex;
	short hoverelem = 0;
	char dividers;
	Rect magicrect;
	unsigned char detectavial;
	short t, tt, baseexp, inc, bonus;
	long grow;

	incombat = 0;
	templong = MaxMem(&grow);
	if (blankround > 5) mode = 2;
	killparty = 0;
	blankround = 0;

	for (t = 0; t <= charnum; t++) {
		c[t].traiter = 0;
		c[t].bleeding = 0;
		if ((c[t].stamina < 1) || (c[t].condition[25] < 0)) killparty++;
	}

	EnableItem(gFile, 3);
	EnableItem(gFile, 4);
	for (t = 0; t < 20; t++) {
		spellfield33[t].active = 0;
		spellfield33[t].phase = 0;
	}
	for (t = 0; t < 332; t++) list[t] = 0;

	EnableItem(gSpellMenu, 0);
	EnableItem(gMenu2216, 0);
	inbooty = 1;
	SetCCursor(sword);

	if (partycondition[0]) loaddark((partycondition[0] / 30) + 1);
	else loaddark(0);

	if (mode == 2) {
		inbooty = 0;
		return;
	}

	if (make) sound(20);

	SetMenuBar(copywright);
	DrawMenuBar();

	leftindex = downindex = bootyitemindex = listindex = detectavial = numtreasure =
		tempshare = shareamount = dividers = 0;

	/* Added in 3.3: recover weapons fumbled/dropped during combat */
	for (t = 0; t < numdropped_33; t++) {
		list[listindex++] = -dropped_items_33[t];
		dropped_items_33[t] = 0;
	}
	if (numdropped_33) dropped_flag = 1;
	numdropped_33 = 0;

	if ((mode) && (mode != 5)) {
		for (t = 0; t < 20; t++) {
			if (treasure_items[t] > 0) list[listindex++] = treasure_items[t];
			treasure_items[t] = 0;
		}
		if (treasure_exp < 0) totalexp += Rand(abs(treasure_exp));
		else totalexp += treasure_exp;
		if (treasure_gold < 0) moneypool[0] += Rand(abs(treasure_gold));
		else moneypool[0] += treasure_gold;
		if (treasure_gems < 0) moneypool[1] += Rand(abs(treasure_gems));
		else moneypool[1] += treasure_gems;
		if (treasure_jew < 0) moneypool[2] += Rand(abs(treasure_jew));
		else moneypool[2] += treasure_jew;
	}

	if (nummon) {
		for (t = 0; t < nummon; t++) {
			if ((MON[t].traiter) || (MON[t].stamina < 1)) {
				moneypool[0] += randrange(0, *(short *)&MON[t].pad2b[0]);
				moneypool[1] += randrange(0, *(short *)&MON[t].pad2b[2]);
				moneypool[2] += randrange(0, *(short *)&MON[t].pad2b[4]);

				switch (MON[t].pad0_0) {
				case 0:  baseexp = 15;   inc = 3;  bonus = 55;   break;
				case 1:  baseexp = 30;   inc = 5;  bonus = 65;   break;
				case 2:  baseexp = 45;   inc = 7;  bonus = 75;   break;
				case 3:  baseexp = 60;   inc = 9;  bonus = 85;   break;
				case 4:  baseexp = 75;   inc = 11; bonus = 65;   break;
				case 5:  baseexp = 90;   inc = 13; bonus = 95;   break;
				case 6:  baseexp = 150;  inc = 15; bonus = 125;  break;
				case 7:  baseexp = 225;  inc = 17; bonus = 175;  break;
				case 8:  baseexp = 375;  inc = 19; bonus = 275;  break;
				case 9:  baseexp = 600;  inc = 21; bonus = 400;  break;
				case 10: baseexp = 900;  inc = 23; bonus = 600;  break;
				case 11: baseexp = 1300; inc = 25; bonus = 850;  break;
				case 12: baseexp = 1800; inc = 30; bonus = 1200; break;
				case 13: baseexp = 2300; inc = 35; bonus = 1600; break;
				case 14: baseexp = 2800; inc = 40; bonus = 2000; break;
				case 15: baseexp = 3200; inc = 45; bonus = 2400; break;
				case 16: baseexp = 3700; inc = 50; bonus = 2800; break;
				case 17: baseexp = 4200; inc = 55; bonus = 3200; break;
				case 18: baseexp = 4700; inc = 60; bonus = 3600; break;
				case 19: baseexp = 5200; inc = 65; bonus = 4000; break;
				case 20: baseexp = 5700; inc = 70; bonus = 4400; break;
				default: baseexp = 6200; inc = 75; bonus = 4800; break;
				}

				for (tt = 0; tt < 6; tt++)
					if (MON[t].items[tt]) list[listindex++] = MON[t].items[tt];

				for (tt = 0; tt < 5; tt++)
					if (MON[t].attacks[tt][1]) totalexp += bonus;

				for (tt = 7; tt < 25; tt++)
					if (MON[t].condition[tt] < 0) totalexp += bonus / 2;

				if (MON[t].attacks[5][2]) totalexp += bonus;
				if (MON[t].pad0_4[2] > 15) totalexp += bonus;
				if (MON[t].pad0_4[2] > 34) totalexp += bonus;
				if (MON[t].pad0_4[1] < 20) totalexp += bonus;
				if (MON[t].pad5) totalexp += bonus;
				if (MON[t].pad1) totalexp += bonus;
				if (MON[t].pad2a_0[6] > 3) totalexp += bonus;

				if (MON[t].traiter)
					totalexp += MON[t].staminamax * inc + baseexp + MON[t].pad64[1];
			}
		}
		for (tt = 0; tt < 40; tt++) MON[t].condition[tt] = 0;
		MON[t].traiter = 0;
		MON[t].stamina = 0;
	}

	if (nummon) {
		for (t = 0; t < nummon; t++) {
			if ((!MON[t].pad2a_0[6]) && (!MON[t].type1) && (Rand(100) < 5) && (listindex < 330))
				list[listindex++] = 877;
			if ((MON[t].pad1) && (!MON[t].pad2a_0[6]) && (Rand(100) < 5) && (listindex < 330))
				list[listindex++] = 806;
		}
	}

	moneypool[0] *= hardpercent;
	moneypool[1] *= hardpercent;
	moneypool[2] *= hardpercent;

	nummon = 0;
	numfoes = 0;

	for (t = 0; t <= charnum; t++) dividers += c[t].inbattle;

	if (dividers) {
		tempshare = totalexp;
		tempshare *= percent;
		shareamount = (short)tempshare / dividers;
	}

	for (t = 0; t < 332; t++)
		if (list[t]) numtreasure++;

	listindex = 0;
	for (t = 0; t <= charnum; t++)
		if (c[t].inbattle) *(long *)c[t].pad5_44 += shareamount;

	bootywindow = GetNewCWindow(130, 0L, (WindowPtr)-1L);
	SetPort(bootywindow);
	BackPixPat(myPixPat);
	TextFont(font);
	MoveWindow(bootywindow, backrect.left, backrect.top, 0);
	ShowWindow(bootywindow);
	EraseRect(&bootywindow->portRect);

	SetRect(&itemsarea, 8, 17, 308, 437);

update2:
	SetPort(bootywindow);
	BackPixPat(myPixPat);
	for (t = 0; t < 7; t++) {
		for (tt = 0; tt < 6; tt++) {
			temp = list[bootyitemindex * 6 + t * 6 + tt];
			if (temp) {
				loaditem(abs(temp));
				iconhand = GetCIcon(item.icon);
				ic.top = t * 60 + 25;
				ic.left = tt * 50 + 16;
				ic.right = ic.left + 32;
				ic.bottom = ic.top + 32;
				if (list[bootyitemindex * 6 + t * 6 + tt] < 0) {
					magicrect.top = t * 60 + 17;
					magicrect.left = tt * 50 + 8;
					magicrect.right = magicrect.left + 48;
					magicrect.bottom = magicrect.top + 48;
					if (showmagic) PlotCIcon(&magicrect, showmagic);
				}
				if (iconhand) {
					PlotCIcon(&ic, iconhand);
					DisposCIcon(iconhand);
				}
			}
		}
	}

	TextFace(bold);
	RGBBackColor(&greycolor);
	listindex = 0;

	ic.left = 320;
	ic.right = 640;
	ic.top = 0;
	ic.bottom = 50 * (charnum + 1);

	if (make) {
		SetPort(bootywindow);
		BackPixPat(myPixPat);
		charb = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
		updatechar(0, 4);
		ic.top = 0;
		ic.bottom = 50;
		ic.left = 380;
		ic.right = 640;
		temprect = ic;
		TextSize(15);

		for (t = 0; t <= charnum; t++) {
			updatepictbox(t, 0);
			temprect.top += 50;
			temprect.bottom += 50;
			ForeColor(blackColor);
			BackColor(whiteColor);
			SetPort(bootywindow);
			BackPixPat(myPixPat);
			if (t < charnum)
				CopyBits(&bootywindow->portBits, &bootywindow->portBits, &ic, &temprect, 0, 0L);
			ic.top += 50;
			ic.bottom += 50;
			ForeColor(yellowColor);
			MoveTo(420, temprect.top - 31);
			CtoPstr(c[t].name);
			DrawString((StringPtr)c[t].name);
			PtoCstr((unsigned char *)c[t].name);
		}
	}

	TextSize(14);
	RGBBackColor(&greycolor);
	RGBForeColor(&cyancolor);
	for (t = 0; t <= charnum; t++) updatebooty(t);

	ic.left = 320;
	ic.top = 50 * (charnum + 1);
	ic.bottom = ic.top + 84;
	msgbox = ic;
	pict(182, ic);
	ForeColor(yellowColor);

	ic.top += 9;
	ic.left += 10;
	ic.right -= 10;
	ic.bottom -= 8;
	msgrect = ic;

	if (!messageafter) {
		temp = 71;
		if ((numtreasure) || (moneypool[0]) || (moneypool[1]) || (moneypool[2])) temp = 35;
		if ((totalexp) && (temp == 35)) temp = 36;
		else if (totalexp) temp = 34;
		textbox(3, temp, 0, 1, ic);
	} else {
		textbox(-1, -messageafter, 0, 1, ic);
	}

	ic.bottom += 8;
	ic.right += 10;

	if (shareamount) {
		TextSize(12);
		TextFont(font);
		ic.top = ic.bottom;
		ic.bottom = ic.top + 26;
		ic.left -= 10;
		pict(169, ic);
		totalexp = 0;
		MoveTo(584, ic.top + 17);
		NumToString(shareamount, tempstr);
		DrawString(tempstr);
	}

	scroll_r.left = 8;
	scroll_r.right = 312;

	ic.top = ic.bottom;
	ic.bottom = ic.top + 50;
	ic.left = 320;
	ic.right = 370;
	if (make) done = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
	pict(168, ic);

	if (numtreasure > 42) {
		ic.right += 50;
		ic.left += 50;
		ic.bottom = ic.top + 25;
		if (make) uparrow = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
		ic.top += 25;
		ic.bottom += 25;
		if (make) downarrow = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
		ic.top -= 25;
		pict(132, ic);
	}

	ic.left += 50;
	ic.right += 50;
	if (make) swapb = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
	pict(167, ic);
	if ((!moneypool[0]) && (!moneypool[1]) && (!moneypool[2])) ploticon3(2019, ic);

	ic.left += 50;
	ic.right += 50;
	ic.bottom -= 25;
	if (make) poolb = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
	ic.top += 25;
	ic.bottom += 25;
	if (make) shareb = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
	ic.top -= 25;
	pict(196, ic);

	ic.left += 50;
	ic.right += 70;
	moneyicon = ic;
	updatebootymoney(moneyicon, (**swapb).contrlRect);

	for (t = 0; t <= charnum; t++) {
		if ((c[t].spellbook[0][3]) && (c[t].spellpoints > 4)) {
			ic.left += 70;
			ic.right += 50;
			if (make) detect = NewControl(bootywindow, &ic, (StringPtr)"\p", 1, 0, 0, 0, 0, 0L);
			pict(139, ic);
			detectavial = t + 1;
			break;
		}
	}

	selrect.top = 50 * charselectnew;
	selrect.left = 320;
	selrect.right = 330;
	selrect.bottom = selrect.top + 50;
	DrawPicture(marker, &selrect);

	/* Added in 3.3: notify player of dropped weapons recovered in booty */
	if (dropped_flag) {
		warn(115);
		dropped_flag = 0;
	}
	PenSize(2, 2);

	for (;;) {
		if (BitAnd((long)gTheEvent.modifiers, (long)alphaLock)) warn(21);
		SystemTask();
		a = GetNextEvent(everyEvent, &gTheEvent);

		/* Added in 3.3: mouseover item hover preview */
		GetMouse(&point);
		if (!PtInRect(point, &itemsarea)) {
			if (hoverelem) {
				PenMode(patXor);
				FrameRect(&hoverrect);
				hoverelem = 0;
				pict(198, msgbox);
				if (!messageafter) {
					temp = 71;
					if ((numtreasure) || (moneypool[0]) || (moneypool[1]) || (moneypool[2])) temp = 35;
					if ((totalexp) && (temp == 35)) temp = 36;
					else if (totalexp) temp = 34;
					textbox(3, temp, 0, 1, msgrect);
				} else {
					textbox(-1, -messageafter, 0, 1, msgrect);
				}
			}
		} else {
			RGBForeColor(&yellowcolor_33);
			leftindex = point.h / 50;
			downindex = (point.v / 62) + bootyitemindex;
			if (leftindex < 6) {
				element = leftindex + downindex * 6;
				if ((list[element]) && (hoverelem != element + 1)) {
					if (hoverelem) {
						PenMode(patXor);
						FrameRect(&hoverrect);
					}
					hoverelem = element + 1;
					hoverrect.top = (downindex - bootyitemindex) * 60 + 17;
					hoverrect.left = leftindex * 50 + 8;
					hoverrect.right = hoverrect.left + 48;
					hoverrect.bottom = hoverrect.top + 48;
					PenMode(patXor);
					FrameRect(&hoverrect);
				}
			}
		}

		switch (gTheEvent.what) {
		case updateEvt:
			BeginUpdate(bootywindow);
			EndUpdate(bootywindow);
			if (mat) {
				BeginUpdate(mat);
				EndUpdate(mat);
			}
			break;

		case osEvt:
			if ((gTheEvent.message >> 24) == 1) {
				if (hide) {
					hide = 0;
					updatechar(0, 4);
					ic.top = 0;
					ic.bottom = 50;
					ic.left = 380;
					ic.right = 640;
					temprect = ic;
					TextSize(15);
					for (t = 0; t <= charnum; t++) {
						updatepictbox(t, 0);
						temprect.top += 50;
						temprect.bottom += 50;
						ForeColor(blackColor);
						BackColor(whiteColor);
						SetPort(bootywindow);
						BackPixPat(myPixPat);
						if (t < charnum)
							CopyBits(&bootywindow->portBits, &bootywindow->portBits, &ic, &temprect, 0, 0L);
						ic.top += 50;
						ic.bottom += 50;
						ForeColor(yellowColor);
						MoveTo(420, temprect.top - 31);
						CtoPstr(c[t].name);
						DrawString((StringPtr)c[t].name);
						PtoCstr((unsigned char *)c[t].name);
					}
					goto iteminfoupdate;
				} else {
					hide = 1;
				}
			}
			break;

		case mouseDown:
			point = gTheEvent.where;
			gCurCtrl = 0L;
			GlobalToLocal(&point);
			thePart = FindWindow(gTheEvent.where, &whichWindow);
			switch (thePart) {
			case inMenuBar:
				templong = MaxMem(&grow);
				menuChoice = MenuSelect(gTheEvent.where);
				HiliteMenu(0);
				break;

			case inContent:
				thePart = FindControl(gTheEvent.where, bootywindow, &gCurCtrl);

		if (gCurCtrl == done) {
			if (((moneypool[0]) || (moneypool[1]) || (moneypool[2])) && (forgettreasure)) {
				if (question(6)) do_equip();
			}
			messageafter = 0;
			sound(141);
			ploticon3(129, (**done).contrlRect);

			for (t = 0; t <= charnum; t++) {
				flag[t] = 0;
				if ((*(long *)c[t].pad5_44 > 0) && (c[t].inbattle)) {
					if (!levelup(t, 0)) {
						for (tt = 0; tt < 15; tt++) (&c[t].f1f1)[tt] = 0;
						for (tt = 0; tt < 40; tt++) c[t].condition[tt] = 0;
						for (tt = 0; tt < c[t].numitems; tt++) c[t].items[tt].equip = 0;
						c[t].spellpoints = 0;
						c[t].spellpointsmax = 0;
						c[t].staminamax = -10;
						c[t].stamina = -10;
						killparty++;
						if (checkdead()) killchar(t);
					} else {
						getexp(c[t].level, c[t].caste, t);
						if ((c[t].caste == 6) || (c[t].caste == 8)) flag[t] = 1;
					}
				}
			}

			for (t = 0; t <= charnum; t++) {
				if (flag[t]) {
					characterl = c[t];
					Spellselect(1);
					c[t] = characterl;
				}
			}

			DisposeWindow(bootywindow);
			inbooty = 0;
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			needupdate = 1;
			totalexp = 0;
			return;
		}

		if (gCurCtrl == swapb) {
			magicrect.top = 0;
			magicrect.left = 320;
			magicrect.right = 640;
			magicrect.bottom = 320;
			SetPort(bootywindow);
			ForeColor(blackColor);
			BackColor(whiteColor);
			CopyBits(&bootywindow->portBits, *gbuff2, &magicrect, &backrect, 0, 0L);
			ploticon3(129, (**swapb).contrlRect);
			do_equip();
iteminfoupdate:
			SetPort(bootywindow);
			BackPixPat(myPixPat);
			ForeColor(blackColor);
			BackColor(whiteColor);
			CopyBits(*gbuff2, &bootywindow->portBits, &backrect, &magicrect, 0, 0L);
			RGBBackColor(&greycolor);
			make = 0;
			goto update2;
		}

		if (gCurCtrl == poolb) {
			ploticon3(133, (**poolb).contrlRect);
			pool();
			SetPort(bootywindow);
			TextSize(14);
			RGBBackColor(&greycolor);
			RGBForeColor(&cyancolor);
			for (t = 0; t <= charnum; t++) updatebooty(t);
			updatebootymoney(moneyicon, (**swapb).contrlRect);
			ploticon3(134, (**poolb).contrlRect);
		}

		if (gCurCtrl == shareb) {
			ploticon3(133, (**shareb).contrlRect);
			share();
			SetPort(bootywindow);
			TextSize(14);
			RGBBackColor(&greycolor);
			RGBForeColor(&cyancolor);
			for (t = 0; t <= charnum; t++) updatebooty(t);
			updatebootymoney(moneyicon, (**swapb).contrlRect);
			ploticon3(134, (**shareb).contrlRect);
		}

		if (gCurCtrl == uparrow) {
			ploticon3(133, (**uparrow).contrlRect);
			scroll_r.top = 0;
			scroll_r.bottom = 425;
			sound(141);
			while ((bootyitemindex > 0) && (StillDown())) {
				bootyitemindex--;
				for (t = 0; t < 4; t++) ScrollRect(&scroll_r, 0, 15, 0L);
				for (t = 0; t < 6; t++) {
					temp = list[bootyitemindex * 6 + t];
					if (temp) {
						loaditem(abs(temp));
						ic.top = 25;
						ic.bottom = 57;
						ic.left = 50 * t + 16;
						ic.right = ic.left + 32;
						iconhand = GetCIcon(item.icon);
						if (temp < 0) {
							magicrect.top = 17;
							magicrect.left = 50 * t + 8;
							magicrect.right = magicrect.left + 48;
							magicrect.bottom = 65;
							if (showmagic) PlotCIcon(&magicrect, showmagic);
						}
						if (iconhand) {
							PlotCIcon(&ic, iconhand);
							DisposCIcon(iconhand);
						}
					}
				}
			}
			ploticon3(134, (**uparrow).contrlRect);
		}

		if ((gCurCtrl == detect) && (detectavial)) {
			flashmessage((char *)"\pDetecting magical items.", 350, 332, -1, 6001);
			SetPort(bootywindow);
			ploticon3(129, (**detect).contrlRect);
			for (t = 0; t < 322; t++) {
				if (list[t]) {
					loaditem(abs(list[t]));
					if (*(long *)&item.race[0]) list[t] = -abs(list[t]);
				}
			}
			c[detectavial - 1].spellpoints -= 5;
			select[detectavial - 1] = 1;
			listindex = 0;
			for (t = 0; t < 7; t++) {
				for (tt = 0; tt < 6; tt++) {
					temp = list[bootyitemindex * 6 + t * 6 + tt];
					if (temp) {
						loaditem(abs(temp));
						iconhand = GetCIcon(item.icon);
						ic.top = t * 60 + 25;
						ic.left = tt * 50 + 16;
						ic.right = ic.left + 32;
						ic.bottom = ic.top + 32;
						if (temp < 0) {
							magicrect.top = t * 60 + 17;
							magicrect.left = tt * 50 + 8;
							magicrect.right = magicrect.left + 48;
							magicrect.bottom = magicrect.top + 48;
							if (showmagic) PlotCIcon(&magicrect, showmagic);
						}
						if (iconhand) {
							PlotCIcon(&ic, iconhand);
							DisposCIcon(iconhand);
						}
					}
				}
			}
			flashmessage((char *)"\p", 350, 332, -1, 6001);
			SetPort(bootywindow);
			ploticon3(130, (**detect).contrlRect);
		}

		if ((gCurCtrl == downarrow) && (numtreasure > 42)) {
			scroll_r.top = 15;
			scroll_r.bottom = 445;
			sound(141);
			ploticon3(133, (**downarrow).contrlRect);
			while ((bootyitemindex * 6 < numtreasure - 42) && (StillDown())) {
				bootyitemindex++;
				for (t = 0; t < 4; t++) ScrollRect(&scroll_r, 0, -15, 0L);
				for (t = 0; t < 6; t++) {
					temp = list[bootyitemindex * 6 + t + 36];
					if (temp) {
						loaditem(abs(temp));
						iconhand = GetCIcon(item.icon);
						ic.top = 385;
						ic.bottom = 417;
						ic.left = 50 * t + 16;
						ic.right = ic.left + 32;
						if (temp < 0) {
							magicrect.top = 377;
							magicrect.left = 50 * t + 8;
							magicrect.right = magicrect.left + 48;
							magicrect.bottom = 425;
							if (showmagic) PlotCIcon(&magicrect, showmagic);
						}
						if (iconhand) {
							PlotCIcon(&ic, iconhand);
							DisposCIcon(iconhand);
						}
					}
				}
			}
			ploticon3(134, (**downarrow).contrlRect);
		}

		if (gCurCtrl == charb) {
			charselectnew = point.v / 50;
			if (charselectnew <= charnum) {
				sound(83);
				buttonrect.top = 50 * charselectnew;
				buttonrect.left = 330;
				buttonrect.right = 380;
				buttonrect.bottom = buttonrect.top + 50;
				ploticon3(129, buttonrect);
				DrawPicture(grey, &selrect);
				selrect.top = buttonrect.top;
				selrect.bottom = buttonrect.bottom;
				DrawPicture(marker, &selrect);
				ploticon3(130, buttonrect);
			}
			continue;
		}

		if (charselectnew > -1) {
			leftindex = point.h / 50;
			downindex = (point.v / 62) + bootyitemindex;
			if (leftindex < 6) {
				element = leftindex + downindex * 6;
				if (list[element]) {
					itemid = abs(list[element]);
					if (itemid) {
						loaditem(itemid);
						if (BitAnd((long)gTheEvent.modifiers, (long)optionKey)) {
							reply = (list[element] < 0);
							magicrect.top = 0;
							magicrect.left = 320;
							magicrect.right = 640;
							magicrect.bottom = 320;
							SetPort(bootywindow);
							ForeColor(blackColor);
							BackColor(whiteColor);
							CopyBits(&bootywindow->portBits, *gbuff2, &magicrect, &backrect, 0, 0L);
							sound(30005);
							showiteminfo(itemid, 0, item.pad1a[2], 0);
							goto iteminfoupdate;
						}
						if (check_43a(itemid, 800, 802)) {
							for (t = 0; t < c[charselectnew].numitems; t++) {
								if (check_43a(c[charselectnew].items[t].id, 800, 802)) {
									warn(32);
									make = 0;
									goto update2;
								}
							}
						}
						if ((c[charselectnew].numitems < 30) &&
							((unsigned short)(c[charselectnew].load + item.pad1a[0]) < c[charselectnew].loadmax)) {
							list[element] = 0;
							if ((item.pad1a[1] < 0) && (checkforitem(item.itemid, 0, -1))) {
								warn(79);
							} else {
								c[charselectnew].load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
								c[charselectnew].items[c[charselectnew].numitems].id = itemid;
								c[charselectnew].items[c[charselectnew].numitems].charge = item.pad1a[2];
								c[charselectnew].items[c[charselectnew].numitems].equip = 0;
								c[charselectnew].items[c[charselectnew].numitems].ident = 0;
								if (abs(item.type) == 24)
									c[charselectnew].items[c[charselectnew].numitems].ident = 1;
								c[charselectnew].numitems++;
								movecalc(charselectnew);
								updatebooty(charselectnew);
							}
							PenSize(4, 4);
							ic.top = (downindex - bootyitemindex) * 60 + 17;
							ic.left = leftindex * 50 + 8;
							ic.right = ic.left + 48;
							ic.bottom = ic.top + 48;
							temprect = ic;
							InsetRect(&temprect, 10, 10);
							for (t = 0; t < 24; t++) {
								RGBForeColor(&tempcolor);
								InsetRect(&ic, 1, 1);
								InsetRect(&temprect, -1, -1);
								PenMode(2);
								FrameOval(&temprect);
								PenMode(0);
								FrameOval(&ic);
								PenMode(2);
								tempcolor.red = Rand(32760) * 2;
								tempcolor.blue = Rand(32760) * 2;
								tempcolor.green = Rand(32760) * 2;
								FrameOval(&temprect);
								PenMode(0);
								ForeColor(whiteColor);
								FrameOval(&ic);
							}
							PenSize(2, 2);
							sound(6002);
						} else {
							warn(43);
						}
					}
				}
			}
		}
				break;
			}
			break;
		}
	}
}
