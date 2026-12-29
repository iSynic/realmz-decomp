/*
 * Realmz 1.2.2 -- CODE 2 part A (0xA0020000) decompilation target.
 *
 * actionpicker, attack, attack2, beast, bodyfield, bodyground.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString

/* 170-byte monster record with exact CODE 2 field offsets */
typedef struct {
	unsigned char f00;      /* +0x00 */
	char pad0_1;            /* +0x01 */
	char pad0_2;            /* +0x02 */
	unsigned char pict;     /* +0x03 */
	unsigned char hd;       /* +0x04 */
	char ac;                /* +0x05 */
	char movementmax;       /* +0x06 */
	char pad07;             /* +0x07 */
	char traiter;           /* +0x08 */
	char size;              /* +0x09 */
	char type[7];           /* +0x0A .. +0x10 */
	char pad11_a;           /* +0x11 */
	char pad11_b;           /* +0x12 */
	char magres;            /* +0x13 */
	char attacks[5][4];     /* +0x14 .. +0x27 */
	char damplus;           /* +0x28 */
	char pad29_a;           /* +0x29 */
	char pad2a[4];          /* +0x2A .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad3a[26];         /* +0x3A .. +0x53 */
	short items[6];         /* +0x54 .. +0x5F */
	short weapon;           /* +0x60 .. +0x61 */
	short iconid;           /* +0x62 .. +0x63 */
	short pad64[2];         /* +0x64 .. +0x67 */
	short stamina;          /* +0x68 .. +0x69 */
	short staminamax;       /* +0x6A .. +0x6B */
	short underneath[2][2]; /* +0x6C .. +0x73 */
	char target;            /* +0x74 */
	char pad75;             /* +0x75 */
	char pad76;             /* +0x76 */
	char pad77;             /* +0x77 */
	char movement;          /* +0x78 */
	char pad79;             /* +0x79 */
	char condition[40];     /* +0x7A .. +0xA1 */
	char lr;                /* +0xA2 */
	char pad_a3;            /* +0xA3 */
	char pad_a4[6];         /* +0xA4 .. +0xA9 */
} MonRec2;

extern MonRec2 monster2[];
#define MON2 monster2
#define ITEM_VSSMALL (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE (*(short *)((char *)&item + 0x48))
#define ITEM_HEAT    (*(short *)((char *)&item + 0x4A))
#define ITEM_COLD    (*(short *)((char *)&item + 0x4C))
#define ITEM_ELEC    (*(short *)((char *)&item + 0x4E))
#define ITEM_VSUNDEAD (*(short *)((char *)&item + 0x50))
#define ITEM_VSDD    (*(short *)((char *)&item + 0x52))
#define ITEM_VSEVIL  (*(short *)((char *)&item + 0x54))

#define CHAR_EXP(idx) (*(long *)((char *)&c[idx] + 0x44))

extern char enc2_group[8];
extern char actiontaken[8];
extern short maxmonsters;
extern MonRec2 monpick;
extern short damage, specdamage;
extern char behind, didattack, blankround, monsterturn;
extern char numenemy, attackloop;

extern void in(void);
extern void out(void);
extern void pict(short id, Rect r);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void warn(short id);
extern void ploticon3(short id, Rect r);
extern void sound(short id);
extern void getfilename(char *name);
extern void scratch(void);
extern void loaditem(short id);
extern void fastplot(short tile, Rect r, short a, short b);
extern void loadspell2(short id);
extern short toweap(short who);
extern void combatupdate2(short who);
extern short Rand(short max);
extern short savevs(short type, short who);
extern void showresults(short target, short type, short who);
extern void killbody(short who);
extern void drawbody(short who, short a, short b);
extern short randrange(short lo, short hi);

short actionpicker(void);
short attack(short chare, short mon);
short attack2();
void beast();
void bodyfield(short mon);
void bodyground();

