/*
 * Realmz 2.0.4 - CODE 4 Part B, File 2 (3 functions)
 *
 * Functions:
 *   thiefenc   (0xA004638A, 2458 B)
 *   encounter  (0xA0046D24,  614 B)
 *   encounter2 (0xA0046F8A, 2596 B)
 */

#include <ctype.h>
#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

typedef struct {
	Boolean type[10];
	char modifer[8], codes[8], codef[8];
	short texts[8], textf[8], sounds[8], soundf[8];
	short spell, lowdamage, highdamage, tumblers;
	short prompt[3], sound[3];
} ThiefRecord;

typedef struct {
	char code[4][8];
	short id[4][8];
	char choiceresult[4];
	Boolean canbackout;
	char maxtimes;
	char castesuccess;
	short prompt;
} EncRecord;

typedef struct {
	char code[4][8];
	short id[4][8];
	char choiceresult;
	char wordresult;
	char group[8];
	short spellid[10];
	char spellresult[10];
	short itemid[5];
	char itemresult[5];
	Boolean canbackout;
	Boolean hasthief;
	char maxtimes, castesuccess, thiefsuccess, thieffail;
	short prompt;
} Enc2Record;

typedef struct {
	char sound2;       /* +0x00 */
	char targettype;   /* +0x01 */
	char pad02;        /* +0x02 */
	char special;      /* +0x03 */
	char pad04[26];
} SpellInfo204;

#define thief (*(ThiefRecord *)treasure_buf)
#define enc   (*(EncRecord *)enc_buf)
#define enc2  (*(Enc2Record *)enc2_buf)
#define spellinfo2 (*(SpellInfo204 *)spellinfo)

extern short defaultfont;
extern short reply204;
#define reply reply204
extern short inspell204;
#define inspell inspell204
extern short scribing204;
#define scribing scribing204
extern short GlobalLeft, GlobalTop;
extern char needdungeonupdate;
extern long freemem;
extern char track[10];
extern char encountflag;
extern char gotword[256];
extern short itemused;
extern short actiontaken[8];
extern long y;

/* Intra-segment forward declarations */
extern void delay(short timedelay);

