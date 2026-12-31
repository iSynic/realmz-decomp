/* Realmz 3.3 -- combatmap.c */
#ifdef REALMZ_UNIFIED_BUILD
#include "combat_tile_tables.h"
#endif
/********************************* combatmap (CODE 05 + 0x0004, 3514B) *******/
/* Changed in 3.3: added land_tileset == 4 custom 3x3 tile expansion path. */
void combatmap(void)
{
	char unused_b, rowtoggle, count;
	FILE *fp = NULL;
	short x, tttt, ttt, t, tt, loop, y, temp2;

	unused_b = 0;
	rowtoggle = 0;
	count = 0;
	mapshiftx = mapshifty = 0;

	if (!indung)
	{
		x = lookx - 15 + partyx;
		y = looky - 15 + partyy;
	}
	else
	{
		x = floorx - 15;
		y = floory - 15;
	}

	if (x < 0) { mapshiftx = x * 3; x = 0; }
	if (y < 0) { mapshifty = y * 3; y = 0; }
	if (x > 60) { mapshiftx = (x - 60) * 3; x = 60; }
	if (y > 60) { mapshifty = (y - 60) * 3; y = 60; }

	if (indung)
	{
		for (t = 0; t < 30; t++)
		{
			count = 0;
			if (rowtoggle == 1) rowtoggle = 0;
			else rowtoggle = 1;
			for (tt = 0; tt < 30; tt++)
			{
				temp = field[tt + y][t + x];
				temp2 = 52 + rowtoggle + count++;
				if (count == 2) count = 0;
				if (temp2 == 54) temp2 = 52;
				if (BitTst(&temp, 15)) temp2 = 51;
				if (BitAnd(temp, 20238)) temp2 = 52;
				for (ttt = 0; ttt < 3; ttt++)
				{
					for (tttt = 0; tttt < 3; tttt++)
					{
						tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_base[temp2][tttt][ttt];
					}
				}
			}
		}
	}
	else if (land_tileset == 4)
	{
		/* Added in 3.3: custom tileset 4 direct 3x3 lookup */
		for (t = 0; t < 30; t++)
		{
			for (tt = 0; tt < 30; tt++)
			{
				temp = field[t + x][tt + y] - 1;
				BitClr(&temp, 1L);
				if (temp < 0) temp = 110;
				if (temp > 999)
				{
					temp -= 1000;
					if (temp > 999)
					{
						temp -= 1000;
						if (temp > 999) temp -= 1000;
					}
				}
				else if (temp < -999)
				{
					temp += 1000;
					if (temp < -999)
					{
						temp += 1000;
						if (temp < -999) temp += 1000;
					}
				}
				if (temp > 200) temp = 110;
				for (ttt = 0; ttt < 3; ttt++)
				{
					for (tttt = 0; tttt < 3; tttt++)
					{
						tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_custom4[temp][tttt][ttt];
						if (tempfield[t * 3 + ttt][tt * 3 + tttt] == 111)
						{
							if (Rand(1000) < 35)
								tempfield[t * 3 + ttt][tt * 3 + tttt] = Rand(2) + 96;
						}
					}
				}
			}
		}
	}
	else
	{
		for (tt = 0; tt < 30; tt++)
		{
			for (t = 0; t < 30; t++)
			{
				for (tttt = 0; tttt < 3; tttt++)
				{
					for (ttt = 0; ttt < 3; ttt++)
					{
						temp = field[t + x][tt + y];
						BitClr(&temp, 1L);
						if (temp > 999)
						{
							temp -= 1000;
							if (temp > 999)
							{
								temp -= 1000;
								if (temp > 999) temp -= 1000;
							}
						}
						else if (temp < -999)
						{
							temp += 1000;
							if (temp < -999)
							{
								temp += 1000;
								if (temp < -999) temp += 1000;
							}
						}
retry_tile:
						if (twixt(temp, 61, 114))
						{
							if (twixt(temp, 61, 93)) temp = (temp - 58) / 4;
							else temp -= 85;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_road[temp][tttt][ttt];
						}
						else if (twixt(temp, 169, 183))
						{
							temp -= 169;
#ifdef REALMZ_UNIFIED_BUILD
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_spec1[0][tttt][ttt];
#else
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_spec1[temp][tttt][ttt];
#endif
						}
						else if (twixt(temp, 184, 185))
						{
							tempfield[t * 3 + ttt][tt * 3 + tttt] = -3;
						}
						else if (twixt(temp, 187, 189))
						{
							temp -= 187;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_spec3[temp][tttt][ttt];
						}
						else if (twixt(temp, land_min_wall, land_max_wall))
						{
							tempfield[t * 3 + ttt][tt * 3 + tttt] = -1;
						}
						else if (twixt(temp, 1, 60))
						{
							temp -= 1;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_base[temp][tttt][ttt];
						}
						else if (twixt(temp, 130, 146))
						{
							temp -= 130;
							tempfield[t * 3 + ttt][tt * 3 + tttt] = tile_spec2[temp][tttt][ttt];
						}
						else if (temp > 0)
						{
							tempfield[t * 3 + ttt][tt * 3 + tttt] = randrange(land_base_lo, land_base_hi);
							for (loop = 4; loop < 8; loop++)
							{
								if (Rand(100) <= land_chance[loop])
								{
									tempfield[t * 3 + ttt][tt * 3 + tttt] = randrange(land_pair[loop][0], land_pair[loop][1]);
								}
							}
							if (Rand(100) <= land_tree_chance)
							{
								if (twixt(tempfield[t * 3 + ttt][tt * 3 + tttt], land_base_lo, land_spec_hi))
								{
									if (twixt(tempfield[t * 3 + ttt][tt * 3 + tttt - 1], land_base_lo, land_spec_hi))
									{
										tempfield[t * 3 + ttt][tt * 3 + tttt] = randrange(land_tree_lo, land_tree_hi);
										tempfield[t * 3 + ttt][tt * 3 + tttt - 1] = tempfield[t * 3 + ttt][tt * 3 + tttt] + land_tree_delta;
									}
								}
							}
						}
						else
						{
							temp = 155;
							goto retry_tile;
						}
					}
				}
			}
		}
	}

	/* Copy tempfield into field and resolve negative forest/rubble sentinels */
	for (x = 0; x < 90; x++)
	{
		for (tt = 0; tt < 90; tt++)
		{
			field[tt][x] = tempfield[tt][x];
			if (field[tt][x] < 0)
			{
				switch (field[tt][x])
				{
				case -1:
					if ((twixt(field[tt][x], land_base_lo, land_spec_hi) || field[tt][x] < 0 || twixt(field[tt][x], land_tree_lo, land_tree_hi)) &&
						(twixt(field[tt][x - 1], land_base_lo, land_spec_hi) || field[tt][x - 1] < 0 || twixt(field[tt][x - 1], land_tree_lo, land_tree_hi)))
					{
						if (Rand(100) < 20)
						{
							field[tt][x] = randrange(land_tree_lo, land_tree_hi);
							if (twixt(field[tt][x - 1], land_tree_lo, land_tree_hi))
								field[tt][x - 1] = 110;
							else
								field[tt][x - 1] = field[tt][x] + land_tree_delta;
							break;
						}
					}
					field[tt][x] = randrange(land_base_lo, land_base_hi);
					break;

				case -2:
					if (Rand(100) < 41)
						field[tt][x] = randrange(land_rubble_lo, land_rubble_hi);
					else if (Rand(100) < 21)
						field[tt][x] = randrange(land_spec_lo, land_spec_hi);
					else
						field[tt][x] = randrange(land_base_lo, land_base_hi);
					break;

				case -3:
					if (Rand(100) < 11)
						field[tt][x] = randrange(land_rubble_lo, land_rubble_hi);
					else if (Rand(100) < 11)
						field[tt][x] = randrange(land_spec_lo, land_spec_hi);
					else
						field[tt][x] = randrange(land_base_lo, land_base_hi);
					break;

				case -4:
					if (Rand(100) < 11)
						field[tt][x] = randrange(land_rubble_lo, land_rubble_hi);
					else if (Rand(100) < 41)
						field[tt][x] = randrange(land_spec_lo, land_spec_hi);
					else
						field[tt][x] = randrange(land_base_lo, land_base_hi);
					break;

				case -5:
					if (Rand(100) < 86)
						field[tt][x] = Rand(2) + 185;
					else
						field[tt][x] = Rand(2) + 187;
					break;
				}
			}
		}
	}
#ifdef REALMZ_UNIFIED_BUILD
	for (x = 0; x < 90; x++)
	{
		for (tt = 0; tt < 90; tt++)
		{
			field[tt][x] += 1000;
		}
	}
#endif
}
