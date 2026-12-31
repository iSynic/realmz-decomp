/* Realmz 6.1.2 -- loaditem.c */

/****************************** loaditem (0xA004FF3A, 258B) *********************************/
/* Copy 100-byte ItemRecord `id` from in-memory item tables into `item` and normalize type. */
void loaditem(short id)
{
	short temp;

	id = abs(id);
	temp = (id / 200) * 200;
	switch (temp) {
		case 0:
			item = allweapons[id - temp];
			break;
		case 200:
			item = allarmor[id - temp];
			break;
		case 400:
			item = allhelms[id - temp];
			break;
		case 600:
			item = allmagic[id - temp];
			break;
		case 800:
			item = allsupply[id - temp];
			break;
	}
	item.type = abs(item.type);
}

/****************************** loaditemnotype (0xA0050048, 238B) ***************************/
/* Copy 100-byte ItemRecord `id` into `item` without clearing negative (cursed/quest) type. */
void loaditemnotype(short id)
{
	short temp;

	id = abs(id);
	temp = (id / 200) * 200;
	switch (temp) {
		case 0:
			item = allweapons[id - temp];
			break;
		case 200:
			item = allarmor[id - temp];
			break;
		case 400:
			item = allhelms[id - temp];
			break;
		case 600:
			item = allmagic[id - temp];
			break;
		case 800:
			item = allsupply[id - temp];
			break;
	}
}
