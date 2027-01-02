/* Realmz 5.1.5 -- attack_seg02.c */

/******************************** attack (CODE 9 + 0x0004, 3808B) *********************/
/* Party character melee/weapon attack resolution against monster or character */
short attack(short chare, short mon)
{
	CharRecord character;
	MonRec2 monst;
	Boolean kill = 0;
	Boolean addcond;
	char cond_dur, cond_type;
	short att, specialdam;
	short equippedbonus, eqi, fumbleditem;
	char t;
	Boolean success;

	if (chare < 7) character = c[chare];
	if (mon > 9) monst = MON2[mon - 10];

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
		killmon = numenemy;
		return 0;
	}

	drawbody(chare, 1, 0);

	equippedbonus = 0;
	for (eqi = 0; (eqi < character.numitems) && (eqi < 30); eqi++) {
		if (character.items[eqi].equip) {
			loaditem_515(character.items[eqi].id);
			equippedbonus += item.damage;
		}
	}
	if (character.armor[2]) {
		loaditem_515(character.armor[2]);
		if (item.sp2 > 1100) {
			loadspell2(item.sp2);
			if (spellinfo[26] == 9) {
				if (character.condition[25]) {
					if (character.handtohand >= 8) return 0;
					if (toweap(chare)) {
						character = c[chare];
						loaditem_515(character.armor[2]);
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
		if (item.sp1 == 121) att += 5 * item.damage;
		/* Added in 3.3: weapon inflicts condition on hit */
		if (item.sp1 == -10) {
			if (item.sp2 == 1) {
				if (!savevs(ITEM_SP4, mon)) {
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
		loaditem_515(0);
	}

moveon:
	att += (character.tohit + 20 * behind + 50 + 5 * equippedbonus);
	if (character.condition[2]) att -= abs(character.condition[2]);
	if (character.condition[21]) att += 15;
	if (character.condition[6]) att -= 15;
	if (character.condition[29]) att -= 10;
	if (character.condition[27]) att -= 15;
	if (character.condition[4]) att += 5;
	if (character.condition[3]) att -= 5;
	if (character.condition[36]) att -= abs(character.condition[36]);
	if ((mon > 9) && (monst.type[4]) && (character.condition[22])) att += 10;
	att += Rand(character.ch + character.maglu);

	if (mon > 9) {
		for (t = 0; t < 8; t++) {
			if (monst.type[t]) {
				att += (5 * character.special[t]);
				damage += character.special[t];
			}
		}
	}

	/* Defense modifiers (updated in 4.1.2: -ac - 2*abs(cond[7]) + cond[27/29/24/22]) */
	if (mon > 9) {
		att -= monst.ac + 2 * abs(monst.condition[7]);
		if (monst.condition[29]) att += 10;
		if (monst.condition[27]) att += 15;
		if (monst.condition[6]) att += 15;
		if (monst.condition[4]) att -= 5;
		if (monst.condition[3]) att += 5;
		if (monst.condition[24]) att -= 10;
		if (monst.condition[2]) att += abs(monst.condition[2]);
		if (monst.condition[37]) att += abs(monst.condition[37]);
		if (monst.condition[38]) att -= abs(monst.condition[38]);
		if (monst.condition[22]) att -= 10;
		att -= tyme_yday / 120;
	} else {
		att -= c[mon].ac + 2 * abs(c[mon].condition[7]);
		if (c[mon].condition[29]) att += 10;
		if (c[mon].condition[27]) att += 15;
		if (c[mon].condition[6]) att += 15;
		if (c[mon].condition[4]) att -= 5;
		if (c[mon].condition[3]) att += 5;
		if (c[mon].condition[24]) att -= 10;
		if (c[mon].condition[2]) att += abs(c[mon].condition[2]);
		if (c[mon].condition[37]) att += abs(c[mon].condition[37]);
		if (c[mon].condition[38]) att -= abs(c[mon].condition[38]);
	}

	if (att < 5) att = 5;

	if ((Rand(100) <= att) || ((mon > 9) && (monst.condition[1])) || ((mon < 9) && (c[mon].condition[1])))
		success = 1;

	/* Added in 3.3 / updated in 8.0.7: weapon fumble / drop check scales with character level */
	if (allowfumble) {
		templong = Rand(1000 + 100 * c[chare].level);
		if ((templong > 50) && (templong < 60) && (c[chare].armor[2])) {
			for (fumble_idx_33 = 0; (fumble_idx_33 < c[chare].numitems) && (fumble_idx_33 < 30); fumble_idx_33++) {
				if (c[chare].armor[2] == c[chare].items[fumble_idx_33].id) {
					if (numdropped_33 >= 20) break;
					fumbleditem = c[chare].items[fumble_idx_33].id;
					if (unequip_check(chare, fumble_idx_33, 0)) {
						sound(-10121);
						sound(-10123);
						dropped_items_33[numdropped_33++] = fumbleditem;
						dropitem(chare, fumbleditem, fumble_idx_33, 1, FALSE);
						c[chare].weaponnum = 0;
						c[chare].armor[2] = 0;
						warn(114);
						success = 0;
						combatupdate2(chare);
						break;
					}
				}
			}
		}
	}

	/* Changed in 4.1.2: weapon immunity failures disable auto-combat via immune_fail */
	if ((mon > 9) && (monst.pad79 > 0)) {
		if ((success && (monst.pad79 > item.damage) && c[chare].armor[2]) ||
		    ((!c[chare].armor[2]) && (monst.pad79 > c[chare].level / 8))) {
			success = damage = 0;
			showresults(mon, -15, chare);
			goto immune_fail;
		}
	}

	/* Added in 3.3 / updated in 4.1.2: silver / bludgeoning / specific weapon immunity */
	if ((mon > 9) && (monst.weaponimmune == -1) && success && (ITEM_MAT != -1) && c[chare].armor[2]) {
		success = damage = 0;
		showresults(mon, -50, chare);
		goto immune_fail;
	}
	if ((mon > 9) && (monst.weaponimmune == -2) && success && (ITEM_MAT != -2) && c[chare].armor[2]) {
		success = damage = 0;
		showresults(mon, -51, chare);
		goto immune_fail;
	}
	if ((mon > 9) && (monst.weaponimmune != 0) && (monst.weaponimmune != -1) &&
	    (monst.weaponimmune != -2) && success && ((ITEM_ID - 1024) != monst.weaponimmune)) {
		success = damage = 0;
		showresults(mon, -45, chare);
		goto immune_fail;
	}

	if (item.sp1 == 120) success = 1;

	if (success) {
		if ((mon > 9) && (monst.condition[31]) && (Rand(100) < 34)) mon = chare;
		else if (mon < 9) {
			if ((c[mon].condition[31]) && (Rand(100) < 34)) mon = chare;
		}

		if (character.condition[21]) damage += 3;
		if (!character.armor[2]) {
			damage += Rand(character.handtohand);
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
				if ((ITEM_VSDD) && (monst.type[2])) damage += Rand(ITEM_VSDD);
				if ((ITEM_VSEVIL) && (monst.type[4])) damage += Rand(ITEM_VSEVIL);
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

		if (Rand(100) <= character.spec[0]) {
			damage *= 3;
			behind = -1;
		}
		if (Rand(100) <= character.spec[3]) {
			damage *= 2;
			behind = -2;
		}
		if (damage < 0) damage = 0;

		if (mon > 9) {
			/* Added in 3.3: weapon condition-on-hit */
			if (addcond) {
				if (MON2[mon - 10].condition[cond_type - 20] >= 0)
					MON2[mon - 10].condition[cond_type - 20] += cond_dur;
				showresults(mon, -40, chare);
			}
			if (monst.condition[1]) damage = monst.stamina;
			MON2[mon - 10].pad77 = 1;
			MON2[mon - 10].stamina -= (damage + specialdam);
			c[chare].stat_damdealt += (long)(damage + specialdam);
			c[chare].stat_hits++;
			if (MON2[mon - 10].stamina <= 0) {
				showresults(mon, 0, chare);
				c[chare].stat_kills++;
				killbody(mon, 0);
				monsterturn = 0;
				kill = 1;
			}
		} else {
			/* Added in 3.3: weapon condition-on-hit */
			if (addcond) {
				if (c[mon].condition[cond_type - 20] >= 0)
					c[mon].condition[cond_type - 20] += cond_dur;
				showresults(mon, -40, chare);
			}
			if (c[mon].condition[1]) damage = c[mon].stamina;
			c[mon].beenattacked = 1;
			c[mon].stamina -= (damage + specialdam);
			c[mon].stat_damtaken += (long)(damage + specialdam);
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
		c[chare].stat_misses++;
	}
	return kill;

immune_fail:
	if (c[chare].condition[25] == 1) {
		combat_flag_auto = 0;
		c[chare].condition[25] = 0;
	}
	ploticon3(129, (**campbut).contrlRect);
	sound(141);
	combatupdate2(chare);
	if (autocombat[chare]) {
		theControl = autoctrl[chare];
	}
	checkcomputer();
	return 0;
}
