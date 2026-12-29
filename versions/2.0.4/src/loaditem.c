/* Realmz 2.0.4 -- loaditem.c */

/****************************** loaditem (CODE 06 + 0x4948, 252B) ****************************/
/* Copy 100-byte ItemRecord `id` from in-memory item tables (allweapons..allsupply) into `item`. */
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
}
