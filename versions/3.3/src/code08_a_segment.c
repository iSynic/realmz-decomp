/*
 * Realmz 3.3 -- CODE 8 Part A1 (0xA0080004 .. 0xA0081743).
 *
 * movemonster, Name, newcharacter, number.
 */

#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#include "realmz_globals.h"
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef MonsterRecord
#undef monster

extern short gStop, incombat, inspell, reply;

typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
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
	short underneath[2][2];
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
} MonsterRecord;

extern MonsterRecord monster[];

extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *d, char *s, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern char monsterup;
extern char deltay;
extern unsigned char f710_base, f70f_solid, f70d_solid2;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern PixPatHandle gBackPat;
extern short damage;
extern char numenemy;
extern char name_extra_str[40];
extern GrafPtr thePort;

extern void scratch(short err);
extern void sound(short id);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern short yesno(short id);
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
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void setfiletype(char *path, char *type);
extern void getexp(short level, short caste, short who);
extern short Rand(short range);
extern short randrange(short low, short high);
extern void strength(short st);
extern void addspells(short a, short b);
extern void updatespec(short caste, short mode);
extern void levelup(short who, short mode);
extern void ShowStats(void);
extern void downbutton(short mode);
extern void showspecial(void);
extern void DialogStr(short item, Str255 str);
extern void pict(short id, Rect r);
extern void movecalc(short who);
extern void string(short n);

short movemonster(void);
short Name(short mode);
void newcharacter(register short level);

/****************************** movemonster (CODE 8 + 0x0004, 1616B) *********************/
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

	/* Changed in 3.3: tile IDs offset by +1000 */
	monhit[0] = monhit[1] = monhit[2] = monhit[3] = f710_base + 1000;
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
		if (monhit[idx] == q[lightthresh]) monhit[idx] = f710_base + 1000;
		if ((short)(monhit[idx] - 1000) <= (short)f70f_solid) {
			if ((!size) || ((short)(monhit[idx] - 1000) <= (short)f70d_solid2)) {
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
		/* Added in 3.3: bounce back if monster cannot flee off-map */
		if (monster[monsterup].attacks[5][3] == -1) {
			deltax = -deltax;
			deltay = -deltay;
		} else {
			monster[monsterup].movement = monster[monsterup].pad4_a = 0;
			lightthresh--;
			monster[monsterup].attacks[5][1] = 101;
		}
	}

	if ((monpos[monsterup][0] < 1) || (monpos[monsterup][0] > 8) ||
	    (monpos[monsterup][1] < 1) || (monpos[monsterup][1] > 8)) {
		centerfield(monpos[monsterup][0], monpos[monsterup][1]);
	}
	return TRUE;
}

/****************************** Name (CODE 8 + 0x0654, 1006B) ****************************/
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
	BackPixPat(gBackPat);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	gStop = 0;
	MoveWindow(namewindow, GlobalLeft + 162, GlobalTop + 125, FALSE);
	ShowWindow(namewindow);
	EraseRect(&thePort->portRect);
	sound(30005);
	GetDItem(namewindow, 2, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");

over:
	DrawDialog(namewindow);
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if ((itemHit == 1) || (itemHit == 4)) {
			GetDItem(namewindow, 4, &itemType, &itemHandle, &buttonrect);
			GetDItem(namewindow, 2, &itemType, &itemHandle, &itemRect);
			if (!mode) GetIText(itemHandle, (StringPtr)cname);
			else {
				GetIText(itemHandle, tempstr);
				GetIText(itemHandle, (StringPtr)name_extra_str);
			}
			ploticon3(133, buttonrect);

			if (mode) {
				PtoCstr(tempstr);
				if (!(short)strlen((char *)tempstr)) {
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
					flashmessage((StringPtr)"\pIf you play a saved game which has a character by this name, this one may change to match that one.", 100, 200, 0, 6000);
					if (yesno(4)) {
						sound(6001);
						DrawDialog(namewindow);
						goto out;
					} else {
						goto tryagain;
					}
				} else {
					/* Changed in 3.3: Data CD moved to :Character Files:Data CD */
					if ((fp = fopen(":Character Files:Data CD", "r+b")) == NULL) {
						if ((fp = fopen(":Character Files:Data CD", "w+b")) == NULL) scratch(121);
					}
					for (t = 0; t < 5000; t++) {
						strcpy(cname, "");
						fread(cname, 30, 1, fp);
						fread(&temp, 2, 1, fp);
						if (!strcmp(cname, "")) {
							gStop = 1;
							sound(6001);
							fseek(fp, (long)(t * 32), 0);
							fwrite(characterl.name, 30, 1, fp);
							fwrite(&characterl.level, 2, 1, fp);
							fclose(fp);
							setfiletype(":Character Files:Data CD", "CDat");
							goto out;
						}
					}
				}
			} else {
				sound(6000);
				if (!yesno(11)) goto over;
				ok = FALSE;
				goto out;
			}
		}
	}
out:
	DisposDialog(namewindow);
	return ok;
}

