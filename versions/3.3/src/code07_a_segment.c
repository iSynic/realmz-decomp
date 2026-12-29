/*
 * Realmz 3.3 -- CODE 7 Part A1 (modify, cancast, itemcost: 0x0004 .. 0x034B).
 */

#include "realmz_globals.h"

extern short incombat_w;
extern short shop_inflation;

extern void scratch(short location);
extern void in(void);
extern void portrait(short mode);
extern void iconpicture(short mode);
extern void updatemain(short a, short b);
extern void warn(short id);

void modify(short mode);
short cancast(short who);
void itemcost(short mode);

/****************************** modify (0xA0070004, 346B) ******************************/
/* Loads selected party member's character file, updates portrait or icon, and saves. */
void modify(short mode)
{
	FILE *fp = NULL;
	char name[256];

	strcpy(name, c[charselectnew].name);
	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if ((fp = fopen(filename, "rb")) == NULL) scratch(119);
	fread(&characterl, sizeof(characterl), 1, fp);
	fclose(fp);
	in();

	switch (mode) {
		case 1:
			characterl = c[charselectnew];
			portrait(0);
			updatemain(FALSE, 0);
			in();
			break;
		case 2:
			characterl = c[charselectnew];
			iconpicture(0);
			updatemain(FALSE, 0);
			in();
			break;
	}

	if ((fp = fopen(filename, "w+b")) == NULL) scratch(120);
	fwrite(&characterl, sizeof(characterl), 1, fp);
	fclose(fp);
	warn(20);
	updatemain(TRUE, -1);
}

/****************************** cancast (0xA007015E, 156B) *****************************/
/* Returns TRUE if party member who is able to cast spells right now. */
short cancast(short who)
{
	char ok = TRUE;

	if (who < 10) {
		if (c[who].condition[29] || c[who].condition[39] || c[who].condition[1] ||
		    c[who].condition[5] || c[who].condition[25] ||
		    c[who].spellpoints < 1 || c[who].stamina < 1)
			ok = FALSE;
		if (incombat_w && c[who].pad1a)
			ok = FALSE;
		if (c[who].caste != 3 && c[who].caste < 6)
			ok = FALSE;
	}
	return ok;
}

/****************************** itemcost (0xA00701FA, 338B) ****************************/
/* Scales item.cost by shop inflation (mode 0 = buy, 1 = sell capped at 100%). */
void itemcost(short mode)
{
	float newcost;

	newcost = abs(item.pad1a[1]);
	if (!mode) newcost *= shop_inflation;
	else {
		if (shop_inflation > 100) newcost *= 100;
		else newcost *= shop_inflation;
	}
	newcost /= 100;
	if (newcost > 32000) newcost = 32000;
	item.pad1a[1] = newcost;
}
