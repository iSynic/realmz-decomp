/*
 * Realmz 1.2.2 -- CODE 2b part 1 (0xA002304C..0xA0025DD9).
 *
 * Booty distribution screen, booty money display, and main map/dungeon
 * button/movement handler.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern Rect backrect;
extern short key_g;
extern char deltay;
extern unsigned char mapstats2[22][2];
extern char cl, cr;
extern short numitems_g;
extern char track[60];
extern ControlHandle gCurCtrl;
extern ControlHandle movelook, searchbut, torchbut, barbut, showitembut, showconditionbut;
extern ControlHandle campbut, swapbut, charbut, orderbut, equipbut, castbut;
extern char blankround;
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

extern void pict(short id, Rect r);
extern void ploticon3(short id, Rect r);
extern void checkmoneypool(void);
extern void warn(short id);
extern void updatecontrols(void);
extern void moveparty(short m);
extern void timeclick(short a, short b);
extern void updatearrow(short m);
extern void tickcheck(void);
extern short checkdelay(short m);
extern short check_43a(short tile, short a, short b);
extern void sound(short id);
extern void newland(long x, long y, short a, short b);
extern short checkforsecret(short m);
extern short checkforitem(short id, short a, short b);
extern void loadspell2(short id);
extern void resolvespell(void);
extern void delay(short ticks);
extern short cancast(short who);
extern void updatecharshort(short who, short m);
extern short Rand(short max);
extern void heal(short who, short amt, short m);
extern void downbutton(short flag);
extern void upbutton(short flag);
extern void showcondition(short a, short b, short c);
extern void updatefat(short a, short b, short c);
extern short checkfortype(short who, short type, short m);
extern void makescroll(void);
extern void in_func(void);
extern void seeshop(short m);
extern void temple(void);
extern void viewchar(short who, short m);
extern void updatemain(short a, short b);
extern void do_order(void);
extern void updatewalls(long a, long b, long c);
extern void do_equip(void);
extern short do_scroll(void);
extern short castspell(void);
extern void prep_spell(void);
extern void textbox(short a, short b, ...);
extern short gettargets(short n, short a, short b);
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
extern void showiteminfo(short id, short ident, short charge);

void booty();
void updatebootymoney(Rect r1, Rect r2);
void buttonchoice(void);

/****************************** booty (CODE 2 + 0x304C, 7462B) ******************************/
/* Post-combat / treasure distribution window: XP, money, item list, detect magic, level-up */
void booty(mode)
char mode;
{
	WindowPtr whichWindow;
	RGBColor tempcolor;
	char flag[6];
	float tempshare;
	short list[332];
	short element, itemid, shareamount, listindex, numtreasure;
	char make = 1;
	Rect selrect, scroll_r, ic, temprect, moneyicon;
	ControlHandle charb, downarrow, uparrow, done, detect, swapb, shareb, poolb;
	short leftindex, downindex, bootyitemindex;
	char dividers;
	Rect magicrect;
	unsigned char detectavial;
	short t, tt, baseexp, inc, bonus;

	if (blankround > 5) mode = 2;
	killparty = 0;
	blankround = 0;

	for (t = 0; t <= charnum; t++) {
		if ((c[t].stamina < 1) || (c[t].condition[25] < 0)) killparty++;
	}

	EnableItem(gFile, 5);
	for (t = 0; t < 20; t++) spellfield[t].active = 0;
	for (t = 0; t < 332; t++) list[t] = 0;
	for (t = 0; t < 6; t++) {
		c[t].bleeding = 0;
		c[t].traiter = 0;
	}

	EnableItem(gSpellMenu, 0);
	EnableItem(gMenu2216, 0);
	inbooty = 1;
	incombat = 0;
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

	if (mode) {
		for (t = 0; t < 20; t++) {
			if (treasure_items[t] > 0) list[listindex++] = treasure_items[t];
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
			if ((monster[t].traiter) || (monster[t].stamina < 1)) {
				moneypool[0] += randrange(0, *(short *)&monster[t].pad2b[0]);
				moneypool[1] += randrange(0, *(short *)&monster[t].pad2b[2]);
				moneypool[2] += randrange(0, *(short *)&monster[t].pad2b[4]);

				switch (monster[t].pad0_0) {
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
					if (monster[t].items[tt]) list[listindex++] = monster[t].items[tt];

				for (tt = 0; tt < 5; tt++)
					if (monster[t].attacks[tt][1]) totalexp += bonus;

				for (tt = 7; tt < 25; tt++)
					if (monster[t].condition[tt] < 0) totalexp += bonus / 2;

				if (monster[t].attacks[5][2]) totalexp += bonus;
				if (monster[t].pad0_4[2] > 15) totalexp += bonus;
				if (monster[t].pad0_4[2] > 34) totalexp += bonus;
				if (monster[t].pad0_4[1] < 20) totalexp += bonus;
				if (monster[t].pad5) totalexp += bonus;
				if (monster[t].pad1) totalexp += bonus;
				if (monster[t].pad2a_0[6] > 3) totalexp += bonus;

				if (monster[t].traiter)
					totalexp += monster[t].staminamax * inc + baseexp + monster[t].pad64[1];
			}
		}
		for (tt = 0; tt < 40; tt++) monster[t].condition[tt] = 0;
		monster[t].traiter = 0;
		monster[t].stamina = 0;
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

update2:
	SetPort(bootywindow);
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
	pict(182, ic);
	ForeColor(yellowColor);

	ic.top += 9;
	ic.left += 10;
	ic.right -= 10;
	ic.bottom -= 8;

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
		ic.top = ic.bottom;
		ic.bottom = ic.top + 26;
		ic.left -= 10;
		pict(169, ic);
		totalexp = 0;
		MoveTo(584, ic.top + 17);
		string(shareamount);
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

	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (gTheEvent.what != mouseDown) continue;

		point = gTheEvent.where;
		GlobalToLocal(&point);
		if (FindWindow(gTheEvent.where, &whichWindow) != inContent) continue;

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
							showiteminfo(itemid, reply, item.pad1a[2]);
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
							c[charselectnew].load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
							c[charselectnew].items[c[charselectnew].numitems].id = itemid;
							c[charselectnew].items[c[charselectnew].numitems].charge = item.pad1a[2];
							c[charselectnew].items[c[charselectnew].numitems].equip = 0;
							c[charselectnew].items[c[charselectnew].numitems].ident = 0;
							if (item.type == 24)
								c[charselectnew].items[c[charselectnew].numitems].ident = 1;
							c[charselectnew].numitems++;
							movecalc(charselectnew);
							updatebooty(charselectnew);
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
							PenSize(1, 1);
							sound(6002);
						} else {
							warn(43);
						}
					}
				}
			}
		}
	}
}

