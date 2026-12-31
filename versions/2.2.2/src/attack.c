/* Realmz 2.0.4 -- attack.c */

/******************************** attack (CODE 2 + 0x039E, 2520B) *********************/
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
	canundo_204 = blankround = 0;

	reply = 0;
	for (t = 0; t <= charnum; t++) {
		if ((c[t].inbattle) && (!c[t].traiter))
			reply = 1;
	}
	if (!reply) {
		killmon = nummon_204;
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
		if (monst.condition[37]) att += monst.condition[37];
		if (monst.condition[38]) att -= monst.condition[38];
		att -= tyme_yday / 120;
	} else {
		att += (3 * c[mon].ac - 2 * c[mon].condition[7]);
		if (c[mon].condition[6]) att += 15;
		if (c[mon].condition[4]) att -= 5;
		if (c[mon].condition[3]) att += 5;
		if (c[mon].condition[2]) att += c[mon].condition[2];
		if (monst.condition[37]) att += monst.condition[37];
		if (monst.condition[38]) att -= monst.condition[38];
	}

	if (att < 5) att = 5;

	if ((Rand(100) <= att) || ((monst.condition[1]) && (mon > 9)) || ((c[mon].condition[1]) && (mon < 9)))
		success = 1;

	if ((mon > 9) && (monst.pad79 > 0)) {
		if ((success && (monst.pad79 > item.damage) && c[chare].armor[2]) || ((!c[chare].armor[2]) && (monst.pad79 > 0))) {
			success = damage = 0;
			showresults(mon, -15, chare);
			return 0;
		}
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

/******************************** attack2 (CODE 2 + 0x0D76, 6996B) ********************/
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

	canundo_204 = blankround = 0;
	specialdam = specdamage = damage = success = att = kill = 0;
	didattack = 1;

	reply = 0;
	for (t = 0; t <= charnum; t++) {
		if ((c[t].inbattle) && (!c[t].traiter))
			reply = 1;
	}
	if (!reply) {
		killmon = nummon_204;
		return 0;
	}

trynewweapon:
	if (monst.weapon) {
		loaditem(monst.weapon);
		if (item.sp2) {
			loadspell2(item.sp2);
			if (spellinfo[14] == 9) {
				MON2[monsterup_204].weapon = monst.weapon = MON2[monsterup_204].items[0];
				goto trynewweapon;
			}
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
		if (character.condition[33]) att += character.condition[37];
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

	if ((chare < 9) && (c[chare].condition[31]) && (Rand(100) < 34)) chare = mon;
	else if ((chare > 9) && (MON2[chare - 10].condition[31]) && (Rand(100) < 34)) chare = mon;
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
						c[chare].condition[0] += specdamage;
						sound(630);
						showresults(chare, -33, mon);
					}
					break;
				case 2:
					if ((!savevs(4, chare)) && (character.condition[1] > -1)) {
						c[chare].condition[1] += specdamage;
						sound(630);
						showresults(chare, -32, mon);
					}
					break;
				case 3:
					if ((!savevs(6, chare)) && (character.condition[3] > -1)) {
						c[chare].condition[3] += specdamage;
						sound(630);
						showresults(chare, -31, mon);
					}
					break;
				case 4:
					if ((!savevs(5, chare)) && (character.condition[5] > -1)) {
						c[chare].condition[5] += specdamage;
						sound(630);
						showresults(chare, -30, mon);
					}
					break;
				case 5:
					if ((!savevs(7, chare)) && (character.condition[6] > -1)) {
						c[chare].condition[6] += specdamage;
						sound(630);
						showresults(chare, -29, mon);
					}
					break;
				case 6:
					if ((!savevs(4, chare)) && (character.condition[9] > -1)) {
						c[chare].condition[9] += specdamage;
						sound(630);
						showresults(chare, -28, mon);
					}
					break;
				case 7:
					if ((!savevs(5, chare)) && (character.condition[29] > -1)) {
						c[chare].condition[29] += specdamage;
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
				}
			} else {
				switch (t) {
				case 1:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[0] > -1)) {
						MON2[chare - 10].condition[0] += specdamage;
						sound(630);
						showresults(chare, -33, mon);
					}
					break;
				case 2:
					if ((!savevs(4, chare)) && (MON2[chare - 10].condition[1] > -1)) {
						MON2[chare - 10].condition[1] += specdamage;
						sound(630);
						showresults(chare, -32, mon);
					}
					break;
				case 3:
					if ((!savevs(6, chare)) && (MON2[chare - 10].condition[3] > -1)) {
						MON2[chare - 10].condition[3] += specdamage;
						sound(630);
						showresults(chare, -31, mon);
					}
					break;
				case 4:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[5] > -1)) {
						MON2[chare - 10].condition[5] += specdamage;
						sound(630);
						showresults(chare, -30, mon);
					}
					break;
				case 5:
					if ((!savevs(7, chare)) && (MON2[chare - 10].condition[6] > -1)) {
						MON2[chare - 10].condition[6] += specdamage;
						sound(630);
						showresults(chare, -29, mon);
					}
					break;
				case 6:
					if ((!savevs(4, chare)) && (MON2[chare - 10].condition[9] > -1)) {
						MON2[chare - 10].condition[9] += specdamage;
						sound(630);
						showresults(chare, -28, mon);
					}
					break;
				case 7:
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[29] > -1)) {
						MON2[chare - 10].condition[29] += specdamage;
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
