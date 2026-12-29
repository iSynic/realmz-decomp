/*
 * Realmz 2.0.4 -- CODE 06 part 1 (iteminfo, killbody, levelup, loadsavedgame) decompilation target.
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_b_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) Realmz 2.0.4 monster record */
typedef struct {
	char pad0[8];          /* +0x00 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2[0x5C];       /* +0x0C .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4[3];          /* +0x75 .. +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char tail[0x30];       /* +0xA2 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

extern MonsterRecord204 monster204[];
extern short incombat_w;
extern short nummon_w;
extern char numenemy;
extern short GlobalLeft;
extern short GlobalTop;
extern RGBColor greencolor;
extern char viewtype;
extern char extra_save[10];
extern char reg_flag;
extern char ctd3_buf[0x28];
extern char note_buf204[0x10C];

extern void loaditem(short id);
extern short getselection(short id);
extern void textbox(short strid, short idx, short a, short b, Rect r);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, char *str);
extern void ploticon2(short id);
extern void center(short mon);
extern void updatelight(short mon, short flag);
extern void showresults(short mon, short code);
extern void bodyground(short mon, short flag);
extern void bodyfield(short mon);
extern void sound(short id);
extern void updatecharshort(short mon, short flag);
extern void delay(short t);
extern void updatecontrols(void);
extern void partyloss(short flag);
extern void spelleffect(short mon);
extern void stub_seg02_017(short a);
extern void stub_seg05_060(short a);
extern short Rand(short n);
extern short randrange(short a, short b);
extern void addspells(short caste, short level);
extern void plotportrait(short id, Rect r, short caste);
extern void updatespec(short caste, short mode);
extern void stub_seg07_104(short who, short flag);
extern short fileprep(short mode);
extern void warn(short id);
extern void centerpict(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern short checkdemo(void);
extern short checksave(char *s, short mode);
extern void stub_seg13_227(short v);
extern void scratch(short err);
extern void stub_seg11_179(char *s, short mode);
extern void stub_seg09_145(short v);
extern void loadland();
extern void loadlog(short id);
extern void stub_seg11_181(short v);
extern void setspellsmenu(void);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString

void iteminfo(short id, short ident, short charge, short flag);
void killbody(short mon);
short levelup();
short loadsavedgame(void);

/***************************** iteminfo (CODE 06 + 0x28B0, 1006B) ****************************/
/* Show item properties, bonuses, and class/race restrictions in DLOG 149. */
void iteminfo(short id, short ident, short charge, short flag)
{
	DialogPtr info;

	loaditem(id);

	info = GetNewDialog(149, 0L, (WindowPtr)-1L);
	SetPort(info);
	gCurrent = info;
	ForeColor(yellowColor);

	GetDItem(info, 2, &itemType, &itemHandle, &icon);
	MoveWindow(info, GlobalLeft + 285, GlobalTop, 0);
	ShowWindow(info);
	DrawDialog(info);

	if (item.pad1a[3] && !flag)
		textbox(getselection(item.itemid) + (2 * ident), item.pad1a[3], 0, 1, icon);
	else
		textbox(getselection(item.itemid) + (2 * ident), item.pad08, 0, 1, icon);

	RGBForeColor(&greencolor);
	DialogNum(16, item.pad1a[0] + item.pad60[0] * charge);
	if (item.nohands) DialogNum(19, item.nohands);

	RGBForeColor(&cyancolor);
	if (item.caste[9]) DialogNum(5, item.caste[9]);
	if (item.caste[10]) DialogNum(6, item.caste[10]);

	if (ident && !item.pad1a[3]) {
		if (item.sp1 > 19) {
			ForeColor(yellowColor);
			GetDItem(info, 3, &itemType, &itemHandle, &icon);
			textbox(136, item.sp1 - 19, 0, 1, icon);
		}
		RGBForeColor(&greencolor);
		if (item.st) DialogNum(14, item.st);
		if (item.lu) DialogNum(15, item.lu);
		if (item.ac) DialogNum(17, item.ac);
		if (item.movement) DialogNum(18, item.movement);
		if (item.magres) DialogNum(20, item.magres);
		if (item.spellpoints) DialogNum(21, item.spellpoints);
		if (item.damage) DialogNum(13, item.damage);

		RGBForeColor(&cyancolor);
		if (item.caste[14]) DialogNum(11, item.caste[14]);
		if (item.caste[15]) DialogNum(12, item.caste[15]);
		if (item.caste[16]) DialogNum(10, item.caste[16]);
		if (item.caste[11]) DialogNum(7, item.caste[11]);
		if (item.caste[12]) DialogNum(8, item.caste[12]);
		if (item.caste[13]) DialogNum(9, item.caste[13]);

		GetDItem(info, 26, &itemType, &itemHandle, &icon);
		if (item.pad1a[1] > -1) DrawPicture(picLightYellow, &icon);
	}

	for (t = 27; t < 44; t++) {
		GetDItem(info, t, &itemType, &itemHandle, &icon);
		if (item.race[t - 26] == 0) DrawPicture(picLightYellow, &icon);
	}

	GetDItem(info, 4, &itemType, &itemHandle, &icon);
	ploticon2(item.icon);

	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (gTheEvent.what == mouseDown || gTheEvent.what == keyDown) break;
	}
	DisposDialog(info);
	FlushEvents(everyEvent, 0);
}