/******************************** actionpicker (CODE 2 + 0x0004, 870B) ****************/
/* Complex encounter multi-action selection dialog (DLOG 148) */
short actionpicker(void)
{
	FILE *fp;
	char unused = 1;
	char count = 0;
	char countmax = 0;
	Rect temp;
	CCrsrHandle counter;

	in();
	for (t = 0; t < 8; t++)
		if (enc2_group[t])
			countmax++;
	if (!count)
		count = 1;
	count = countmax;
	counter = GetCCursor(147 + count);
	SetCCursor(counter);
	DisposCCursor(counter);

	gGeneration = GetNewDialog(148, 0L, (WindowPtr)-1L);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	ForeColor(blackColor);
	BackColor(whiteColor);

	GetDItem(gGeneration, 9, &itemType, &itemHandle, &temp);
	pict(156, temp);
	GetDItem(gGeneration, 1, &itemType, &itemHandle, &itemRect);
	pict(179, itemRect);

	itemRect = temp;
	for (t = 1; t < 8; t++) {
		itemRect.top += 50;
		itemRect.bottom += 50;
		CopyBits(&gGeneration->portBits, &gGeneration->portBits, &temp, &itemRect, 0, 0L);
	}
	itemRect = temp;
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	for (t = 0; t < 8; t++) {
		actiontaken[t] = 0;
		MoveTo(itemRect.left + 30, itemRect.top + 30);
		itemRect.top += 50;
		DialogStr(19 + t, (StringPtr)str_buf[t]);
	}

	for (;;) {
	over:
		if (count < 0)
			counter = GetCCursor(147);
		else
			counter = GetCCursor(147 + count);
		SetCCursor(counter);
		DisposCCursor(counter);

		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 17) {
			if (count) {
				SetPort(look);
				warn(58);
				SetPort(gGeneration);
				goto over;
			} else {
				ploticon3(129, buttonrect);
				reply = 1;
				goto out;
			}
		}

		if (itemHit == 18) {
			ploticon3(129, buttonrect);
			reply = 0;
			goto out;
		} else {
			GetDItem(gGeneration, itemHit - 8, &itemType, &itemHandle, &itemRect);
			itemRect.top += 2;
			itemRect.left += 2;
			itemRect.right -= 2;
			itemRect.bottom -= 2;
			if (actiontaken[itemHit - 9]) {
				DrawPicture(picLightYellow, &itemRect);
				sound(144);
				actiontaken[itemHit - 9] = 0;
				count++;
			} else {
				DrawPicture(picLightGreen, &itemRect);
				sound(145);
				actiontaken[itemHit - 9] = 1;
				count--;
			}
		}
	}
out:
	DisposDialog(gGeneration);
	SetCCursor(sword);
	return reply;
}

