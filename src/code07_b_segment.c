/*
 * Realmz 1.2.2 -- CODE 7 Part B1 (moveicon @ 0xA0071180, newcharacter @ 0xA0072D1C).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern ControlHandle gCurCtrl, charitemsvert, gRightCtrl;
extern short curControlValue, gshopitem, shopselection, shopindex, leftscroll;
extern short shop_items[1000];
extern char shop_counts[1000];
extern char identified;
extern char cl, cr;
extern char skip_flag, ischar, shopequip, shopdir, updateshop_flag, drawright_flag;
extern short shop_step;
extern short shop_mode;
extern RGBColor greencolor;
extern CCrsrHandle stopcursor;
extern short damage;

extern void loaditem(short id);
extern void itemcost(void);
extern void string(short number);
extern short getselection(short id);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void showiteminfo(short id, short ident, short charge);
extern void Showitems(short mode);
extern void warn(short id);
extern short twixt(short val, short left, short right);
extern void movecalc();
extern void drawitemicon(short id);
extern void showcharge2(short ch);
extern void updateshopscroll(short code);
extern void updatemoney(void);
extern void redrawshop(short mode);
extern void refreshshop(void);
extern void refreshright(void);

extern void getexp();
extern short Rand(short max);
extern short randrange(short low, short high);
extern void strength(short caste, short st);
extern void addspells(short a, short b);
extern void updatespec(short caste, short mode);
extern void levelup(short who, short mode);
extern void ShowStats(void);
extern void downbutton(short mode);
extern void showpartyinfo(short who, short a, short b);
extern void upbutton(short mode);
extern void showspecial(void);
extern void DialogStr(short item, Str255 str);

void moveicon(void);
void newcharacter(short level);

/****************************** moveicon (0xA0071180, 4400B) ***************************/
/* Handles drag-and-drop of items between party characters and shop inventory lists. */
void moveicon(void)
{
	float charge1, charge2 = 0;
	Rect iconpict, iconnp, iconop, iconstore, store;
	Point oldpoint;
	char empty = 0;
	short leftvalue;
	Boolean doupdateshop = 0;
	Boolean prob = 0;
	short valu, max;

	store.top = 0;
	store.bottom = 32;
	store.left = 0;
	store.right = 32;
	TextMode(1);

	if (gCurCtrl != charitemsvert) gCurCtrl = gRightCtrl;
	curControlValue = GetCtlValue(gCurCtrl);
	shopindex = gshopitem + curControlValue;
	leftvalue = GetCtlValue(charitemsvert);

	if (point.h < 320) {
		tempid = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].id;
		charge1 = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].charge;
		identified = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].ident;
	}
	if (point.h > 320) {
		if (cr < 0) {
			tempid = shop_items[shopindex + shopselection];
			identified = 1;
		} else {
			tempid = characterr.items[gshopitem + GetCtlValue(gRightCtrl) - 1].id;
			identified = characterr.items[gshopitem + GetCtlValue(gRightCtrl) - 1].ident;
		}
	}

	loaditem(-tempid);
	charge2 = item.pad1a[2];
	if (point.h <= 320) {
		item.pad1a[2] = charge1;
	} else if (cr >= 0) {
		item.pad1a[2] = characterr.items[gshopitem + GetCtlValue(gRightCtrl) - 1].charge;
	}

	RGBForeColor(&cyancolor);
	MoveTo(212, 427);
	string(item.pad1a[0] + item.pad1a[2] * item.pad60[0]);

	if (cr != -1) item.pad1a[1] = 0;

	if ((point.h > 320) && (cr == -1)) {
		ForeColor(yellowColor);
		MoveTo(109, 427);
		itemcost();
		string(item.pad1a[1]);
	} else if (logloaded) {
		if (item.pad1a[2] > 0) charge1 = item.pad1a[2];
		else charge1 = 0;
		charge2 = item.pad1a[2] / charge2;
		item.pad1a[1] = item.pad1a[1] * charge2;
		if (cr == -1) {
			MoveTo(159, 427);
			RGBForeColor(&greencolor);
			itemcost();
			string(abs(item.pad1a[1]));
		} else {
			item.pad1a[1] = 0;
		}
	}

	skip_flag = 0;
	iconstore.top = 395;
	iconstore.left = 68;
	iconstore.bottom = 427;
	iconstore.right = 100;

	iconpict.top = 40 * gshopitem - 4;
	iconpict.left = 390 - 380 * ischar;
	iconpict.bottom = 40 * gshopitem + 28;
	iconpict.right = 422 - 380 * ischar;

	iconnp.top = point.v;
	iconnp.left = point.h;
	iconnp.bottom = point.v + 32;
	iconnp.right = point.h + 32;
	iconop = iconpict;

	RGBBackColor(&greycolor);
	TextMode(0);
	MoveTo(72, 447);
	DrawString("\p                                                ");
	MoveTo(72, 447);
	ForeColor(yellowColor);
	TextSize(13);
	GetIndString(tempstr, getselection(item.itemid) + identified, item.pad08);
	DrawString(tempstr);
	TextSize(16);
	ForeColor(blackColor);
	BackColor(whiteColor);

	if (point.h < 300) {
		if (cr != -1) {
			if (!item.race[characterr.race]) prob = 1;
			if (!item.caste[characterr.caste]) prob = 1;
		}
	} else {
		if (!item.race[characterl.race]) prob = 1;
		if (!item.caste[characterl.caste]) prob = 1;
	}

	if (prob) {
		SetCCursor(stopcursor);
		sound(674);
	} else {
		HideCursor();
		sound(10118);
	}

	ploticon3(item.icon, iconstore);
	CopyBits(&screenBits, *gbuff2, &iconpict, &store, 0, 0L);

	if (BitAnd(gTheEvent.modifiers, optionKey)) {
		ShowCursor();
		showiteminfo(item.itemid, identified, item.pad1a[2]);
		Showitems(1);
	}

	if (!BitAnd(gTheEvent.modifiers, shiftKey) && !shopdir) {
		while (StillDown()) {
			GetMouse(&point);
			if ((point.h != oldpoint.h) || (point.v != oldpoint.v)) {
				iconnp.top = point.v;
				iconnp.left = point.h;
				iconnp.bottom = point.v + 32;
				iconnp.right = point.h + 32;
				CopyBits(*gbuff2, &screenBits, &store, &iconop, 0, 0L);
				CopyBits(&screenBits, *gbuff2, &iconnp, &store, 0, 0L);
				CopyBits(&screenBits, &screenBits, &iconpict, &iconnp, 36, 0L);
				iconop = iconnp;
				oldpoint = point;
			}
		}
	} else {
		GetMouse(&point);
		FlushEvents(everyEvent, 0);
		if (point.h < 310) point.h = 500;
		else point.h = 35;
	}

	CopyBits(*gbuff2, &screenBits, &store, &iconop, 0, 0L);
	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	EraseRect(&iconstore);
	TextMode(0);
	sound(83);
	MoveTo(iconstore.left + 4, iconstore.bottom + 20);
	DrawString("\p                                                ");
	MoveTo(iconstore.left + 4, iconstore.bottom + 20);
	CtoPstr(c[cl].name);
	DrawString((StringPtr)c[cl].name);
	PtoCstr((unsigned char *)c[cl].name);
	MoveTo(107, 425);
	DrawString("\p        ");
	MoveTo(159, 425);
	DrawString("\p        ");
	MoveTo(211, 425);
	DrawString("\p        ");
	BackColor(whiteColor);
	ForeColor(blackColor);
	SetCCursor(sword);
	ShowCursor();

	if (((point.h < 300) &&
	    (((characterl.numitems == 30) && (!ischar)) ||
	     (((unsigned short)(item.pad60[0] * item.pad1a[2] + item.pad1a[0] + characterl.load) > characterl.loadmax) && (!ischar)))) ||
	    (((point.h > 300) && (cr != -1)) &&
	     ((characterr.numitems == 30) ||
	      ((unsigned short)(item.pad60[0] * item.pad1a[2] + item.pad1a[0] + characterr.load) > characterr.loadmax)))) {
		warn(19);
		return;
	}

	if ((point.h > 300) && ischar && (cr >= 0)) {
		if (item.type == 13) {
			for (t = 0; t < characterr.numitems; t++) {
				if (twixt(characterr.items[t].id, 800, 802)) {
					warn(32);
					return;
				}
			}
			for (t = 0; t < 5; t++) {
				characterr.scrollcase[t] = characterl.scrollcase[t];
				characterl.scrollcase[t].powerlevel = 0;
			}
		}

		gCurCtrl = gRightCtrl;
		valu = GetCtlValue(gRightCtrl);
		max = GetCtlMax(gRightCtrl);
		temp = characterr.numitems;
		characterr.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		characterl.load -= item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		movecalc(-2);
		movecalc(-1);

		if (valu < max) {
			for (t = characterr.numitems; t > valu + 9; t--) {
				characterr.items[t] = characterr.items[t - 1];
			}
			temp = valu + 9;
		}
		characterr.items[temp] = characterl.items[gshopitem + leftvalue - 1];
		characterr.items[temp].equip = 0;

		if (characterr.numitems < 9) {
			icon.top = characterr.numitems * 40 + 16;
			identified = characterr.items[temp].ident;
			drawitemicon(tempid);
			showcharge2(characterr.items[temp].charge);
			shopequip = 0;
		}
		characterr.numitems++;
		if (characterr.numitems > 9) SetCtlMax(gRightCtrl, characterr.numitems - 9);
		shop_step = 21;
		if (valu < max) skip_flag = 0;
		updateshopscroll(21);
	}

	if ((point.h < 250) && (!ischar)) {
		if (item.type == 13) {
			for (t = 0; t < characterl.numitems; t++) {
				if (twixt(characterl.items[t].id, 800, 802)) {
					warn(32);
					return;
				}
			}
			for (t = 0; t < 5; t++) {
				characterl.scrollcase[t] = characterr.scrollcase[t];
				characterr.scrollcase[t].powerlevel = 0;
			}
		}

		gCurCtrl = charitemsvert;
		valu = GetCtlValue(charitemsvert);
		max = GetCtlMax(charitemsvert);
		temp = characterl.numitems;
		if ((long)(moneypool[0] + characterl.money[0]) < (long)item.pad1a[1]) {
			warn(37);
			return;
		}

		if (valu < max) {
			for (t = characterl.numitems; t > valu + 9; t--) {
				characterl.items[t] = characterl.items[t - 1];
			}
			temp = valu + 9;
		}

		moneypool[0] -= item.pad1a[1];
		if (moneypool[0] < 0) {
			characterl.money[0] += moneypool[0];
			characterl.load += moneypool[0];
			moneypool[0] = 0;
		}
		movecalc(-1);
		updatemoney();
		characterl.items[temp].equip = 0;
		characterl.numitems++;

		if (cr == -1) {
			valu = GetCtlValue(gRightCtrl) + shopselection + gshopitem - 1;
			characterl.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
			characterl.items[temp].id = item.itemid;
			characterl.items[temp].ident = 1;
			characterl.items[temp].charge = item.pad1a[2];
			if (shop_counts[valu]-- == 1) {
				shop_items[valu] = 0;
				empty = 1;
			}
		} else {
			valu = gshopitem + GetCtlValue(gRightCtrl);
			characterl.items[temp] = characterr.items[valu - 1];
		}

		if (characterl.numitems < 9) {
			icon.top = temp * 40 + 16;
			identified = characterl.items[temp].ident;
			shopequip = 0;
			drawitemicon(tempid);
			showcharge2(characterl.items[temp].charge);
		} else {
			SetCtlMax(charitemsvert, characterl.numitems - 9);
			shop_step = 21;
			skip_flag = (max <= valu);
			updateshopscroll(21);
		}
	}

	skip_flag = 0;
	if (empty) {
		icon.top = gshopitem * 40 - 24;
		icon.left = 390;
		icon.bottom = gshopitem * 40 + 8;
		icon.right = 640;
		EraseRect(&icon);
		gCurCtrl = gRightCtrl;
		redrawshop(2000);
	}

	if ((point.h < 250) && (!ischar) && (cr != -1)) {
		characterl.load += item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		characterr.load -= item.pad1a[0] + item.pad60[0] * item.pad1a[2];
		movecalc(-1);
		movecalc(-2);
		for (t = gshopitem + GetCtlValue(gRightCtrl) - 1; t < characterr.numitems; t++) {
			characterr.items[t] = characterr.items[t + 1];
		}
		gCurCtrl = gRightCtrl;
		max = GetCtlMax(gRightCtrl);
		leftscroll = GetCtlValue(gRightCtrl);
		if (max) SetCtlMax(gRightCtrl, max - 1);
		characterr.numitems--;
		updateshop_flag = 1;
		if (characterr.numitems - leftscroll > 9) shop_mode = 2;
		refreshshop();
		shop_mode = 0;
		updateshop_flag = 0;
	}

	if ((point.h > 330) && ischar) {
		if (cr == -1) {
			moneypool[0] += item.pad1a[1];
			tempid = characterl.items[gshopitem + GetCtlValue(charitemsvert) - 1].id;
			characterl.load -= item.pad1a[0] + item.pad1a[2] * item.pad60[0];
			getselection(tempid);
			for (t = tempselection; t < tempselection + 200; t++) {
				if (shop_items[t] == tempid) {
					if ((tempselection == shopselection) && (!shop_counts[t])) doupdateshop = 1;
					shop_counts[t]++;
					goto done_sell;
				}
			}
			for (t = tempselection; t < tempselection + 200; t++) {
				if (!shop_counts[t]) {
					shop_counts[t]++;
					doupdateshop = 1;
					shop_items[t] = tempid;
					break;
				}
			}
		}
done_sell:
		ShowCursor();
		for (t = gshopitem + GetCtlValue(charitemsvert) - 1; t < characterl.numitems; t++) {
			characterl.items[t] = characterl.items[t + 1];
		}
		movecalc(-1);
		gCurCtrl = charitemsvert;
		max = GetCtlMax(charitemsvert);
		leftscroll = GetCtlValue(charitemsvert);
		if (max) SetCtlMax(charitemsvert, max - 1);
		characterl.numitems--;
		if (doupdateshop) skip_flag = 1;
		if (characterl.numitems - leftscroll > 9) shop_mode = 2;
		refreshshop();
		shop_mode = 0;
	}

	if (doupdateshop) {
		gCurCtrl = gRightCtrl;
		drawright_flag = 1;
		skip_flag = 0;
		refreshright();
	}
}

