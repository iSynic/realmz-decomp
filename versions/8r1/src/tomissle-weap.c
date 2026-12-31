/* Realmz 5.1.5 -- tomissle-weap.c */

/****************************** finddxdy (CODE 10 + 0x67C4, 274B) ****************************/
/* Computes unit direction vector between attacker and target and loads missile sprite */
void finddxdy(from, to)
char from, to;
{
	char tempx, tempy, tempx1, tempy1;
	float dx = 0;
	float dy = 0;

	if (from > 9) {
		from -= 10;
		tempx1 = monpos[from][0];
		tempy1 = monpos[from][1];
	} else {
		tempx1 = pos[from][0];
		tempy1 = pos[from][1];
	}

	if (to < 9) {
		tempx = pos[to][0];
		tempy = pos[to][1];
	} else {
		to -= 10;
		tempx = monpos[to][0];
		tempy = monpos[to][1];
	}

	if (tempx < tempx1 - 1) dx = -1;
	if (tempx > tempx1 + 1) dx = 1;
	if (tempy < tempy1 - 1) dy = -1;
	if (tempy > tempy1 + 1) dy = 1;

	missileset(dx, dy);
}

/****************************** toweap (CODE 10 + 0x73C2, 248B) ****************************/
/* Switches character to melee weapon, equipping one from inventory if unarmed */
short toweap(short who)
{
	if ((who < 0) || (who > charnum)) return 0;
	*(char *)&c[who].pad6a2 = 0;
	if (c[who].armor[2]) {
		loaditem(c[who].armor[2]);
		c[who].weaponsound = item.sound;
		return (0);
	}
	c[who].weaponsound = c[who].gender * 8 + 30;
	for (tt = 0; tt < c[who].numitems; tt++) {
		if (c[who].items[tt].id < 200) {
			loaditem(c[who].items[tt].id);
			if (abs(item.type) == 2) {
				if (wear(who, tt, 0)) return (1);
			}
		}
	}
	return (0);
}

/****************************** tomissle (CODE 10 + 0x74BA, 90B) ****************************/
/* Returns 1 if character can fire a missile weapon (no adjacent enemy, valid missile spell) */
short tomissle(short who)
{
	if ((who < 0) || (who > charnum)) return 0;
	if (checkforenemy(1)) return (FALSE);
	if (!c[who].armor[15]) return (FALSE);
	loaditem(c[who].armor[15]);
	/* Changed in 3.3: check spellinfo[23] via loadspell(item.sp2) */
#ifdef REALMZ_UNIFIED_BUILD
	loadspell2(item.sp2);
#else
	loadspell(item.sp2);
#endif
	if (spellinfo[23] != 1) return (0);
	return (1);
}

/****************************** missileset (CODE 10 + 0x6F48, 296B) ****************************/
/* Loads directional missile CIcon and copies it into gthePixels offscreen sheet */
void missileset(dx, dy)
float dx, dy;
{
	Rect targetrect;

	SetPort(mainwin);
	targetrect.right = 0;
	targetrect.top = 320;
	targetrect.left = -32;
	targetrect.bottom = 352;
	OffsetRect(&targetrect, spelllook1 * 32, 0);
	iconhand = 0L;
	if (spelllook1 > 3)
		iconhand = GetCIcon(12032);
	else
		iconhand = GetCIcon(11992 + spelllook1 * 8 + direction(dx, dy));

	if (iconhand) {
		ForeColor(blackColor);
		BackColor(whiteColor);
		PlotCIcon(&spell, iconhand);
		if (iconhand) {
			CopyBits((BitMap *)&(**iconhand).iconPMap, *gthePixels,
				&(**iconhand).iconPMap.bounds, &targetrect, 0, 0L);
			DisposeCIcon(iconhand);
		}
		RGBBackColor(&greycolor);
	}
}