/******************************** attack (CODE 2 + 0x036A, 2344B) *********************/
/* Party character melee/weapon attack resolution against monster or character */
short attack(short chare, short mon)
{
	Boolean kill = 0;
	CharRecord character;
	MonRec2 monst;
	short att, specialdam;
	char t;
	Boolean success;

	character = c[chare];
	monst = MON2[mon - 10];

	SetPort(look);

	damage = success = att = specialdam = 0;
	didattack = 1;
	blankround = 0;

	if (character.armor[2]) {
		loaditem(character.armor[2]);
		if (item.sp2 > 1100) {
			loadspell2(item.sp2);
			if (spellinfo[14] == 9) {
				if (character.condition[25]) {
					if (toweap(chare)) {
						character = c[chare];
						loaditem(character.armor[2]);
						goto moveon;
					} else
						return;
				} else {
					if (q[lightthresh] == charup) {
						SetPort(look);
						ForeColor(blackColor);
						BackColor(whiteColor);
						warn(39);
						combatupdate2(charup);
						return 0;
					} else
						return 0;
				}
			}
		}
		damage += item.damage;
		if (item.sp1 == 121) att += 5 * item.damage;
	}

moveon:
	att += (character.tohit + 20 * behind);
	if (character.condition[21]) att += 15;
	if (character.condition[6]) att -= 15;
	if (character.condition[4]) att += 5;
	if (character.condition[3]) att -= 5;
	att += Rand(character.ch + character.maglu);
	if (character.condition[2]) att -= character.condition[2];
	if (character.condition[36]) att -= character.condition[2];

	if (mon > 9) {
		for (t = 0; t < 8; t++) {
			if (monst.type[t]) {
				att += (5 * character.special[t]);
				damage += character.special[t];
			}
		}
	}

	/* Defense modifiers */
	if (mon > 9) {
		att += (3 * monst.ac - 2 * monst.condition[7]);
		if (monst.condition[6]) att += 15;
		if (monst.condition[4]) att -= 5;
		if (monst.condition[3]) att += 5;
		if (monst.condition[24]) att -= 10;
		if (monst.condition[2]) att += monst.condition[2];
		if (monst.condition[38]) att += monst.condition[38];
		if (monst.condition[39]) att -= monst.condition[39];
	} else {
		att += (3 * c[mon].ac - 2 * c[mon].condition[7]);
		if (c[mon].condition[6]) att += 15;
		if (c[mon].condition[4]) att -= 5;
		if (c[mon].condition[3]) att += 5;
		if (c[mon].condition[2]) att += c[mon].condition[2];
		if (monst.condition[38]) att += monst.condition[38];
		if (monst.condition[39]) att -= monst.condition[39];
	}

	if ((Rand(100) <= att) || ((monst.condition[1]) && (mon > 9)) || ((c[mon].condition[1]) && (mon < 9)))
		success = 1;

	if ((chare > 9) && (((success && (monst.pad79 > item.damage) && c[mon].armor[2]) || !c[mon].armor[2]))) {
		success = 0;
		showresults(mon, -15, chare);
		return kill;
	}

	if (item.sp1 == 120) success = 1;

	if (success) {
		if ((mon > 9) && (monst.condition[31])) mon = chare;
		else if (mon < 9) {
			if (c[mon].condition[31]) mon = chare;
		}

		if (character.condition[21]) damage += 3;
		if (!character.armor[2]) {
			damage += Rand(character.f1ef);
			if (character.caste == 2) damage += 2;
		} else {
			if (mon > 9) {
				if ((ITEM_HEAT) && (!monst.immune[1])) {
					specdamage = Rand(ITEM_HEAT);
					if (monst.condition[11]) specdamage /= 2;
					if (savevs(1, chare)) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(mon, -19, chare);
				}
				if ((ITEM_COLD) && (!monst.immune[2])) {
					specdamage = Rand(ITEM_COLD);
					if (monst.condition[12]) specdamage /= 2;
					if (savevs(2, chare)) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(mon, -20, chare);
				}
				if ((ITEM_ELEC) && (!monst.immune[3])) {
					specdamage = Rand(ITEM_ELEC);
					if (monst.condition[13]) specdamage /= 2;
					if (savevs(3, chare)) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(mon, -21, chare);
				}
				if ((ITEM_VSUNDEAD) && (monst.type[1])) damage += Rand(ITEM_VSUNDEAD);
				if ((ITEM_VSDD) && ((monst.type[2]) || (monst.type[3]))) damage += Rand(ITEM_VSDD);
				if ((ITEM_VSEVIL) && ((monst.type[4]) || (monst.type[5]))) damage += Rand(ITEM_VSEVIL);
				if ((monst.size < 3) || (mon < 9)) damage += Rand(ITEM_VSSMALL);
				else damage += Rand(ITEM_VSLARGE);
			} else {
				if (ITEM_HEAT) {
					specdamage = Rand(ITEM_HEAT);
					if (savevs(1, mon)) specdamage /= 2;
					if (c[mon].condition[11]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(mon, -19, chare);
				}
				if (ITEM_COLD) {
					specdamage = Rand(ITEM_COLD);
					if (c[mon].condition[12]) specdamage /= 2;
					if (savevs(2, mon)) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(mon, -20, chare);
				}
				if (ITEM_ELEC) {
					specdamage = Rand(ITEM_ELEC);
					if (c[mon].condition[13]) specdamage /= 2;
					if (savevs(3, mon)) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(mon, -21, chare);
				}
				damage += Rand(ITEM_VSSMALL);
			}
		}

		damage += character.damage;
		damage += character.condition[32];

		if (Rand(100) <= character.f1f1) {
			damage *= 3;
			behind = -1;
		}
		if (Rand(100) <= character.spec[2]) {
			damage *= 2;
			behind = -2;
		}

		if (mon > 9) {
			if (monst.condition[1]) damage = monst.stamina;
			MON2[mon - 10].pad77 = 1;
			MON2[mon - 10].stamina -= (damage + specialdam);
			if (MON2[mon - 10].stamina <= 0) {
				showresults(mon, 0, chare);
				killbody(mon);
				monsterturn = 0;
				kill = 1;
			}
		} else {
			if (c[mon].condition[1]) damage = c[mon].stamina;
			c[mon].pad1a = 1;
			c[mon].stamina -= (damage + specialdam);
			if (c[mon].stamina <= 0) {
				c[mon].bleeding = 1;
				killbody(mon);
				showresults(mon, 0, chare);
				kill = 1;
			}
		}
		if (!kill) showresults(mon, 0, chare);
	} else {
		showresults(mon, -1, chare);
	}
	return kill;
}

/******************************** attack2 (CODE 2 + 0x0C92, 6680B) ********************/
/* Monster melee/weapon/special attack resolution against character or monster */
short attack2(mon, chare, attacknum)
char mon;
char chare;
char attacknum;
{
	CharRecord character;
	MonRec2 monst;
	short att, specialdam;
	char t;
	char pad_2b3;
	Boolean success, kill;

	character = c[chare];
	monst = MON2[mon - 10];

	SetPort(look);

	blankround = 0;
	specialdam = specdamage = damage = success = att = kill = 0;
	didattack = 1;

	if (monst.weapon) {
		loaditem(monst.weapon);
		if (item.sp2) {
			loadspell2(item.sp2);
			if (spellinfo[14] == 9) return 0;
		}
		att += 5 * item.damage;
		if (item.sp1 == 121) att += 5 * item.damage;
		if (item.sp1 == 120) success = 1;
	}

	att += (5 * monst.f00) + (5 * monst.damplus) + 20 * behind;
	if (monst.condition[4]) att += 5;
	if (monst.condition[3]) att -= 5;
	if (monst.condition[6]) att -= 15;
	if (monst.condition[36]) att -= monst.condition[36];

	if (chare < 9) {
		if ((pos[chare][0] > monpos[mon - 10][0]) && (monst.lr == 0)) {
			MON2[mon - 10].lr = 1;
			bodyground(mon, 0);
			drawbody(mon, 0, 0);
		} else if ((pos[chare][0] < monpos[mon - 10][0]) && (monst.lr == 1)) {
			MON2[mon - 10].lr = 0;
			bodyground(mon, 0);
			drawbody(mon, 0, 0);
		}
		if (character.condition[24]) att -= 10;
		if (character.condition[6]) att += 15;
		if (character.condition[4]) att -= 5;
		if (character.condition[3]) att += 5;
		if (character.condition[38]) att += character.condition[38];
		if (character.condition[39]) att -= character.condition[39];
		att += Rand(character.ch + character.maglu);
		att += (3 * character.ac - 2 * character.condition[7]);
		if (((monst.type[4]) || (monst.type[5])) && (character.condition[22])) att -= 10;
	} else {
		if ((monpos[chare - 10][0] > monpos[mon - 10][0]) && (monst.lr == 0)) {
			MON2[mon - 10].lr = 1;
			bodyground(mon, 0);
			drawbody(mon, 0, 0);
		} else if ((monpos[chare - 10][0] < monpos[mon - 10][0]) && (monst.lr == 1)) {
			MON2[mon - 10].lr = 0;
			bodyground(mon, 0);
			drawbody(mon, 0, 0);
		}
		if (MON2[chare - 10].condition[6]) att += 15;
		if (MON2[chare - 10].condition[4]) att -= 5;
		if (MON2[chare - 10].condition[3]) att += 5;
		if (MON2[chare - 10].condition[38]) att += MON2[chare - 10].condition[38];
		if (MON2[chare - 10].condition[39]) att -= MON2[chare - 10].condition[39];
		att += (3 * MON2[chare - 10].ac - 2 * MON2[chare - 10].condition[7]);
		if (((monst.type[4]) || (monst.type[5])) && (MON2[chare - 10].condition[22])) att -= 10;
	}

	if (Rand(100) <= att) success = 1;

	if ((chare < 9) && (c[chare].condition[31])) chare = mon;
	else if ((chare > 9) && (MON2[chare - 10].condition[31])) chare = mon;
	else if ((chare < 9) && (character.condition[1])) {
		damage = character.stamina + Rand(10);
		goto doit;
	} else if ((chare > 9) && (MON2[chare - 10].condition[1])) {
		damage = MON2[chare - 10].stamina;
		goto doit;
	}

	if (success) {
		damage += monst.damplus;
		if (monst.condition[21]) damage += 3;
		damage += monst.condition[32];
		if (!monst.weapon) {
			damage += randrange(monst.attacks[attacknum][0], monst.attacks[attacknum][1]);
		} else {
			damage += item.damage;
			if (chare > 9) {
				if (MON2[chare - 10].size != 3) damage += Rand(ITEM_VSSMALL);
				else damage += Rand(ITEM_VSLARGE);

				if ((ITEM_HEAT) && (!monst.immune[1])) {
					specdamage = Rand(ITEM_HEAT);
					if (savevs(1, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[11]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -19, mon);
				}
				if ((ITEM_COLD) && (!monst.immune[2])) {
					specdamage = Rand(ITEM_COLD);
					if (savevs(2, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[12]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -20, mon);
				}
				if ((ITEM_ELEC) && (!monst.immune[3])) {
					specdamage = Rand(ITEM_ELEC);
					if (savevs(3, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[13]) specdamage /= 2;
					if (specdamage) specialdam += specdamage;
					if (specdamage) showresults(chare, -21, mon);
				}
				if ((ITEM_VSUNDEAD) && (monst.type[4])) {
					specdamage = Rand(ITEM_ELEC);
					if (savevs(3, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[13]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -21, mon);
				}
				if ((ITEM_VSDD) && (monst.type[5])) {
					specdamage = Rand(ITEM_ELEC);
					if (savevs(3, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[13]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -21, mon);
				}
				if ((ITEM_VSEVIL) && (monst.type[6])) {
					specdamage = Rand(ITEM_ELEC);
					if (savevs(3, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[13]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -21, mon);
				}
			} else {
				damage += Rand(ITEM_VSSMALL);
				if (ITEM_HEAT) {
					specdamage = Rand(ITEM_HEAT);
					if (savevs(1, chare)) specdamage /= 2;
					if (c[chare].condition[11]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -19, mon);
				}
				if (ITEM_COLD) {
					specdamage = Rand(ITEM_COLD);
					if (savevs(2, chare)) specdamage /= 2;
					if (c[chare].condition[12]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -20, mon);
				}
				if (ITEM_ELEC) {
					specdamage = Rand(ITEM_ELEC);
					if (savevs(3, chare)) specdamage /= 2;
					if (c[chare].condition[13]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -21, mon);
				}
			}
		}

doit:
		t = monst.attacks[attacknum][3];
		if (t) {
			specdamage = randrange(monst.f00 / 2, monst.f00);
			if (specdamage < 1) specdamage = 1;

			if (chare < 9) {
				switch (t) {
				case 1:
					if ((!savevs(5, chare)) && (character.condition[0] > -1)) {
						c[chare].condition[0] += specdamage;
						sound(630);
						showresults(chare, 1, mon);
					}
					break;
				case 2:
					if ((!savevs(4, chare)) && (character.condition[1] > -1)) {
						c[chare].condition[1] += specdamage;
						sound(630);
						showresults(chare, 2, mon);
					}
					break;
				case 3:
					if ((!savevs(6, chare)) && (character.condition[3] > -1)) {
						c[chare].condition[3] += specdamage;
						sound(630);
						showresults(chare, 4, mon);
					}
					break;
				case 4:
					if ((!savevs(5, chare)) && (character.condition[5] > -1)) {
						c[chare].condition[5] += specdamage;
						sound(630);
						showresults(chare, 5, mon);
					}
					break;
				case 5:
					if ((!savevs(7, chare)) && (character.condition[6] > -1)) {
						c[chare].condition[6] += specdamage;
						sound(630);
						showresults(chare, 7, mon);
					}
					break;
				case 6:
					if ((!savevs(4, chare)) && (character.condition[9] > -1)) {
						c[chare].condition[9] += specdamage;
						sound(630);
						showresults(chare, 10, mon);
					}
					break;
				case 7:
					if ((!savevs(5, chare)) && (character.condition[29] > -1)) {
						c[chare].condition[29] += specdamage;
						sound(630);
						showresults(chare, 30, mon);
					}
					break;
				case 8:
					if ((!savevs(6, chare)) && (c[chare].spellpoints)) {
						temp = monst.f00 * 3;
						if (temp > c[chare].spellpoints) temp = c[chare].spellpoints;
						c[chare].spellpoints -= temp;
						MON2[mon - 10].pad64[0] += temp;
						showresults(chare, -17, mon);
					}
					break;
				case 9:
					if (!savevs(5, chare)) {
						CHAR_EXP(chare) -= (monst.staminamax * 20);
						sound(630);
						showresults(chare, -18, mon);
					}
					break;
				case 10:
					if (!savevs(0, chare)) {
						if (!c[chare].traiter) {
							killparty++;
							numenemy++;
							showresults(chare, 51, mon);
						}
						c[chare].traiter = monst.traiter;
					}
					break;
				case 11:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(1, chare)) specdamage /= 2;
					if (c[chare].condition[11]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -19, mon);
					break;
				case 12:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(2, chare)) specdamage /= 2;
					if (c[chare].condition[12]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -20, mon);
					break;
				case 13:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(3, chare)) specdamage /= 2;
					if (c[chare].condition[13]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -21, mon);
					break;
				case 14:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(4, chare)) specdamage /= 2;
					if (c[chare].condition[14]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -22, mon);
					break;
				case 15:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(5, chare)) specdamage /= 2;
					if (c[chare].condition[15]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -23, mon);
					break;
				}
			} else {
				sound(630);
				switch (t) {
				case 1:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[0] > -1)) {
						MON2[chare - 10].condition[0] += specdamage;
						sound(630);
						showresults(chare, 1, mon);
					}
					break;
				case 2:
					if ((!savevs(4, chare)) && (MON2[chare - 10].condition[1] > -1)) {
						MON2[chare - 10].condition[1] += specdamage;
						sound(630);
						showresults(chare, 2, mon);
					}
					break;
				case 3:
					if ((!savevs(6, chare)) && (MON2[chare - 10].condition[3] > -1)) {
						MON2[chare - 10].condition[3] += specdamage;
						sound(630);
						showresults(chare, 4, mon);
					}
					break;
				case 4:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[5] > -1)) {
						MON2[chare - 10].condition[5] += specdamage;
						sound(630);
						showresults(chare, 6, mon);
					}
					break;
				case 5:
					if ((!savevs(7, chare)) && (MON2[chare - 10].condition[6] > -1)) {
						MON2[chare - 10].condition[6] += specdamage;
						sound(630);
						showresults(chare, 7, mon);
					}
					break;
				case 6:
					if ((!savevs(4, chare)) && (MON2[chare - 10].condition[9] > -1)) {
						MON2[chare - 10].condition[9] += specdamage;
						sound(630);
						showresults(chare, 10, mon);
					}
					break;
				case 7:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[29] > -1)) {
						MON2[chare - 10].condition[29] += specdamage;
						sound(630);
						showresults(chare, 30, mon);
					}
					break;
				case 8:
					if ((!savevs(6, chare)) && (MON2[chare - 10].pad64[0])) {
						temp = monst.f00 * 3;
						if (temp > MON2[chare - 10].pad64[0]) temp = MON2[chare - 10].pad64[0];
						MON2[chare - 10].pad64[0] -= temp;
						MON2[mon - 10].pad64[0] += temp;
						showresults(chare, -17, mon);
					}
					break;
				case 10:
					if (!savevs(0, chare)) {
						if (!monst.traiter) killmon--;
						if ((monst.traiter) && (!MON2[chare - 10].traiter)) killmon++;
						MON2[chare - 10].traiter = monst.traiter;
						MON2[mon - 10].target = -1;
						showresults(chare, 51, mon);
					}
					break;
				case 11:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(1, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[11]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -19, mon);
					break;
				case 12:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(2, chare)) specdamage /= 2;
					specialdam += specdamage;
					if (MON2[chare - 10].condition[12]) specdamage /= 2;
					if (specdamage) showresults(chare, -20, mon);
					break;
				case 13:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(3, chare)) specdamage /= 2;
					specialdam += specdamage;
					if (MON2[chare - 10].condition[13]) specdamage /= 2;
					if (specdamage) showresults(chare, -21, mon);
					break;
				case 14:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(4, chare)) specdamage /= 2;
					specialdam += specdamage;
					if (MON2[chare - 10].condition[14]) specdamage /= 2;
					if (specdamage) showresults(chare, -22, mon);
					break;
				case 15:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(5, chare)) specdamage /= 2;
					specialdam += specdamage;
					if (MON2[chare - 10].condition[15]) specdamage /= 2;
					if (specdamage) showresults(chare, -23, mon);
					break;
				}
			}
		}

		if ((partycondition[2]) && (damage > 1) && (chare < 9)) {
			damage -= 5;
			if (damage < 1) damage = 1;
			sound(689);
		}

		if (chare < 9) {
			c[chare].stamina -= specialdam;
			c[chare].stamina -= damage;
			if (c[chare].stamina < 1) c[chare].bleeding = 1;
			c[chare].pad1a = 1;
		} else {
			MON2[chare - 10].pad77 = 1;
			MON2[chare - 10].stamina -= damage;
			MON2[chare - 10].stamina -= specialdam;
		}
		showresults(chare, 0, mon);
	} else {
		showresults(chare, -1, mon);
	}

	if (((c[chare].stamina <= 0) && (chare < 9)) || ((MON2[chare - 10].stamina <= 0) && (chare > 9))) {
		kill = 1;
		killbody(chare);
	}
	return kill;
}

