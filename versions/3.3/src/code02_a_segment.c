/*
 * Realmz 3.3 -- CODE 2 part A1 (0xA0020004..0xA002111F) decompilation target.
 *
 * actionpicker, attack.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString

/* 210-byte monster record with exact CODE 2 field offsets */
typedef struct {
	unsigned char f00;      /* +0x00 */
	char pad0_1;            /* +0x01 */
	char pad0_2;            /* +0x02 */
	unsigned char pict;     /* +0x03 */
	unsigned char hd;       /* +0x04 */
	char ac;                /* +0x05 */
	char movementmax;       /* +0x06 */
	char weaponimmune;      /* +0x07 (Added in 3.3: -1 silver, -2 bludgeon, >0 specific weapon) */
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
	char monname[40];       /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonRec2;

extern MonRec2 monster2[];
#define MON2 monster2
#define ITEM_ID      (*(short *)((char *)&item + 0x02))
#define ITEM_MAT     (*(short *)((char *)&item + 0x08))
#define ITEM_VSSMALL (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE (*(short *)((char *)&item + 0x48))
#define ITEM_HEAT    (*(short *)((char *)&item + 0x4A))
#define ITEM_COLD    (*(short *)((char *)&item + 0x4C))
#define ITEM_ELEC    (*(short *)((char *)&item + 0x4E))
#define ITEM_VSUNDEAD (*(short *)((char *)&item + 0x50))
#define ITEM_VSDD    (*(short *)((char *)&item + 0x52))
#define ITEM_VSEVIL  (*(short *)((char *)&item + 0x54))
#define ITEM_SP3     (*(short *)((char *)&item + 0x5A))
#define ITEM_SP4     (*(short *)((char *)&item + 0x5C))
#define ITEM_SP5     (*(short *)((char *)&item + 0x5E))

extern char enc2_group[8];
extern short actiontaken_33[8];
extern short reply_33, blankround_33, monsterturn_33, didattack_33;
extern char canundo_33, nummon_33, monsterup_33;
extern char partyattacked_33, nofumble_33;
extern short fumble_idx_33, numdropped_33;
extern short dropped_items_33[20];
extern PixPatHandle myPixPat;
extern Rect backrect;
#define actiontaken actiontaken_33
#define reply reply_33
#define blankround blankround_33
#define monsterturn monsterturn_33
#define didattack didattack_33
extern short tyme_yday;
extern short damage, specdamage;
extern char behind;
extern long templong;

extern void in(void);
extern void out(void);
extern void pict(short id, Rect r);
extern void DialogStr(short item, Str255 str);
extern void warn(short id);
extern void ploticon3(short id, Rect r);
extern void sound(short id);
extern void loaditem(short id);
extern void loadspell2(short id);
extern short toweap(short who);
extern void combatupdate2(short who);
extern short Rand(short max);
extern short savevs(short type, short who);
extern void showresults(short target, short type, short who);
extern void killbody(short who, short mode);
extern short unequip_check(short chare, short slot, short mode);
extern void dropitem(short chare, short id, short mode);

short actionpicker(void);
short attack(short chare, short mon);

/******************************** actionpicker (CODE 2 + 0x0004, 940B) ****************/
/* Complex encounter multi-action selection dialog (DLOG 148) */
short actionpicker(void)
{
	FILE *fp = NULL;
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
	/* Added in 3.3: custom PixPat background */
	BackPixPat(myPixPat);
	TextFont(font);
	ForeColor(blackColor);
	BackColor(whiteColor);
	MoveWindow(gGeneration, backrect.left + 407, backrect.top + 4, 0);
	ShowWindow(gGeneration);
	/* Added in 3.3: erase dialog rect with background pattern */
	EraseRect(&gGeneration->portRect);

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
	out();
	return reply;
}

/******************************** attack (CODE 2 + 0x03B0, 3440B) *********************/
/* Party character melee/weapon attack resolution against monster or character */
short attack(short chare, short mon)
{
	CharRecord character;
	MonRec2 monst;
	Boolean kill = 0;
	Boolean addcond;
	char cond_dur, cond_type;
	short att, specialdam;
	char t;
	Boolean success;

	character = c[chare];
	monst = MON2[mon - 10];

	SetPort(look);

	addcond = cond_dur = cond_type = 0;
	damage = success = att = specialdam = 0;
	didattack = partyattacked_33 = 1;
	canundo_33 = blankround = 0;

	reply = 0;
	for (t = 0; t <= charnum; t++) {
		if ((c[t].inbattle) && (!c[t].traiter))
			reply = 1;
	}
	if (!reply) {
		killmon = nummon_33;
		return 0;
	}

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
						return 0;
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
		/* Added in 3.3: weapon inflicts condition on hit */
		if (item.sp1 == -10) {
			if (item.sp2 == 1) {
				if (!savevs(ITEM_SP3, mon)) {
					addcond = 1;
					cond_dur = ITEM_SP5;
					cond_type = ITEM_SP3;
				}
			} else if (item.sp2 == 2) {
				if (Rand(100) <= ITEM_SP4) {
					addcond = 1;
					cond_dur = ITEM_SP5;
					cond_type = ITEM_SP3;
				}
			} else {
				addcond = 1;
				cond_dur = ITEM_SP5;
				cond_type = ITEM_SP3;
			}
		}
	}

moveon:
	att += (character.tohit + 20 * behind);
	if (character.condition[21]) att += 15;
	if (character.condition[6]) att -= 15;
	if (character.condition[4]) att += 5;
	if (character.condition[3]) att -= 5;
	att += Rand(character.ch + character.maglu);
	if (character.condition[2]) att -= character.condition[2];
	/* Changed in 3.3: fixed condition[36] (was condition[2] in 2.0.4) */
	if (character.condition[36]) att -= character.condition[36];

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
		if (monst.condition[37]) att += monst.condition[37];
		if (monst.condition[38]) att -= monst.condition[38];
		att -= tyme_yday / 120;
	} else {
		att += (3 * c[mon].ac - 2 * c[mon].condition[7]);
		if (c[mon].condition[6]) att += 15;
		if (c[mon].condition[4]) att -= 5;
		if (c[mon].condition[3]) att += 5;
		if (c[mon].condition[2]) att += c[mon].condition[2];
		/* Changed in 3.3: fixed c[mon].condition[37/38] */
		if (c[mon].condition[37]) att += c[mon].condition[37];
		if (c[mon].condition[38]) att -= c[mon].condition[38];
	}

	if (att < 5) att = 5;

	if ((Rand(100) <= att) || ((monst.condition[1]) && (mon > 9)) || ((c[mon].condition[1]) && (mon < 9)))
		success = 1;

	/* Added in 3.3: weapon fumble / drop check */
	if (!nofumble_33) {
		templong = Rand(1000);
		if ((templong > 50) && (templong < 60) && (c[chare].armor[2])) {
			for (fumble_idx_33 = 0; fumble_idx_33 <= c[chare].numitems; fumble_idx_33++) {
				if ((c[chare].armor[2] == c[chare].items[fumble_idx_33].id) &&
				    (unequip_check(chare, fumble_idx_33, 0))) {
					sound(149);
					sound(630);
					dropped_items_33[numdropped_33++] = c[chare].items[fumble_idx_33].id;
					dropitem(chare, c[chare].items[fumble_idx_33].id, 1);
					c[chare].weaponnum = 0;
					c[chare].armor[2] = 0;
					warn(72);
					success = 0;
					combatupdate2(charup);
					break;
				}
			}
		}
	}

	/* Changed in 3.3: unarmed level/8 can hit +N immune monsters */
	if ((mon > 9) && (monst.pad79 > 0)) {
		if ((success && (monst.pad79 > item.damage) && c[chare].armor[2]) ||
		    ((!c[chare].armor[2]) && (monst.pad79 > c[chare].level / 8))) {
			success = damage = 0;
			showresults(mon, -15, chare);
			return 0;
		}
	}

	/* Added in 3.3: silver / bludgeoning / specific weapon immunity */
	if ((mon > 9) && (monst.weaponimmune == -1) && success && (ITEM_MAT != -1) && c[chare].armor[2]) {
		success = damage = 0;
		showresults(mon, -50, chare);
		return 0;
	}
	if ((mon > 9) && (monst.weaponimmune == -2)) {
		if ((success && (ITEM_MAT != -2) && c[chare].armor[2]) || (!c[chare].armor[2])) {
			success = damage = 0;
			showresults(mon, -51, chare);
			return 0;
		}
	}
	if ((mon > 9) && (monst.weaponimmune != 0) && (monst.weaponimmune != -1) &&
	    (monst.weaponimmune != -2) && success && ((ITEM_ID - 1024) != monst.weaponimmune)) {
		success = damage = 0;
		showresults(mon, -45, chare);
		return 0;
	}

	if (item.sp1 == 120) success = 1;

	if (success) {
		if ((mon > 9) && (monst.condition[31]) && (Rand(100) < 34)) mon = chare;
		else if (mon < 9) {
			if ((c[mon].condition[31]) && (Rand(100) < 34)) mon = chare;
		}

		if (character.condition[21]) damage += 3;
		if (!character.armor[2]) {
			damage += Rand(character.f1ef);
		} else {
			if (mon > 9) {
				MON2[mon - 10].pad77 = 1;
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
			/* Added in 3.3: weapon condition-on-hit */
			if (addcond) {
				if (MON2[mon - 10].condition[cond_type] >= 0)
					MON2[mon - 10].condition[cond_type] += cond_dur;
				showresults(mon, -40, chare);
			}
			if (monst.condition[1]) damage = monst.stamina;
			MON2[mon - 10].pad77 = 1;
			MON2[mon - 10].stamina -= (damage + specialdam);
			if (MON2[mon - 10].stamina <= 0) {
				showresults(mon, 0, chare);
				killbody(mon, 0);
				monsterturn = 0;
				kill = 1;
			}
		} else {
			/* Added in 3.3: weapon condition-on-hit */
			if (addcond) {
				if (c[mon].condition[cond_type] >= 0)
					c[mon].condition[cond_type] += cond_dur;
				showresults(mon, -40, chare);
			}
			if (c[mon].condition[1]) damage = c[mon].stamina;
			c[mon].pad1a = 1;
			c[mon].stamina -= (damage + specialdam);
			if (c[mon].stamina <= 0) {
				if (c[mon].stamina > -10) c[mon].bleeding = 1;
				killbody(mon, 0);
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