/****************************** killbody (CODE 06 + 0x2C9E, 1110B) ***************************/
/* Handle a party member (mon <= 9) or monster (mon > 9) falling unconscious or dying. */
void killbody(short mon)
{
	Rect iconrect;
	short t, tempstamina, escape = 0;

	if (incombat_w) {
		if (mon > 9) {
			/********** monster killed in combat **********/
			tempstamina = monster204[mon - 10].stamina;
			monster204[mon - 10].stamina = 1;
			center(mon);
			monster204[mon - 10].stamina = tempstamina;
			size = monster204[mon - 10].size;
			iconrect.top = monpos[mon - 10][1] * 32;
			iconrect.left = monpos[mon - 10][0] * 32;
			if (monster204[mon - 10].traiter) killmon++;
			monster204[mon - 10].traiter = 0;
			monster204[mon - 10].movement = 0;
			for (t = 0; t < 40; t++) monster204[mon - 10].condition[t] = 0;
		} else {
			/********** party character downed in combat **********/
			temp = c[mon].stamina;
			c[mon].stamina = 1;
			iconrect.top = pos[mon][1] * 32;
			iconrect.left = pos[mon][0] * 32;
			c[mon].stamina = temp;
			size = c[mon].inbattle = 0;
			if (temp > -10) c[mon].bleeding = 1;
			c[mon].position = -1;
			updatelight(mon, 0);
			if (c[mon].traiter) killmon++;
			else if (!c[mon].traiter && c[mon].condition[25] < 1) killparty++;
			c[mon].condition[25] = 0;
			for (t = 0; t < 40; t++) if (c[mon].condition[t] > 0) c[mon].condition[t] = 0;
		}

		iconrect.bottom = iconrect.top + 32;
		iconrect.right = iconrect.left + 32;
		if (size == 1 || size == 3) iconrect.top -= 32;
		if (size > 1) iconrect.left -= 32;

		SetPort(look);
		iconhand = 0L;
		iconhand = GetCIcon(2015 + size);
		if (iconhand) {
			PlotCIcon(&iconrect, iconhand);
			DisposeCIcon(iconhand);
		}

		for (t = 1; t < 57; t++) if (q[t] == mon) q[t] = -1;
		if (mon < 9) {
			if (c[mon].stamina > -10) showresults(mon, -11);
			else showresults(mon, -2);
		} else {
			if (monster204[mon - 10].type1) showresults(mon, -14);
			else if (monster204[mon - 10].stamina > -10) showresults(mon, -11);
			else showresults(mon, -2);
		}

		bodyground(mon, 0);
		bodyfield(mon);
		if (mon > 9) {
			monster204[mon - 10].f6c = 0;
			monster204[mon - 10].f70 = 0;
			monster204[mon - 10].f6e = 0;
			monster204[mon - 10].f72 = 0;
		}
		EraseRect(&spellrect);
	} else {
		if (incombat_w) spelleffect(mon);
		killparty++;
		sound(132);
		updatecharshort(mon, 1);
		MoveTo(30, 400);
		if (c[mon].stamina < -9) DrawString("\pDeath!");
		else DrawString("\pUnconscious!");
		delay(0);
		if (mon == charselectnew) updatecontrols();
		EraseRect(&textrect);
	}

	if (killparty > charnum) partyloss(0);

	for (t = 0; t <= charnum; t++) {
		if (c[t].position == -1 || c[t].stamina < 1 || c[t].traiter || c[t].condition[25])
			escape++;
	}
	if (escape > charnum) {
		killmon = numenemy;
		for (t = 0; t < 50; t++) {
			monster204[t].traiter = 0;
			monster204[t].stamina = 1;
		}
		stub_seg02_017(2);
		stub_seg05_060(0);
	}

	for (t = 0; t <= charnum; t++) if (c[t].target == mon) c[t].target = -1;
	for (t = 0; t < nummon_w; t++) if (monster204[t].target == mon) monster204[t].target = -1;
}

