/* Realmz 6.1.2 -- combatsetup.c */
/************************* combatsetup (0xA003CF48, 6298B) *************************/
/* Changed in 6.1.2: clamp weapon >= 0 in mode!=0, clear charup, heldover placement, fclose order. */
short combatsetup(short mode, short suprise, short combatmode)
{
	FILE *fp = NULL;
	Boolean swi = 1;
	short temp, lr, ud, start, stop, looplr, loopud, retry;
	Rect goodrect;
	short weapons[9][5][3] = {
		0, 50, 10,   51, 60, 20,   61, 70, 71,   71, 95, 75,   96, 100, 24,
		0, 35, 65,   36, 70, 37,   71, 85, 125,  85, 94, 137,  95, 100, 138,
		0, 40, 120,  41, 60, 37,   61, 90, 125,  91, 95, 65,   96, 100, 138,
		0, 40, 81,   41, 80, 92,   81, 85, 81,   86, 93, 92,   94, 100, 136,
		0, 35, 81,   36, 70, 75,   71, 90, 81,   91, 95, 75,   96, 100, 136,
		0, 20, 37,   21, 40, 65,   41, 60, 75,   61, 80, 120,  81, 100, 120,
		0, 15, 140,  16, 30, 142,  31, 45, 120,  46, 75, 140,  76, 100, 120,
		0, 25, 92,   26, 50, 81,   51, 75, 120,  76, 90, 120,  91, 100, 120,
		0, 20, 1,    21, 40, 31,   41, 65, 75,   66, 90, 44,   91, 100, 31
	};
	float direction, degree;
	short monx, mony, weapon, roll;
	char shiftlr, loop;
	BattleRec33 battle;

	for (t = 0; t < 20; t++) fumque[t] = 0;
	for (t = 0; t < 100; t++) monbattleid_8r1[t] = 0;
	charup = 0;
	monsterturn = 0;
	todoqueindex = quetodo = doingque = fumtotal = 0;

	if (mode) {
		roll = Rand(100);
		weapon = abs(mode) - 1;
		for (temp = 0; temp < 5; temp++) {
			if (weapon < 0) weapon = 0;
			if (twixt(roll, weapons[weapon][temp][0], weapons[weapon][temp][1]))
				return weapons[weapon][temp][2];
		}
		return 0;
	}

	incombat33 = 1;
	goodrect.top = goodrect.left = 7;
	goodrect.right = goodrect.bottom = 83;

	fieldx = 45 + mapshiftx;
	fieldy = 45 + mapshifty;

	makepath("Data BD");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(8);
	fseek(fp, abs(battlenum) * sizeof(battle), SEEK_SET);
	fread(&battle, sizeof(battle), 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapBattleRec(&battle);
#endif

	messageafter = battle.messageafter;
	special_enc = battle.battlemacro;
	direction = Rand(360);
	degree = direction / 57.3;

	battle.dist = Rand(battle.dist);

	monx = (cos(degree) * battle.dist) - 5;
	mony = (sin(degree) * battle.dist) - 5;

	fled_flag = coward = undead33 = numenemy = nummon33 = 0;
	ud = 1;
	shiftlr = -1;
	swi = 0;

	if (((direction < 45.0) || (direction > 315.0)) || ((direction > 135.0) && (direction < 225.0)))
		swi = 1;
	if (direction < 180.0)
		ud = -1;
	if ((direction > 90.0) && (direction < 270.0))
		shiftlr = 1;

	for (t = 0; t <= charnum; t++) {
		start = -1;
		stop = 1;
		load_race_caste(0, c[t].caste);
		c[t].beenattacked = 0;
		c[t].spells_cast_round = 0;
		c[t].max_spells_round = *(short *)(&caste_rec_515[0x1BE]);
		c[t].guarding = 0;
		c[t].traiter = 0;
		c[t].bleeding = 0;
		c[t].toggle = 0;
		c[t].iconset = 0;

		if (c[t].armor[2]) {
			loaditem_fast(c[t].armor[2]);
			c[t].weaponsound = item.sound;
		} else if (c[t].armor[15]) {
			c[t].toggle = 1;
			c[t].weaponsound = 30 + c[t].gender * 8;
		} else {
			c[t].weaponsound = 30 + c[t].gender * 8;
		}

		retry = 0;
tryagain2:
		for (loopud = start; loopud < stop; loopud++) {
			for (looplr = start; looplr < stop; looplr++) {
				if (!swi) {
					pos[t][0] = t - 3 * abs(t / 3) + abs(t / 3) * shiftlr + looplr;
					pos[t][1] = (t / 3) * ud + loopud;
				} else {
					pos[t][0] = (t / 3) * shiftlr + looplr;
					pos[t][1] = t - 3 * abs(t / 3) + abs(t / 3) * ud + loopud;
				}

				point.h = pos[t][0] + fieldx;
				point.v = pos[t][1] + fieldy;

				if (PtInRect(point, &goodrect)) {
					temp = field[pos[t][0] + fieldx][pos[t][1] + fieldy];
					if (temp > 999 && tiledef_515[temp - 1000].solid == 0) {
						charunder[t] = temp;
						field[pos[t][0] + fieldx][pos[t][1] + fieldy] = t;
						goto good2;
					}
				}
			}
		}
		start--;
		stop++;
		if (++retry < 90) goto tryagain2;
		pos[t][0] = goodrect.left + t - fieldx;
		pos[t][1] = goodrect.top - fieldy;
		temp = field[pos[t][0] + fieldx][pos[t][1] + fieldy];
		if (temp > 999) {
			charunder[t] = temp;
			field[pos[t][0] + fieldx][pos[t][1] + fieldy] = t;
		}

good2:
		c[t].target = -1;
		c[t].beenattacked = 0;
		c[t].hasturned = 0;
		c[t].attacks = 0;
		if (c[t].stamina > 0) {
			movecalc(t);
			c[t].movement = c[t].movementmax;
		}
	}

	for (t = 0; t < 100; t++) {
		monster33[t].stamina = monster33[t].underneath[0][0] = monster33[t].underneath[1][0] =
			monster33[t].underneath[0][1] = monster33[t].underneath[1][1] = 0;
	}

	if (heldover && !no_npc_combat_8r1) {
		for (t = 0; t < heldover; t++) {
			monster33[nummon33] = holdover[t];
			monster33[nummon33].target = start = -1;
			monster33[nummon33].attacknum = 0;
			stop = 1;
			size = monster33[nummon33].size;

			retry = 0;
tryagain3:
			for (ud = start; ud < stop; ud++) {
				for (lr = start; lr < stop; lr++) {
					point.h = lr + fieldx;
					point.v = ud + fieldy;
					if (PtInRect(point, &goodrect)) {
						monpos[nummon33][0] = lr;
						monpos[nummon33][1] = ud;
						placemonster(lr, ud, nummon33);

						if (monster33[nummon33].underneath[1][1] < 1000 ||
							(tiledef_515[monster33[nummon33].underneath[1][1] - 1000].solid != 0 && !monster33[nummon33].size) ||
							tiledef_515[monster33[nummon33].underneath[1][1] - 1000].solid == 2)
							goto yep2;
						if (((size == 1) || (size == 3)) &&
							(monster33[nummon33].underneath[1][0] < 1000 ||
							 tiledef_515[monster33[nummon33].underneath[1][0] - 1000].solid > 1))
							goto yep2;
						if ((size == 3) &&
							(monster33[nummon33].underneath[0][0] < 1000 ||
							 tiledef_515[monster33[nummon33].underneath[0][0] - 1000].solid > 1))
							goto yep2;
						if ((size > 1) &&
							(monster33[nummon33].underneath[0][1] < 1000 ||
							 tiledef_515[monster33[nummon33].underneath[0][1] - 1000].solid > 1))
							goto yep2;

						goto good3;
yep2:
						bodyfield(nummon33 + 10);
					}
				}
			}
			start--;
			stop++;
			if (++retry < 90) goto tryagain3;
			monster33[nummon33].stamina = 0;
			continue;

good3:
			nummon33++;
		}
	}

onemoretime:
	makepath("Data MD");
	if (monsterset) {
		NumToString((long)monsterset, tempstr);
		PtoCstr(tempstr);
		strcat(filename, (char *)tempstr);
	}
	if ((fp = fopen(filename, "rb")) == NULL) {
		monsterset = 0;
		warn(102);
		goto onemoretime;
	}

	for (tt = 0; tt < 13; tt++) {
		for (t = 0; t < 13; t++) {
			if ((battle.battle[t][tt]) && (nummon33 < 100)) {
				monster33[nummon33].magtohit = 0;
				fseek(fp, abs(battle.battle[t][tt]) * sizeof(monster33[0]), SEEK_SET);
				fread(&monster33[nummon33], sizeof(monster33[0]), 1, fp);
#ifdef REALMZ_SDL_BUILD
				BE_SwapMonsterRec(&monster33[nummon33]);
#endif

				if (!monster33[nummon33].hd) goto skipmonster;

				monster33[nummon33].target = start = -1;
				monster33[nummon33].attacknum = 0;
				monbattleid_8r1[nummon33] = battle.battle[t][tt];
				stop = 1;
				size = monster33[nummon33].size;

				retry = 0;
tryagain:
				for (ud = start; ud < stop; ud++) {
					for (lr = start; lr < stop; lr++) {
						point.h = t + monx + lr + fieldx;
						point.v = tt + mony + ud + fieldy;
						if (PtInRect(point, &goodrect)) {
							monpos[nummon33][0] = t + monx + lr;
							monpos[nummon33][1] = tt + mony + ud;
							placemonster(t + monx + lr, tt + mony + ud, nummon33);

							if (monster33[nummon33].underneath[1][1] < 1000 ||
								(tiledef_515[monster33[nummon33].underneath[1][1] - 1000].solid != 0 && !monster33[nummon33].size) ||
								tiledef_515[monster33[nummon33].underneath[1][1] - 1000].solid == 2)
								goto yep;
							if (((size == 1) || (size == 3)) &&
								(monster33[nummon33].underneath[1][0] < 1000 ||
								 tiledef_515[monster33[nummon33].underneath[1][0] - 1000].solid > 1))
								goto yep;
							if ((size == 3) &&
								(monster33[nummon33].underneath[0][0] < 1000 ||
								 tiledef_515[monster33[nummon33].underneath[0][0] - 1000].solid > 1))
								goto yep;
							if ((size > 1) &&
								(monster33[nummon33].underneath[0][1] < 1000 ||
								 tiledef_515[monster33[nummon33].underneath[0][1] - 1000].solid > 1))
								goto yep;

							goto good;
yep:
							bodyfield(nummon33 + 10);
						}
					}
				}
				start--;
				stop++;
				if (++retry < 90) goto tryagain;
				monster33[nummon33].stamina = 0;
				goto skipmonster;

good:
				monster33[nummon33].up = monster33[nummon33].lr = 0;
				monster33[nummon33].ac += Rand(3) - 2;
				monster33[nummon33].dx += Rand(3) - 2;
				if (!monster33[nummon33].dx) monster33[nummon33].dx = 1;

				temp = monster33[nummon33].spellpoints / 10;
				monster33[nummon33].spellpoints += randrange(-temp, temp);

				if (battle.battle[t][tt] < 0) {
					if (monster33[nummon33].traiter) monster33[nummon33].traiter = 0;
					else monster33[nummon33].traiter = 1;
				}

				monster33[nummon33].stamina = monster33[nummon33].bonus;
				for (loop = 0; loop < monster33[nummon33].hd; loop++)
					monster33[nummon33].stamina += Rand(8);
				weapon = monster33[nummon33].weapon;

				if ((monster33[nummon33].magres < 99) && (monster33[nummon33].magres > 9))
					monster33[nummon33].magres += 3 * howhard;
				for (loop = 0; loop < 6; loop++)
					monster33[nummon33].save[loop] += 10 * howhard;
				monster33[nummon33].ac -= 3 * howhard;
				monster33[nummon33].dx += howhard;
				monster33[nummon33].spellpoints *= (1 + (howhard * 0.40));
				monster33[nummon33].maxspellpoints = monster33[nummon33].spellpoints;

				monster33[nummon33].stamina *= (1 + (howhard * 0.40));
				if (monster33[nummon33].stamina < 1) monster33[nummon33].stamina = 1;
				monster33[nummon33].stamina += (tyme_day / (180 - (30 * howhard)));
				monster33[nummon33].staminamax = monster33[nummon33].stamina;

				if (weapon < 0) {
					roll = Rand(100);
					weapon = abs(weapon) - 1;
					for (temp = 0; temp < 5; temp++) {
						if (twixt(roll, weapons[weapon][temp][0], weapons[weapon][temp][1]))
							monster33[nummon33].weapon = monster33[nummon33].items[0] = weapons[weapon][temp][2];
					}
				}
				if (monster33[nummon33].traiter) {
					numenemy++;
					if ((monster33[nummon33].type[1]) || (monster33[nummon33].type[2]))
						undead33++;
				}
				nummon33++;
			}
skipmonster:
			swi = 0;
		}
	}

	numfoes = numenemy;
	fclose(fp);

	for (t = 0; t < nummon33; t++) {
		if (monpos[t][0] < pos[0][0]) monster33[t].lr = 1;
		else if (monpos[t][0] > pos[0][0]) monster33[t].lr = -1;
	}

	getbattleorder(suprise);
	up_g = 0;

	for (t = 0; t <= charnum; t++) {
		c[t].inbattle = 1;
		c[t].guarding = 0;
		if ((c[t].stamina < 1) || ((combatmode) && (!track[t]))) {
			bodyfield(t);
			c[t].inbattle = 0;
			q[c[t].position] = -1;
			pos[t][0] = pos[t][1] = c[t].position = -1;
		}
		updatelight(t, 0);
	}

	if (!no_npc_combat_8r1) heldover = 0;


	DisableItem(gFile, 3);
	DisableItem(gFile, 4);
	getup(0);
	return 0;
}
