/*
 * Realmz 3.3 CODE 16 Part A2 (Segment 16, Function 2)
 *
 * Functions:
 *   2: encounter2 (0xA0100C06, 5114 B)
 */

#include "realmz_globals.h"
#include <ctype.h>

/* 118-byte (0x76) Thief encounter record */
typedef struct {
	char type[10];
	char modifer[8];
	char codes[8];
	char codef[8];
	short texts[8];
	short textf[8];
	short sounds[8];
	short soundf[8];
	short spell;
	short lowdamage;
	short highdamage;
	short tumblers;
	short prompt[3];
	short sound[3];
} ThiefRecord;

/* 160-byte (0xA0) Complex encounter record */
typedef struct {
	char pad0[4];
	char choiceresult;
	char wordresult;
	char group[8];
	short spellid[10];
	char spellresult[10];
	short itemid[5];
	char itemresult[5];
	char canbackout;
	char hasthief;
	char pad3d[2];
	char thiefsuccess;
	char pad40[2];
	short prompt;
	char tail[0x5C];
} Enc2Record;

typedef struct {
	char sound2;           /* +0x00 */
	char pad01;            /* +0x01 */
	char targettype;       /* +0x02 */
	char pad03;            /* +0x03 */
	char special;          /* +0x04 */
	char pad05;            /* +0x05 */
	char caste;            /* +0x06 */
	char pad07[23];
} SpellInfo33;

typedef struct {
	unsigned char hd;
	unsigned char bonus;
	char dx;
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
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	short f_a4;
	short f_a6;
	short f_a8;
	char monname[40];
} MonsterRecord33;

typedef struct {
	short pad0;
	char pad2;
	char percent;
	short pad4[2];
	short codes1[8];
	short codes2[8];
} DoorRecord33;

typedef struct {
	short day;
	short pad02;
	short chance;
	short pad06;
	short f08;
	short f0a;
	short f0c;
	short f0e;
	short f10;
	short f12;
	short pad14[10];
} TimeEncRecord33;

#define thief      (*(ThiefRecord *)treasure_buf)
#define enc2       (*(Enc2Record *)enc2_buf)
#define spellinfo2 (*(SpellInfo33 *)spellinfo)

extern short defaultfont;
extern short GlobalTop, GlobalLeft;
extern short inspell33;
extern short scribing33;
extern char encountflag;
extern short itemused;
extern short actiontaken[8];
extern char gotword[80];
extern char track[10];
extern long freemem;
extern PixPatHandle backpat;
extern GrafPtr thePort;
extern MenuHandle gScenMenu;
extern MenuHandle gMenu1;
extern MenuHandle gMenu2;
extern Handle gMenuBar;
extern long startinfo[5];
extern char needupdate_flag;
extern short booty_items[20];
extern DoorRecord33 door_buf;
extern DoorRecord33 doors[4];
extern TimeEncRecord33 timeenc;
extern short tyme_day;
extern char questflags[130];
extern MonsterRecord33 temp_mon;
extern MonsterRecord33 npc[2];
extern short numnpc;

extern short thiefenc(void);
extern void scratch(short code);
extern void sound(short id);
extern void in_func(void);
extern void textbox(short a, short b, short c1, short d, short e);
extern void pict(short id, Rect r);
extern void ploticon3(short id, Rect r);
extern void centerpict(void);
extern void updatemain(short a, short b);
extern void delay(short ticks);
extern short checkfortype(short ch, short typ, short flag);
extern void getword(void);
extern void saveland(long lvl);
extern void loadland(long lvl, short mode);
extern void makepath(char *name);
extern void drawstr(unsigned char *s, short x, short y, short snd, short flag);
extern void booty(short mode);
extern void runencounter(long a, long b, short typ, short id, short e);
extern void updatenpcs(void);
extern short castspell(void);
extern void updatecontrols(void);
extern void updatecharshort(short ch);
extern void cleartarget(void);
extern void loadspell2(short id);
extern void loadspell3(short id);
extern void resolvespell(void);
extern void tickcheck(void);
extern short getscroll(void);
extern short items_func(void);
extern short actionpicker(void);
extern void updatefat(short a, short b, short c1);
extern short Rand(short n);
extern short randrange(short lo, short hi);
extern void heal(short ch, short amt, short flag);
extern char *stub_PtoCstr(unsigned char *s);
extern unsigned char *stub_CtoPstr(char *s);
extern pascal void stub_StringToNum(Str255 s, long *num);
#define PtoCstr stub_PtoCstr
#define CtoPstr stub_CtoPstr
#define StringToNum stub_StringToNum

