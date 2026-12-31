/* Realmz 4.1.2 -- removeitem.c */

/****************************** removeitem (CODE 8 + 0x4FB8, 928B) ***************************/
/* Unequip item slot `itemnum` from `character`, reversing stat/condition/armor bonuses. */
short removeitem(character, itemnum, play, force)
short character;
short itemnum;
char play;
char force;
{
	Rect box2;

	if (incombat && character != q[lightthresh] && play) {
		warn(10);
		return 0;
	}
	box2.right = 640;
	box2.bottom = 460;
	box2.left = box2.right - 356;
	box2.top = box2.bottom - 119;
	loaditem_515(c[character].items[itemnum].id);
	item.type = abs(item.type);
	if (item.pad1a[3] && !force) {
		warn(7);
		return 0;
	}
	switch (item.type) {
		case 2:
			c[character].armor[2] = 0;
			c[character].weaponsound = 38;
			c[character].nohands -= item.nohands;
			if (c[character].nohands < 0) c[character].nohands = 0;
			if (c[character].armor[15]) ((char *)&c[character].pad6a2)[0] = 1;
			break;
		case 15:
			c[character].armor[15] = 0;
			((char *)&c[character].pad6a2)[0] = 0;
			break;
		case 3:
			c[character].nohands--;
			if (c[character].nohands < 0) c[character].nohands = 0;
			c[character].armor[3] = 0;
			break;
		case 0:
			if (c[character].armor[0] == item.itemid) c[character].armor[0] = 0;
			else c[character].armor[1] = 0;
			break;
		case 10:
			if (c[character].armor[15]) {
				if (play) warn(90);
				return 0;
			}
			c[character].armor[10] = 0;
			break;
		default:
			/* Changed in 3.3: guard armor[] bounds < 20 */
			if (item.type < 20) c[character].armor[abs(item.type)] = 0;
			break;
	}
	/* Added in 5.1.5: special 122 reverses attackbonus */
	if (item.sp1 == 122) c[character].attackbonus -= item.sp2;
	if (item.sp3) {
		if (item.sp3 < 0) c[character].special[abs(item.sp3) - 1] -= item.sp5;
		else if ((item.sp3 < 16) && (item.sp3 > 0)) c[character].spec[item.sp3 - 1] -= item.sp5;
		else partycondition[item.sp3 - 30] = 0;
	}
	if (item.sp4) {
		if (item.sp4 < 0) c[character].special[abs(item.sp4) - 1] -= item.sp5;
		else if ((item.sp4 < 16) && (item.sp4 > 0)) c[character].spec[item.sp4 - 1] -= item.sp5;
		else partycondition[item.sp4 - 30] = 0;
	}
	c[character].items[itemnum].equip = 0;
	c[character].magst -= item.st;
	c[character].maglu -= item.lu;
	c[character].magres -= item.magres;
	/* Changed in 5.1.5: signed short AC clamped at 0 */
	if ((short)(c[character].ac - item.ac) < 1) c[character].ac = 0;
	else c[character].ac -= item.ac;
	c[character].spellpointsmax -= item.spellpoints;
	c[character].spellpoints -= item.spellpoints;
	c[character].damage -= item.damage;
	c[character].movebonus -= item.movement;
	movecalc(character);
	if (item.sp1 > 59 && item.sp1 < 99) c[character].condition[item.sp2] = 0;
	if (item.sp1 > 19 && item.sp1 < 60) {
		if (c[character].condition[item.sp1 - 20] < 0) c[character].condition[item.sp1 - 20] -= item.sp2;
		if (c[character].condition[item.sp1 - 20] > 0) c[character].condition[item.sp1 - 20] = 0;
	}
	if (item.sound && play) sound(item.sound + 600);
	select[character] = 1;
	return 1;
}
