/*
 * Realmz 2.0.4 -- CODE 7 Part B1 (0xA00714C6 .. 0xA0074222, excluding moveicon).
 *
 * Shop/inventory scroll callback, fatal error handler (scratch), character
 * portrait/icon modification, spellcasting eligibility check, shop item cost
 * scaling, monster combat pathfinding, overland party movement, and character
 * naming dialog.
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
	char pad6[46];
} MonsterRecord204;

#define monster monster204
extern MonsterRecord204 monster204[];

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern char *my_strncat(char *dst, char *src, short n);
#define strncat my_strncat
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr

extern short gStop_w;
extern short incombat_w;
extern char monsterup;
extern char deltay;
extern unsigned char f710_base, f70f_solid, f70d_solid2;
extern short shop_inflation;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern char in_scratch;
extern long scratch_flag;
extern char cr;
extern char shop;
extern char skip;
extern unsigned char middle;
extern short curControlValue, maxControlValue, minControlValue;
extern short shopselection;
extern short identified;
extern short theshop_id[1000];
extern ControlHandle gCurCtrl;
extern ControlHandle charitemsvert, shopitemsvert;

extern void sound(short id);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern short question(short id);
extern void savegame(short mode);
extern void myexit(void);
extern void in(void);
extern void portrait(short mode);
extern void iconpicture(short mode);
extern void updatemain(short a, short b);
extern void warn(short id);
extern void checkforenemy(short mode);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void placemonster(short x, short y, short who);
extern void drawbody(short who, short a, short b);
extern void collide(short who, short mode);
extern void delay(short ticks);
extern void centerfield(short x, short y);
extern char getmovecost(short tile);
extern void shift(short x, short y, short target);
extern void swap(void);
extern void updatecontrols(void);
extern void centerpict(short mode);
extern void ploticon3(short id, Rect r);

void scratch(short location);
void modify(short mode);
short cancast(short who);
void itemcost(short mode);
short movemonster(void);
void moveparty();
short Name(short mode);

/****************************** scratch (0xA0071BB4, 200B) *****************************/
/* Displays fatal error dialog with error code, offers emergency save, and exits. */
void scratch(short location)
{
	DialogPtr dlg;
	char loc[256];

	NumToString(abs(location), (StringPtr)loc);
	CtoPstr(filename);
	sound(10141);
	ParamText((StringPtr)loc, "\p", "\p", "\p");
	dlg = GetNewDialog(168, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	ForeColor(yellowColor);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	if (!in_scratch && location > 0) {
		in_scratch = 1;
		if (!scratch_flag) {
			flashmessage((char *)"\pWe can try and save the game. CAUTION: DO NOT! save over a saved game you wish to keep.", 100, 100, 0, 6000);
			if (question(1))
				savegame(0);
		}
	}
	myexit();
}

/****************************** modify (0xA0071C7C, 346B) ******************************/
/* Loads selected party member's character file, updates portrait or icon, and saves. */
void modify(short mode)
{
	FILE *fp = NULL;
	char name[256];

	strcpy(name, c[charselectnew].name);
	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if ((fp = fopen(filename, "rb")) == NULL) scratch(119);
	fread(&characterl, sizeof(characterl), 1, fp);
	fclose(fp);
	in();

	switch (mode) {
		case 1:
			characterl = c[charselectnew];
			portrait(0);
			updatemain(FALSE, 0);
			in();
			break;
		case 2:
			characterl = c[charselectnew];
			iconpicture(0);
			updatemain(FALSE, 0);
			in();
			break;
	}

	if ((fp = fopen(filename, "w+b")) == NULL) scratch(120);
	fwrite(&characterl, sizeof(characterl), 1, fp);
	fclose(fp);
	warn(20);
	updatemain(TRUE, -1);
}

/****************************** cancast (0xA0071DD6, 156B) *****************************/
/* Returns TRUE if party member who is able to cast spells right now. */
short cancast(short who)
{
	char ok = TRUE;

	if (who < 10) {
		if (c[who].condition[29] || c[who].condition[39] || c[who].condition[1] ||
		    c[who].condition[5] || c[who].condition[25] ||
		    c[who].spellpoints < 1 || c[who].stamina < 1)
			ok = FALSE;
		if (incombat_w && c[who].pad1a)
			ok = FALSE;
		if (c[who].caste != 3 && c[who].caste < 6)
			ok = FALSE;
	}
	return ok;
}

/****************************** itemcost (0xA0071E72, 338B) ****************************/
/* Scales item.cost by shop inflation (mode 0 = buy, 1 = sell capped at 100%). */
void itemcost(short mode)
{
	float newcost;

	newcost = abs(item.pad1a[1]);
	if (!mode) newcost *= shop_inflation;
	else {
		if (shop_inflation > 100) newcost *= 100;
		else newcost *= shop_inflation;
	}
	newcost /= 100;
	if (newcost > 32000) newcost = 32000;
	item.pad1a[1] = newcost;
}

/****************************** movemonster (0xA0073736, 1536B) ************************/
/* Advances the active monster one step toward (or fleeing from) its combat target. */
short movemonster(void)
{
	register char retreat = 1;
	short monhit[4];
	char tar[2];
	short numtry = 0;
	char tempcost, cost;
	register char temptarget;
	register short idx;
	register char mony, monx;

	if (monster[monsterup].condition[0]) {
		retreat = -1;
		checkforenemy(1);
	}

	tempcost = cost = 0;
	temptarget = monster[monsterup].target;
	if (temptarget < 9) {
		tar[0] = pos[temptarget][0];
		tar[1] = pos[temptarget][1];
	} else {
		tar[0] = monpos[temptarget - 10][0];
		tar[1] = monpos[temptarget - 10][1];
	}

	monx = monpos[monsterup][0];
	mony = monpos[monsterup][1];
	size = monster[monsterup].size;
	deltax = deltay = 0;

	if (monx < tar[0]) deltax = 1 * retreat;
	if (monx > tar[0]) deltax = -1 * retreat;
	if (mony < tar[1]) deltay = 1 * retreat;
	if (mony > tar[1]) deltay = -1 * retreat;

	monster[monsterup].lr = deltax;
	monster[monsterup].pad6_odd = deltay;

goback:
	if (numtry++ > 20) {
		monster[monsterup].target = -1;
		monster[monsterup].movement = 0;
		return FALSE;
	}

	monhit[0] = monhit[1] = monhit[2] = monhit[3] = f710_base;
	monhit[0] = abs(field[monx + fieldx + deltax][mony + fieldy + deltay]);
	if ((size == 1) || (size == 3))
		monhit[1] = abs(field[monx + fieldx + deltax][mony + fieldy + deltay - 1]);
	if (size > 1)
		monhit[2] = abs(field[monx + fieldx + deltax - 1][mony + fieldy + deltay]);
	if (size == 3)
		monhit[3] = abs(field[monx + fieldx + deltax - 1][mony + fieldy + deltay - 1]);

	for (idx = 0; idx <= size; idx++) {
		if ((!deltax) && (!deltay)) goto doshift;
		if ((size == 2) && (idx == 1)) idx++;
		if (monhit[idx] == q[lightthresh]) monhit[idx] = f710_base;
		if (monhit[idx] <= (short)f70f_solid) {
			if ((!size) || (monhit[idx] <= (short)f70d_solid2)) {
doshift:
				shift(monpos[monsterup][0], monpos[monsterup][1], temptarget);
				goto goback;
			}
		}
		tempcost = getmovecost(monhit[idx]);
		if (tempcost > cost) cost = tempcost;
		if (cost > monster[monsterup].movement) goto goback;
	}

	if (monster[monsterup].condition[0]) checkforenemy(2);
	bodyground(monsterup + 10, 0);
	bodyfield(monsterup + 10);
	monpos[monsterup][0] = monx + deltax;
	monpos[monsterup][1] = mony + deltay;
	monster[monsterup].movement -= cost;
	placemonster(monx + deltax, mony + deltay, monsterup);
	drawbody(monsterup + 10, 0, 0);
	sound(91);
	collide(q[lightthresh], 0);
	delay(delayspeed / 2);

	if ((fieldx + monx + deltax < 2) || (fieldy + mony + deltay < 2) ||
	    (fieldx + monx + deltax > 87) || (fieldy + mony + deltay > 87)) {
		monster[monsterup].movement = monster[monsterup].pad4_a = 0;
		lightthresh--;
		monster[monsterup].pad2b[1] = 101;
	}

	if ((monpos[monsterup][0] < 1) || (monpos[monsterup][0] > 8) ||
	    (monpos[monsterup][1] < 1) || (monpos[monsterup][1] > 8)) {
		centerfield(monpos[monsterup][0], monpos[monsterup][1]);
	}
	return TRUE;
}

/****************************** moveparty (0xA0073D36, 286B) ***************************/
/* Moves the party forward/backward on the overland map and handles moneypool/shops. */
void moveparty(forward)
char forward;
{
	short unused;

	if ((moneypool[0] || moneypool[1] || moneypool[2]) && forward) {
		if (question(6)) {
			in();
			swap();
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			updatemain(0, -1);
			return;
		} else {
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
		}
	}

	if (indung) return;

	if (forward) {
		if (logloaded || templeavail) {
			campavail = TRUE;
			logloaded = inshop = currentlog = intemple = templeavail = FALSE;
			updatecontrols();
		}
		campavail = TRUE;
		logloaded = inshop = currentlog = intemple = templeavail = FALSE;
	}

	lookx += deltax * forward;
	looky += deltay * forward;
	centerpict(1);
	SetPort(mainwin);
}

/****************************** Name (0xA0073E54, 974B) ********************************/
/* Prompts for a new character name (mode 0) or generic string input (mode != 0). */
short Name(short mode)
{
	FILE *fp = NULL;
	char ok = TRUE;
	char cname[30];
	DialogPtr namewindow;

	namewindow = GetNewDialog(132, 0L, (WindowPtr)-1L);
	gCurrent = namewindow;
tryagain:
	SetPort(namewindow);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	gStop_w = 0;
	MoveWindow(namewindow, GlobalLeft + 162, GlobalTop + 125, FALSE);
	ShowWindow(namewindow);
	sound(30005);
	GetDItem(namewindow, 2, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");

over:
	DrawDialog(namewindow);
	while (!gStop_w) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if ((itemHit == 1) || (itemHit == 4)) {
			GetDItem(namewindow, 4, &itemType, &itemHandle, &buttonrect);
			GetDItem(namewindow, 2, &itemType, &itemHandle, &itemRect);
			if (!mode) GetIText(itemHandle, (StringPtr)cname);
			else GetIText(itemHandle, tempstr);
			ploticon3(133, buttonrect);

			if (mode) {
				PtoCstr(tempstr);
				if (((short)strlen((char *)tempstr) > 26) || (!(short)strlen((char *)tempstr))) {
					warn(70);
					SetPort(namewindow);
					ForeColor(yellowColor);
					SetIText(itemHandle, "\p");
					goto over;
				} else {
					GetIText(itemHandle, (StringPtr)demodata);
					goto out;
				}
			}

			if (StringWidth((StringPtr)cname)) {
				PtoCstr((StringPtr)cname);
				strcpy(characterl.name, cname);
				TextFont(font);
				TextSize(15);
				CtoPstr(characterl.name);
				temp = StringWidth((StringPtr)characterl.name);
				if (temp > 133) {
					warn(44);
					goto over;
				}
				PtoCstr((StringPtr)characterl.name);
				if ((short)strlen(cname) > 28) {
					warn(44);
					goto over;
				}
				strcpy(filename, ":Character Files:");
				strncat(filename, cname, 30);
				if ((fp = fopen(filename, "rb")) != NULL) {
					fclose(fp);
					flashmessage((char *)"\pIf you play a saved game which has a character by this name, this one may change to match that one.", 100, 200, 0, 6000);
					if (question(4)) {
						sound(6001);
						DrawDialog(namewindow);
						goto out;
					} else {
						goto tryagain;
					}
				} else {
					if ((fp = fopen(":Data Files:Data CD", "r+b")) == NULL) {
						if ((fp = fopen(":Data Files:Data CD", "w+b")) == NULL) scratch(121);
					}
					for (t = 0; t < 5000; t++) {
						strcpy(cname, "");
						fread(cname, 30, 1, fp);
						fread(&temp, 2, 1, fp);
						if (!strcmp(cname, "")) {
							gStop_w = 1;
							sound(6001);
							fseek(fp, (long)(t * 32), 0);
							fwrite(characterl.name, 30, 1, fp);
							fwrite(&characterl.level, 2, 1, fp);
							fclose(fp);
							goto out;
						}
					}
				}
			} else {
				sound(6000);
				if (!question(11)) goto over;
				ok = FALSE;
				goto out;
			}
		}
	}
out:
	DisposDialog(namewindow);
	return ok;
}