/****************************** levelup (CODE 06 + 0x30F4, 1984B) ***************************/
/* Advance `character` by one level. If `mode` == 0, play fanfare and show DLOG 150. */
short levelup(character, mode)
char character;
char mode;
{
	DialogPtr levelup;
	Boolean alive = 1;
	short temp;
	char tohit, spellpoints, stamina, magres;

	if (!mode) sound(3002);
	c[character].level++;
	characterl = c[character];
	spellpoints = tohit = 0;
	needupdate = 1;
	templong = characterl.age;
	templong = templong / 365;

	/********** award caste-specific bonuses, attacks, and spells **********/
	switch (characterl.caste) {
		case 1: /* Fighter */
			tohit = 5;
			characterl.missile += Rand(4);
			characterl.dodge++;
			characterl.spec[2] += randrange(0, 1);
			switch (characterl.level) {
				case 5: characterl.normattacks++; break;
				case 10: characterl.normattacks++; break;
				case 15: characterl.normattacks++; break;
				case 20: characterl.normattacks++; break;
			}
			break;
		case 2: /* Martial Artist */
			tohit = 4;
			characterl.missile += Rand(3);
			characterl.f1ef += 2;
			characterl.dodge++;
			characterl.spec[2] += randrange(0, 2);
			switch (characterl.level) {
				case 4: characterl.normattacks++; break;
				case 5:
					if (characterl.condition[15] > 0) characterl.condition[15] = -1;
					else characterl.condition[15]--;
					break;
				case 7: characterl.normattacks++; break;
				case 10:
					if (characterl.condition[14] > 0) characterl.condition[14] = -1;
					else characterl.condition[14]--;
					break;
				case 11: characterl.normattacks++; break;
				case 15:
					characterl.normattacks++;
					if (characterl.condition[10] > 0) characterl.condition[10] = -1;
					else characterl.condition[10]--;
					break;
				case 19: characterl.normattacks++; break;
				case 23: characterl.normattacks++; break;
			}
			break;
		case 3: /* Crusader */
			tohit = 5;
			characterl.dodge++;
			characterl.spec[2] += randrange(0, 1);
			if (characterl.level > 6) spellpoints = characterl.level + Rand(characterl.wi + 3);
			addspells(3, characterl.level);
			switch (characterl.level) {
				case 6: characterl.normattacks++; break;
				case 12: characterl.normattacks++; break;
				case 18: characterl.normattacks++; break;
				case 24: characterl.normattacks++; break;
			}
			break;
		case 4: /* Archer */
			tohit = 5;
			characterl.spec[2] += randrange(0, 1);
			characterl.dodge++;
			characterl.missile += Rand(6) + 1;
			switch (characterl.level) {
				case 5: characterl.normattacks++; break;
				case 11: characterl.normattacks++; break;
				case 17: characterl.normattacks++; break;
				case 23: characterl.normattacks++; break;
			}
			break;
		case 5: /* Rogue */
			tohit = 3;
			characterl.dodge++;
			characterl.missile += Rand(4);
			break;
		case 6: /* Sorcerer */
			tohit = 2;
			characterl.missile += Rand(2);
			addspells(6, characterl.level);
			spellpoints = characterl.level + Rand(characterl.in + (characterl.wi / 2));
			break;
		case 7: /* Priest */
			tohit = 4;
			addspells(7, characterl.level);
			spellpoints = characterl.level + Rand(characterl.wi + (characterl.in / 2));
			break;
		case 8: /* Enchanter */
			tohit = 3;
			characterl.missile += Rand(2);
			addspells(8, characterl.level);
			spellpoints = characterl.level + Rand(characterl.wi + (characterl.in / 2));
			break;
	}

	characterl.tohit += tohit;
	characterl.spellpoints += spellpoints;
	characterl.spellpointsmax += spellpoints;

	/********** roll stamina gain + Constitution bonuses **********/
	temp = 10;
	if (characterl.caste == 8 || characterl.caste == 6) temp = 4;
	if (characterl.caste == 4 || characterl.caste == 7) temp = 8;
	if (characterl.caste == 5 || characterl.caste == 2) temp = 6;
	stamina = Rand(temp);
	if (characterl.co > 15) stamina++;
	if (characterl.co > 16) stamina++;
	if (characterl.co > 17 && characterl.caste != 8 && characterl.caste != 6) stamina++;
	if (characterl.co > 18 && characterl.caste < 5) {
		stamina += characterl.co - 18;
	}
	characterl.stamina += stamina;
	characterl.staminamax += stamina;

	/********** roll magic resistance increase **********/
	temp = characterl.wi + characterl.in + characterl.co;
	magres = (Rand(100) <= temp);
	characterl.magres += magres;

	/********** display level-up summary dialog (DLOG 150) **********/
	if (!mode) {
		levelup = GetNewDialog(150, 0L, (WindowPtr)-1L);
		MoveWindow(levelup, GlobalLeft + 18, GlobalTop + 44, 0);
		ShowWindow(levelup);
		SetPort(levelup);
		gCurrent = levelup;
		TextFace(bold);
		TextFont(font);
		TextSize(16);
		ForeColor(yellowColor);
		DrawDialog(levelup);
		BeginUpdate(levelup);
		EndUpdate(levelup);
		GetDItem(levelup, 2, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.portrait, itemRect, characterl.caste);
		CtoPstr(characterl.name);
		DialogStr(4, characterl.name);
		PtoCstr((StringPtr)characterl.name);
		DialogNum(5, stamina);
		DialogNum(6, spellpoints);
		DialogNum(7, magres);
		DialogNum(8, 5);
		if (characterl.normattacks > 8) characterl.normattacks = 8;
		switch (characterl.normattacks) {
			case 0: DialogStr(9, "0 / 1"); break;
			case 1: DialogStr(9, "1 / 2"); break;
			case 2: DialogStr(9, "1 / 1"); break;
			case 3: DialogStr(9, "3 / 2"); break;
			case 4: DialogStr(9, "2 / 1"); break;
			case 5: DialogStr(9, "5 / 2"); break;
			case 6: DialogStr(9, "3 / 1"); break;
			case 7: DialogStr(9, "7 / 2"); break;
			case 8: DialogStr(9, "4 / 1"); break;
		}
	}

	characterl.dodge++;
	updatespec(characterl.caste, 0);

	if (!mode) {
		FlushEvents(everyEvent, 0);
		if (!alive) flashmessage("This character has died of old age!", 30, 100, 0, 612);
		else ModalDialog(0L, &itemHit);
		DisposDialog(levelup);
	}

	c[character] = characterl;
	if (!mode) stub_seg07_104(character, 0);
	return alive;
}

