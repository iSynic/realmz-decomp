/* Realmz 2.0.4 -- combatsetup.c */

/*************************** combatsetup **************************/
#ifdef REALMZ_UNIFIED_BUILD
short combatsetup(mode, suprise, combatmode)
short mode;
short suprise;
short combatmode;
#else
short combatsetup(short mode, short suprise, short combatmode)
#endif
{
	FILE *fp = NULL;
	Boolean swi = FALSE;
	short temp, lr, ud, start, stop, looplr, loopud;
	Rect goodrect;
	short weapons[9][5][3] = {
		0,50,10, 51,60,20, 61,70,71, 71,95,75, 96,100,24,
		0,35,65, 36,70,37, 71,85,125, 85,94,137, 95,100,138,
		0,40,120, 41,60,37, 61,90,125, 91,95,65, 96,100,138,
		0,40,81, 41,80,92, 81,85,81, 86,93,92, 94,100,136,
		0,35,81, 36,70,75, 71,90,81, 91,95,75, 96,100,136,
		0,20,37, 21,40,65, 41,60,75, 61,80,120, 81,100,120,
		0,15,140, 16,30,142, 31,45,120, 46,75,140, 76,100,120,
		0,25,92, 26,50,81, 51,75,120, 76,90,120, 91,100,120,
		0,20,1, 21,40,31, 41,65,75, 66,90,44, 91,100,31
	};
	short direction;
	short monx, mony, weapon, roll;
	char udchar, shiftlr, unused_c, loop;
	BattleRecord battle;

	if (mode)
	{
		roll = Rand(100);
		weapon = abs(mode) - 1;
		for (temp = 0; temp < 5; temp++)
		{
			if (twixt(roll, weapons[weapon][temp][0], weapons[weapon][temp][1]))
				return (weapons[weapon][temp][2]);
		}
		return (0);
	}

	goodrect.top = goodrect.left = 7;
	goodrect.right = goodrect.bottom = 83;

	fieldx = 45 + mapshiftx;
	fieldy = 45 + mapshifty;

	getfilename("Data BD");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(8);
	fseek(fp, abs(battlenum) * sizeof(battle), SEEK_SET);
	fread(&battle, sizeof(battle), 1, fp);
	fclose(fp);

	messageafter = battle.messageafter;
	direction = Rand(360);
	battle.dist = randrange(battle.dist / 2, battle.dist);
	monx = cos(direction) * battle.dist - 5;
	mony = sin(direction) * battle.dist - 5;

	nummon = numenemy = undead = 0;

	getfilename("Data MD");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(9);

	for (t = 0; t < 50; t++)
	{
		monster[t].stamina = monster[t].f6c = monster[t].f70 = monster[t].f6e = monster[t].f72 = 0;
	}

	for (tt = 0; tt < 13; tt++)
	{
		for (t = 0; t < 13; t++)
		{
			if ((battle.battle[t][tt]) && (nummon < 49))
			{
				monster[nummon].pad5 = 0;
				fseek(fp, abs(battle.battle[t][tt]) * sizeof(monster[0]), SEEK_SET);
				fread(&monster[nummon], sizeof(monster[0]), 1, fp);

				if (!monster[nummon].pad0_0) goto skipmonster;

				monster[nummon].target = start = -1;
				monster[incr].pad6[0] = 0;
				stop = 1;
				size = monster[nummon].size;

tryagain:
				for (ud = start; ud < stop; ud++)
				{
					for (lr = start; lr < stop; lr++)
					{
						point.h = t + monx + lr + fieldx;
						point.v = tt + mony + ud + fieldy;

						if (PtInRect(point, &goodrect))
						{
							monpos[nummon][0] = t + monx + lr;
							monpos[nummon][1] = tt + mony + ud;

							placemonster(t + monx + lr, tt + mony + ud, nummon);

							if (monster[nummon].f72 <= land_solid_max) goto yep;
							if ((size == 1) || (size == 3))
							{
								if (monster[nummon].f70 <= land_solid_max) goto yep;
							}
							if (size == 3)
							{
								if (monster[nummon].f6c <= land_solid_max) goto yep;
							}
							if (size > 1)
							{
								if (monster[nummon].f6e <= land_solid_max) goto yep;
							}
							goto good;
yep:
							bodyfield(nummon + 10);
						}
					}
				}
				start--;
				stop++;
				goto tryagain;

good:
				monster[nummon].lr = 0;
				monster[nummon].pad6_odd = 0;
				monster[nummon].pad0_4[1] += Rand(3) - 2;
				monster[nummon].pad0_2 += Rand(3) - 2;
				temp = monster[nummon].pad64[0] / 10;
				monster[nummon].pad64[0] += randrange(-temp, temp);

				if (battle.battle[t][tt] < 0) monster[nummon].traiter = 0;

				monster[nummon].stamina = (unsigned char)monster[nummon].pad0_1;
				for (loop = 0; loop < (unsigned char)monster[nummon].pad0_0; loop++)
					monster[nummon].stamina += Rand(8);

				weapon = monster[nummon].weapon;

				/* Update for difficulty level */
				monster[nummon].pad0_4[2] += (3 * howhard);
				for (loop = 0; loop < 6; loop++) monster[nummon].save[loop] += 7 * howhard;
				monster[nummon].pad0_4[1] -= (2 * howhard);
				monster[nummon].pad0_2 += howhard;

				monster[nummon].pad64[0] *= (1 + (howhard * 0.33L));
				monster[nummon].stamina *= (1 + (howhard * 0.33L));
				if (monster[nummon].stamina < 1) monster[nummon].stamina = 1;
				monster[nummon].stamina += (tyme_yday / (180 - (30 * howhard)));
				monster[nummon].staminamax = monster[nummon].stamina;

				if (weapon < 0)
				{
					roll = Rand(100);
					weapon = abs(weapon) - 1;
					for (temp = 0; temp < 5; temp++)
					{
						if (twixt(roll, weapons[weapon][temp][0], weapons[weapon][temp][1]))
							monster[nummon].weapon = monster[nummon].items[0] = weapons[weapon][temp][2];
					}
				}
				if (monster[nummon].traiter)
				{
					numenemy++;
					if (monster[nummon].type1) undead++;
				}
				nummon++;
			}
skipmonster:
			swi = FALSE;
		}
	}

	numfoes = numenemy;
	ud = -1;
	shiftlr = 1;

	if (abs(monpos[0][0] - 2) > abs(monpos[0][1])) swi = TRUE;
	if (monpos[0][0] > 1) shiftlr = -1;
	if (monpos[0][1] < 1) ud = 1;

	for (t = 0; t <= charnum; t++)
	{
		start = -1;
		stop = 1;
		c[t].traiter = c[t].bleeding = c[t].toggle = 0;
		if (c[t].armor[2])
		{
			loaditem(c[t].armor[2]);
			c[t].weaponsound = item.sound;
		}
		else if (c[t].armor[15])
		{
			c[t].toggle = 1;
			c[t].weaponsound = (30 + c[t].gender * 8);
		}
		else c[t].weaponsound = (30 + c[t].gender * 8);

tryagain2:
		for (loopud = start; loopud < stop; loopud++)
		{
			for (looplr = start; looplr < stop; looplr++)
			{
				if (!swi)
				{
					pos[t][0] = t - 3 * abs(t / 3) + abs(t / 3) * shiftlr + looplr;
					pos[t][1] = (t / 3) * ud + loopud;
				}
				else
				{
					pos[t][0] = (t / 3) * shiftlr + looplr;
					pos[t][1] = t - 3 * abs(t / 3) + abs(t / 3) * ud + loopud;
				}

				point.h = pos[t][0] + fieldx;
				point.v = pos[t][1] + fieldy;

				if (PtInRect(point, &goodrect))
				{
					temp = field[pos[t][0] + fieldx][pos[t][1] + fieldy];
					if (temp > land_solid_max)
					{
						c[t].pad2_10 = temp;
						field[pos[t][0] + fieldx][pos[t][1] + fieldy] = t;
						goto good2;
					}
				}
			}
		}
		start--;
		stop++;
		goto tryagain2;

good2:
		c[t].target = -1;
		c[t].pad1a = c[t].hasturned = c[t].pad3b_odd = 0;
		if (c[t].stamina > 0)
		{
			movecalc(t);
			c[t].pad3d = c[t].movementmax;
		}
	}

	for (t = 0; t < nummon; t++)
	{
		if (monpos[t][0] < pos[0][0]) monster[t].lr = 1;
		else if (monpos[t][0] > pos[0][0]) monster[t].lr = -1;
	}

	getbattleorder(suprise);
	lightthresh = 0;

	for (t = 0; t <= charnum; t++)
	{
		c[t].inbattle = TRUE;
		c[t].pad1b = 0;
		if ((c[t].stamina < 1) || ((combatmode) && (!track[t])))
		{
			bodyfield(t);
			c[t].inbattle = FALSE;
			q[c[t].position] = -1;
			pos[t][0] = pos[t][1] = c[t].position = -1;
		}
		updatelight(t, FALSE);
	}

	if (suprise) flashmessage("", 30, 100, -1, 0);

	if (q[1] < 10) centercombat(pos[q[1]][0], pos[q[1]][1]);
	else centercombat(monpos[q[1] - 10][0], monpos[q[1] - 10][1]);

	DisableItem(gFile, 5);
	DisableItem(gFile, 6);
	fclose(fp);
	getup(FALSE);
}
