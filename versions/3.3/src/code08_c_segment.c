/*
 * Realmz 3.3 -- CODE 8 Part C1 (0xA0084730 .. 0xA008589F).
 *
 * pickrace, reduce, pickclass, removeitem, resist.
 */

#define nummon _old_nummon
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#include "realmz_globals.h"
#undef nummon
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef MonsterRecord
#undef monster

extern short gStop, incombat, inspell, reply;

typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short underneath[2][2];
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[46];
} MonsterRecord;

extern MonsterRecord monster[];
extern MonsterRecord char_extra[];

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString

extern PicHandle picButton;
extern short damage, regenerate, poisoned, ttt;
extern char monsterup;
extern PixPatHandle gBackPat;
extern GrafPtr thePort;
extern short GlobalLeft, GlobalTop;
extern char levitate_flag, levitate_redraw, traitorcount;

extern void sound(short id);
extern void drawmap(short mode);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void loaddark(short level);
extern void centerpict(short mode);
extern void updatetorch(void);
extern void heal(short who, short howmuch, short show);
extern void showresults2(short tar, short special);
extern void updatecharshort(short who, short forcebox);
extern void killbody(short who, short mode);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern void loaditem(short id);
extern void movecalc(short who);
extern short Rand(short range);
extern void delay(short ticks);
extern void ploticon3(short id, Rect r);

void pickrace(void);
void reduce(void);
void pickclass(void);
short removeitem();
short resist();