/****************************** newcharacter (0xA0072D1C, 3014B) ***********************/
/* Interactive character stat roller dialog (race/caste tables, saves, levelup). */
void newcharacter(short level)
{
	char racebonus[9][7] = {
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0}
	};
	char castesave[5][8] = {
		{0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0}
	};
	char castemin[8][6] = {
		{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},
		{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0}
	};
	char racemin[9][6] = {
		{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},
		{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0},
		{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0}
	};
	short i;
	char *statptr;

	for (i = 0; i < 7; i++) {
		characterl.pad3b[i] = 0;
		for (tt = 0; tt < 12; tt++) characterl.spellbook[i][tt] = 0;
	}
	for (i = 0; i < 15; i++) (&characterl.f1f1)[i] = 0;
	for (i = 0; i < 20; i++) characterl.armor[i] = 0;
	for (i = 0; i < 40; i++) characterl.condition[i] = 0;
	for (tt = 0; tt < 12; tt++) characterl.special[tt] = 0;
	for (i = 0; i < 30; i++) {
		characterl.items[i].equip = 0;
		characterl.items[i].ident = 0;
		characterl.items[i].id = 0;
		characterl.items[i].charge = 0;
	}

	characterl.weaponsound = 38;
	gGeneration = GetNewDialog(128, 0L, (WindowPtr)-1L);
	DrawDialog(gGeneration);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	DialogStr(19, (StringPtr)characterl.name);
	ploticon3(characterl.portrait, itemRect);

	for (;;) {
		characterl.spellpointsmax = 0;
		characterl.pad3b[0] = 0;
		characterl.pad0c = 0;
		characterl.numitems = 0;
		characterl.nohands = 0;
		characterl.missile = 0;
		characterl.magres = 0;
		characterl.level = 1;
		characterl.f1ef = 2;
		characterl.pad3b_odd = 2;
		characterl.normattacks = 2;
		getexp(level + 1, characterl.caste, -1);

		for (i = 0; i < 8; i++) {
			characterl.special[i] = 0;
			characterl.save[i] = 0;
		}
		characterl.damage = 0;
		characterl.magres = 0;
		characterl.tohit = 0;
		characterl.load = Rand(150);
		characterl.money[0] = characterl.load;

		statptr = &characterl.st;
		for (i = 0; i < 7; i++) {
			temp = racemin[characterl.race - 1][i];
			if (temp < castemin[characterl.caste - 1][i])
				temp = castemin[characterl.caste - 1][i];
			*statptr++ = racebonus[characterl.race - 1][i] + randrange(temp, 18);
		}

		if (characterl.gender == 2) {
			characterl.st--;
			characterl.de++;
		} else {
			characterl.st++;
			characterl.de--;
		}

		if (Rand(100) > 70) characterl.special[randrange(0, 7)]++;
		if (Rand(100) > 85) characterl.special[randrange(0, 7)]++;
		if (Rand(100) > 92) characterl.special[randrange(0, 7)]++;

		characterl.staminamax = Rand(characterl.staminadice);
		if (characterl.co > 15) characterl.staminamax++;
		if (characterl.co > 16) characterl.staminamax++;
		if ((characterl.co > 17) && (characterl.caste != 8) && (characterl.caste != 6))
			characterl.staminamax++;
		if ((characterl.co > 18) && ((characterl.caste == 1) || (characterl.caste == 3) || (characterl.caste == 4)))
			characterl.staminamax += characterl.co - 18;

		strength(characterl.caste, characterl.st);
		characterl.damage += damage;
		characterl.tohit += temp;
		characterl.magres = (characterl.wi + characterl.in) / 10;
		if (characterl.caste > 5) characterl.magres *= 2;

		characterl.ac = 20;
		if (characterl.de < 6) characterl.ac = 26 - characterl.de;
		else if (characterl.de > 14) characterl.ac = 34 - characterl.de;
		characterl.dodge = characterl.de * 2;

		switch (characterl.race) {
			case 1:
				characterl.age = randrange(15, 20);
				for (i = 0; i < level; i++) characterl.age += Rand(2);
				break;
			case 2:
				characterl.magres += 3;
				characterl.age = randrange(75, 100);
				for (i = 0; i < level; i++) characterl.age += Rand(24);
				characterl.save[0] += 25;
				characterl.save[2] -= 10;
				break;
			case 3:
				characterl.missile += 5;
				characterl.pad0c = -5;
				characterl.magres += 3;
				characterl.age = randrange(75, 100);
				for (i = 0; i < level; i++) characterl.age += Rand(24);
				characterl.save[0] += 25;
				characterl.save[2] -= 5;
				characterl.save[4] -= 5;
				break;
			case 4:
				characterl.missile = -5;
				characterl.pad0c = 10;
				characterl.age = randrange(15, 20);
				for (i = 0; i < level; i++) characterl.age += Rand(2);
				characterl.save[0] -= 10;
				characterl.save[1] += 5;
				characterl.save[2] += 5;
				characterl.save[4] += 5;
				characterl.save[6] -= 5;
				break;
			case 5:
				characterl.missile += 10;
				characterl.pad0c = -10;
				characterl.magres += 6;
				characterl.age = randrange(25, 40);
				for (i = 0; i < level; i++) characterl.age += Rand(6);
				characterl.save[2] += 10;
				characterl.save[6] += 5;
				break;
			case 6:
				characterl.missile -= 5;
				characterl.pad0c = 5;
				characterl.magres += 4;
				characterl.age = randrange(70, 90);
				for (i = 0; i < level; i++) characterl.age += Rand(10);
				characterl.save[2] += 10;
				characterl.save[3] -= 10;
				characterl.save[4] += 5;
				characterl.save[6] += 5;
				break;
			case 7:
				characterl.missile -= 5;
				characterl.pad0c = 5;
				characterl.magres += 5;
				characterl.age = randrange(100, 120);
				for (i = 0; i < level; i++) characterl.age += Rand(16);
				characterl.save[6] += 10;
				characterl.save[4] += 15;
				characterl.save[3] -= 10;
				break;
			case 8:
				characterl.magres += 2;
				characterl.age = randrange(25, 40);
				for (i = 0; i < level; i++) characterl.age += Rand(6);
				characterl.save[0] = 45;
				break;
			case 9:
				characterl.age = randrange(15, 20);
				for (i = 0; i < level; i++) characterl.age += Rand(2);
				characterl.save[0] -= 10;
				characterl.save[1] += 5;
				characterl.save[2] += 5;
				characterl.save[4] += 5;
				characterl.save[6] -= 5;
				break;
		}

		switch (characterl.caste) {
			case 1:
				characterl.missile += 5;
				characterl.tohit += 5;
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[0][i];
				break;
			case 2:
				characterl.missile += 4;
				characterl.save[5] += 10;
				characterl.tohit += 4;
				characterl.f1ef = 1;
				characterl.staminamax += Rand(characterl.staminadice);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[1][i];
				break;
			case 3:
				characterl.missile = 0;
				characterl.condition[22] = -1;
				characterl.tohit += 5;
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[0][i];
				break;
			case 4:
				characterl.tohit += 5;
				characterl.missile += 15;
				characterl.staminamax += Rand(characterl.staminadice);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[0][i];
				break;
			case 5:
				characterl.missile += 4;
				characterl.tohit += 3;
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[1][i];
				break;
			case 6:
				characterl.tohit = 2;
				characterl.missile += 3;
				characterl.spellpointsmax = Rand(characterl.wi) + characterl.in + 4;
				addspells(6, 1);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[2][i];
				break;
			case 7:
				characterl.tohit += 4;
				characterl.missile = 0;
				characterl.spellpointsmax = Rand(characterl.in) + characterl.wi + 4;
				addspells(7, 1);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[3][i];
				break;
			case 8:
				characterl.tohit += 3;
				characterl.missile += 3;
				characterl.spellpointsmax = Rand(characterl.in + characterl.wi) + 10;
				addspells(8, 1);
				for (i = 0; i < 8; i++) characterl.save[i] += castesave[4][i];
				break;
		}

		characterl.age *= 365;
		characterl.spellpoints = characterl.spellpointsmax;
		movecalc(-1);
		characterl.stamina = characterl.staminamax;
		updatespec(characterl.caste, 1);

		if (level) {
			c[0] = characterl;
			for (i = 0; i < level; i++) {
				levelup(0, 1);
				characterl = c[0];
				updatespec(characterl.caste, 0);
			}
		}

		ShowStats();
		for (;;) {
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
			if (itemHit == 2) {
				c[0] = characterl;
				downbutton(0);
				showpartyinfo(0, 0, 1);
				upbutton(0);
			} else if (itemHit == 3) {
				c[0] = characterl;
				downbutton(0);
				showpartyinfo(0, 0, 0);
				upbutton(0);
			} else {
				sound(130);
			}
			if ((itemHit == 17) || (itemHit == 1)) {
				ploticon3(133, buttonrect);
				return;
			}
			if (itemHit == 4) {
				downbutton(0);
				showspecial();
				SetPort(gGeneration);
				gCurrent = gGeneration;
				ShowStats();
				continue;
			}
			if (itemHit == 18) break;
		}
		ploticon3(133, buttonrect);
		ploticon3(134, buttonrect);
	}
}
