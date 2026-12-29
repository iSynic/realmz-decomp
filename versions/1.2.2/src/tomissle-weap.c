/* Realmz 1.2.2 -- tomissle-weap.c */

/****************************** finddxdy (CODE 10 + 0x4B2A, 274B) ****************************/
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

/****************************** toweap (CODE 10 + 0x4C3C, 238B) ****************************/
/* Switches character to melee weapon, equipping one from inventory if unarmed */
#ifdef REALMZ_UNIFIED_BUILD
short toweap(who)
#else
void toweap(who)
#endif
char who;
{
	*(char *)&c[who].pad6a2 = 0;
	if (c[who].armor[2]) {
		loaditem(c[who].armor[2]);
		c[who].weaponsound = item.sound;
		return;
	}
	c[who].weaponsound = 38;
	for (tt = 0; tt < c[who].numitems; tt++) {
		if (twixt(c[who].items[tt].id, 0, 200)) {
			loaditem(c[who].items[tt].id);
			if (item.type == 2) {
				if (wear(who, tt, 0)) return;
			}
		}
	}
}

/****************************** tomissle (CODE 10 + 0x4D2A, 118B) ****************************/
/* Returns 1 if character can fire a missile weapon (no adjacent enemy, has bow/ammo) */
short tomissle(who)
char who;
{
	if (checkforenemy(1)) return (FALSE);
	if (!c[who].armor[15]) return (FALSE);
	loaditem(c[who].armor[15]);
	if (twixt(item.itemid, 104, 108) && !c[who].armor[10]) return (0);
	return (1);
}

/****************************** missileset (CODE 10 + 0x4DA0, 294B) ****************************/
/* Loads directional missile CIcon and copies it into gthePixels offscreen sheet */
void missileset(dx, dy)
float dx, dy;
{
	Rect targetrect;

	SetPort(mainwin);
	targetrect.right = 0;
	targetrect.top = 0;
	targetrect.left = -32;
	targetrect.bottom = 32;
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