/************************* updatebootymoney (CODE 2 + 0x4D9C, 242B) *************************/
/* Redraws gold/gems/jewelry totals and swap button in the booty window */
void updatebootymoney(r1, r2)
Rect r1, r2;
{
	register short moneytop, goldleft, gemleft, jewleft;

	SetPort(bootywindow);
	pict(163, r1);
	RGBForeColor(&cyancolor);
	moneytop = r1.top + 12;
	goldleft = r1.left + 29;
	gemleft = r1.left + 34;
	jewleft = r1.left + 42;

	TextSize(12);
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

/************************** buttonchoice (CODE 2 + 0x4E8E, 3916B) ***************************/
/* Dispatches main-screen control clicks: outdoor movement, camp, rest, heal, shop, spells */
void buttonchoice(void)
{
	short hit, t, tt, temp;
	Boolean nosound, usedscroll;
	Rect pad_r;
	short reply = 0;

	usedscroll = 0;

	if ((!indung) && (gCurCtrl == movelook)) {
		checkmoneypool();
		if (fat > 134) {
			warn(54);
			return;
		}
		lastdir = 20;
		if (incamp) {
			incamp = 0;
			updatecontrols();
			moveparty(0);
			timeclick(5, 0);
			timeclick(10, 1);
		}
		do {
			GetMouse(&point);
			if (PtInRect(point, &backrect))
				updatearrow(1);
			else {
				SetCCursor(sword);
				lastdir = 20;
			}
			tickcheck();
			if (checkdelay(1)) {
				if (!key_g) {
					deltax = deltay = 0;
					if (point.v < looky * 32) deltay--;
					if (point.v > looky * 32 + 32) deltay++;
					if (point.h < lookx * 32) deltax--;
					if (point.h > lookx * 32 + 32) deltax++;
					if ((!deltax) && (!deltay)) return;
				}
				hit = field[partyx + lookx + deltax][partyy + looky + deltay];
				nosound = (hit < 0);
				if (nosound) hit = abs(hit);
				BitClr(&hit, 1L);
				if ((hit > 179) && (hit < 184)) hit = 60;
				if ((hit > 2999) || (hit < -2999)) {
					if (hit > 2999) hit -= 3000;
					else hit += 3000;
				}
				if (hit > 999) {
					temp = hit - 1000;
					if (temp > 999) temp -= 1000;
					if (temp > 999) temp -= 1000;
					fieldx = partyx + lookx;
					fieldy = partyy + looky;
					moveparty(1);
					for (t = 1; t < 9; t++) {
						if (check_43a(temp, mapstats2[t][0], mapstats2[t][1])) {
							if (!nosound) sound(t + 81);
							timeclick(t, 1);
							goto door_done;
						}
					}
					if (!nosound) sound(82);
door_done:
					if (nosound) sound(82);
					nosound = 0;
					if (hit < 2999)
						newland(partyx + lookx, partyy + looky, 0, 0);
				} else {
					if (check_43a(hit, mapstats2[0][0], mapstats2[0][1])) {
						sound(-148);
					} else if (deltax || deltay) {
						moveparty(1);
						for (t = 1; t < 9; t++) {
							if (check_43a(hit, mapstats2[t][0], mapstats2[t][1])) {
								if (!nosound) sound(t + 81);
								timeclick(t, 1);
								goto move_done;
							}
						}
						if (!nosound) sound(82);
					}
				}
move_done:
				if (nosound) sound(82);
				key_g = 0;
				if (checkforsecret(0))
					newland(partyx + lookx, partyy + looky, 0, 1);
			}
		} while (((StillDown()) || (key_g)) && (fat < 135));
	}

	if (gCurCtrl == searchbut) {
		sound(141);
		if (partycondition[5]) {
			partycondition[5] = 0;
			SetPort(mainwin);
			ploticon3(128, (**searchbut).contrlRect);
		} else {
			partycondition[5] = -1;
		}
	}

	if (gCurCtrl == torchbut) {
		if (checkforitem(805, 1, -1)) {
			loadspell2(item.sp2);
			powerlevel = abs(item.sp1);
			sound(600 + spellinfo[22]);
			resolvespell();
		}
	}

	if (gCurCtrl == barbut) {
		ploticon3(129, (**barbut).contrlRect);
		if (fat > 134) {
			warn(54);
			ploticon3(130, (**barbut).contrlRect);
			return;
		}
		sound(10105);
		do {
			delay(2);
			timeclick(1 + 4 * (unsigned char)indung, 1);
			tickcheck();
			for (t = 0; t <= charnum; t++) {
				if (((c[t].caste == 3) || (c[t].caste == 7)) && cancast(t)) {
					for (tt = 0; tt <= charnum; tt++) {
						if ((c[tt].stamina < c[tt].staminamax) && (c[tt].stamina > -10) &&
							(c[t].spellpoints > 9)) {
							c[t].spellpoints -= 10;
							updatecharshort(t, 0);
							heal(tt, Rand(8), 0);
						}
					}
				}
			}
		} while ((Button()) && (fat < 135));
		ploticon3(130, (**barbut).contrlRect);
	}

	if (gCurCtrl == showitembut) {
		buttonrect = (**showitembut).contrlRect;
		downbutton(1);
		showcondition(charselectnew, charselectnew, 1);
		upbutton(1);
	}

	if (gCurCtrl == showconditionbut) {
		buttonrect = (**showconditionbut).contrlRect;
		downbutton(1);
		showcondition(charselectnew, charselectnew, 0);
		upbutton(1);
	}

	if (gCurCtrl == rest) {
		ploticon3(129, (**rest).contrlRect);
		sound(6001);
		do {
			tickcheck();
			delay(1);
			updatefat(0, -2, 0);
			timeclick(3, 0);
			timeclick(2, 1);
		} while (StillDown());
		ploticon3(130, (**rest).contrlRect);
	}

	if (gCurCtrl == campbut) {
		if (!indung) EraseRect(&textrect);
		ploticon3(129, (**campbut).contrlRect);
		if (!incamp) {
			sound(10001);
			incamp = 1;
			currentlog = 0;
			logloaded = 0;
			templeavail = 0;
			intemple = 0;
			inshop = 0;
			deltay = 0;
			deltax = 0;
			moveparty(0);
			ploticon3(130, (**campbut).contrlRect);
			timeclick(3, 0);
			timeclick(2, 1);
			updatecontrols();
		} else {
			sound(141);
			incamp = 0;
			moveparty(0);
			ploticon3(130, (**campbut).contrlRect);
			timeclick(2, 0);
			updatecontrols();
		}
	}

	if (gCurCtrl == overviewbut) {
		ploticon3(129, (**overviewbut).contrlRect);
		if ((incamp) && (c[charselectnew].stamina > 0)) {
			if ((c[charselectnew].caste < 6) && (c[charselectnew].caste != 3)) {
				warn(15);
			} else {
				sound(6001);
				if (checkfortype(charselectnew, 13, 1)) {
					makescroll();
					goto moveon;
				}
				warn(16);
			}
		} else if (!incamp) {
			if (fat > 134) {
				warn(54);
				ploticon3(130, (**overviewbut).contrlRect);
				return;
			}
			sound(6001);
			while ((Button()) && (fat < 135)) {
				delay(1);
				if (checkforsecret(1))
					newland(partyx + lookx, partyy + looky, 0, 1);
				timeclick(1, 1);
				tickcheck();
			}
		}
		SetPort(mainwin);
		ploticon3(130, (**overviewbut).contrlRect);
	}

moveon:
	if (gCurCtrl == shopbut) {
		sound(141);
		if (logloaded) {
			ploticon3(129, (**shopbut).contrlRect);
			characterl = c[charselectnew];
			cl = charselectnew;
			cr = -1;
			numitems_g = 200;
			in_func();
			seeshop(0);
			return;
		} else if (templeavail) {
			intemple = 1;
			ploticon3(129, (**shopbut).contrlRect);
			in_func();
			temple();
			return;
		}
	}

	if ((gCurCtrl == swapbut) && (charnum)) {
		sound(141);
		ploticon3(129, (**swapbut).contrlRect);
		in_func();
		characterl = c[charselectnew];
		cl = charselectnew;
		cr = charselectnew + 1;
		if (cr > charnum) cr = 0;
		characterr = c[cr];
		numitems_g = characterr.numitems;
		seeshop(0);
	}

	if (gCurCtrl == charbut) {
		if (abs(point.v / 50) <= charnum) {
			charselectnew = point.v / 50;
			itemRect.top = charselectnew * 50;
			itemRect.left = 330;
			itemRect.bottom = itemRect.top + 50;
			itemRect.right = 380;
			ploticon3(129, itemRect);
			sound(141);
			if (charselectnew == charselectold) {
				ploticon3(130, itemRect);
				in_func();
				viewchar(charselectnew, 0);
				updatemain(0, -1);
			} else {
				updatecontrols();
				charselectnew = point.v / 50;
				itemRect.top = charselectnew * 50;
				itemRect.left = 330;
				itemRect.bottom = itemRect.top + 50;
				itemRect.right = 380;
				ploticon3(130, itemRect);
			}
		}
	}

	if (gCurCtrl == orderbut) {
		sound(141);
		ploticon3(129, (**orderbut).contrlRect);
		in_func();
		do_order();
		if (!indung) {
			updatemain(0, -1);
		} else {
			updatemain(1, -1);
			updatewalls(-1L, 0L, 0L);
		}
	}

	if (gCurCtrl == equipbut) {
		sound(141);
		in_func();
		ploticon3(129, (**equipbut).contrlRect);
		do_equip();
		characterl = c[charselectnew];
		updatemain(0, -1);
	}

	if (gCurCtrl == viewspellsbut) {
		ploticon3(129, (**viewspellsbut).contrlRect);
		if (!do_scroll()) {
			ploticon3(130, (**viewspellsbut).contrlRect);
			return;
		}
		usedscroll = 1;
		ploticon3(130, (**viewspellsbut).contrlRect);
	} else {
		if (gCurCtrl != castbut) return;
		sound(141);
		if (!cancast(charselectnew)) return;
		scribing = 1;
		if (!inspell) {
			ploticon3(129, (**castbut).contrlRect);
			castspell();
		}
	}

	if (castnum < 0) {
		updatemain(1, -1);
	} else {
		if (!usedscroll) updatemain(1, -1);
		updatecharshort(charselectnew, 0);
		prep_spell();
		t = 0;
		if (spellinfo[23] > 2) t = charnum;
		if (spellinfo[23] == 0) t = powerlevel - 1;
		if (spellinfo[23] == 5) {
			track[charselectnew] = 1;
		} else if (t < charnum) {
			textbox(3, 47, 0, 0, &textrect);
			if (!gettargets(t, 0, 1)) return;
		} else {
			for (t = 0; t <= charnum; t++) track[t] = 1;
		}
		EraseRect(&textrect);
		sound(-(spellinfo[21] + 600));
		resolvespell();
		if (spellinfo[23] == 11) sound(spellinfo[22] + 600);
		EraseRect(&textrect);
		inspell = 0;
		updatecontrols();
	}
}
