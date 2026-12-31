/* Realmz 4.1.2 -- resolvespell.c */
/****************************** resolvespell (CODE 8 + 0x579A, 4624B) ************************/
/* Resolve active spell effects (light, buffs, phase, summon, damage, conditions) on targets. */
short resolvespell(void)
{
	MonsterRecord monst;
	float fmult;
	char misslecount = 1;
	register char doesresist = 0;
	register unsigned char special;
	char spellclass, damagetype;
	short i;
	char *attr;

	duration = 0;
	damage = 0;
	adjdam = 0;
	special = abs((unsigned char)spellinfo[25]);
	damagetype = abs(spellinfo[26]);
	spellclass = spellinfo[27];
	duration = randrange(spellinfo[15], spellinfo[16]);

	/* Added in 3.3: remember last cast spell per character */
	if (incombat && q[lightthresh] < 9) {
		lastspell[charup].castcaste = castcaste;
		lastspell[charup].castlevel = castlevel;
		lastspell[charup].castnum = castnum;
		lastspell[charup].powerlevel = powerlevel;
	} else if (!incamp) {
		lastspell[charselectnew].castcaste = castcaste;
		lastspell[charselectnew].castlevel = castlevel;
		lastspell[charselectnew].castnum = castnum;
		lastspell[charselectnew].powerlevel = powerlevel;
	}

	if (spellinfo[17]) {
		for (i = 0; i < powerlevel; i++) {
			duration += randrange(spellinfo[17], spellinfo[18]);
		}
	}
	damage = randrange(spellinfo[11], spellinfo[12]);
	if (spellinfo[13]) {
		for (i = 0; i < powerlevel; i++) {
			damage += randrange(spellinfo[13], spellinfo[14]);
		}
	}
	adjdam = damage;

	/* Added in 3.3: special 48 identifies all items of targeted party members */
	if (special == 48) {
		sound(spellinfo[22] + 600);
		for (i = 0; i <= charnum; i++) {
			if (track[i]) {
				for (tt = 0; tt <= c[i].numitems; tt++) {
					c[i].items[tt].ident = 1;
				}
			}
		}
	}

	if (spellinfo[23] == 7) {
		if (special == 50) {
			sound(spellinfo[22] + 600);
			if (powerlevel * 30 > partycondition[0]) {
				partycondition[0] = powerlevel * 30 - 1;
				if (thePort == mainwin || thePort == look) {
					RGBBackColor(&greycolor);
					buttonrect = (**torch).contrlRect;
					downbutton(1);
					InsetRect(&buttonrect, 1, 1);
					EraseRect(&buttonrect);
					InsetRect(&buttonrect, -1, -1);
					updatetorch();
				}
				loaddark(powerlevel);
				if (FrontWindow() == look) centerpict(0);
			}
			inspell = 0;
			if (thePort == mainwin && checkforitem(805, 0, -1)) upbutton(1);
		} else {
			if (duration > partycondition[special]) partycondition[special] = duration;
			inspell = 0;
			if (special == 4 && indung) {
				warn(96);
				drawmap(0);
			}
		}
		return 0;
	}
	if (special == 66) {
		if (!spellinfo[24]) spellinfo[24] = Rand(7);
		for (i = 0; i <= charnum; i++) {
			if (track[i]) {
				attr = &c[i].st;
				attr += (spellinfo[24] - 1);
				/* Changed in 3.3: cap stat at 25, add tohit & con save bonuses */
				if (*attr < 25) {
					*attr += 1;
					switch (spellinfo[24]) {
						case 1:
							if (c[i].st > 15 && c[i].st < 18) {
								c[i].damage++;
								c[i].tohit += 5;
							} else if (c[i].caste == 1 || c[i].caste == 3 || (c[i].caste == 4 && c[i].st > 15)) {
								c[i].damage++;
								c[i].tohit += 5;
							}
							break;
						case 2:
							if (c[i].in > 15) c[i].magres++;
							break;
						case 3:
							if (c[i].wi > 15) c[i].magres++;
							break;
						case 4:
							/* Changed in 4.1.2: ascending AC (+2 per agility > 14) */
							if (c[i].de > 14) c[i].ac += 2;
							break;
						case 5:
							if (c[i].co > 18) {
								for (tt = 0; tt < 8; tt++) c[i].save[tt] += 5;
							}
							break;
					}
				} else {
					warn(111);
				}
			}
		}
	}
	if (special == 57) {
		adjdam = damage = -damage;
		special = 0;
	}
	if (special == 56) {
		if (canundo) {
			showresults(charup, special, q[lightthresh]);
			sound(699);
			spelleffect(charup, 0);
			bodyground(charup, 0);
			bodyfield(charup);
			pos[charup][0] = target[0][0] - fieldx;
			pos[charup][1] = target[0][1] - fieldy;
			centerfield(pos[charup][0], pos[charup][1]);
			temp = field[pos[charup][0] + fieldx][pos[charup][1] + fieldy];
			char_ground[charup] = temp;
			/* Changed in 3.3: telefrag if destination tile is solid */
			if (!checksolid(temp) && temp > 60) {
				field[pos[charup][0] + fieldx][pos[charup][1] + fieldy] = charup;
				sound(658);
				spelleffect(charup, 0);
				if (spellinfo[24]) lightthresh--;
				c[charup].pad1a = 1;
			} else {
				field[pos[charup][0] + fieldx][pos[charup][1] + fieldy] = charup;
				sound(658);
				spelleffect(charup, 0);
				warn(112);
				c[charup].stamina = -10;
				killbody(charup, 0);
			}
			return 0;
		} else {
			warn(87);
			return 0;
		}
	}
	if (special == 58) {
		/* Changed in 3.3: summon monster cap raised to 100 */
		if (nummon >= 100) {
			cleartarget();
			targetnum = 0;
			loop = 6;
			flashmessage((StringPtr)"\pSorry, this battle has reached it's limit of monsters.", 50, 100, 0, 6000);
			inspell = 0;
			combatupdate2(charup);
			return 0;
		} else {
			spelllist(0, special);
			return 0;
		}
	}
	if (spellinfo[23] == 9) {
		if (incombat) {
			flashmessage((StringPtr)"\pThis spell affects all those friendly to the caster.", 305, 322, -1, 6001);
			delay(60);
		}
	} else if (spellinfo[23] == 10 && incombat) {
		flashmessage((StringPtr)"\pThis spell affects all enemies of the caster.", 305, 322, -1, 6001);
		delay(60);
	}
	/* Changed in 3.3: target array expanded from 60 to 110 */
	for (i = 0; i < 110; i++) {
		if (track[i] > 0) {
doagain:
			damage = adjdam;
#ifdef REALMZ_UNIFIED_BUILD
			monst = ((MonsterRecord *)monster)[i - 10];
#else
			monst = monster[i - 10];
#endif
			if (i < 9) {
				if (i != q[lightthresh] && c[i].spellpointsmax && c[i].condition[35] && incombat && q[lightthresh] > 9) {
					c[i].spellpoints += curControlValue;
				}
			} else {
				if (i != q[lightthresh] && monster[i - 10].pad64[0] && monster[i - 10].condition[35] && incombat && q[lightthresh] < 9) {
					monster[i - 10].pad64[0] += curControlValue;
				}
			}
			doesresist = resist(i);
			/* Added in 4.1.2: skip if collide_idx already resolved this spellfield */
			if (collide_idx && collide_skip[collide_idx]) goto out;
			if (!doesresist || !incombat) {
				if (i < 9) {
					if (damagetype < 8 && damagetype) {
						if (savevs(damagetype, i) && spellinfo[8] < 2) {
							if (damage) {
								damage /= 2;
							} else {
								showresults(i, -24, q[lightthresh]);
								goto out;
							}
						}
						if (damage && c[i].condition[damagetype + 10]) damage /= 2;
						/* Added in 4.1.2: mark spellfield collision resolved */
						collide_skip[collide_idx] = 1;
					}
				} else if (damagetype < 8 && damagetype) {
					if (savevs(damagetype, i)) {
						if (damage) {
							damage /= 2;
						} else {
							showresults(i, -24, q[lightthresh]);
							goto out;
						}
					}
					if (damage && monst.condition[damagetype + 10]) damage /= 2;
					/* Added in 4.1.2: mark spellfield collision resolved */
					collide_skip[collide_idx] = 1;
					if (monst.immune[spellclass] && spellclass < 6) {
						damage = 0;
						showresults(i, -4, q[lightthresh]);
						continue;
					}
					/* Added in 3.3: negative monster save amplifies spell damage */
					if (damagetype && monst.save[damagetype - 1] < 0) {
						temp = abs(monst.save[damagetype - 1]);
						fmult = (float)temp / 100.0 + 1.0;
						damage = (short)(damage * fmult);
					}
				}
				if (special < 41 && special) {
					if (special == 28) adjdam = damage = duration;
					if (i > 9) {
						if (abs(monster[i - 10].condition[special - 1] + duration) < 125 && monster[i - 10].condition[special - 1] > -1) {
							monster[i - 10].condition[special - 1] += duration;
						}
					} else {
						if (c[i].condition[special - 1] + duration < 125 && c[i].condition[special - 1] > -1) {
							c[i].condition[special - 1] += duration;
						}
					}
				} else if (special > 99) {
					if (i > 9) monster[i - 10].condition[special - 101] = 0;
					else c[i].condition[special - 101] = 0;
				}
				if (spelllist(i, special)) {
					if (!adjdam && special) {
						sound(spellinfo[22] + 600);
						showresults(i, abs(special), q[lightthresh]);
						spelleffect(i, 0);
					}
				}
				if (special == 49) adjdam = damage;
				if (adjdam && !damage && special != 60 && special != 59) damage = 1;
				if (i < 9 && adjdam && c[i].stamina > -10) {
					sound(spellinfo[22] + 600);
					if (damage < 0) {
						heal(i, abs(damage), 0);
					} else {
						if (c[i].stamina < 0 && damage > 0) continue;
						c[i].stamina -= damage;
						select[i] = -1;
						if (damage > 0) c[i].pad1a = 1;
						if (c[i].stamina <= 0 && c[i].stamina + damage > 0) {
							killbody(i, 0);
						} else {
							showresults(i, abs(special), q[lightthresh]);
							spelleffect(i, 0);
							if (!incombat) {
								delay(0);
								SetPort(mainwin);
								EraseRect(&textrect);
							}
						}
					}
				} else if (adjdam) {
					sound(spellinfo[22] + 600);
					monster[i - 10].pad4_c = 1;
					monster[i - 10].stamina -= damage;
					if (monster[i - 10].stamina <= 0) {
						killbody(i, 0);
					} else {
						if (damage) showresults(i, 0, q[lightthresh]);
						spelleffect(i, 0);
						if (spellclass == 9 && misslecount++ < spellinfo[5]) {
							if (killmon == numenemy) return 0;
							goto doagain;
						}
					}
				}
			} else if (spellinfo[27] == 9) {
				sound(652);
				showresults(i, -10, q[lightthresh]);
			} else if (doesresist == 1) {
				sound(133);
				showresults(i, -3, q[lightthresh]);
			}
out:
			if (incombat) {
				if (inspell && spellinfo[23] > 8) delay(5);
				else delay(0);
			}
		}
	}
	if ((spellinfo[23] == 9 || spellinfo[23] == 10) && incombat) {
		flashmessage((StringPtr)"\p", 342, 305, 0, -1);
	}
	return 0;
}
