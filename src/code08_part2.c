/*
 * Realmz 1.2.2 — CODE 8 part 2 (0xA0081C86..0xA008392E).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern unsigned char identified;
extern PicHandle picButton;
extern short damage;
extern char regenerate, poisoned;
extern short ttt;
extern char monsterup;
extern short duration;
extern ControlHandle torch;
extern RGBColor greycolor;
extern char track[60];
extern char target[20][2];
extern char pos[10][2];
extern unsigned char nummon;
extern short loop;
extern short curControlValue;
extern Rect textrect;

extern void sound(short id);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void loaddark(short level);
extern void centerpict(short mode);
extern void updatetorch(void);
extern void heal(short who, short howmuch, short show);
extern void showresults(short tar, short special, short from);
extern void showresults2(short tar, short special);
extern void updatecharshort(short who, short forcebox);
extern void killbody(short who);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern void loaditem(short id);
extern void movecalc(short who);
extern short Rand(short range);
extern void delay(short t);
extern short getitemstr(short id);
extern short randrange(short low, short high);
extern short checkforitem(short id, short usecharge, short who);
extern void spelleffect(short who);
extern void bodyground(short body, short where);
extern void bodyfield(short body);
extern void centerfield(short x, short y);
extern void cleartarget(void);
extern void combatupdate2(short body);
extern short savevs(short which, short who);
extern short spelllist(short who, short special);

void pickrace(void);
void reduce(void);
void pickclass(void);
short removeitem();
short resist();
void resolvespell(void);
void ploticon(short id);
void ploticon3(short id, Rect r);
void plotitem(short id);

/****************************** pickrace (CODE 8 + 0x1C86, 696B) *****************************/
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
	TextSize(22);
	ForeColor(yellowColor);
	TextFont(font);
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

/****************************** reduce (CODE 8 + 0x1F3E, 790B) *******************************/
/* Decrement party/character timed conditions and apply regeneration, disease, poison, drain. */
void reduce(void)
{
	short i, j;
	Boolean tag = 0;
	Rect flamerect;

	if (partycondition[0] == 1) tag = 1;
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
		if (c[i].condition[10] && c[i].stamina > -10 && c[i].stamina < c[i].staminamax && !c[i].condition[25]) {
			damage = abs(c[i].condition[10]);
			heal(i, damage, 0);
			regenerate = 1;
			if (damage && incombat) showresults2(i, 0);
			else updatecharshort(i, 0);
			regenerate = 0;
		}
		if (c[i].condition[28] && c[i].stamina > 0 && c[i].condition[25] > -1) {
			damage = abs(c[i].condition[28]);
			c[i].stamina -= damage;
			spellinfo[20] = 7;
			if (c[i].stamina < 1) {
				killbody(i);
				flashmessage("\pDisease takes it's toll!", 30, 100, 100, 10122);
			} else if (incombat) {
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
				killbody(i);
				flashmessage("\pPoison takes it's toll!", 30, 100, 100, 684);
			} else if (incombat) {
				showresults2(i, 0);
			} else {
				updatecharshort(i, 0);
			}
			poisoned = 0;
		}
		if (c[i].condition[34]) {
			c[i].spellpoints -= c[i].condition[34];
			if (c[i].spellpoints < 0) c[i].spellpoints = 0;
			updatecharshort(i, 0);
		}
		if (c[i].condition[33] && c[i].spellpointsmax) {
			c[i].spellpoints += c[i].condition[33];
			if (c[i].spellpoints > c[i].spellpointsmax) c[i].spellpoints = c[i].spellpointsmax;
			updatecharshort(i, 0);
		}
		if (c[i].condition[29] == 1) {
			killparty--;
			c[i].traiter = 0;
		}
		for (j = 0; j < 40; j++) {
			if (c[i].condition[j] > 0) c[i].condition[j]--;
		}
	}
}

/****************************** pickclass (CODE 8 + 0x2254, 682B) ****************************/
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
	TextSize(18);
	ForeColor(yellowColor);
	TextFont(font);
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

