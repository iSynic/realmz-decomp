/* Realmz 1.2.2 -- resolvespell.c */

/****************************** resolvespell (CODE 8 + 0x2BA6, 2994B) ************************/
/* Resolve active spell effects (light, buffs, phase, summon, damage, conditions) on targets. */
void resolvespell(void)
{
	short unused_s;
	MonsterRecord monst;
	char spellclass, special;
	char misslecount = 1;
	char damagetype;
	short adjdam = 0;
	short i;
	char doesresist = 0;
	char *attr;

	duration = 0;
	damage = 0;
	special = abs(spellinfo[25]);
	damagetype = abs(spellinfo[26]);
	spellclass = spellinfo[27];
	duration = randrange(spellinfo[15], spellinfo[16]);
	if (spellinfo[17]) {
		for (i = 0; i < powerlevel; i++) {
			duration += randrange(spellinfo[17], spellinfo[18]);
		}
	}
	damage = Rand(spellinfo[12] - spellinfo[11]) + spellinfo[11] - 1;
	if (spellinfo[13]) {
		for (i = 0; i < powerlevel; i++) {
			damage += Rand(spellinfo[14] - spellinfo[13]) + spellinfo[13];
		}
	}
	adjdam = damage;
	if (spellinfo[23] == 7) {
		if (special == 50) {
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
		}
		return;
	}
	if (special == 66) {
		if (!spellinfo[24]) spellinfo[24] = Rand(7);
		for (i = 0; i <= charnum; i++) {
			if (track[i]) {
				attr = &c[i].st;
				attr += (spellinfo[24] - 1);
				*attr += 1;
			}
		}
	}
	if (special == 57) {
		adjdam = damage = -damage;
		special = 0;
	}
	if (special == 56) {
		showresults(charup, special, q[lightthresh]);
		sound(699);
		spelleffect(charup);
		bodyground(charup, 0);
		bodyfield(charup);
		pos[charup][0] = target[0][0] - fieldx;
		pos[charup][1] = target[0][1] - fieldy;
		centerfield(pos[charup][0], pos[charup][1]);
		c[charup].pad2_10 = field[pos[charup][0] + fieldx][pos[charup][1] + fieldy];
		field[pos[charup][0] + fieldx][pos[charup][1] + fieldy] = charup;
		sound(658);
		spelleffect(charup);
		if (spellinfo[24]) lightthresh--;
		c[charup].pad1a = 1;
		return;
	}
	if (special == 58) {
		if (nummon > 49) {
			cleartarget();
			targetnum = 0;
			loop = 6;
			flashmessage("\pSorry, this battle has reached it's limit of monsters.", 50, 100, 0, 6000);
			inspell = 0;
			combatupdate2(charup);
			return;
		} else {
			spelllist(0, special);
			return;
		}
	}
	if (spellinfo[23] == 9) {
		if (incombat) {
			flashmessage("\pThis spell affects all those friendly to the caster.", 342, 305, 6001, -1);
			delay(0);
		}
	} else if (spellinfo[23] == 10) {
		flashmessage("\pThis spell affects all enemies of the caster.", 342, 305, 6001, -1);
		delay(0);
	}
	for (i = 0; i < 60; i++) {
		if (track[i] > 0) {
doagain:
			monst = monster[i - 10];
			damage = adjdam;
			if (i < 9) {
				if (i != q[lightthresh] && c[i].spellpointsmax && c[i].condition[35]) {
					c[i].spellpoints += curControlValue;
				}
			} else {
				if (i != q[lightthresh] && monster[i - 10].pad64[0] && monster[i - 10].condition[35]) {
					monster[i - 10].pad64[0] += curControlValue;
				}
			}
			doesresist = resist(i);
			if (!doesresist || !incombat) {
				if (i < 9) {
					if (damagetype < 8 && damagetype) {
						if (savevs(damagetype - 1, i)) {
							if (damage) {
								damage /= 2;
							} else {
								showresults(i, -24, q[lightthresh]);
								goto out;
							}
						}
						if (damage && c[i].condition[damagetype + 10]) damage /= 2;
					}
				} else if (damagetype < 8 && damagetype) {
					if (savevs(damagetype - 1, i)) {
						if (damage) {
							damage /= 2;
						} else {
							showresults(i, -24, q[lightthresh]);
							goto out;
						}
					}
					if (damage && monst.condition[damagetype + 10]) damage /= 2;
					if (monst.immune[spellclass] && spellclass < 6) {
						damage = 0;
						showresults(i, -4, q[lightthresh]);
						continue;
					}
				}
				if (special < 41 && special) {
					if (i > 9) {
						if (monster[i - 10].condition[special - 1] > -1) {
							if (spellinfo[25] < 0) monster[i - 10].condition[special - 1] = 1;
							else monster[i - 10].condition[special - 1] += duration;
						}
					} else {
						if (c[i].condition[special - 1] > -1) {
							if (spellinfo[25] < 0) c[i].condition[special - 1] = 1;
							else c[i].condition[special - 1] += duration;
						}
					}
				} else if (special > 99) {
					if (i > 9) monster[i - 10].condition[special - 101] = 0;
					else c[i].condition[special - 101] = 0;
				}
				if (spelllist(i, special)) {
					if (!adjdam && special) {
						sound(spellinfo[22] + 600);
						showresults(i, special, q[lightthresh]);
						spelleffect(i);
					}
				}
				if (special == 49) adjdam = damage;
				if (adjdam && !damage) damage = 1;
				if (i < 9 && adjdam && c[i].stamina > -10) {
					sound(spellinfo[22] + 600);
					if (damage < 0) {
						heal(i, abs(damage), 0);
					} else {
						if (c[i].stamina < 0 && damage > 0) continue;
						c[i].stamina -= damage;
						select[i] = -1;
						if (damage > 0) c[i].pad1a = 1;
						if (c[i].stamina < 1 && c[i].stamina + damage > 0) {
							killbody(i);
						} else {
							showresults(i, special, q[lightthresh]);
							spelleffect(i);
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
					if (monster[i - 10].stamina < 1) {
						killbody(i);
					} else {
						if (damage) showresults(i, 0, q[lightthresh]);
						spelleffect(i);
						if (spellclass == 9 && misslecount++ < spellinfo[5]) goto doagain;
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
		flashmessage("\p", 342, 305, 0, -1);
	}
}
