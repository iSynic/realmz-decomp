/*
 * Realmz 3.3 -- CODE 06 Unit B part 1 (killbody, levelup, loadsavedgame).
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_b_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) Realmz 3.3 monster record */
typedef struct {
	char pad0[3];          /* +0x00 .. +0x02 */
	unsigned char pict;    /* +0x03 */
	char pad0b[4];         /* +0x04 .. +0x07 */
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
	char pad_a2[4];        /* +0xA2 .. +0xA5 */
	short deathevent;      /* +0xA6 */
	char tail[0x2A];       /* +0xA8 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord33;

/* 14-byte (0x0E) deferred death-event entry added in 3.3 */
typedef struct {
	unsigned short pict;   /* +0x00 */
	short traiter;         /* +0x02 */
	short eventid;         /* +0x04 */
	long x;                /* +0x06 */
	long y;                /* +0x0A */
} DeathQueueEntry;

extern MonsterRecord33 monster33[];
extern short incombat_w;
extern short nummon_w;
extern short numenemy_w;
extern char numenemy;
extern short GlobalLeft;
extern short GlobalTop;
extern RGBColor greencolor;
extern char viewtype;
extern char extra_save33[30];
extern char save_extra2[];
extern short save_extra3[2];
extern char save_flag_c1;
extern short save_opts[20];
extern char char_extra6[6];
extern short char_extra_1e0[];
extern char save_buf_3000[];
extern char reg_flag;
extern char reg_name_buf[40];
extern char reg_name_cur[40];
extern char reg_override;
extern long reg_serial;
extern MenuHandle gOptionsMenu;
extern char ctd3_buf[0x28];
extern char note_buf33[0x10C];
extern char landmap[];
extern char lowdisk;
extern PixPatHandle gBackPat;
extern short deathq_count;
extern DeathQueueEntry deathq[10];
extern char indeathevent;
extern short deathq_mon;
extern short deathq_flag;
extern short saved_a[8];
extern short saved_b[8];
extern short q_idx;
extern short inspell_w;
extern char party_fled;
extern unsigned char scenario_title[];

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
extern void pict(short id, Rect r);
extern void loaddoor2(short id);
extern void stub_seg07_080(short a, short b, short c, short d, short e, short f, short g);
extern void stub_seg05_044(short who);
extern void stub_seg05_061(short a);
extern short Rand(short n);
extern short randrange(short a, short b);
extern void addspells(short caste, short level);
extern void plotportrait(short id, Rect r, short caste);
extern void updatespec(short caste, short mode);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, char *str);
extern short fileprep(short mode);
extern void warn(short id);
extern void centerpict(void);
extern void stub_seg03_021(short a, short b);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern short checkdemo(void);
extern short checksave(char *s, short mode);
extern void stub_seg11_174(short v);
extern void scratch(short err);
extern void stub_seg11_207(short v);
extern void stub_seg09_2396(short v);
extern void loadland();
extern void loadlog(short id);
extern void stub_seg11_160(short v);
extern void setspellsmenu(void);
extern void stub_seg15_303(void);
extern short stub_seg02_017(short a);
extern void stub_seg02_016(void);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString
extern pascal short _GetVInfo(short drvNum, StringPtr volName, short *vRefNum, long *freeBytes);
#define GetVInfo _GetVInfo

void killbody(short mon, short defer_idx);
short levelup();
short loadsavedgame(void);