/****************************** removeitem (CODE 8 + 0x24FE, 782B) ***************************/
/* Unequip item slot `itemnum` from `character`, reversing stat/condition/armor bonuses. */
short removeitem(character, itemnum, play, force)
short character;
short itemnum;
char play;
char force;
{
	short unused_s;
	Rect box2;
	Rect unused_r;

	if (incombat && character != q[lightthresh] && play) {
		warn(10);
		return 0;
	}
	box2.right = 640;
	box2.bottom = 460;
	box2.left = box2.right - 356;
	box2.top = box2.bottom - 119;
	loaditem(c[character].items[itemnum].id);
	if (item.pad1a[3] && !force) {
		warn(7);
		return 0;
	}
	switch (abs(item.type)) {
		case 2:
			c[character].armor[2] = 0;
			c[character].weaponsound = 38;
			c[character].nohands -= item.nohands;
			break;
		case 15:
			c[character].armor[15] = 0;
			break;
		case 3:
			c[character].nohands--;
			c[character].armor[3] = 0;
			break;
		case 0:
			if (c[character].armor[0] == item.itemid) c[character].armor[0] = 0;
			else c[character].armor[1] = 0;
			break;
		default:
			c[character].armor[abs(item.type)] = 0;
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
		if (c[character].condition[item.sp1 - 20] < 0) c[character].condition[item.sp1 - 20] = 0;
	}
	if (item.sound && play) sound(item.sound + 600);
	select[character] = 1;
	return 1;
}