/* Cross-segment prototypes */
extern void scratch(short code);
extern void sound(short id);
extern void pict(short id, Rect r);
extern short Rand(short max);
extern short randrange(short lo, short hi);
extern void ploticon3(short id, Rect r);
extern void updatemain(short a, short b);
extern void centerpict(void);
extern void viewcharacter(short who, short mode);
extern void in_func(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void textbox(short a, short b, short c, short d, short e);
extern void plotportrait(short id, Rect r, short caste);
extern short picklock(short who, short type);
extern void loadspell2(short id);
extern void resolvespell(void);
extern short checkfortype(short who, short type, short mode);
extern void heal(short who, short amt, short mode);
extern short getscroll(void);
extern void getword(void);
extern short castspell(void);
extern void updatecontrols(void);
extern void updatecharshort(short who);
extern void cleartarget(void);
extern void tickcheck(void);
extern short items_func(void);
extern short actionpicker(short mode);
extern void updatefat(short a, short b, short c);
extern void saveland(long lvl);
extern void loadland(long lvl, short mode);

/******************* thiefenc (CODE 04 + 0x638A, 2458B) **********************/
short thiefenc(void)
{
	FILE *fp = NULL;
	char type, try = 0;
	Boolean first = 0;

	SetCCursor(sword);
	needdungeonupdate = TRUE;
	SetRect(&buttonrect, 0, 0, 0, 0);

	if ((fp = fopen(":Current:CT", "rb")) == NULL) scratch(51);
	fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
	fread(&thief, sizeof(ThiefRecord), 1, fp);
	fclose(fp);

	templewindow = GetNewDialog(162, 0L, (WindowPtr)-1L);
	MoveWindow(templewindow, GlobalLeft + 7, GlobalTop + 7, FALSE);
	ShowWindow(templewindow);
	gCurrent = templewindow;
	sound(6001);
	in_func();

bigupdate:
	if (thief.sound[0]) sound(thief.sound[0]);
	textbox(-1, -(abs(thief.prompt[0])), 0, 0, 0);
	charselectnew--;
	goto tryover;

update:
	SetPort(templewindow);
	gCurrent = templewindow;
	TextFont(defaultfont);
	ForeColor(yellowColor);
	TextFont(font);
	TextSize(14);
	TextFace(bold);
	DialogStr(2, "\p");
	pict(0, itemRect);
	GetDItem(templewindow, 7, &itemType, &itemHandle, &itemRect);
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
	CtoPstr(c[charselectnew].name);
	DialogStr(41, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	for (t = 24; t < 32; t++) {
		GetDItem(templewindow, t, &itemType, &itemHandle, &itemRect);
		GetDItem(templewindow, t - 16, &itemType, &itemHandle, &buttonrect);
		GetIndString(tempstr, 1201, t - 18);
		if ((c[charselectnew].spec[t - 19] + thief.modifer[t - 24] > 0) &&
		    thief.type[t - 24] && c[charselectnew].spec[t - 19]) {
			upbutton(FALSE);
			if (!first) ForeColor(yellowColor);
		} else {
			downbutton(FALSE);
		}
		DialogStr(t, tempstr);
		if (c[charselectnew].spec[t - 19])
			DialogNum(t + 8, c[charselectnew].spec[t - 19] + thief.modifer[t - 24]);
		else
			DialogNum(t + 8, 0);
		GetDItem(templewindow, t - 8, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
	}

	first = TRUE;
	ForeColor(yellowColor);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(templewindow, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit > 7 && itemHit < 16 &&
		    c[charselectnew].spec[itemHit - 3] > 0 && thief.type[itemHit - 8]) {
			downbutton(FALSE);
			sound(10129);
			type = itemHit - 8;
			thief.type[type] = FALSE;
			if (type == 4 && thief.type[9]) thief.type[4] = TRUE;

			if (type != 2 && type != 6 && type != 7 && type != 4) {
				if (Rand(100) <= (c[charselectnew].spec[itemHit - 3] + thief.modifer[itemHit - 8])) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, 0);
					if (type == 1 && thief.type[9]) {
						thief.type[2] = TRUE;
						first = FALSE;
					}
					if (thief.codes[type]) {
						reply = thief.codes[type];
						goto out;
					} else goto update;
				} else {
					goto dotrap;
				}
				if (thief.codef[type]) {
					reply = thief.codef[type];
					goto out;
				} else goto update;
			} else {
				if (thief.type[9] && type != 2) goto sprungtrap;
				if (picklock(charselectnew, type)) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, 0);
					if (type == 2) thief.type[9] = 0;
					if (thief.codes[type]) {
						reply = thief.codes[type];
						if (reply != 4)
							*(long *)c[charselectnew].pad5_44 += (300 * thief.tumblers);
						goto out;
					}
				} else {
				dotrap:
					sound(thief.soundf[type]);
					textbox(-1, thief.textf[type], 0, 0, 0);
					if (thief.type[9]) {
					sprungtrap:
						textbox(3, 55, TRUE, 0, 0);
						thief.type[9] = thief.type[1] = 0;
						if (thief.lowdamage) {
							if (thief.type[8]) {
								sound(thief.prompt[1]);
								temp = randrange(thief.lowdamage, thief.highdamage);
								heal(charselectnew, -temp, TRUE);
							} else {
								for (t = 0; t <= charnum; t++) {
									sound(thief.prompt[1]);
									temp = randrange(thief.lowdamage, thief.highdamage);
									heal(t, -temp, TRUE);
								}
							}
						}
						if (thief.spell) {
							if (thief.type[8]) track[charselectnew] = 1;
							else for (t = 0; t <= charnum; t++) track[t] = 1;
							loadspell2(thief.spell);
							powerlevel = thief.prompt[2];
							resolvespell();
						}
						thief.type[6] = TRUE;
						if (c[charselectnew].stamina < 1) {
							itemHit = 4;
							goto tryover;
						}
						goto update;
					}
				}
				if (thief.codef[type]) {
					reply = thief.codef[type];
					goto out;
				} else goto update;
			}
		}

		if (itemHit == 5 || itemHit == 1) {
			GetDItem(templewindow, 5, &itemType, &itemHandle, &buttonrect);
			sound(141);
			ploticon3(129, buttonrect);
			reply = 0;
		out:
			if (enc2.thiefsuccess) {
				if ((fp = fopen(":Current:CT", "r+b")) == NULL) scratch(52);
				fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
				fwrite(&thief, sizeof(ThiefRecord), 1, fp);
				fclose(fp);
			}
			DisposDialog(templewindow);
			centerpict();
			return (reply);
		}

		if (itemHit == 3 || itemHit == 4) {
			ploticon3(135, buttonrect);
			sound(141);
		tryover:
			charselectnew++;
			if (itemHit == 3) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			if (c[charselectnew].stamina < 1 || c[charselectnew].condition[25]) goto tryover;
			ploticon3(136, buttonrect);
			goto update;
		}

		if (itemHit == 2) {
			ploticon3(129, buttonrect);
			viewcharacter(charselectnew, 0);
			updatemain(FALSE, -1);
			DrawDialog(templewindow);
			in_func();
			goto update;
		}
	}
}