/****************************** killbody (CODE 06 + 0x29DC, 1750B) ***************************/
/* Handle a party member (mon <= 9) or monster (mon > 9) falling unconscious or dying. */
/* Changed in 3.3: takes defer_idx for monster death events, queues nested death events, draws pict 207. */
void killbody(short mon, short defer_idx)
{
	short save_a[8];
	short save_b[8];
	Rect iconrect;
	short tempstamina;
	short t, escape;

	escape = 0;

	if (incombat_w) {
		if (!defer_idx) {
			if (mon > 9) {
				/********** monster killed in combat **********/
				tempstamina = monster33[mon - 10].stamina;
				monster33[mon - 10].stamina = 1;
				center(mon);
				monster33[mon - 10].stamina = tempstamina;
				size = monster33[mon - 10].size;
				iconrect.top = monpos[mon - 10][1] * 32;
				iconrect.left = monpos[mon - 10][0] * 32;
				if (monster33[mon - 10].traiter) killmon++;
				monster33[mon - 10].movement = 0;
				for (t = 0; t < 40; t++) monster33[mon - 10].condition[t] = 0;
			} else {
				/********** party character downed in combat **********/
				temp = c[mon].stamina;
				c[mon].stamina = 1;
				iconrect.top = pos[mon][1] * 32;
				iconrect.left = pos[mon][0] * 32;
				c[mon].stamina = temp;
				char_extra6[mon] = 0;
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

			/* Changed in 3.3: queue size expanded from 57 to 110 */
			for (t = 1; t < 110; t++) if (q[t] == mon) q[t] = -1;
			if (mon < 9) {
				if (c[mon].stamina > -10) showresults(mon, -11);
				else showresults(mon, -2);
			} else {
				if (monster33[mon - 10].type1) showresults(mon, -14);
				else if (monster33[mon - 10].stamina > -10) showresults(mon, -11);
				else showresults(mon, -2);

				/* Added in 3.3: monster death-event trigger / queue */
				if (monster33[mon - 10].deathevent) {
					if (!indeathevent && !inspell_w) goto dodeathevent;
					deathq[deathq_count].pict = monster33[mon - 10].pict;
					deathq[deathq_count].traiter = monster33[mon - 10].traiter;
					deathq[deathq_count].eventid = monster33[mon - 10].deathevent;
					deathq[deathq_count].x = fieldx + monpos[mon - 10][0];
					deathq[deathq_count].y = fieldy + monpos[mon - 10][1];
					deathq_count++;
				}
			}

			bodyground(mon, 0);
			bodyfield(mon);
		} else {
		dodeathevent:
			/* Added in 3.3: execute monster death event */
			indeathevent = 1;
			for (t = 0; t < 8; t++) {
				save_a[t] = saved_a[t];
				save_b[t] = saved_b[t];
			}
			if (!defer_idx) {
				loaddoor2(monster33[mon - 10].deathevent);
				bodyground(mon, 0);
				bodyfield(mon);
				deathq_mon = mon - 10;
				stub_seg07_080(0, 0, 0, 0, -1, monster33[mon - 10].deathevent, mon);
				deathq_mon = 0;
			} else {
				loaddoor2(deathq[defer_idx - 1].eventid);
				stub_seg07_080(0, 0, 0, 0, -1, deathq[defer_idx - 1].eventid, -defer_idx);
			}
			monster33[mon - 10].traiter = 0;
			if (q[q_idx] != -1) stub_seg05_044(q[q_idx]);
			for (t = 0; t < 8; t++) {
				saved_a[t] = save_a[t];
				saved_b[t] = save_b[t];
			}
			deathq_flag = 0;
			indeathevent = 0;
		}
		pict(207, spellrect);
	} else {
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

	if (incombat_w) {
		if (!defer_idx) {
			for (t = 0; t <= charnum; t++) {
				if (c[t].position == -1 || c[t].stamina < 1 || c[t].traiter || c[t].condition[25] < 0)
					escape++;
			}
			if (escape > charnum) {
				killmon = numenemy;
				party_fled = 1;
				stub_seg05_061(0);
			}
		}
		for (escape = 0; escape <= charnum; escape++) if (c[escape].target == mon) c[escape].target = -1;
		for (escape = 0; escape < nummon_w; escape++) if (monster33[escape].target == mon) monster33[escape].target = -1;
	}
}

/****************************** levelup (CODE 06 + 0x30B2, 1962B) ***************************/
/* Advance `character` by one level. If `mode` == 0, play fanfare and show DLOG 150. */
/* Changed in 3.3: demo cap at level 7, BackPixPat + EraseRect on DLOG 150, no age death check. */
short levelup(character, mode)
char character;
char mode;
{
	DialogPtr levelup;
	char tohit, spellpoints, stamina, magres;

	if (!mode) sound(3002);
	/* Added in 3.3: unregistered demo level cap */
	if (c[character].level > 6) {
		if (!checkdemo()) {
			warn(40);
			return 0;
		}
	}
	c[character].level++;
	characterl = c[character];
	spellpoints = tohit = stamina = magres = 0;
	needupdate = 1;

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
	stamina = 10;
	if (characterl.caste == 8 || characterl.caste == 6) stamina = 4;
	if (characterl.caste == 4 || characterl.caste == 7) stamina = 8;
	if (characterl.caste == 5 || characterl.caste == 2) stamina = 6;
	stamina = Rand(stamina);
	if (characterl.co > 15) stamina++;
	if (characterl.co > 16) stamina++;
	if (characterl.co > 17 && characterl.caste != 8 && characterl.caste != 6) stamina++;
	if (characterl.co > 18 && characterl.caste < 5) {
		stamina += characterl.co - 18;
	}
	characterl.stamina += stamina;
	characterl.staminamax += stamina;

	/********** roll magic resistance increase **********/
	if (Rand(100) <= (characterl.wi + characterl.in + characterl.co)) magres++;
	characterl.magres += magres;

	/********** display level-up summary dialog (DLOG 150) **********/
	if (!mode) {
		levelup = GetNewDialog(150, 0L, (WindowPtr)-1L);
		SetPort(levelup);
		BackPixPat(gBackPat);
		MoveWindow(levelup, GlobalLeft + 18, GlobalTop + 44, 0);
		ShowWindow(levelup);
		EraseRect(&thePort->portRect);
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
		ModalDialog(0L, &itemHit);
		DisposDialog(levelup);
	}

	c[character] = characterl;
	return 1;
}

/****************************** loadsavedgame (CODE 06 + 0x385C, 4192B) **********************/
/* Prompt for save slot A-J, restore belowA5 state + c[6], and copy Data files into :Data Files:. */
/* Changed in 3.3: disk-space check, extended Data I1 state + registration check, 10-level cap, landmap copy. */
short loadsavedgame(void)
{
	FILE *fp = NULL, *op = NULL;
	long serial = 0;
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

	/* Added in 3.3: low-disk-space check */
	lowdisk = 0;
	GetVInfo(0, tempstr, &temp, &templong);
	if (templong < 512000L) lowdisk = 1;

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
		if (!incombat_w) centerpict();
		else stub_seg03_021(5, 5);
		flashmessage("Reverting to a previously saved game, please wait...", 25, 350, -1, 0);
		showing = 1;
		partyloss(1);
	}

	if (currentscenario < 5) currentscenario = 5;
	CheckItem(gGame, currentscenario, 0);
	save_extra3[0] = 0;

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
	/* Changed in 3.3: expanded Data I1 state blocks */
	fread(extra_save33, 1, 30, fp);
	fread(save_extra2, 0x4EC, 1, fp);
	fread(save_extra3, 2, 2, fp);
	fread(&serial, 4, 1, fp);
	fread(&save_flag_c1, 1, 1, fp);
	fread(save_opts, 0x28, 1, fp);
	fread(char_extra6, 6, 1, fp);
	fread(char_extra_1e0, 0x1E0, 1, fp);
	fread(save_buf_3000, 3000, 1, fp);

	if (reg_flag == 'B') {
		if (!fread(reg_name_buf, 0x28, 1, fp)) {
			if (showing) flashmessage("", 25, 350, -1, 0);
			showing = 0;
			warn(125);
			if (!stub_seg02_017(1)) stub_seg11_174(0);
		} else {
			strcpy(reg_name_cur, reg_name_buf);
			stub_seg02_016();
		}
	}
	if (reg_override) reg_serial = serial;
	if (serial != reg_serial && reg_flag == 'B') {
		warn(110);
		stub_seg11_174(0);
	}
	fclose(fp);

	for (t = 0; t < 11; t++) {
		if (!save_opts[t]) CheckItem(gOptionsMenu, t + 8, 1);
		else CheckItem(gOptionsMenu, t + 8, 0);
	}

	viewtype = 1;

	if (!checkdemo() && currentscenario > 5) {
		CheckItem(gGame, 5, 1);
		currentscenario = 5;
		strcpy(scenarioname, ":Scenarios:City of Bywater:");
		if (showing) flashmessage("", 10, 10, -1, 0);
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
		if (showing) flashmessage("", 10, 10, -1, 0);
		warn(69);
		if (background) return 0;
		stub_seg11_174(0);
	}

	if ((CountResources('RLMZ') - 1 != currentscenario) && (CountResources('RLMZ') != 1)) {
		warn(92);
		scratch(-502);
	}

	picturehandle = GetPicture(32128);
	if (picturehandle) {
		splash = GetNewCWindow(131, 0L, (WindowPtr)-1L);
		if (look) MoveWindow(splash, GlobalLeft, GlobalTop, 0);
		else MoveWindow(splash, GlobalLeft + 160, GlobalTop + 70, 0);
		ShowWindow(splash);
		itemRect.top = itemRect.left = 0;
		itemRect.bottom = itemRect.right = 320;
		SetPort(splash);
		DrawPicture(picturehandle, &itemRect);
		GetIndString(tempstr, 1, 3);
		stub_seg11_207(2);
		TextSize(18);
		TextFace(bold);
		ForeColor(redColor);
		MoveTo(90, 15);
		DrawString(scenario_title);
	}

	CheckItem(gGame, currentscenario, 1);
	killparty = 0;
	for (t = 0; t <= charnum; t++) {
		if (c[t].stamina < 1 || c[t].condition[25]) killparty++;
	}

	if (partycondition[0]) stub_seg09_2396(partycondition[0] / 30 + 1);
	else stub_seg09_2396(0);

	strcpy(fname, hold);
	strcat(fname, "Data H1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(66);
	if ((op = fopen(":Data Files:CT", "w+b")) == NULL) scratch(67);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, op)) scratch(68);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data TD3");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(69);
	if ((op = fopen(":Data Files:CTD3", "w+b")) == NULL) scratch(70);
	while (fread(ctd3_buf, sizeof(ctd3_buf), 1, fp) == 1) {
		if (!fwrite(ctd3_buf, sizeof(ctd3_buf), 1, op)) scratch(71);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data F1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(72);
	if ((op = fopen(":Data Files:CE", "w+b")) == NULL) scratch(73);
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
	if ((op = fopen(":Data Files:CE2", "w+b")) == NULL) scratch(77);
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
	if ((op = fopen(":Data Files:DN", "w+b")) == NULL) scratch(81);
	while (fread(note_buf33, sizeof(note_buf33), 1, fp) == 1) {
		if (!fwrite(note_buf33, sizeof(note_buf33), 1, op)) scratch(82);
	}
	fclose(op);
	fclose(fp);

	strcpy(fname, hold);
	strcat(fname, "Data C1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(83);
	if ((op = fopen(":Data Files:WN", "w+b")) == NULL) scratch(84);
	while (fread(note_buf33, sizeof(note_buf33), 1, fp) == 1) {
		if (!fwrite(note_buf33, sizeof(note_buf33), 1, op)) scratch(85);
	}
	fclose(op);
	fclose(fp);

	t = 0;
	strcpy(fname, hold);
	strcat(fname, "Data B1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(86);
	if ((op = fopen(":Data Files:CD", "w+b")) == NULL) scratch(87);
	while (fread(&door, sizeof(door), 1, fp) == 1 && t < 10) {
		t++;
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(88);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(89);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(90);
	}
	fclose(fp);
	fclose(op);

	t = 0;
	strcpy(fname, hold);
	strcat(fname, "Data A1");
	if ((fp = fopen(fname, "rb")) == NULL) scratch(91);
	if ((op = fopen(":Data Files:CL", "w+b")) == NULL) scratch(92);
	while (fread(&door, sizeof(door), 1, fp) == 1 && t < 10) {
		t++;
		fread(&field, sizeof(field), 1, fp);
		fread(&randlevel, sizeof(randlevel), 1, fp);
		/* Added in 3.3: 90x90 landmap block */
		fread(landmap, 0x1FA4, 1, fp);
		if (!fwrite(&door, sizeof(door), 1, op)) scratch(93);
		if (!fwrite(&field, sizeof(field), 1, op)) scratch(94);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, op)) scratch(95);
		if (!fwrite(landmap, 0x1FA4, 1, op)) scratch(27);
	}
	fclose(fp);
	fclose(op);

	strcpy(fname, hold);
	strcat(fname, "Data E1");
	if ((op = fopen(":Data Files:CS", "w+b")) == NULL) scratch(96);
	if ((fp = fopen(fname, "rb")) == NULL) scratch(97);
	while (fread(&logdata, sizeof(logdata), 1, fp)) {
		if (!fwrite(&logdata, sizeof(logdata), 1, op)) scratch(98);
	}
	fclose(fp);
	fclose(op);

	lowdisk = 0;
	charselectnew = 0;
	charselectold = 0;
	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 1);
	if (logloaded) loadlog(0);
	stub_seg11_160(currentscenario);
	setspellsmenu();
	stub_seg15_303();

	if (look == 0L) {
		SetPort(background);
		BackColor(blackColor);
		ForeColor(yellowColor);
		DialogStr(2, "");
		BackColor(whiteColor);
		ForeColor(blackColor);
		if (showing && background) flashmessage("", 10, 10, -1, 0);
	} else {
		if (showing) flashmessage("", 25, 350, -1, 0);
	}
	if (splash) DisposeWindow(splash);
	return 1;
}