/******************************** beast (CODE 2 + 0x26EA, 1802B) **********************/
/* Monster / Bestiary inspection dialog (DLOG 163 / 158) */
void beast(who, mode)
short who;
char mode;
{
	FILE *fp;
	short index;
	Boolean winjump = 0;

	SetCCursor(sword);
	if (mode) winjump++;
	sound(133);
	in();

	gGeneration = GetNewDialog(163 - 5 * winjump, 0L, (WindowPtr)-1L);
	gCurrent = gGeneration;
	SetPort(gGeneration);
	ForeColor(yellowColor);
	DialogStr(42, (StringPtr)"\p");

	if (mode == 2) pict(154, itemRect);
	else pict(142, itemRect);

	if (mode == 1) {
		getfilename("Data MD");
		if ((fp = fopen(filename, "rb")) == NULL) scratch();
		fseek(fp, (long)(who - 1) * sizeof(monpick), 0);
		fread(&monpick, sizeof(monpick), 1, fp);
		fclose(fp);
	} else {
		monpick = MON2[who - 10];
	}

	index = who;
	gStop = 0;
	if (mode) {
		for (t = 29; t < 42; t++)
			DialogStr(t, (StringPtr)"\p");
	}

backup:
	GetIndString(tempstr, 5000, monpick.pict + 1);
	DialogStr(7, tempstr);
	GetIndString(tempstr, 5001, monpick.pict + 1);
	DialogStr(28, tempstr);
	DialogStr(6, (StringPtr)"\p");

	if (monpick.size < 2) InsetRect(&itemRect, 16, 0);
	if ((monpick.size == 0) || (monpick.size == 2)) InsetRect(&itemRect, 0, 16);

	iconhand = 0L;
	iconhand = GetCIcon(monpick.iconid);
	if (!iconhand) iconhand = GetCIcon(131);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	if (monpick.weapon > 0) {
		loaditem(monpick.weapon);
		DialogStr(8, (StringPtr)"\pVs. Sm/Md");
		DialogStr(9, (StringPtr)"\pVs. Large");
		DialogStr(10, (StringPtr)"\p");
		DialogNum(18, ITEM_VSSMALL + monpick.damplus);
		DialogNum(19, ITEM_VSLARGE + monpick.damplus);
		DialogNum(13, monpick.damplus + 1);
		DialogNum(14, monpick.damplus + 1);
	} else if (monpick.weapon) {
		DialogStr(8, (StringPtr)"\p    By");
		DialogStr(9, (StringPtr)"\pWeapon");
		DialogStr(10, (StringPtr)"\p   Type");
		for (t = 11; t < 23; t++)
			DialogStr(t, (StringPtr)"\p");
	} else {
		for (t = 0; t < 5; t++) {
			if (monpick.attacks[t][0]) {
				DialogNum(t + 13, monpick.attacks[t][0]);
				DialogNum(t + 18, monpick.attacks[t][1]);
				GetIndString(tempstr, 128, monpick.attacks[t][2] - 31);
				DialogStr(t + 8, tempstr);
			} else {
				DialogStr(t + 13, (StringPtr)"\p");
				DialogStr(t + 18, (StringPtr)"\p");
				DialogStr(t + 8, (StringPtr)"\p");
			}
		}
	}

	DialogNum(27, monpick.magres);
	DialogNum(26, monpick.movementmax);
	DialogNum(25, monpick.ac);
	DialogNum(24, monpick.hd);
	DialogNum(23, abs(monpick.condition[10]));

	if (mode) {
		GetDItem(gGeneration, 29, &itemType, &itemHandle, &itemRect);
		for (t = 0; t < 7; t++) {
			if (monpick.type[t]) DrawPicture(picLightGreen, &itemRect);
			else DrawPicture(picLightYellow, &itemRect);
			OffsetRect(&itemRect, 0, 17);
		}
		GetDItem(gGeneration, 36, &itemType, &itemHandle, &itemRect);
		for (t = 0; t < 6; t++) {
			if (monpick.immune[t]) DrawPicture(picLightGreen, &itemRect);
			else DrawPicture(picLightYellow, &itemRect);
			OffsetRect(&itemRect, 0, 17);
		}
	}

	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
		if (mode != 1) goto out;
		if ((itemHit == 1) || (itemHit == 4)) gStop = 1;
		if ((itemHit == 2) || (itemHit == 3)) {
			sound(141);
			ploticon3(135, buttonrect);
			index--;
			if (itemHit == 3) index += 2;
			if (index < 1) index = 1;
			if (index > maxmonsters) index = maxmonsters;
			getfilename("Data MD");
			if ((fp = fopen(filename, "rb")) == NULL) scratch();
			fseek(fp, (long)(index - 1) * sizeof(monpick), 0);
			fread(&monpick, sizeof(monpick), 1, fp);
			fclose(fp);
			ploticon3(136, buttonrect);
			goto backup;
		}
	}