/****************************** newcharacter (CODE 8 + 0x0A42, 3244B) ********************/
/* Interactive character stat roller dialog (race/caste tables, saves, levelup). */
void newcharacter(register short level)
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
	char castemin[8][7] = {
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0}
	};
	char racemin[9][7] = {
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0},{0,0,0,0,0,0,0},{0,0,0,0,0,0,0}
	};
	register short i, staminadice;
	register char statval;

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
		characterl.items[i].id = characterl.items[i].charge = 0;
	}

	characterl.weaponsound = characterl.gender * 8 + 30;
	gGeneration = GetNewDialog(128, 0L, (WindowPtr)-1L);
	MoveWindow(gGeneration, GlobalLeft + 12, GlobalTop + 15, 0);
	ShowWindow(gGeneration);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	EraseRect(&thePort->portRect);
	DialogStr(15, "\p");
	pict(154, itemRect);
	GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste);

	for (;;) {
		characterl.spellpointsmax = 0;
		characterl.pad3b[0] = 0;
		characterl.pad0c = 0;
		characterl.numitems = 0;
		characterl.nohands = 0;
		characterl.missile = 0;
		characterl.magres = 0;
		characterl.inbattle = 1;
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
		characterl.money[2] = 0;
		characterl.money[1] = 0;
		characterl.load = Rand(150);
		characterl.money[0] = characterl.load;

		for (i = 0; i < 7; i++) {
			temp = racemin[characterl.race - 1][i];
			if (temp < castemin[characterl.caste - 1][i])
				temp = castemin[characterl.caste - 1][i];
			statval = racebonus[characterl.race - 1][i] + randrange(temp, 18);
			/* Changed in 3.3: explicit switch instead of pointer increment */
			switch (i) {
				case 0: characterl.st = statval; break;
				case 1: characterl.in = statval; break;
				case 2: characterl.wi = statval; break;
				case 3: characterl.de = statval; break;
				case 4: characterl.co = statval; break;
				case 5: characterl.lu = statval; break;
				case 6: characterl.ch = statval; break;
			}
		}
		/* Added in 3.3: sanity check on strength > 25 */
		if (characterl.st > 25) {
			warn(111);
			exit(0);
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

		staminadice = 10;
		if ((characterl.caste == 8) || (characterl.caste == 6)) staminadice = 4;
		if ((characterl.caste == 4) || (characterl.caste == 7)) staminadice = 8;
		if ((characterl.caste == 5) || (characterl.caste == 2)) staminadice = 6;
		characterl.staminamax = Rand(staminadice);
		if (characterl.co > 15) characterl.staminamax++;
		if (characterl.co > 16) characterl.staminamax++;
		if ((characterl.co > 17) && (characterl.caste != 8) && (characterl.caste != 6))
			characterl.staminamax++;
		if ((characterl.co > 18) && (characterl.caste < 5))
			characterl.staminamax += characterl.co - 18;

		strength(characterl.st);
		characterl.damage += damage;
		characterl.tohit += temp;
		characterl.magres = (characterl.wi + characterl.in) / 10;
		if (characterl.caste > 5) characterl.magres *= 2;

		characterl.ac = 20;
		if (characterl.de < 6) characterl.ac = 26 - characterl.de;
		else if (characterl.de > 14) characterl.ac = 34 - characterl.de;
		characterl.dodge = characterl.de * 2;

		/* Changed in 3.3: wider starting age ranges */
		switch (characterl.race) {
			case 1:
				characterl.age = randrange(15, 45);
				for (i = 0; i < level; i++) characterl.age += Rand(2);
				break;
			case 2:
				characterl.magres += 3;
				characterl.age = randrange(75, 200);
				for (i = 0; i < level; i++) characterl.age += Rand(24);
				characterl.save[0] += 25;
				characterl.save[2] -= 10;
				break;
			case 3:
				characterl.missile += 5;
				characterl.pad0c = -5;
				characterl.magres += 3;
				characterl.age = randrange(75, 200);
				for (i = 0; i < level; i++) characterl.age += Rand(24);
				characterl.save[0] += 25;
				characterl.save[2] -= 5;
				characterl.save[4] -= 5;
				break;
			case 4:
				characterl.missile = -5;
				characterl.pad0c = 10;
				characterl.age = randrange(15, 40);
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
				characterl.age = randrange(25, 90);
				for (i = 0; i < level; i++) characterl.age += Rand(6);
				characterl.save[2] += 10;
				characterl.save[6] += 5;
				break;
			case 6:
				characterl.missile -= 5;
				characterl.pad0c = 5;
				characterl.magres += 4;
				characterl.age = randrange(80, 155);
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
				characterl.age = randrange(100, 185);
				for (i = 0; i < level; i++) characterl.age += Rand(16);
				characterl.save[6] += 10;
				characterl.save[4] += 15;
				characterl.save[3] -= 10;
				break;
			case 8:
				characterl.magres += 2;
				characterl.age = randrange(30, 100);
				for (i = 0; i < level; i++) characterl.age += Rand(6);
				characterl.save[0] = 45;
				break;
			case 9:
				characterl.age = randrange(13, 30);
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
				characterl.f1ef = 4;
				characterl.staminamax += Rand(staminadice);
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
				characterl.staminamax += Rand(staminadice);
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
		/* Added in 3.3: sync characterl through c[0] */
		c[0] = characterl;
		characterl = c[0];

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
			sound(130);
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
