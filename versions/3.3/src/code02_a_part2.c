/*
 * Realmz 3.3 -- CODE 2 part A2 (0xA0021120..0xA0023729) decompilation target.
 *
 * attack2, bodyfield, bodyground.
 */

#include "realmz_globals.h"

/* 210-byte monster record with exact CODE 2 field offsets */
typedef struct {
	unsigned char f00;      /* +0x00 */
	char pad0_1;            /* +0x01 */
	char pad0_2;            /* +0x02 */
	unsigned char pict;     /* +0x03 */
	unsigned char hd;       /* +0x04 */
	char ac;                /* +0x05 */
	char movementmax;       /* +0x06 */
	char weaponimmune;      /* +0x07 */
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

#define CHAR_EXP(idx) (*(long *)((char *)&c[idx] + 0x44))

extern short reply_33, incombat_33, blankround_33, didattack_33;
extern char canundo_33, nummon_33, monsterup_33;
extern char partyattacked_33, nofumble_33;
extern short charunder_33[10];
extern short tyme_yday;
extern short damage, specdamage;
extern char behind;
extern char numenemy, attackloop;
extern long templong;
#define reply reply_33
#define incombat incombat_33
#define blankround blankround_33
#define didattack didattack_33

extern void sound(short id);
extern void loaditem(short id);
extern void fastplot(short tile, Rect r, short a, short b, short c_arg);
extern void loadspell2(short id);
extern void combatupdate2(short who);
extern short Rand(short max);
extern short savevs(short type, short who);
extern void showresults(short target, short type, short who);
extern void killbody(short who, short mode);
extern void drawbody(short who, short a, short b);
extern short randrange(short lo, short hi);
extern short monhasatt(short mon, short attid);

short attack2();
short bodyfield(short mon);
short bodyground();

/******************************** attack2 (CODE 2 + 0x1120, 9022B) ********************/
/* Monster melee/weapon/special attack resolution against character or monster */
short attack2(mon, chare, attacknum)
char mon;
char chare;
char attacknum;
{
	CharRecord character;
	MonRec2 monst;
	Boolean addcond;
	char cond_dur, cond_type;
	Boolean kill;
	char t;
	short att, specialdam;
	Boolean success;

	character = c[chare];
	monst = MON2[mon - 10];

	SetPort(look);

	addcond = cond_dur = cond_type = kill = 0;
	specialdam = specdamage = damage = success = att = 0;
	canundo_33 = blankround = 0;
	didattack = partyattacked_33 = 1;

	reply = 0;
	for (t = 0; t <= charnum; t++) {
		if ((c[t].inbattle) && (!c[t].traiter))
			reply = 1;
	}
	if (!reply) {
		killmon = nummon_33;
		return 0;
	}

trynewweapon:
	if (monst.weapon) {
		loaditem(monst.weapon);
		if (item.sp2) {
			loadspell2(item.sp2);
			if (spellinfo[14] == 9) {
				MON2[monsterup_33].weapon = monst.weapon = MON2[monsterup_33].items[0];
				goto trynewweapon;
			}
		}
		att += 5 * item.damage;
		if (item.sp1 == 121) att += 5 * item.damage;
		if (item.sp1 == 120) success = 1;
		/* Added in 3.3: monster weapon condition-on-hit */
		if (item.sp1 == -10) {
			if (item.sp2 == 1) {
				if (!savevs(ITEM_SP3, chare)) {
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
	} else {
		ITEM_MAT = 0;
	}

	att += (5 * monst.f00) + (5 * monst.damplus) + 20 * behind;
	if (monst.condition[4]) att += 5;
	if (monst.condition[3]) att -= 5;
	if (monst.condition[6]) att -= 15;
	if (monst.condition[36]) att -= monst.condition[36];
	att += tyme_yday / 70;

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
		if (character.condition[37]) att += character.condition[37];
		if (character.condition[38]) att -= character.condition[38];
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
		if (MON2[chare - 10].condition[37]) att += MON2[chare - 10].condition[37];
		if (MON2[chare - 10].condition[38]) att -= MON2[chare - 10].condition[38];
		att += (3 * MON2[chare - 10].ac - 2 * MON2[chare - 10].condition[7]);
		if (((monst.type[4]) || (monst.type[5])) && (MON2[chare - 10].condition[22])) att -= 10;
	}

	if (att < 5) att = 5;
	if (Rand(100) <= att) success = 1;

	/* Added in 3.3: monster weapon fumble check */
	if (!nofumble_33) {
		templong = Rand(1000);
		if ((templong > 20) && (templong < 35) && (MON2[mon - 10].weapon)) {
			MON2[mon - 10].weapon = 0;
			sound(149);
			sound(630);
			combatupdate2(charup);
			showresults(chare, -46, mon);
			success = 0;
		}
	}

	/* Added in 3.3: monster-vs-monster weapon immunity checks */
	if (success && (chare > 9) &&
	    (MON2[chare - 10].weaponimmune != 0) &&
	    (MON2[chare - 10].weaponimmune != -1) &&
	    (MON2[chare - 10].weaponimmune != -2) &&
	    ((ITEM_ID - 1024) != MON2[chare - 10].weaponimmune)) {
		damage = 0;
		showresults(chare, -45, mon);
		return 0;
	}
	if (success && (chare > 9) && (MON2[chare - 10].weaponimmune == -1) &&
	    (((ITEM_MAT != -1) && monst.weapon) || ((!monst.weapon) && monhasatt(mon, 33)))) {
		damage = 0;
		showresults(chare, -50, mon);
		return 0;
	}
	if (success && (chare > 9) && (MON2[chare - 10].weaponimmune == -2) &&
	    (((ITEM_MAT != -2) && monst.weapon) ||
	     ((!monst.weapon) && (!monhasatt(mon, 33)) && (monst.attacks[attackloop][2] != 40)))) {
		damage = 0;
		showresults(chare, -51, mon);
		return 0;
	}

	if ((chare < 9) && (c[chare].condition[31]) && (Rand(100) < 34) && (!MON2[mon - 10].weaponimmune))
		chare = mon;
	else if ((chare > 9) && (MON2[chare - 10].condition[31]) && (Rand(100) < 34) && (!MON2[mon - 10].weaponimmune))
		chare = mon;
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
			if (monst.attacks[attacknum][0])
				damage += randrange(monst.attacks[attacknum][0], monst.attacks[attacknum][1]);
			else
				damage += randrange(monst.attacks[0][0], monst.attacks[0][1]);
		} else {
			damage += item.damage;
			if (chare > 9) {
				MON2[chare - 10].pad77 = 1;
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
						c[chare].condition[0] += abs(specdamage);
						if (c[chare].condition[0] < 30) c[chare].condition[0] += abs(specdamage);
						sound(630);
						showresults(chare, -33, mon);
					}
					break;
				case 2:
					if ((!savevs(4, chare)) && (character.condition[1] > -1)) {
						c[chare].condition[1] += abs(specdamage);
						if (c[chare].condition[1] < 30) c[chare].condition[1] += abs(specdamage);
						sound(630);
						showresults(chare, -32, mon);
					}
					break;
				case 3:
					if ((!savevs(6, chare)) && (character.condition[3] > -1)) {
						c[chare].condition[3] += abs(specdamage);
						if (c[chare].condition[3] < 30) c[chare].condition[3] += abs(specdamage);
						sound(630);
						showresults(chare, -31, mon);
					}
					break;
				case 4:
					if ((!savevs(5, chare)) && (character.condition[5] > -1)) {
						c[chare].condition[5] += abs(specdamage);
						if (c[chare].condition[5] < 30) c[chare].condition[5] += abs(specdamage);
						sound(630);
						showresults(chare, -30, mon);
					}
					break;
				case 5:
					if ((!savevs(7, chare)) && (character.condition[6] > -1)) {
						c[chare].condition[6] += abs(specdamage);
						if (c[chare].condition[6] < 30) c[chare].condition[6] += abs(specdamage);
						sound(630);
						showresults(chare, -29, mon);
					}
					break;
				case 6:
					if ((!savevs(4, chare)) && (character.condition[9] > -1)) {
						c[chare].condition[9] += abs(specdamage);
						if (c[chare].condition[9] < 30) c[chare].condition[9] += abs(specdamage);
						sound(630);
						showresults(chare, -28, mon);
					}
					break;
				case 7:
					if ((!savevs(5, chare)) && (character.condition[29] > -1)) {
						c[chare].condition[29] += abs(specdamage);
						if (c[chare].condition[29] < 30) c[chare].condition[29] += abs(specdamage);
						sound(630);
						showresults(chare, -27, mon);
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
							showresults(chare, -26, mon);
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
				/* Added in 3.3: cases 16..19 */
				case 16:
					if ((!savevs(5, chare)) && (character.condition[28] > -1)) {
						c[chare].condition[28] += abs(specdamage);
						if (c[chare].condition[28] < 30) c[chare].condition[28] += abs(specdamage);
						sound(630);
						showresults(chare, -34, mon);
					}
					break;
				case 17:
					if (!savevs(5, chare)) {
						showresults(chare, -48, mon);
						c[chare].age += (Rand(5) * 30);
					}
					break;
				case 18:
					if (!savevs(5, chare)) {
						showresults(chare, -47, mon);
						c[chare].condition[27] = -1;
					}
					break;
				case 19:
					if (!savevs(5, chare)) {
						c[chare].stamina = 0;
						c[chare].condition[26] = -1;
						showresults(chare, -49, mon);
						goto finish;
					}
					break;
				}
			} else {
				/* Added in 3.3: high movement/HD check */
				if (MON2[chare - 10].movementmax > 100) goto missed;
				switch (t) {
				case 1:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[0] > -1)) {
						MON2[chare - 10].condition[0] += abs(specdamage);
						sound(630);
						showresults(chare, -33, mon);
					}
					break;
				case 2:
					if ((!savevs(4, chare)) && (MON2[chare - 10].condition[1] > -1)) {
						MON2[chare - 10].condition[1] += abs(specdamage);
						sound(630);
						showresults(chare, -32, mon);
					}
					break;
				case 3:
					if ((!savevs(6, chare)) && (MON2[chare - 10].condition[3] > -1)) {
						MON2[chare - 10].condition[3] += abs(specdamage);
						sound(630);
						showresults(chare, -31, mon);
					}
					break;
				case 4:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[5] > -1)) {
						MON2[chare - 10].condition[5] += abs(specdamage);
						sound(630);
						showresults(chare, -30, mon);
					}
					break;
				case 5:
					if ((!savevs(7, chare)) && (MON2[chare - 10].condition[6] > -1)) {
						MON2[chare - 10].condition[6] += abs(specdamage);
						sound(630);
						showresults(chare, -29, mon);
					}
					break;
				case 6:
					if ((!savevs(4, chare)) && (MON2[chare - 10].condition[9] > -1)) {
						MON2[chare - 10].condition[9] += abs(specdamage);
						sound(630);
						showresults(chare, -28, mon);
					}
					break;
				case 7:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[29] > -1)) {
						MON2[chare - 10].condition[29] += abs(specdamage);
						sound(630);
						showresults(chare, -27, mon);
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
						showresults(chare, -26, mon);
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
				/* Added in 3.3: cases 16, 18, 19 */
				case 16:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[28] > -1)) {
						MON2[chare - 10].condition[28] += abs(specdamage);
						sound(630);
						showresults(chare, -34, mon);
					}
					break;
				case 18:
					if (!savevs(5, chare)) {
						MON2[chare - 10].condition[27] = -1;
						showresults(chare, -47, mon);
					}
					break;
				case 19:
					if (!savevs(5, chare)) {
						MON2[chare - 10].condition[26] = 1;
						MON2[chare - 10].stamina = 0;
						showresults(chare, -48, mon);
						goto finish;
					}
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
			/* Added in 3.3: weapon condition-on-hit */
			if (addcond) {
				if (c[chare].condition[cond_type] >= 0)
					c[chare].condition[cond_type] += cond_dur;
				showresults(chare, -40, mon);
			}
			c[chare].stamina -= specialdam;
			c[chare].stamina -= damage;
			if ((c[chare].stamina < 1) && (c[chare].stamina > -10)) c[chare].bleeding = 1;
			c[chare].pad1a = 1;
		} else {
			/* Added in 3.3: weapon condition-on-hit */
			if (addcond) {
				if (MON2[chare - 10].condition[cond_type] >= 0)
					MON2[chare - 10].condition[cond_type] += cond_dur;
				showresults(chare, -40, mon);
			}
			MON2[chare - 10].pad77 = 1;
			MON2[chare - 10].stamina -= damage;
			MON2[chare - 10].stamina -= specialdam;
		}
		showresults(chare, 0, mon);
	} else {
missed:
		specdamage = damage = 0;
		showresults(chare, -1, mon);
	}

