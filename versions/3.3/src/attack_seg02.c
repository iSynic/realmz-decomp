/* Realmz 3.3 -- attack_seg02.c */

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
#ifdef REALMZ_UNIFIED_BUILD
					dropitem(chare, c[chare].items[fumble_idx_33].id, fumble_idx_33, 1);
#else
					dropitem(chare, c[chare].items[fumble_idx_33].id, 1);
#endif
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