/****************************** loadsavedgame (CODE 06 + 0x38B4, 3788B) **********************/
/* Prompt for save slot A-J, restore belowA5 state + c[6], and copy Data files into :Current:. */
short loadsavedgame(void)
{
	FILE *fp = NULL, *op = NULL;
	WindowPtr splash = 0L;
	PicHandle picturehandle;
	short choice, t;
	Boolean showing = 0;
	char hold[80];
	char fname[80];

	strcpy(hold, ":Save:Game ");
	choice = fileprep(1);
	if (background) {
		DrawDialog(background);
		gCurrent = background;
	}
	if (!choice) return 0;

	switch (choice) {
		case 4: strcat(hold, "A:"); break;
		case 5: strcat(hold, "B:"); break;
		case 6: strcat(hold, "C:"); break;
		case 7: strcat(hold, "D:"); break;
		case 8: strcat(hold, "E:"); break;
		case 9: strcat(hold, "F:"); break;
		case 10: strcat(hold, "G:"); break;
		case 11: strcat(hold, "H:"); break;
		case 12: strcat(hold, "I:"); break;
		case 13: strcat(hold, "J:"); break;
	}

	strcpy(fname, hold);
	strcat(fname, "Data I1");
	if ((fp = fopen(fname, "rb")) == NULL) {
		warn(11);
		return 0;
	}
	fclose(fp);

	if (look == 0L) {
		gCurrent = background;
		SetPort(background);
		TextFont(font);
		TextSize(32);
		BackColor(blackColor);
		ForeColor(yellowColor);
		DialogStr(2, (char *)"\pLoading......Please wait.");
	} else {
		centerpict();
		flashmessage("Reverting to a previously saved game, please wait...", 25, 350, -1, 0);
		showing = 1;
		partyloss(1);
	}

	if (currentscenario < 5) currentscenario = 5;
	CheckItem(gGame, currentscenario, 0);

	strcpy(fname, hold);
	strcat(fname, "Data I1");
	if ((fp = fopen(fname, "rb")) == NULL) {
		warn(11);
		return 0;
	}

	fread(&currentscenario, 2, 13, fp);
	fread(&percent, 4, 2, fp);
	fread(&deltax, 1, 240, fp);
	fread(&x, 4, 19, fp);
	fread(&tyme, 18, 1, fp);
	fread(c, 0xC30, 1, fp);
	fread(extra_save, 1, 10, fp);
	fclose(fp);

	viewtype = 1;

	if (reg_flag == 'B') {
		if (showing) flashmessage("", 25, 350, -1, 0);
		if (background)
			flashmessage("This is a registered saved game.", 10, 10, -1, 0);
		else
			flashmessage("This is a registered saved game.", 25, 350, -1, 0);
		showing = 1;
	}

	if (!checkdemo() && currentscenario > 5) {
		CheckItem(gGame, 5, 1);
		currentscenario = 5;
		strcpy(scenarioname, ":Scenarios:City of Bywater:");
		warn(65);
		return 0;
	}

	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	strcpy(fname, (char *)tempstr);
	if (!checksave((char *)tempstr, 0)) {
		CheckItem(gGame, 5, 1);
		strcpy(scenarioname, ":Scenarios:City of Bywater:");
		currentscenario = 5;
		warn(69);
		if (background) return 0;
		stub_seg13_227(0);
	}

	if ((CountResources('RLMZ') - 1 != currentscenario) && (CountResources('RLMZ') != 1)) {
		warn(92);
		scratch(-502);
	}

	if (look) {
		picturehandle = GetPicture(32128);
		if (picturehandle) {
			splash = GetNewCWindow(131, 0L, (WindowPtr)-1L);
			MoveWindow(splash, GlobalLeft, GlobalTop, 0);
			ShowWindow(splash);
			itemRect.top = itemRect.left = 0;
			itemRect.bottom = itemRect.right = 320;
			SetPort(splash);
			DrawPicture(picturehandle, &itemRect);
			GetIndString(tempstr, 1, 3);
			stub_seg11_179((char *)tempstr, 2);
			TextFace(bold);
			ForeColor(redColor);
			MoveTo(60, 15);
			DrawString(tempstr);
		}
	}

	CheckItem(gGame, currentscenario, 1);
	killparty = 0;
	for (t = 0; t <= charnum; t++) {
		if (c[t].stamina < 1 || c[t].condition[25]) killparty++;
	}

	if (partycondition[0]) stub_seg09_145(partycondition[0] / 30 + 1);
	else stub_seg09_145(0);

	strcpy(fname, hold);
	strcat(fname, "Journal");
	if ((fp = fopen(fname, "rb")) != NULL) {
		if ((op = fopen(":Current:Journal", "w+b")) == NULL) scratch(398);
		while (fread(tempstr, 256, 1, fp) == 1) {
			if (!fwrite(tempstr, 256, 1, op)) scratch(397);
		}
		fclose(op);
		fclose(fp);
	}

	strcpy(fname, hold);
	strcat(fname, "Data H1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(66);
	if ((op = fopen(":Current:CT", "w+b")) == NULL) scratch(67);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, op)) scratch(68);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data TD3");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(69);
	if ((op = fopen(":Current:CTD3", "w+b")) == NULL) scratch(70);
	while (fread(ctd3_buf, sizeof(ctd3_buf), 1, fp) == 1) {
		if (!fwrite(ctd3_buf, sizeof(ctd3_buf), 1, op)) scratch(71);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data F1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(72);
	if ((op = fopen(":Current:CE", "w+b")) == NULL) scratch(73);
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, op)) scratch(74);
		for (t = 0; t < 4; t++) {
			if (!fwrite(str_buf[t], 80, 1, op)) scratch(75);
		}
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data G1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(76);
	if ((op = fopen(":Current:CE2", "w+b")) == NULL) scratch(77);
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, op)) scratch(78);
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, op)) scratch(79);
		}
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data D1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(80);
	if ((op = fopen(":Current:DN", "w+b")) == NULL) scratch(81);
	while (fread(note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		if (!fwrite(note_buf204, sizeof(note_buf204), 1, op)) scratch(82);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data C1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(83);
	if ((op = fopen(":Current:WN", "w+b")) == NULL) scratch(84);
	while (fread(note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		if (!fwrite(note_buf204, sizeof(note_buf204), 1, op)) scratch(85);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data B1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(86);
	if ((op = fopen(":Current:CD", "w+b")) == NULL) scratch(87);
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(88);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(89);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(90);
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data A1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(91);
	if ((op = fopen(":Current:CL", "w+b")) == NULL) scratch(92);
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(93);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(94);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(95);
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data E1");
	if ((op = fopen(":Current:CS", "w+b")) == NULL) scratch(96);
	if ((fp = fopen(fname, "rb")) == NULL) scratch(97);
	while (fread(&logdata, sizeof(logdata), 1, fp)) {
		if (!fwrite(&logdata, sizeof(logdata), 1, op)) scratch(98);
	}
	fclose(fp);
	fclose(op);

	charselectnew = 0;
	charselectold = 0;
	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 1);
	if (logloaded) loadlog(0);
	stub_seg11_181(currentscenario);
	setspellsmenu();

	if (look == 0L) {
		if (showing) flashmessage("", 25, 350, -1, 0);
		SetPort(background);
		BackColor(blackColor);
		ForeColor(yellowColor);
		DialogStr(2, "");
		BackColor(whiteColor);
		ForeColor(blackColor);
	} else {
		if (showing) flashmessage("", 25, 350, -1, 0);
	}
	if (splash) DisposeWindow(splash);
	return 1;
}
