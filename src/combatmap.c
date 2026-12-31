/* Realmz 5.1.5 -- combatmap.c */
/********************************* combatmap (CODE 05 + 0x0004, 2258B) *******/
/* Rewritten in 5.1.5: data-driven 3x3 expansion using tiledef_515 & base_tile_515 */
void combatmap(void)
{
	short dung_tbl[4][3][3] = {
		{ {234,234,234}, {234,234,234}, {234,234,234} },
		{ {232,232,232}, {232,232,232}, {232,232,232} },
		{ {252,252,252}, {252,252,252}, {252,252,252} },
		{ {233,233,233}, {233,233,233}, {233,233,233} }
	};
	short x, y, t, tt, ttt, tttt, temp2;
	short base_t;
	TileDef515 td, td_above;

	mapshiftx = mapshifty = 0;

	if (!indung)
	{
		x = (short)(lookx + partyx - 15);
		y = (short)(looky + partyy - 15);
	}
	else
	{
		x = (short)(floorx - 15);
		y = (short)(floory - 15);
	}

	if (x < 0) { mapshiftx = x * 3; x = 0; }
	if (y < 0) { mapshifty = y * 3; y = 0; }
	if (x > 60) { mapshiftx = (x - 60) * 3; x = 60; }
	if (y > 60) { mapshifty = (y - 60) * 3; y = 60; }

	base_t = base_tile_515[(short)land_type_515];

	if (!indung)
	{
		for (tt = 0; tt < 30; tt++)
		{
			for (t = 0; t < 30; t++)
			{
				for (tttt = 0; tttt < 3; tttt++)
				{
					for (ttt = 0; ttt < 3; ttt++)
					{
						short raw = field[t + x][tt + y];
						temp = raw;
						BitClr(&temp, 1L);
						BitClr(&temp, 2L);
						if (raw >= 1000)
						{
							temp = raw - 1000;
							if (temp > 999)
							{
								temp -= 1000;
								if (temp > 999) temp -= 1000;
							}
						}
						else if (raw < -999)
						{
							temp = base_t;
						}
						if (temp < 1 || temp > 200)
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tiledef_515[base_t].extra[3 + tttt * 3 + ttt];
						else
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tiledef_515[temp].extra[3 + tttt * 3 + ttt];
					}
				}
			}
		}
	}
	else
	{
		for (t = 0; t < 30; t++)
		{
			for (tt = 0; tt < 30; tt++)
			{
				temp = field[tt + y][t + x];
				temp2 = BitTst(&temp, 15) ? 0 : 1;
				BitClr(&temp, 2L);
				if (BitAnd(temp, 0x4F0E)) temp2 = 1;
				if (!fullcolor) temp2 = 3;
				for (ttt = 0; ttt < 3; ttt++)
				{
					for (tttt = 0; tttt < 3; tttt++)
					{
						tempfield[t * 3 + ttt][tt * 3 + tttt] = dung_tbl[temp2][tttt][ttt];
					}
				}
			}
		}
	}

	/* Second pass: randomize decorations, trees, and foliage (6.1.2: 2..87) */
	for (y = 2; y < 88; y++)
	{
		for (x = 2; x < 88; x++)
		{
			if (indung)
			{
				if (Rand(100) < 10 && tiledef_515[tempfield[x][y]].solid == 0)
				{
					tempfield[x][y] = randrange(141, 158) + 200;
				}
				continue;
			}

			td = tiledef_515[tempfield[x][y]];
			td_above = (y > 0) ? tiledef_515[tempfield[x][y - 1]] : td;

			if (td.extra[1] == 0)
			{
				if (tempfield[x][y] == base_t)
				{
					switch (land_type_515)
					{
					case 0:
						if (Rand(100) < 20) tempfield[x][y] = randrange(81, 91) + 200;
						break;
					case 3:
						if (Rand(100) < 20) tempfield[x][y] = randrange(92, 100) + 200;
						break;
					case 5:
						if (Rand(100) < 20) tempfield[x][y] = randrange(121, 131) + 200;
						break;
					case 9:
						if (Rand(100) < 20) tempfield[x][y] = randrange(159, 171) + 200;
						break;
					case 10:
						if (Rand(100) < 20) tempfield[x][y] = randrange(172, 180) + 200;
						break;
					}
				}
			}
			else if ((td.solid + td.boatblock + td.boatflag + td.secret + td.opaque) == 0 &&
			         (td.boatblock + td_above.solid + td_above.boatblock + td_above.boatflag + td_above.secret) == 0)
			{
				switch (td.extra[1])
				{
				case 1:
					if (Rand(100) < 20)
					{
						tempfield[x][y] = randrange(67, 71) + 200;
						if (y > 0)
						{
							if (twixt(tempfield[x][y - 1], 267, 271))
								tempfield[x][y - 1] = 266;
							else
								tempfield[x][y - 1] = randrange(61, 65) + 200;
						}
					}
					else if (Rand(100) < 10)
						tempfield[x][y] = randrange(81, 91) + 200;
					else
						tempfield[x][y] = base_t;
					break;

				case 2:
					if (Rand(100) < 20)
					{
						tempfield[x][y] = randrange(107, 111) + 200;
						if (y > 0)
						{
							if (twixt(tempfield[x][y - 1], 307, 311))
								tempfield[x][y - 1] = 306;
							else
								tempfield[x][y - 1] = randrange(101, 105) + 200;
						}
					}
					else if (Rand(100) < 10)
						tempfield[x][y] = randrange(121, 131) + 200;
					else
						tempfield[x][y] = base_t;
					break;

				case 3:
					if (Rand(100) < 20 && y > 0 && !twixt(tempfield[x][y - 1], 273, 280))
					{
						tempfield[x][y] = randrange(77, 80) + 200;
						tempfield[x][y - 1] = tempfield[x][y] - 4;
					}
					else if (Rand(100) < 10)
						tempfield[x][y] = randrange(92, 100) + 200;
					else
						tempfield[x][y] = base_t;
					break;

				case 4:
					if (Rand(100) < 20 && y > 0 && !twixt(tempfield[x][y - 1], 381, 391))
					{
						tempfield[x][y] = randrange(186, 190) + 200;
						if (!twixt(tempfield[x][y - 1], 307, 311))
							tempfield[x][y - 1] = tempfield[x][y] - 5;
					}
					else if (Rand(100) < 10)
						tempfield[x][y] = randrange(159, 171) + 200;
					else
						tempfield[x][y] = base_t;
					break;

				case 5:
					if (Rand(100) < 20 && y > 0 && !twixt(tempfield[x][y - 1], 391, 400))
					{
						tempfield[x][y] = randrange(196, 200) + 200;
						if (!twixt(tempfield[x][y - 1], 317, 321))
							tempfield[x][y - 1] = tempfield[x][y] - 5;
					}
					else if (Rand(100) < 10)
						tempfield[x][y] = randrange(172, 180) + 200;
					else
						tempfield[x][y] = base_t;
					break;
				}
			}
			else
			{
				tempfield[x][y] = base_t;
			}
		}
	}

	for (y = 0; y < 90; y++)
	{
		for (x = 0; x < 90; x++)
		{
			field[x][y] = tempfield[x][y] + 1000;
		}
	}
}