/****************************** pickrace (CODE 8 + 0x4730, 756B) *****************************/
/* Character generation race selection dialog (DLOG 134, STR# 129, 9 races x 8 castes). */
void pickrace(void)
{
	short olditem = 2;
	char canrace[8][9] = {
		{1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 1, 1, 0, 1, 0, 0, 0, 0},
		{1, 1, 1, 0, 1, 1, 1, 0, 0},
		{1, 1, 1, 1, 1, 0, 0, 1, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 1, 1, 0, 1, 1, 0, 1, 0},
		{1, 1, 1, 1, 1, 1, 1, 0, 0},
		{1, 1, 1, 0, 1, 1, 0, 1, 0}
	};

	gGeneration = GetNewDialog(134, 0L, (WindowPtr)-1L);
	gStop = 0;
	SetPort(gGeneration);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextSize(22);
	ForeColor(yellowColor);
	TextFont(font);
	MoveWindow(gGeneration, GlobalLeft + 240, GlobalTop + 25, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
	for (t = 2; t < 11; t++) {
		GetDItem(gGeneration, t, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		GetIndString(tempstr, 129, t - 1);
		DrawPicture(picButton, &itemRect);
		MoveTo(itemRect.left + 30, itemRect.top + 25);
		DrawString(tempstr);
		if (!canrace[characterl.caste - 1][t - 2]) {
			GetDItem(gGeneration, t + 9, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightRed, &itemRect);
		}
	}
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit == 21 || itemHit == 1) {
			GetDItem(gGeneration, 21, &itemType, &itemHandle, &buttonrect);
			if (characterl.race) {
				ploticon3(133, buttonrect);
				sound(6001);
				gStop = 1;
			} else {
				sound(6000);
			}
		} else if (!canrace[characterl.caste - 1][itemHit - 2]) {
			sound(6000);
		} else {
			GetDItem(gGeneration, itemHit + 20, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			sound(130);
			GetDItem(gGeneration, olditem + 9, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightYellow, &itemRect);
			characterl.race = itemHit - 1;
			GetDItem(gGeneration, itemHit + 9, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightGreen, &itemRect);
			olditem = itemHit;
			upbutton(0);
		}
	}
	SetPort(background);
	BackColor(blackColor);
	DisposDialog(gGeneration);
}

/****************************** reduce (CODE 8 + 0x4A24, 978B) *******************************/
/* Decrement party/character timed conditions and apply regeneration, disease, poison, drain. */
void reduce(void)
{
	short i, j;
	Boolean tag = 0;
	Boolean had_lev = 0;
	Rect flamerect;

	if (partycondition[0] == 1) tag = 1;
	if (partycondition[4]) had_lev = 1;
	SetRect(&flamerect, 367, 330, 399, 362);
	for (i = 1; i < 10; i++) {
		if (partycondition[i] == 1 && i != 5) {
			SetPort(mainwin);
			EraseRect(&flamerect);
		}
		if (i == 5) OffsetRect(&flamerect, -156, 40);
		OffsetRect(&flamerect, 39, 0);
	}
	for (i = 0; i < 10; i++) {
		if (partycondition[i] > 0) partycondition[i]--;
	}
	if (partycondition[0]) partycondition[0]--;
	if (!incombat) {
		if (!partycondition[4] && had_lev && !levitate_flag && indung) {
			warn(95);
			levitate_redraw = 1;
			drawmap(0);
		}
		if (partycondition[0] / 30 != (partycondition[0] + 1) / 30) {
			loaddark(partycondition[0] / 30 + 1);
			centerpict(0);
		} else if (tag) {
			loaddark(0);
			centerpict(0);
			updatetorch();
		}
	}
	for (i = 0; i <= charnum; i++) {
		if (c[i].condition[10] && c[i].stamina > -10 && c[i].stamina < c[i].staminamax && !c[i].condition[25]
			&& ((incombat && c[i].stamina > 0) || !incombat)) {
			damage = abs(c[i].condition[10]);
			heal(i, damage, 0);
			regenerate = 1;
			if (damage && incombat && c[i].inbattle) showresults2(i, 0);
			else updatecharshort(i, 0);
			regenerate = 0;
		}
		if (c[i].condition[28] && c[i].stamina > 0 && c[i].condition[25] > -1) {
			damage = abs(c[i].condition[28]);
			c[i].stamina -= damage;
			spellinfo[20] = 7;
			if (c[i].stamina < 1) {
				killbody(i, 0);
				flashmessage((StringPtr)"\pDisease takes it's toll!", 30, 100, 100, 10122);
			} else if (incombat && c[i].inbattle) {
				showresults2(i, 29);
			} else {
				updatecharshort(i, 0);
			}
		}
		if (c[i].condition[9] && c[i].stamina > 0 && c[i].condition[25] > -1) {
			spellinfo[20] = 7;
			damage = abs(c[i].condition[9]);
			c[i].stamina -= damage;
			poisoned = 1;
			if (c[i].stamina < 1) {
				killbody(i, 0);
				flashmessage((StringPtr)"\pPoison takes it's toll!", 30, 100, 100, 684);
			} else if (incombat && c[i].inbattle) {
				showresults2(i, 0);
			} else {
				updatecharshort(i, 0);
			}
			poisoned = 0;
		}
		if (c[i].condition[34]) {
			c[i].spellpoints -= abs(c[i].condition[34]);
			if (c[i].spellpoints < 0) c[i].spellpoints = 0;
			updatecharshort(i, 0);
		}
		if (c[i].condition[33] && c[i].spellpointsmax) {
			c[i].spellpoints += abs(c[i].condition[33]);
			if (c[i].spellpoints > c[i].spellpointsmax) c[i].spellpoints = c[i].spellpointsmax;
			updatecharshort(i, 0);
		}
		if (c[i].condition[29] && c[i].traiter) {
			c[i].traiter = 0;
			killparty--;
			traitorcount--;
		}
		for (j = 0; j < 40; j++) {
			if (c[i].condition[j] > 0) c[i].condition[j]--;
		}
		/* Added in 3.3: decrement 6 timed conditions on char_extra[i] */
		for (j = 0; j < 6; j++) {
			if (char_extra[i].condition[j] > 0) char_extra[i].condition[j]--;
		}
	}
}

/****************************** pickclass (CODE 8 + 0x4DF6, 742B) ****************************/
/* Character generation social/background class selection dialog (DLOG 130, STR# 130). */
void pickclass(void)
{
	short olditem = 2;
	char canclass[8][7] = {
		{0, 0, 0, 0, 0, 0, 0},
		{1, 0, 0, 0, 0, 0, 1},
		{0, 1, 1, 1, 1, 1, 0},
		{0, 0, 0, 0, 1, 1, 1},
		{1, 1, 1, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 1, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0}
	};

	gGeneration = GetNewDialog(130, 0L, (WindowPtr)-1L);
	gStop = 0;
	SetPort(gGeneration);
	/* Added in 3.3: patterned dialog background */
	BackPixPat(gBackPat);
	TextSize(18);
	ForeColor(yellowColor);
	TextFont(font);
	MoveWindow(gGeneration, GlobalLeft + 240, GlobalTop + 72, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
	for (t = 2; t < 9; t++) {
		GetDItem(gGeneration, t, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		GetIndString(tempstr, 130, t - 1);
		DrawPicture(picButton, &itemRect);
		MoveTo(itemRect.left + 30, itemRect.top + 25);
		DrawString(tempstr);
		if (canclass[characterl.caste - 1][t - 2]) {
			GetDItem(gGeneration, t + 8, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightRed, &itemRect);
		}
	}
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit != 17 && itemHit != 1) {
			if (!canclass[characterl.caste - 1][itemHit - 2]) {
				GetDItem(gGeneration, itemHit + 16, &itemType, &itemHandle, &buttonrect);
				downbutton(0);
				sound(130);
				GetDItem(gGeneration, olditem + 8, &itemType, &itemHandle, &itemRect);
				DrawPicture(picLightYellow, &itemRect);
				characterl.pad3c_b = itemHit - 1;
				GetDItem(gGeneration, itemHit + 8, &itemType, &itemHandle, &itemRect);
				DrawPicture(picLightGreen, &itemRect);
				olditem = itemHit;
				upbutton(0);
			} else {
				sound(6000);
			}
		} else {
			if (characterl.pad3c_b) {
				GetDItem(gGeneration, 17, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				gStop = 1;
				sound(6001);
			} else {
				sound(6000);
			}
		}
	}
	DisposDialog(gGeneration);
}

/****************************** removeitem (CODE 8 + 0x50DC, 898B) ***************************/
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
	loaditem(c[character].items[itemnum].id);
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
		default:
			/* Changed in 3.3: guard armor[] bounds < 20 */
			if (item.type < 20) c[character].armor[abs(item.type)] = 0;
			break;
	}
	if (item.sp3) {
		if (item.sp3 < 0) c[character].special[abs(item.sp3) - 1] -= item.sp5;
		else if (item.sp3 < 16) ((char *)&c[character].f1f1)[item.sp3 - 1] -= item.sp5;
		else partycondition[item.sp3 - 30] -= item.sp5;
	}
	if (item.sp4) {
		if (item.sp4 < 0) c[character].special[abs(item.sp4) - 1] -= item.sp5;
		else if (item.sp4 < 16) ((char *)&c[character].f1f1)[item.sp4 - 1] -= item.sp5;
		else partycondition[item.sp4 - 30] -= item.sp5;
	}
	c[character].items[itemnum].equip = 0;
	c[character].magst -= item.st;
	c[character].maglu -= item.lu;
	c[character].magres -= item.magres;
	c[character].ac -= item.ac;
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

/****************************** resist (CODE 8 + 0x545E, 1090B) ******************************/
/* Check spell resistance / DRV / magic screen / missile dodge. Returns 0, 1, or 2 (DRV). */
short resist(who)
char who;
{
	short chance;

	reply = 0;
	/* Changed in 3.3: exclude damagetype == -9 from DRV check */
	if ((spellinfo[26] < 0 && abs(spellinfo[26]) != 9) || spellinfo[27] == 0) {
		chance = 35;
		if (spellinfo[27] == 0) {
			if (who < 9) {
				chance = c[who].save[0];
			} else {
				chance = 35 + 4 * monster[who - 10].pad0_0;
				if ((&monster[who - 10].pad1)[0]) chance += 5;
				if ((&monster[who - 10].pad1)[5]) chance += 5;
			}
		} else {
			if (who < 9) chance += 5 * c[who].level;
			else chance += 5 * monster[who - 10].pad0_0;
			if (q[lightthresh] < 9) chance -= 5 * c[charup].level;
			else chance -= 5 * monster[monsterup].pad0_0;
		}
		if (spellinfo[7]) chance += powerlevel * spellinfo[7];
		if (Rand(100) <= chance) {
			showresults2(who, -25);
			delay(0);
			return 2;
		}
	}
	/* Added in 3.3: monster immunity or magres >= 101 immediately resists */
	if (who > 9 && spellinfo[27] <= 6 &&
	    (monster[who - 10].immune[spellinfo[27]] || monster[who - 10].pad0_4[2] >= 101)) {
		return 1;
	}
	if ((spellinfo[8] == 1 || spellinfo[8] > 2) && abs(spellinfo[27]) != 9) return 0;
	if (who < 9) {
		for (ttt = castlevel; ttt < 5; ttt++) {
			if (c[who].condition[ttt + 16]) reply = 1;
		}
		if ((spellinfo[27] == 0 || spellinfo[27] == 5) && c[who].condition[25]) return 1;
		if (abs(spellinfo[27]) == 9 && inspell) {
			reply = 0;
			if (c[who].condition[8]) return 1;
			if (Rand(100) <= c[who].dodge - spellinfo[3]) return 1;
		} else if (Rand(100) <= c[who].magres + powerlevel * spellinfo[9]) {
			return 0;
		}
	} else {
		for (ttt = castlevel; ttt < 5; ttt++) {
			if (monster[who - 10].condition[ttt + 16]) reply = 1;
		}
		if ((spellinfo[27] == 0 || spellinfo[27] == 5) && monster[who - 10].condition[25]) return 1;
		if (abs(spellinfo[27]) == 9 && inspell) {
			reply = 0;
			if (monster[who - 10].condition[8]) return 1;
			if (Rand(100) <= 5 * monster[who - 10].pad0_2 - c[charup].missile - 2 * c[charup].level - spellinfo[3]) return 1;
		} else if (Rand(100) <= monster[who - 10].pad0_4[2] + powerlevel * spellinfo[9]) {
			reply = 1;
		}
	}
	return reply;
}