/**************** encounter (CODE 04 + 0x6D24, 614B) ************************/
short encounter(short id, short mode)
{
	FILE *fp = NULL;
	DialogPtr win;
	char unused[2];
	long grow;

	freemem = MaxMem(&grow);
	needdungeonupdate = TRUE;
	SetCCursor(sword);
	if (mode) {
		sound(20005);
		if ((fp = fopen(":Current:Data CE", "rb")) == NULL) scratch(53);
		fseek(fp, id * (sizeof(EncRecord) + 320), SEEK_SET);
		fread(&enc, sizeof(EncRecord), 1, fp);
		for (t = 0; t < 4; t++) {
			GetIndString((unsigned char *)str_buf[t], 3, 1);
			fread(str_buf[t], 80, 1, fp);
		}
		fclose(fp);
	}

	for (t = 0; t < 4; t++)
		if (!enc.choiceresult[t]) GetIndString((unsigned char *)str_buf[t], 3, 1);

	ParamText((unsigned char *)str_buf[0], (unsigned char *)str_buf[1],
	          (unsigned char *)str_buf[2], (unsigned char *)str_buf[3]);
	textbox(-1, -(abs(enc.prompt)), 0, 0, 0);

	in_func();
	SetCCursor(sword);
	win = GetNewDialog(147, 0L, (WindowPtr)-1L);
	SetPort(win);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	if (!enc.canbackout) SizeWindow(win, 259, 267, 0);
	else SizeWindow(win, 259, 320, 0);
	MoveWindow(win, GlobalLeft + 30, GlobalTop, FALSE);
	ShowWindow(win);

	FlushEvents(everyEvent, 0);
	delay(15);
over:
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);

	if (itemHit == 9) reply = 0;
	else if (enc.choiceresult[itemHit - 1]) reply = itemHit;
	else {
		sound(6000);
		goto over;
	}

	DisposDialog(win);
	SetCCursor(sword);
	centerpict();
	EraseRect(&textrect);
	if (reply) return (enc.choiceresult[reply - 1]);
	else return (0);
}

/**************** encounter2 (CODE 04 + 0x6F8A, 2596B) **********************/
short encounter2(short mode)
{
	FILE *fp = NULL;
	DialogPtr win;
	short spell, t, knockchance;
	char loc_reply, encsuccess, tag, goodword = TRUE;
	char word[256];

	encsuccess = tag = FALSE;
	SetCCursor(sword);
	in_func();

	win = GetNewDialog(153, 0L, (WindowPtr)-1L);
	if (!enc2.canbackout) SizeWindow(win, 300, 50, 0);
	else SizeWindow(win, 350, 50, 0);
	MoveWindow(win, GlobalLeft - 1, GlobalTop + 270, FALSE);
	ShowWindow(win);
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
	if (enc2.spellid[0] < 1101) {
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
		for (t = 0; t < 40; t++) {
			if (word[t] != 32) {
				gotword[t] = tolower(gotword[t]);
				if (word[t] != gotword[t]) {
					goodword = FALSE;
					goto done;
				}
			} else goto done;
		}
	done:
		if (!strcmp(gotword, "home")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			indung = partyx = partyy = 0;
			landlevel = 0;
			loadland(landlevel, 1);
			lookx = x = 5;
			looky = y = 5;
			centerpict();
			in_func();
			goto out;
		}
		if (goodword) encsuccess = enc2.wordresult;
		else encsuccess = 4;
		goto out;
	}

	if (itemHit == 2) {
		if (!enc2.spellid[0]) goto nochoice;
		scribing = 1;
		spell = castspell();
	tryspell:
		updatemain(TRUE, -1);
	tryspell2:
		inspell = FALSE;
		if (spell < 1101) goto backup;

		updatecontrols();
		updatecharshort(charselectnew);
		cleartarget();
		sound(spellinfo2.sound2 + 600);

		if ((spellinfo2.special == 65 || spellinfo2.special == 70) && enc2.hasthief) {
			if ((fp = fopen(":Current:CT", "rb")) == NULL) scratch(54);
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
							for (t = 0; t <= charnum; t++) {
								sound(thief.prompt[1]);
								temp = randrange(thief.lowdamage, thief.highdamage);
								heal(t, -temp, TRUE);
							}
						}
					}
					if (thief.spell) {
						if (thief.type[8]) track[charselectnew] = 1;
						else for (t = 0; t <= charnum; t++) track[t] = 1;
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

		for (t = 0; t < 10; t++) {
			if (spell == enc2.spellid[t]) {
				encsuccess = enc2.spellresult[t];
				goto out;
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
				inspell = FALSE;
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
		for (t = 0; t < 5; t++) {
			if (itemused == enc2.itemid[t]) {
				encsuccess = enc2.itemresult[t];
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
		loc_reply = actionpicker(mode);
		updatemain(TRUE, -1);
		if (!loc_reply) goto backup;
		temp = 0;
		encsuccess = TRUE;
		for (t = 0; t < 8; t++) if (enc2.group[t]) temp++;
		if (!temp) {
			encsuccess = 4;
			goto out;
		}
		for (t = 0; t < 8; t++) {
			if (actiontaken[t] && !enc2.group[t]) encsuccess = 0;
			if (!actiontaken[t] && enc2.group[t]) encsuccess = 0;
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