finish:
	if (((c[chare].stamina <= 0) && (chare < 9)) || ((MON2[chare - 10].stamina <= 0) && (chare > 9))) {
		kill = 1;
		killbody(chare, 0);
	}
	return kill;
}

/******************************** bodyfield (CODE 2 + 0x345E, 370B) *******************/
/* Changed in 3.3: unrolled by monster size; character underneath moved to short array */
short bodyfield(short mon)
{
	if (mon > 9) {
		mon -= 10;
		if (MON2[mon].size == 3)
			field[monpos[mon][0] + fieldx - 1][monpos[mon][1] + fieldy - 1] = MON2[mon].underneath[0][0];
		if (MON2[mon].size > 1)
			field[monpos[mon][0] + fieldx - 1][monpos[mon][1] + fieldy] = MON2[mon].underneath[0][1];
		if ((MON2[mon].size == 3) || (MON2[mon].size == 1))
			field[monpos[mon][0] + fieldx][monpos[mon][1] + fieldy - 1] = MON2[mon].underneath[1][0];
		field[monpos[mon][0] + fieldx][monpos[mon][1] + fieldy] = MON2[mon].underneath[1][1];
	} else {
		field[pos[mon][0] + fieldx][pos[mon][1] + fieldy] = charunder_33[mon];
	}
	return 0;
}

/******************************** bodyground (CODE 2 + 0x35D0, 346B) ******************/
/* Redraws underlying ground tile(s) beneath a character or monster */
short bodyground(body, where)
char body;
char where;
{
	char x, y;
	short t, tt;
	Rect groundrect;

	if (!incombat) return 0;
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
					fastplot(MON2[body].underneath[t][tt], groundrect, 0, where, 0);
				}
			}
		}
	} else {
		groundrect.top = 32 * pos[body][1];
		groundrect.left = 32 * pos[body][0];
		groundrect.right = groundrect.left + 32;
		groundrect.bottom = groundrect.top + 32;
		/* Changed in 3.3: uses short charunder_33[body] and 5-arg fastplot */
		fastplot(charunder_33[body], groundrect, 0, where, 0);
	}
	return 0;
}
