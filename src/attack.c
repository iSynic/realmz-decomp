/* Realmz 5.1.5 -- attack.c */
/******************************** attack2 (CODE 9 + 0x0EE4, 9710B) ********************/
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
	short att, specialdam, tempage, didage;
	float tempfloat;
	Boolean success;

	if (chare < 6) character = c[chare];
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
		killmon = numenemy;
		return 0;
	}

trynewweapon:
	if (monst.weapon) {
		loaditem_515(monst.weapon);
		if (item.sp2 > 1100) {
			loadspell2(item.sp2);
			if (spellinfo[26] == 9) {
				if (mon >= 10) {
					if (MON2[mon - 10].items[0] == monst.weapon)
						MON2[mon - 10].weapon = monst.weapon = 0;
					else
						MON2[mon - 10].weapon = monst.weapon = MON2[mon - 10].items[0];
				} else {
					monst.weapon = 0;
				}
				goto trynewweapon;
			}
		}
		att += 5 * item.damage;
		if (item.sp1 == 121) att += 5 * item.damage;
		if (item.sp1 == 120) success = 1;
		/* Added in 3.3: monster weapon condition-on-hit */
		if (item.sp1 == -10) {
			if (item.sp2 == 1) {
				if (!savevs(ITEM_SP4, chare)) {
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

	att += (5 * monst.f00) + (5 * monst.damplus) + 20 * behind + 50;
	if (monst.condition[29]) att -= 10;
	if (monst.condition[27]) att -= 15;
	if (monst.condition[22]) att += 10;
	if (monst.condition[21]) att += 15;
	if (monst.condition[2]) att -= abs(monst.condition[2]);
	if (monst.condition[4]) att += 5;
	if (monst.condition[3]) att -= 5;
	if (monst.condition[6]) att -= 15;
	if (monst.condition[36]) att -= abs(monst.condition[36]);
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
		if (character.condition[27]) att += 15;
		if (character.condition[29]) att += 10;
		if (character.condition[3]) att += 5;
		if (character.condition[2]) att += abs(character.condition[2]);
		if (character.condition[37]) att += abs(character.condition[37]);
		if (character.condition[38]) att -= abs(character.condition[38]);
		att -= Rand(character.ch + character.maglu);
		att -= character.ac + 2 * abs(character.condition[7]);
		if ((monst.type[4]) && (character.condition[22])) att -= 10;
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
		if (MON2[chare - 10].condition[27]) att += 15;
		if (MON2[chare - 10].condition[29]) att += 10;
		if (MON2[chare - 10].condition[24]) att -= 10;
		if (MON2[chare - 10].condition[2]) att += abs(MON2[chare - 10].condition[2]);
		if (MON2[chare - 10].condition[37]) att += abs(MON2[chare - 10].condition[37]);
		if (MON2[chare - 10].condition[38]) att -= abs(MON2[chare - 10].condition[38]);
		att -= MON2[chare - 10].ac + 2 * abs(MON2[chare - 10].condition[7]);
		if ((monst.type[4]) && (MON2[chare - 10].condition[22])) att -= 10;
	}

	if (att < 10) att = 10;
	if (Rand(100) <= att) success = 1;

	/* Added in 3.3 / updated in 8.0.7: monster weapon fumble check scales with HD */
	if (allowfumble) {
		templong = Rand(600 + 50 * MON2[mon - 10].f00);
		if ((templong > 20) && (templong < 35) && (MON2[mon - 10].weapon)) {
			MON2[mon - 10].weapon = 0;
			combatupdate2(mon);
			sound(-10121);
			sound(-655);
			showresults(mon, -46, mon);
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
		showresults(mon, -45, chare);
		return 0;
	}
	/* Changed in 4.1.2: monster disarms itself when weapon fails -1/-2 immunity check */
	if (success && (chare > 9) && (MON2[chare - 10].weaponimmune == -1) &&
	    (ITEM_MAT != -1) && monst.weapon) {
		damage = 0;
		success = 0;
		showresults(mon, -50, chare);
		if (monst.weapon) {
			monst.weapon = 0;
			MON2[mon - 10].weapon = 0;
			combatupdate2(mon);
			showresults(mon, -52, mon);
			return 0;
		}
	}
	if (success && (chare > 9) && (MON2[chare - 10].weaponimmune == -2) &&
	    (ITEM_MAT != -2) && monst.weapon) {
		damage = 0;
		success = 0;
		showresults(mon, -51, chare);
		if (monst.weapon) {
			monst.weapon = 0;
			MON2[mon - 10].weapon = 0;
			combatupdate2(mon);
			showresults(mon, -52, mon);
			return 0;
		}
	}

	if ((chare < 9) && (c[chare].condition[31]) && (Rand(100) < 34) && (!MON2[mon - 10].weaponimmune))
		chare = mon;
	else if ((chare > 9) && (MON2[chare - 10].condition[31]) && (Rand(100) < 34) && (!MON2[mon - 10].weaponimmune))
		chare = mon;

	if ((chare < 9) && (character.condition[1])) {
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

				if ((ITEM_HEAT) && (!MON2[chare - 10].immune[1])) {
					specdamage = Rand(ITEM_HEAT);
					if (savevs(1, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[11]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -19, mon);
				}
				if ((ITEM_COLD) && (!MON2[chare - 10].immune[2])) {
					specdamage = Rand(ITEM_COLD);
					if (savevs(2, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[12]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -20, mon);
				}
				if ((ITEM_ELEC) && (!MON2[chare - 10].immune[3])) {
					specdamage = Rand(ITEM_ELEC);
					if (savevs(3, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[13]) specdamage /= 2;
					if (specdamage) specialdam += specdamage;
					if (specdamage) showresults(chare, -21, mon);
				}
				if ((ITEM_VSUNDEAD) && (MON2[chare - 10].type[1])) damage += Rand(ITEM_VSUNDEAD);
				if ((ITEM_VSDD) && (MON2[chare - 10].type[2])) damage += Rand(ITEM_VSDD);
				if ((ITEM_VSEVIL) && (MON2[chare - 10].type[4])) damage += Rand(ITEM_VSEVIL);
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
						if (c[chare].condition[0] < 30) c[chare].condition[0] += abs(specdamage);
						sound(630);
						showresults(chare, -33, mon);
					}
					break;
				case 2:
					if ((!savevs(5, chare)) && (character.condition[1] > -1)) {
						if (c[chare].condition[1] < 30) c[chare].condition[1] += abs(specdamage);
						sound(630);
						showresults(chare, -32, mon);
					}
					break;
				case 3:
					if ((!savevs(7, chare)) && (character.condition[3] > -1)) {
						if (c[chare].condition[3] < 30) c[chare].condition[3] += abs(specdamage);
						sound(630);
						showresults(chare, -31, mon);
					}
					break;
				case 4:
					if ((!savevs(5, chare)) && (character.condition[5] > -1)) {
						if (c[chare].condition[5] < 30) c[chare].condition[5] += abs(specdamage);
						sound(630);
						showresults(chare, -30, mon);
					}
					break;
				case 5:
					if ((!savevs(7, chare)) && (character.condition[6] > -1)) {
						if (c[chare].condition[6] < 30) c[chare].condition[6] += abs(specdamage);
						sound(630);
						showresults(chare, -29, mon);
					}
					break;
				case 6:
					if ((!savevs(4, chare)) && (character.condition[9] > -1)) {
						if (c[chare].condition[9] < 30) c[chare].condition[9] += abs(specdamage);
						sound(630);
						showresults(chare, -28, mon);
					}
					break;
				case 7:
					if ((!savevs(5, chare)) && (character.condition[29] > -1)) {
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
					if ((!savevs(4, chare)) && (character.condition[28] > -1)) {
						if (c[chare].condition[28] < 30) c[chare].condition[28] += abs(specdamage);
						sound(630);
						showresults(chare, -34, mon);
					}
					break;
				case 17:
					if (!savevs(7, chare)) {
						load_race_caste_515(c[chare].race, 0);
						showresults(chare, -48, mon);
						tempage = monst.attacks[attackloop][1] * monst.f00;
						tempfloat = (float)(*(short *)(&race_rec_515[0xC0])) * 0.01f;
						tempfloat *= tempage;
						tempage = (short)tempfloat;
						c[chare].age += tempage;
						characterl = c[chare];
						didage = age(c[chare].age, c[chare].race, c[chare].agegroup);
						c[chare] = characterl;
						if (didage != 0) {
							in();
							showageupdate(chare, c[chare].agegroup, 0);
							updatemain(1, -1);
							centerfield(screensize ? 7 : 5, screensize ? 6 : 5);
							combatupdate2(q[lightthresh]);
							updatecontrols();
						}
					}
					break;
				case 18:
					if (!savevs(7, chare)) {
						showresults(chare, -47, mon);
						c[chare].condition[27] = -1;
					}
					break;
				case 19:
					if (!savevs(7, chare)) {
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
					if ((!savevs(5, chare)) && (MON2[chare - 10].condition[1] > -1)) {
						MON2[chare - 10].condition[1] += abs(specdamage);
						sound(630);
						showresults(chare, -32, mon);
					}
					break;
				case 3:
					if ((!savevs(7, chare)) && (MON2[chare - 10].condition[3] > -1)) {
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
						if ((!monst.traiter) && (MON2[chare - 10].traiter)) numenemy--;
						if ((monst.traiter) && (!MON2[chare - 10].traiter)) numenemy++;
						MON2[chare - 10].traiter = monst.traiter;
						MON2[mon - 10].target = -1;
						showresults(chare, -26, mon);
						if (killmon >= numenemy) killbody(chare, 0);
					}
					break;
				case 11:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(1, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[11]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -19, mon);
					break;
				/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
				 * Realmz Castle PR #320: Apply cold, electrical, chemical, and mental
				 * protection before accumulating specialdam against monster targets.
				 */
				case 12:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(2, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[12]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -20, mon);
					break;
				case 13:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(3, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[13]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -21, mon);
					break;
				case 14:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(4, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[14]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -22, mon);
					break;
				case 15:
					specdamage = Rand(monst.attacks[attackloop][1]);
					if (savevs(5, chare)) specdamage /= 2;
					if (MON2[chare - 10].condition[15]) specdamage /= 2;
					specialdam += specdamage;
					if (specdamage) showresults(chare, -23, mon);
					break;
				/* *** END CHANGES *** */
				/* Added in 3.3: cases 16, 18, 19 */
				case 16:
					if ((!savevs(4, chare)) && (MON2[chare - 10].condition[28] > -1)) {
						MON2[chare - 10].condition[28] += abs(specdamage);
						sound(684);
						showresults(chare, -34, mon);
					}
					break;
				case 18:
					if (!savevs(7, chare)) {
						MON2[chare - 10].condition[27] = -1;
						showresults(chare, -47, mon);
					}
					break;
				case 19:
					if (!savevs(7, chare)) {
						MON2[chare - 10].condition[26] = 1;
						MON2[chare - 10].stamina = 0;
						showresults(chare, -49, mon);
						goto finish;
					}
					break;
				}
			}
		}

		if (damage < 0) damage = 0;

		if ((partycondition[2]) && (damage > 1) && (chare < 9)) {
			damage -= 5;
			if (damage < 1) damage = 1;
			sound(-694);
		}

		if (chare < 9) {
			/* Added in 3.3: weapon condition-on-hit */
			if (addcond) {
				if (c[chare].condition[cond_type - 20] >= 0)
					c[chare].condition[cond_type - 20] += cond_dur;
				showresults(chare, -40, mon);
			}
			/* Added in 5.1.5: track career damage taken and times hit */
			c[chare].stat_damtaken += (long)specialdam + (long)damage;
			c[chare].stat_timeshit++;
			c[chare].stamina -= specialdam;
			c[chare].stamina -= damage;
			if ((c[chare].stamina < 1) && (c[chare].stamina > -10)) c[chare].bleeding = 1;
			c[chare].beenattacked = 1;
		} else {
			/* Added in 3.3: weapon condition-on-hit */
			if (addcond) {
				if (MON2[chare - 10].condition[cond_type - 20] >= 0)
					MON2[chare - 10].condition[cond_type - 20] += cond_dur;
				showresults(chare, -40, mon);
			}
			MON2[chare - 10].pad77 = 1;
			MON2[chare - 10].stamina -= damage;
			MON2[chare - 10].stamina -= specialdam;
		}
		showresults(chare, 0, mon);
	} else {
missed:
		if (chare < 6) c[chare].stat_dodges++;
		specdamage = damage = 0;
		showresults(chare, -1, mon);
	}

finish:
	if (((chare < 9) && (c[chare].stamina <= 0)) || ((chare > 9) && (MON2[chare - 10].stamina <= 0))) {
		kill = 1;
		killbody(chare, 0);
	}
	return kill;
}
