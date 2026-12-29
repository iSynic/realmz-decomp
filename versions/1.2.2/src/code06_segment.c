/*
 * Realmz 1.2.2 — CODE 06 (0xA0060000, 10,342 bytes) decompilation target.
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

extern void getfilename(char *name);
extern void scratch(void);
extern void setftype(char *fname, char *ftype);
extern void stub_seg11_017(void);
extern void stub_seg15_030(short val);
extern void fastplot(short tile, Rect r, short a, short b);
extern void ploticon3(short id, Rect r);
extern void in_func(void);
extern void saveland(long lvl);
extern void xy(short mode);
extern void centerpict(void);
extern void showdialogtext(short itemno, char *txt);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatemain(short a, short b);
extern void center(short mon);
extern void updatelight(short mon, short flag);
extern void showresults(short mon, short code);
extern void bodyground(short mon, short flag);
extern void bodyfield(short mon);
extern void sound(short id);
extern void updatecharshort(short mon, short flag);
extern void delay(short t);
extern void updatecontrols(void);
extern void partyloss(void);
extern void spelleffect(short mon);
extern short Rand(short n);
extern short stub_seg07_132(short a, short b);
extern void addspells(short caste, short level);
extern void DialogStr(short item, char *str);
extern void DialogNum(short item, short val);
extern void updatespec(short caste, short mode);
extern void viewcharacter(short who);
extern void warn(short id);
extern void castspell(void);
extern void dropitem(short who, short id, short slot, short mode);
extern short fileprep(short mode);
extern short checkdemo(void);
extern short checksave(char *s, short mode);
extern void stub_seg09_175(short v);
extern void stub_seg15_048(short v);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString

short killbody();
short levelup();
void savelog();
void loadlog(short id);
short loadsavedgame(void);
void loaditem(short id);
void loadland();
void loadpixmap(short id);
void loadspell2(short id);
void loadspell();
void makescroll(void);
void fastplotmap(short id, Rect destrect);
void showmap(short mapnumber);
void setspellsmenu(void);

/****************************** killbody (CODE 06 + 0x0004, 1054B) ***************************/
/* Handle a party member (mon <= 9) or monster (mon > 9) falling unconscious or dying. */
short killbody(mon)
char mon;
{
	Rect iconrect;
	short t, tempstamina;

	if (incombat) {
		if (mon > 9) {
			/********** monster killed in combat **********/
			tempstamina = monster[mon - 10].stamina;
			monster[mon - 10].stamina = 1; /* temporarily positive so center() finds it */
			center(mon);
			monster[mon - 10].stamina = tempstamina;
			size = monster[mon - 10].size;
			iconrect.top = monpos[mon - 10][1] * 32;
			iconrect.left = monpos[mon - 10][0] * 32;
			if (monster[mon - 10].traiter) killmon++;
			monster[mon - 10].traiter = 0;
			monster[mon - 10].movement = 0;
			for (t = 0; t < 40; t++) monster[mon - 10].condition[t] = 0;
		} else {
			/********** party character downed in combat **********/
			temp = c[mon].stamina;
			c[mon].stamina = 1;
			iconrect.top = pos[mon][1] * 32;
			iconrect.left = pos[mon][0] * 32;
			c[mon].stamina = temp;
			size = c[mon].inbattle = 0;
			if (temp > -10) c[mon].bleeding = 1; /* unconscious (-9..0) bleeds out */
			c[mon].position = -1;
			updatelight(mon, 0);
			if (!c[mon].traiter && c[mon].condition[25] < 1) killparty++;
			else if (c[mon].condition[25] < 1) killmon++;
			c[mon].condition[25] = 0; /* clear charmed/summoned flag */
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
			if (monster[mon - 10].type1) showresults(mon, -14);
			else if (monster[mon - 10].stamina > -10) showresults(mon, -11);
			else showresults(mon, -2);
		}

		bodyground(mon, 0);
		bodyfield(mon);
		if (mon > 9) {
			monster[mon - 10].f6c = 0;
			monster[mon - 10].f70 = 0;
			monster[mon - 10].f6e = 0;
			monster[mon - 10].f72 = 0;
		}
		EraseRect(&spellrect);
	} else {
		if (incombat) spelleffect(mon);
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

	if (killparty > charnum) partyloss();
	for (t = 0; t <= charnum; t++) if (c[t].target == mon) c[t].target = -1;
	for (t = 0; t < nummon; t++) if (monster[t].target == mon) monster[t].target = -1;
	return 0;
}

/****************************** levelup (CODE 06 + 0x0422, 1854B) ***************************/
/* Advance `character` by one level. If `mode` == 0, play fanfare and show DLOG 150.
 * 1.2.2 hardcodes all 8 castes and checks racial maxage[9] for death by old age. */
short levelup(character, mode)
char character;
char mode;
{
	DialogPtr levelup;
	Boolean alive = 1;
	short temp;
	char tohit, spellpoints, stamina, magres;
	short unused[1];
	short maxage[9] = {100, 1200, 1200, 100, 300, 500, 750, 300, 100}; /* max lifespan (years) by race 1..9 */

	if (!mode) sound(3002);
	c[character].level++;
	characterl = c[character];
	stamina = spellpoints = tohit = magres = 0;
	needupdate = 1;
	/********** check if character has exceeded racial max lifespan **********/
	templong = characterl.age;
	templong = templong / 365;
	if (templong >= maxage[characterl.race - 1]) alive = 0;

	/********** award caste-specific bonuses, attacks, and spells **********/
	switch (characterl.caste) {
		case 1: /* Fighter */
			tohit = 5;
			characterl.missile += Rand(4);
			characterl.dodge++;
			characterl.spec[2] += stub_seg07_132(0, 1);
			switch (characterl.level) {
				case 5: characterl.normattacks = 3; break;
				case 10: characterl.normattacks = 4; break;
				case 15: characterl.normattacks = 5; break;
				case 20: characterl.normattacks = 6; break;
			}
			break;
		case 2: /* Martial Artist */
			tohit = 4;
			characterl.missile += Rand(3);
			characterl.f1ef += 2;
			characterl.dodge++;
			characterl.spec[2] += stub_seg07_132(0, 2);
			switch (characterl.level) {
				case 4: characterl.normattacks = 3; break;
				case 5: characterl.condition[15]--; break;
				case 7: characterl.normattacks = 4; break;
				case 10: characterl.condition[14]--; break;
				case 11: characterl.normattacks = 5; break;
				case 15:
					characterl.normattacks = 6;
					characterl.condition[10]--;
					break;
				case 19: characterl.normattacks = 7; break;
				case 23: characterl.normattacks = 8; break;
			}
			break;
		case 3: /* Crusader */
			tohit = 5;
			characterl.dodge++;
			characterl.spec[2] += stub_seg07_132(0, 1);
			if (characterl.level > 6) spellpoints = characterl.level + Rand(characterl.wi + 3);
			addspells(3, characterl.level - 6);
			switch (characterl.level) {
				case 6: characterl.normattacks = 3; break;
				case 12: characterl.normattacks = 4; break;
				case 18: characterl.normattacks = 5; break;
				case 24: characterl.normattacks = 6; break;
			}
			break;
		case 4: /* Archer */
			tohit = 5;
			characterl.spec[2] += stub_seg07_132(0, 1);
			characterl.dodge++;
			characterl.missile += Rand(6) + 1;
			switch (characterl.level) {
				case 5: characterl.normattacks = 3; break;
				case 11: characterl.normattacks = 4; break;
				case 17: characterl.normattacks = 5; break;
				case 23: characterl.normattacks = 6; break;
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
	stamina = Rand(characterl.staminadice);
	if (characterl.co > 15) stamina++;
	if (characterl.co > 16) stamina++;
	if (characterl.co > 17 && characterl.caste != 8 && characterl.caste != 6) stamina++;
	if (characterl.co > 18 && (characterl.caste == 1 || characterl.caste == 3 || characterl.caste == 4)) {
		stamina += characterl.co - 18;
	}
	characterl.stamina += stamina;
	characterl.staminamax += stamina;

	/********** roll magic resistance increase **********/
	temp = characterl.wi + characterl.in + characterl.co;
	if (Rand(100) <= temp) magres++;
	characterl.magres += magres;

	/********** display level-up summary dialog (DLOG 150) **********/
	if (!mode) {
		levelup = GetNewDialog(150, 0L, (WindowPtr)-1L);
		DrawDialog(levelup);
		SetPort(levelup);
		gCurrent = levelup;
		TextFace(bold);
		TextFont(font);
		TextSize(16);
		ForeColor(yellowColor);
		DialogStr(2, "");
		ploticon3(characterl.portrait, itemRect);
		CtoPstr(characterl.name);
		DialogStr(4, characterl.name);
		PtoCstr((StringPtr)characterl.name);
		DialogNum(5, stamina);
		DialogNum(6, spellpoints);
		DialogNum(7, magres);
		DialogNum(8, 5);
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
	return alive;
}

/****************************** savelog (CODE 06 + 0x0B60, 274B) *****************************/
/* mode 1: write current log record into :Data Files:Log; mode 2: export entire log file. */
void savelog(mode, destname)
char mode;
char *destname;
{
	FILE *fp, *fp2;

	if (mode == 1) {
		if ((fp = fopen(":Data Files:Log", "r+b")) == NULL) scratch();
		fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
		fwrite(&logdata, sizeof(logdata), 1, fp);
		fclose(fp);
	}
	if (mode == 2) {
		if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch();
		if ((fp2 = fopen(destname, "wb")) == NULL) scratch();
		while (fread(&logdata, sizeof(logdata), 1, fp)) {
			if (!fwrite(&logdata, sizeof(logdata), 1, fp2)) scratch();
		}
		fclose(fp);
		fclose(fp2);
		setftype(destname, "TEXT");
		if (logloaded) loadlog(0);
	}
}

/****************************** loadlog (CODE 06 + 0x0C72, 148B) *****************************/
/* Load party log entry `id` (or currentlog if id == 0) from :Data Files:Log. */
void loadlog(short id)
{
	FILE *fp;

	if (id) currentlog = id;
	if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch();
	fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
	fread(&logdata, sizeof(logdata), 1, fp);
	fclose(fp);
	if (!id) logloaded = 1;
	if (look && !id) {
		stub_seg11_017();
		stub_seg15_030(30005);
	}
}

/****************************** loadsavedgame (CODE 06 + 0x0D06, 2566B) **********************/
/* Prompt for save slot A-E, restore belowA5 state + c[6], and copy Data A1..H1 into :Current:. */
short loadsavedgame(void)
{
	FILE *fp, *op;
	short choice, t;
	char hold[88];
	char fname[80];

	strcpy(hold, ":Save:Game ");
	choice = fileprep(1);
	DrawDialog(background);
	gCurrent = background;
	if (!choice) return 0;

	gCurrent = background;
	SetPort(background);
	TextFont(font);
	TextSize(32);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, (char *)"\pLoading......Please wait.");
	if (currentscenario < 5) currentscenario = 5;
	CheckItem(gGame, currentscenario, 0);

	switch (choice) {
		case 1: strcat(hold, "A:"); break;
		case 2: strcat(hold, "B:"); break;
		case 3: strcat(hold, "C:"); break;
		case 4: strcat(hold, "D:"); break;
		case 5: strcat(hold, "E:"); break;
	}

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
	fclose(fp);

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
		return 0;
	}

	CheckItem(gGame, currentscenario, 1);
	killparty = 0;
	for (t = 0; t <= charnum; t++) {
		if (c[t].stamina < 1 || c[t].condition[25]) killparty++;
	}

	if (partycondition[0]) stub_seg09_175(partycondition[0] / 30 + 1);
	else stub_seg09_175(0);

	strcpy(fname, hold);
	strcat(fname, "Data H1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CT", "w+b")) == NULL) scratch();
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, op)) scratch();
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data F1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CE", "w+b")) == NULL) scratch();
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, op)) scratch();
		for (t = 0; t < 4; t++) {
			if (!fwrite(str_buf[t], 80, 1, op)) scratch();
		}
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data G1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CE2", "w+b")) == NULL) scratch();
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, op)) scratch();
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, op)) scratch();
		}
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data D1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:DN", "w+b")) == NULL) scratch();
	while (fread(&note_buf, sizeof(note_buf), 1, fp) == 1) {
		if (!fwrite(&note_buf, sizeof(note_buf), 1, op)) scratch();
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data C1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:WN", "w+b")) == NULL) scratch();
	while (fread(&note_buf, sizeof(note_buf), 1, fp) == 1) {
		if (!fwrite(&note_buf, sizeof(note_buf), 1, op)) scratch();
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data B1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CD", "w+b")) == NULL) scratch();
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch();
		if (!fwrite(&field, sizeof(field), 1, op)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data A1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	if ((op = fopen(":Current:CL", "w+b")) == NULL) scratch();
	while (fread(&door, sizeof(door), 1, fp) == 1) {
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch();
		if (!fwrite(&field, sizeof(field), 1, op)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data E1");
	if ((op = fopen(":Current:CS", "w+b")) == NULL) scratch();
	if ((fp = fopen(fname, "rb")) == NULL) scratch();
	while (fread(&logdata, sizeof(logdata), 1, fp)) {
		if (!fwrite(&logdata, sizeof(logdata), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);

	charselectnew = 0;
	charselectold = 0;
	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 1);
	if (logloaded) loadlog(0);
	stub_seg15_048(currentscenario);
	setspellsmenu();
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "");
	BackColor(whiteColor);
	ForeColor(blackColor);
	return 1;
}