/****************************** resist (CODE 8 + 0x280C, 922B) *******************************/
/* Check spell resistance / DRV / magic screen / missile dodge. Returns 0, 1, or 2 (DRV). */
short resist(who)
char who;
{
	short chance;
	long unused;

	reply = 0;
	if (spellinfo[8] == 1 || spellinfo[8] > 2) return 0;
	if (spellinfo[26] < 0 || spellinfo[27] == 0) {
		chance = 50;
		if (spellinfo[27] == 0) {
			if (who < 9) {
				chance = c[who].save[0];
			} else {
				chance = 45 + 4 * (unsigned char)monster[who - 10].pad0_0;
				if ((&monster[who - 10].pad1)[0]) chance += 10;
				if ((&monster[who - 10].pad1)[5]) chance += 10;
			}
		} else {
			if (who < 9) {
				chance += 5 * c[charup].level - 5 * (unsigned char)monster[who - 10].pad0_0;
			} else {
				chance += 5 * (unsigned char)monster[monsterup].pad0_0 - 5 * c[who].level;
			}
		}
		if (spellinfo[7]) chance += powerlevel * spellinfo[7];
		if (Rand(100) <= chance) {
			showresults2(who, -25);
			delay(0);
			return 2;
		}
	}
	if (who < 9) {
		for (ttt = castlevel; ttt < 5; ttt++) {
			if (c[who].condition[16 + ttt]) reply = 1;
		}
		if ((spellinfo[27] == 0 || spellinfo[27] == 5) && c[who].condition[25]) return 1;
		if (spellinfo[27] == 9 && inspell) {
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
		if (spellinfo[27] == 9 && inspell) {
			reply = 0;
			if (monster[who - 10].condition[8]) return 1;
			if (Rand(100) <= 4 * (unsigned char)monster[who - 10].pad0_2 - c[charup].missile - 2 * c[charup].level - spellinfo[3]) return 1;
		} else if (Rand(100) <= monster[who - 10].pad0_4[2] + powerlevel * spellinfo[9]) {
			reply = 1;
		}
	}
	return reply;
}

/****************************** resolvespell (CODE 8 + 0x2BA6, 2994B) ************************/
/* Resolve active spell effects (light, buffs, phase, summon, damage, conditions) on targets. */
void resolvespell(void)
{
	short unused_s;
	MonsterRecord monst;
	char spellclass, special;
	char misslecount = 1;
	char damagetype;
	short adjdam = 0;
	short i;
	char doesresist = 0;
	char *attr;

	duration = 0;
	damage = 0;
	special = abs(spellinfo[25]);
	damagetype = abs(spellinfo[26]);
	spellclass = spellinfo[27];
	duration = randrange(spellinfo[15], spellinfo[16]);
	if (spellinfo[17]) {
		for (i = 0; i < powerlevel; i++) {
			duration += randrange(spellinfo[17], spellinfo[18]);
		}
	}
	damage = Rand(spellinfo[12] - spellinfo[11]) + spellinfo[11] - 1;
	if (spellinfo[13]) {
		for (i = 0; i < powerlevel; i++) {
			damage += Rand(spellinfo[14] - spellinfo[13]) + spellinfo[13];
		}
	}
	adjdam = damage;
	if (spellinfo[23] == 7) {
		if (special == 50) {
			if (powerlevel * 30 > partycondition[0]) {
				partycondition[0] = powerlevel * 30 - 1;
				if (thePort == mainwin || thePort == look) {
					RGBBackColor(&greycolor);
					buttonrect = (**torch).contrlRect;
					downbutton(1);
					InsetRect(&buttonrect, 1, 1);
					EraseRect(&buttonrect);
					InsetRect(&buttonrect, -1, -1);
					updatetorch();
				}
				loaddark(powerlevel);
				if (FrontWindow() == look) centerpict(0);
			}
			inspell = 0;
			if (thePort == mainwin && checkforitem(805, 0, -1)) upbutton(1);
		} else {
			if (duration > partycondition[special]) partycondition[special] = duration;
			inspell = 0;
		}
		return;
	}
	if (special == 66) {
		if (!spellinfo[24]) spellinfo[24] = Rand(7);
		for (i = 0; i <= charnum; i++) {
			if (track[i]) {
				attr = &c[i].st;
				attr += (spellinfo[24] - 1);
				*attr += 1;
			}
		}
	}
	if (special == 57) {
		adjdam = damage = -damage;
		special = 0;
	}
	if (special == 56) {
		showresults(charup, special, q[lightthresh]);
		sound(699);
		spelleffect(charup);
		bodyground(charup, 0);
		bodyfield(charup);
		pos[charup][0] = target[0][0] - fieldx;
		pos[charup][1] = target[0][1] - fieldy;
		centerfield(pos[charup][0], pos[charup][1]);
		c[charup].pad2_10 = field[pos[charup][0] + fieldx][pos[charup][1] + fieldy];
		field[pos[charup][0] + fieldx][pos[charup][1] + fieldy] = charup;
		sound(658);
		spelleffect(charup);
		if (spellinfo[24]) lightthresh--;
		c[charup].pad1a = 1;
		return;
	}
	if (special == 58) {
		if (nummon > 49) {
			cleartarget();
			targetnum = 0;
			loop = 6;
			flashmessage("\pSorry, this battle has reached it's limit of monsters.", 50, 100, 0, 6000);
			inspell = 0;
			combatupdate2(charup);
			return;
		} else {
			spelllist(0, special);
			return;
		}
	}
	if (spellinfo[23] == 9) {
		if (incombat) {
			flashmessage("\pThis spell affects all those friendly to the caster.", 342, 305, 6001, -1);
			delay(0);
		}
	} else if (spellinfo[23] == 10) {
		flashmessage("\pThis spell affects all enemies of the caster.", 342, 305, 6001, -1);
		delay(0);
	}
	for (i = 0; i < 60; i++) {
		if (track[i] > 0) {
doagain:
			monst = monster[i - 10];
			damage = adjdam;
			if (i < 9) {
				if (i != q[lightthresh] && c[i].spellpointsmax && c[i].condition[35]) {
					c[i].spellpoints += curControlValue;
				}
			} else {
				if (i != q[lightthresh] && monster[i - 10].pad64[0] && monster[i - 10].condition[35]) {
					monster[i - 10].pad64[0] += curControlValue;
				}
			}
			doesresist = resist(i);
			if (!doesresist || !incombat) {
				if (i < 9) {
					if (damagetype < 8 && damagetype) {
						if (savevs(damagetype - 1, i)) {
							if (damage) {
								damage /= 2;
							} else {
								showresults(i, -24, q[lightthresh]);
								goto out;
							}
						}
						if (damage && c[i].condition[damagetype + 10]) damage /= 2;
					}
				} else if (damagetype < 8 && damagetype) {
					if (savevs(damagetype - 1, i)) {
						if (damage) {
							damage /= 2;
						} else {
							showresults(i, -24, q[lightthresh]);
							goto out;
						}
					}
					if (damage && monst.condition[damagetype + 10]) damage /= 2;
					if (monst.immune[spellclass] && spellclass < 6) {
						damage = 0;
						showresults(i, -4, q[lightthresh]);
						continue;
					}
				}
				if (special < 41 && special) {
					if (i > 9) {
						if (monster[i - 10].condition[special - 1] > -1) {
							if (spellinfo[25] < 0) monster[i - 10].condition[special - 1] = 1;
							else monster[i - 10].condition[special - 1] += duration;
						}
					} else {
						if (c[i].condition[special - 1] > -1) {
							if (spellinfo[25] < 0) c[i].condition[special - 1] = 1;
							else c[i].condition[special - 1] += duration;
						}
					}
				} else if (special > 99) {
					if (i > 9) monster[i - 10].condition[special - 101] = 0;
					else c[i].condition[special - 101] = 0;
				}
				if (spelllist(i, special)) {
					if (!adjdam && special) {
						sound(spellinfo[22] + 600);
						showresults(i, special, q[lightthresh]);
						spelleffect(i);
					}
				}
				if (special == 49) adjdam = damage;
				if (adjdam && !damage) damage = 1;
				if (i < 9 && adjdam && c[i].stamina > -10) {
					sound(spellinfo[22] + 600);
					if (damage < 0) {
						heal(i, abs(damage), 0);
					} else {
						if (c[i].stamina < 0 && damage > 0) continue;
						c[i].stamina -= damage;
						select[i] = -1;
						if (damage > 0) c[i].pad1a = 1;
						if (c[i].stamina < 1 && c[i].stamina + damage > 0) {
							killbody(i);
						} else {
							showresults(i, special, q[lightthresh]);
							spelleffect(i);
							if (!incombat) {
								delay(0);
								SetPort(mainwin);
								EraseRect(&textrect);
							}
						}
					}
				} else if (adjdam) {
					sound(spellinfo[22] + 600);
					monster[i - 10].pad4_c = 1;
					monster[i - 10].stamina -= damage;
					if (monster[i - 10].stamina < 1) {
						killbody(i);
					} else {
						if (damage) showresults(i, 0, q[lightthresh]);
						spelleffect(i);
						if (spellclass == 9 && misslecount++ < spellinfo[5]) goto doagain;
					}
				}
			} else if (spellinfo[27] == 9) {
				sound(652);
				showresults(i, -10, q[lightthresh]);
			} else if (doesresist == 1) {
				sound(133);
				showresults(i, -3, q[lightthresh]);
			}
out:
			if (incombat) {
				if (inspell && spellinfo[23] > 8) delay(5);
				else delay(0);
			}
		}
	}
	if ((spellinfo[23] == 9 || spellinfo[23] == 10) && incombat) {
		flashmessage("\p", 342, 305, 0, -1);
	}
}

/****************************** ploticon (CODE 8 + 0x3758, 86B) ******************************/
/* Draw 32x32 cicn `id` at global `icon` rect (top, left). */
void ploticon(short id)
{
	icon.right = icon.left + 32;
	icon.bottom = icon.top + 32;
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if (iconhand) {
		PlotCIcon(&icon, iconhand);
		DisposCIcon(iconhand);
	}
}

/****************************** ploticon3 (CODE 8 + 0x37AE, 56B) *****************************/
/* Draw cicn `id` scaled to `r` and immediately dispose the handle. */
void ploticon3(short id, Rect r)
{
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if (iconhand) {
		PlotCIcon(&r, iconhand);
		DisposCIcon(iconhand);
	}
}

/****************************** plotitem (CODE 8 + 0x37E6, 328B) *****************************/
/* Draw item icon and name in the shop/swap list (unidentified items use outline TextFace). */
void plotitem(short id)
{
	loaditem(id);
	if (gCurCtrl == gRightCtrl) {
		icon.left = 390;
		if (!id && cr != -1) item.icon = 0;
	} else {
		icon.left = 10;
		if (!id) item.icon = 0;
	}
	icon.bottom = icon.top + 32;
	icon.right = icon.left + 250;
	MoveTo(icon.left + 34, icon.bottom - 15);
	EraseRect(&icon);
	icon.right = icon.left + 32;
	if (item.icon) {
		if (inshop) ploticon3(176, icon);
		iconhand = 0L;
		iconhand = GetCIcon(item.icon);
		if (iconhand) {
			PlotCIcon(&icon, iconhand);
			DisposCIcon(iconhand);
		}
		ForeColor(blackColor);
		GetIndString(tempstr, getitemstr(item.itemid) + identified, item.type);
		if (!identified) TextFace(outline);
		DrawString(tempstr);
	}
	TextFace(0);
	identified = 0;
}