out:
	GetDItem(gGeneration, 4, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);
	sound(133);
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
	out();
}

/******************************** bodyfield (CODE 2 + 0x2DF4, 256B) *******************/
/* Restores underlying combat map tiles when a body leaves its square */
void bodyfield(short mon)
{
	char t, tt;

	if (mon > 9) {
		mon -= 10;
		for (t = 0; t < 2; t++) {
			for (tt = 0; tt < 2; tt++) {
				if (MON2[mon].underneath[t][tt])
					field[monpos[mon][0] + fieldx - 1 + t][monpos[mon][1] + fieldy - 1 + tt] = MON2[mon].underneath[t][tt];
			}
		}
	} else {
		field[pos[mon][0] + fieldx][pos[mon][1] + fieldy] = (unsigned char)c[mon].pad2_10;
	}
}

/******************************** bodyground (CODE 2 + 0x2EF4, 344B) ******************/
/* Redraws underlying ground tile(s) beneath a character or monster */
void bodyground(body, where)
char body;
char where;
{
	char x, y;
	short t, tt;
	Rect groundrect;

	if (!incombat) return;
	SetPort(look);

	if (body > 9) {
		body -= 10;
		x = monpos[body][0] - 1;
		y = monpos[body][1] - 1;
		for (t = 0; t < 2; t++) {
			for (tt = 0; tt < 2; tt++) {
				if (MON2[body].underneath[t][tt]) {
					groundrect.top = 32 * (y + tt);
					groundrect.left = 32 * (x + t);
					groundrect.right = groundrect.left + 32;
					groundrect.bottom = groundrect.top + 32;
					fastplot(MON2[body].underneath[t][tt], groundrect, 0, where);
				}
			}
		}
	} else {
		groundrect.top = 32 * pos[body][1];
		groundrect.left = 32 * pos[body][0];
		groundrect.right = groundrect.left + 32;
		groundrect.bottom = groundrect.top + 32;
		fastplot((unsigned char)c[body].pad2_10, groundrect, 0, where);
	}
}