/**************** encounter2 (CODE 16 + 0x0C06, 5114 B) **********************/
short encounter2(void)
{
	FILE *fp = NULL;
	DialogPtr win;
	long val1, val2, val3;
	short spell, loc_t, knockchance;
	short loc_y, loc_id;
	char loc_reply, encsuccess, tag, goodword = TRUE;
	unsigned char oldindung;
	char word[256];

	encsuccess = tag = FALSE;
	SetCCursor(sword);
	in_func();

	win = GetNewDialog(153, 0L, (WindowPtr)-1L);
	if (!enc2.canbackout) SizeWindow(win, 300, 50, 0);
	else SizeWindow(win, 350, 50, 0);
	MoveWindow(win, GlobalLeft - 1, GlobalTop + 270, FALSE);
	ShowWindow(win);
	SetPort(win);
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);
	FlushEvents(everyEvent, 0);

backup:
	SelectWindow(win);
	SetPort(win);
	TextFont(defaultfont);
	DrawDialog(win);
	SetCCursor(sword);

	GetDItem(win, 3, &itemType, &itemHandle, &itemRect);
	pict(151, itemRect);
	if (!checkfortype(-1, 13, FALSE) || !enc2.spellid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 6, &itemType, &itemHandle, &itemRect);
	pict(201, itemRect);
	if (!enc2.hasthief) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 7, &itemType, &itemHandle, &itemRect);
	pict(143, itemRect);
	if (!enc2.wordresult) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 5, &itemType, &itemHandle, &itemRect);
	pict(171, itemRect);
	if (!enc2.choiceresult) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	pict(162, itemRect);
	if (!enc2.spellid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 4, &itemType, &itemHandle, &itemRect);
	pict(172, itemRect);
	if (!enc2.itemid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	textbox(-1, -(abs(enc2.prompt)), 0, 0, 0);
	sound(20005);
	delay(15);
	SetPort(win);
	ForeColor(yellowColor);
	encountflag = 2;

tryagain:
	SelectWindow(win);
	SetPort(win);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);

	if (itemHit == 7) {
		if (!enc2.wordresult) goto nochoice;
		getword();
		sound(1101);
		if (!(short)strlen(gotword)) {
			centerpict();
			goto backup;
		}
		PtoCstr((unsigned char *)gotword);
		PtoCstr((unsigned char *)str_buf[8]);
		strcpy(word, str_buf[8]);
		CtoPstr(str_buf[8]);
		for (loc_t = 0; loc_t < 40; loc_t++) {
			if (word[loc_t] != 32 && word[loc_t] != 0) {
				gotword[loc_t] = tolower(gotword[loc_t]);
				if (word[loc_t] != gotword[loc_t]) {
					goodword = FALSE;
					goto done;
				}
			} else goto done;
		}
	done:
		if (!strcmp(gotword, "home")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			landlevel = 0;
			indung = partyx = partyy = 0;
			loadland(landlevel, 1);
			GetItem(gScenMenu, currentscenario, tempstr);
			PtoCstr(tempstr);
			makepath((char *)tempstr);
			if ((fp = fopen(filename, "rb")) == NULL) scratch(300);
			fread(startinfo, 4, 5, fp);
			fclose(fp);
			lookx = 0;
			looky = 0;
			needupdate_flag = 1;
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "give item")) {
			drawstr("\pItem ID Number:", 40, 20, 6000, -1);
			getword();
			for (loc_t = 0; loc_t < 20; loc_t++) booty_items[loc_t] = 0;
			StringToNum((unsigned char *)gotword, (long *)booty_items);
			drawstr("\p", 40, 20, 0, -1);
			booty(1);
			updatemain(FALSE, -1);
			SetMenuBar(gMenuBar);
			InsertMenu(gMenu1, -1);
			InsertMenu(gMenu2, -1);
			DrawMenuBar();
			goto out;
		} else if (!strcmp(gotword, "alter land")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			oldindung = indung;
			drawstr("\pLand level: X: Y: ID/Bit:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			getword();
			StringToNum((unsigned char *)gotword, &val3);
			drawstr("\p", 40, 20, 0, -1);
			if (freemem < 1) indung = 1;
			else indung = 0;
			loadland(abs((short)freemem) - 1, 1);
			temp = (short)val1;
			loc_y = (short)val2;
			loc_id = (short)val3;
			if (field[temp][loc_y] < 1000 && !indung) {
				field[temp][loc_y] = loc_id;
			}
			saveland(abs((short)freemem) - 1);
			indung = oldindung;
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "reset door")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			oldindung = indung;
			drawstr("\pLand Level:   Door Number:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			drawstr("\p", 40, 20, 0, -1);
			if (freemem < 1) indung = 1;
			else indung = 0;
			loadland(abs((short)freemem) - 1, 1);
			temp = (short)val1;
			if (freemem < 0) makepath("Data DDD");
			else makepath("Data DD");
			fp = fopen(filename, "rb");
			fseek(fp, (freemem - 1) * 0x516cL + temp * 0x28L, SEEK_SET);
			fread(&door_buf, 0x28, 1, fp);
			fclose(fp);
			for (tt = 0; tt < 8; tt++) {
				doors[temp].codes1[tt] = door_buf.codes1[tt];
				doors[temp].codes2[tt] = door_buf.codes2[tt];
			}
			if (temp > 0) saveland(freemem - 1);
			else saveland(freemem - 1);
			indung = oldindung;
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "activate door")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			drawstr("\pLand Level:   Door Number:    New Percent:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			drawstr("\p", 40, 20, 0, -1);
			if (freemem > 0) loadland(freemem - 1, 1);
			else loadland(freemem - 1, 1);
			doors[val1].percent = (char)val2;
			if (temp > 0) saveland(freemem - 1);
			else saveland(freemem - 1);
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger time")) {
			drawstr("\pTime Encounter:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 40, 20, 0, -1);
			fp = fopen(":Data Files:CTD3", "r+b");
			fseek(fp, freemem * 0x28L, SEEK_SET);
			fread(&timeenc, 0x28, 1, fp);
			fclose(fp);
			timeenc.day = tyme_day + 1;
			timeenc.f08 = timeenc.f0a = timeenc.f0c = timeenc.f0e = timeenc.f10 = timeenc.f12 = -1;
			timeenc.chance = 100;
			fp = fopen(":Data Files:CTD3", "r+b");
			fseek(fp, freemem * 0x28L, SEEK_SET);
			fwrite(&timeenc, 0x28, 1, fp);
			fclose(fp);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger simple")) {
			drawstr("\pSimple Encounter:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 40, 20, 0, -1);
			temp = (short)freemem;
			runencounter(0L, 0L, 2, temp, 0);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger complex")) {
			drawstr("\pComplex Encounter:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 40, 20, 0, -1);
			temp = (short)freemem;
			runencounter(0L, 0L, 3, temp, 0);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "set quest")) {
			drawstr("\pQuest ID:   1 = Set, 0 = Clear", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			drawstr("\p", 40, 20, 0, -1);
			if (val1 == 127) val2 = 0;
			questflags[val1] = (char)val2;
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "give npc")) {
			drawstr("\pNPC ID:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			drawstr("\p", 40, 20, 0, -1);
			temp = (short)val1;
			makepath("Data MD");
			fp = fopen(filename, "rb");
			fseek(fp, temp * sizeof(MonsterRecord33), SEEK_SET);
			fread(&temp_mon, sizeof(MonsterRecord33), 1, fp);
			fclose(fp);
			numnpc++;
			temp_mon.stamina = temp_mon.staminamax = temp_mon.hd * 6 + temp_mon.bonus;
			temp_mon.f_a8 = temp_mon.pad64[0];
			temp_mon.traiter = 0;
			npc[numnpc - 1] = temp_mon;
			updatenpcs();
			centerpict();
			in_func();
			goto out;
		} else if (goodword) {
			encsuccess = enc2.wordresult;
		} else {
			encsuccess = 4;
		}
		goto out;
	}

	if (itemHit == 2) {
		if (!enc2.spellid[0]) goto nochoice;
		scribing33 = 1;
		spell = castspell();
	tryspell:
		updatemain(TRUE, -1);
	tryspell2:
		inspell33 = FALSE;
		if (spell < 1101) goto backup;

		updatecontrols();
		updatecharshort(charselectnew);
		cleartarget();
		sound(spellinfo2.sound2 + 600);

		if ((spellinfo2.special == 65 || spellinfo2.special == 70) && enc2.hasthief) {
			if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch(54);
			fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
			fread(&thief, sizeof(ThiefRecord), 1, fp);
			fclose(fp);

			if (thief.sound[2] && spellinfo2.special == 65) {
				if (Rand(100) < thief.sound[2] * powerlevel) {
					thief.type[9] = FALSE;
					sound(thief.sounds[2]);
					textbox(-1, thief.texts[2], 0, 0, 0);
					loc_reply = thief.codes[2];
					encsuccess = loc_reply;
					goto out;
				} else {
					loc_reply = thief.codef[2];
					sound(thief.soundf[2]);
					textbox(-1, thief.textf[2], 0, 0, 0);
					spellinfo2.special = 70;
				}
			}

			if (thief.sound[1] && spellinfo2.special == 70) {
				knockchance = thief.sound[1] * powerlevel;
				if (thief.type[9]) {
					textbox(3, 55, TRUE, 0, 0);
					thief.type[9] = thief.type[1] = 0;
					if (thief.lowdamage) {
						if (thief.type[8]) {
							sound(thief.prompt[1]);
							temp = randrange(thief.lowdamage, thief.highdamage);
							heal(charselectnew, -temp, TRUE);
						} else {
							for (loc_t = 0; loc_t <= charnum; loc_t++) {
								sound(thief.prompt[1]);
								temp = randrange(thief.lowdamage, thief.highdamage);
								heal(loc_t, -temp, TRUE);
							}
						}
					}
					if (thief.spell) {
						if (thief.type[8]) track[charselectnew] = 1;
						else for (loc_t = 0; loc_t <= charnum; loc_t++) track[loc_t] = 1;
						loadspell2(thief.spell);
						powerlevel = thief.prompt[2];
						resolvespell();
					}
					thief.type[6] = TRUE;
				}
				if (Rand(100) < thief.sound[2] * powerlevel) {
					thief.type[9] = FALSE;
					sound(thief.sounds[6]);
					textbox(-1, thief.texts[6], 0, 0, 0);
					loc_reply = thief.codes[6];
					encsuccess = loc_reply;
				} else {
					loc_reply = thief.codef[6];
					sound(thief.soundf[6]);
					textbox(-1, thief.textf[6], 0, 0, 0);
				}
				goto out;
			}
		}

		if (spellinfo2.targettype == 7) {
			resolvespell();
			tickcheck();
		}

		for (loc_t = 0; loc_t < 10; loc_t++) {
			if (spell == enc2.spellid[loc_t]) {
				encsuccess = enc2.spellresult[loc_t];
				goto out;
			}
			if (enc2.spellid[loc_t] != 0 && enc2.spellid[loc_t] < 7) {
				loadspell3(spell);
				if (spellinfo2.caste == enc2.spellid[loc_t]) {
					encsuccess = enc2.spellresult[loc_t];
					goto out;
				}
			}
		}
		encsuccess = 4;
		goto out;
	}

	if (itemHit == 3) {
		if (checkfortype(-1, 13, FALSE) && enc2.spellid[0]) {
			if (getscroll()) {
				spell = 1000 * castcaste + 100 * castlevel + castnum + 1101;
				loadspell2(spell);
				inspell33 = FALSE;
				goto tryspell;
			} else goto backup;
		} else {
		nochoice:
			sound(6000);
			goto backup;
		}
	}

	if (itemHit == 4) {
		if (!enc2.itemid[0]) goto nochoice;
		in_func();
		itemused = items_func();
		updatemain(FALSE, -1);
		if (!itemused) goto backup;

		if (item.type == 20) {
			spell = item.sp2;
			loadspell2(item.sp2);
			goto tryspell2;
		}
		if (item.type == 23) {
			itemused = -(item.sp5 + 100);
			encsuccess = -1;
			goto out;
		}
		for (loc_t = 0; loc_t < 5; loc_t++) {
			if (itemused == enc2.itemid[loc_t]) {
				encsuccess = enc2.itemresult[loc_t];
				goto out;
			}
		}
		encsuccess = 4;
		goto out;
	}

	if (itemHit == 6) {
		if (!enc2.hasthief) goto nochoice;
		loc_reply = thiefenc();
		if (!loc_reply) goto backup;
		else encsuccess = loc_reply;
		goto out;
	}

	if (itemHit == 5) {
		if (!enc2.choiceresult) goto nochoice;
		loc_reply = actionpicker();
		updatemain(TRUE, -1);
		if (!loc_reply) goto backup;
		temp = 0;
		encsuccess = TRUE;
		for (loc_t = 0; loc_t < 8; loc_t++) if (enc2.group[loc_t]) temp++;
		if (!temp) {
			encsuccess = 4;
			goto out;
		}
		for (loc_t = 0; loc_t < 8; loc_t++) {
			if (actiontaken[loc_t] && !enc2.group[loc_t]) encsuccess = 0;
			if (!actiontaken[loc_t] && enc2.group[loc_t]) encsuccess = 0;
		}
		if (encsuccess) encsuccess = enc2.choiceresult;
		else encsuccess = 4;
		goto out;
	}

out:
	SetCCursor(sword);
	DisposDialog(win);
	updatefat(1, 0, 0);
	centerpict();
	return (encsuccess);
}
