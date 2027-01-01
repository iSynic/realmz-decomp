/* Realmz 4.1.2 -- wear.c */

/****************************** wear (CODE 11 + 0x66FE, 2036B) *******************************/
/* Equips an inventory item if unique/race/caste/slot/hands allow and applies bonuses */
short wear(character, itemnum, play)
short character, itemnum;
char play;
{
	short t;
	Boolean correct;
	short holdtype;
	Rect box2;

	if ((incombat) && (character != q[lightthresh]) && (play)) {
		warn(10);
		return 0;
	}
	reply = false;
	loaditem_515(c[character].items[itemnum].id);
	item.type = holdtype = abs(item.type);
	if ((incombat) && (c[character].condition[25])) play = false;
	/* Changed in 5.1.5: unified race/caste usability check via canuseitem */
	if (!canuseitem(c[character].items[itemnum].id, c[character].race, c[character].caste)) {
		if (play) warn(29);
		goto out;
	}
	/* Changed in 3.3: unique-item check moved after race/caste and gated by allowunique */
	if ((item.pad1a[1] < 0) && (allowunique)) {
		for (t = 0; t <= charnum; t++) {
			if (t != character) {
				if (checkforitem(item.itemid, false, t)) {
					if (play) warn(116);
					goto out;
				}
			}
		}
	}
	if (item.type > 19) {
		if (play) warn(48);
		goto out;
	}
	if (item.type > 1) {
		if (c[character].armor[item.type]) {
			correct = false;
			for (t = 0; t <= c[character].numitems; t++) {
				loaditem_515(c[character].items[t].id);
				if ((abs(item.type) == holdtype) && (c[character].items[t].equip)) correct = true;
			}
			if (correct) {
				if (play) warn(9);
				goto out;
			} else {
				loaditem_515(c[character].items[itemnum].id);
				item.type = holdtype = abs(item.type);
				c[character].armor[item.type] = 0;
				if (item.nohands) c[character].nohands = 0;
			}
		}
	}
	switch (item.type) {
		case 2:
			if ((c[character].nohands < 2) && (!c[character].armor[2])) {
				if (item.nohands + c[character].nohands > 2) {
					if (play) warn(8);
					goto out;
				}
				c[character].armor[2] = item.itemid;
				c[character].weaponsound = item.sound;
				c[character].nohands += item.nohands;
				if (c[character].items[itemnum].ident) c[character].weaponnum = 1;
				else c[character].weaponnum = 0;
				reply = true;
				c[character].toggle = false;
			}
			break;
		case 15:
			if (!c[character].armor[15]) {
				if (BitTst((unsigned char *)&item + 0x24, 12L)) {
					if (!c[character].armor[10]) {
						if (play) warn(24);
						goto out;
					}
				}
				c[character].armor[15] = item.itemid;
				if (c[character].items[itemnum].ident) c[character].missilenum = 1;
				else c[character].missilenum = 0;
				c[character].toggle = true;
				reply = true;
			}
			break;
		case 3:
			if (c[character].nohands + item.nohands > 2) {
				if (play) warn(8);
				goto out;
			}
			c[character].armor[3] = item.itemid;
			c[character].nohands++;
			reply = true;
			break;
		case 0:
			if ((c[character].armor[0] == 0) || (c[character].armor[1] == 0)) {
				reply = true;
				if (c[character].armor[0] == 0) c[character].armor[0] = item.itemid;
				else c[character].armor[1] = item.itemid;
				if (c[character].armor[0] == c[character].armor[1]) {
					c[character].armor[1] = 0;
					reply = false;
					if (play) warn(31);
					goto out;
				}
			} else {
				if (play) warn(9);
				goto out;
			}
			break;
		default:
			if (item.type < 20) c[character].armor[item.type] = item.itemid;
			reply = true;
			break;
	}
	if (reply) {
		c[character].items[itemnum].equip = true;
		/* Added in 5.1.5: cursed item auto-identifies and warns */
		if (item.pad1a[3]) {
			c[character].items[itemnum].ident = true;
			warn(7);
		}
		characterr = c[character];
		c[character].magst += item.st;
		/* Changed in 5.1.5: signed short AC clamped at 0 */
		if ((short)(item.ac + c[character].ac) < 0)
			c[character].ac = 0;
		else
			c[character].ac += item.ac;
		c[character].maglu += item.lu;
		c[character].magres += item.magres;
		c[character].spellpointsmax += item.spellpoints;
		c[character].spellpoints += item.spellpoints;
		c[character].damage += item.damage;
		if (c[character].damage > 110) c[character].damage = 110;
		c[character].movebonus += item.movement;
		movecalc(character);
		if ((item.sp1 > 59) && (item.sp1 < 100)) c[character].condition[item.sp2] = 0;
		if (item.sp1 == 122) c[character].attackbonus += item.sp2;
		if ((item.sp1 > 19) && (item.sp1 < 60)) {
			if (c[character].condition[item.sp1 - 20] > -1) c[character].condition[item.sp1 - 20] = 0;
			c[character].condition[item.sp1 - 20] += item.sp2;
		}
		if (item.sp3) {
			if (item.sp3 < 0) c[character].special[abs(item.sp3) - 1] += item.sp5;
			else if (item.sp3 < 16) c[character].spec[item.sp3 - 1] += item.sp5;
			else partycondition[item.sp3 - 30] -= abs(item.sp5);
		}
		if (item.sp4) {
			if (item.sp4 < 0) c[character].special[abs(item.sp4) - 1] += item.sp5;
			else if (item.sp4 < 16) c[character].spec[item.sp4 - 1] += item.sp5;
			else partycondition[item.sp4 - 30] -= abs(item.sp5);
		}
	}
	if (reply) if ((item.sound) && (play)) sound(600 + item.sound);
out:
	select[character] = reply;
	return reply;
}
