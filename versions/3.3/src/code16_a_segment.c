/*
 * Realmz 3.3 CODE 16 Part A1 (Segment 16, Functions 0..1)
 *
 * Functions:
 *   0: thiefenc  (0xA0100004, 2432 B)
 *   1: encounter (0xA0100984,  642 B)
 */

#include "realmz_globals.h"

/* 118-byte (0x76) Thief encounter record */
typedef struct {
	char type[10];         /* +0x00 .. +0x09 */
	char modifer[8];       /* +0x0A .. +0x11 */
	char codes[8];         /* +0x12 .. +0x19 */
	char codef[8];         /* +0x1A .. +0x21 */
	short texts[8];        /* +0x22 .. +0x31 */
	short textf[8];        /* +0x32 .. +0x41 */
	short sounds[8];       /* +0x42 .. +0x51 */
	short soundf[8];       /* +0x52 .. +0x61 */
	short spell;           /* +0x62 .. +0x63 */
	short lowdamage;       /* +0x64 .. +0x65 */
	short highdamage;      /* +0x66 .. +0x67 */
	short tumblers;        /* +0x68 .. +0x69 */
	short prompt[3];       /* +0x6A .. +0x6F */
	short sound[3];        /* +0x70 .. +0x75 */
} ThiefRecord;

/* 106-byte (0x6A) Simple encounter record */
typedef struct {
	char pad[0x60];        /* +0x00 .. +0x5F */
	char choiceresult[4];  /* +0x60 .. +0x63 */
	char canbackout;       /* +0x64 */
	char pad65[3];         /* +0x65 .. +0x67 */
	short prompt;          /* +0x68 .. +0x69 */
} EncRecord;

/* 160-byte (0xA0) Complex encounter record */
typedef struct {
	char pad0[4];          /* +0x00 .. +0x03 */
	char choiceresult;     /* +0x04 */
	char wordresult;       /* +0x05 */
	char group[8];         /* +0x06 .. +0x0D */
	short spellid[10];     /* +0x0E .. +0x21 */
	char spellresult[10];  /* +0x22 .. +0x2B */
	short itemid[5];       /* +0x2C .. +0x35 */
	char itemresult[5];    /* +0x36 .. +0x3A */
	char canbackout;       /* +0x3B */
	char hasthief;         /* +0x3C */
	char pad3d[2];         /* +0x3D .. +0x3E */
	char thiefsuccess;     /* +0x3F */
	char pad40[2];         /* +0x40 .. +0x41 */
	short prompt;          /* +0x42 .. +0x43 */
	char tail[0x5C];       /* +0x44 .. +0x9F */
} Enc2Record;

#define thief (*(ThiefRecord *)treasure_buf)
#define enc   (*(EncRecord *)enc_buf)
#define enc2  (*(Enc2Record *)enc2_buf)

extern short defaultfont;
extern short GlobalTop, GlobalLeft;
extern char needdungeonupdate;
extern short reply33;
extern long freemem;
extern char track[10];
extern PixPatHandle backpat;
extern GrafPtr thePort;

extern void scratch(short code);
extern void sound(short id);
extern void in_func(void);
extern void textbox(short a, short b, short c1, short d, short e);
extern void DialogStr(short itemno, unsigned char *s);
extern void DialogNum(short itemno, short num);
extern void pict(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void upbutton(short flag);
extern void downbutton(short flag);
extern short Rand(short n);
extern short picklock(short ch, short type);
extern short randrange(short lo, short hi);
extern void heal(short ch, short amt, short flag);
extern void loadspell2(short id);
extern void resolvespell(void);
extern void ploticon3(short id, Rect r);
extern void centerpict(void);
extern void viewcharacter(short ch, short mode);
extern void updatemain(short a, short b);
extern void delay(short ticks);
extern char *stub_PtoCstr(unsigned char *s);
extern unsigned char *stub_CtoPstr(char *s);
extern pascal void stub_GetIndString(Str255 s, short listID, short index);
#define PtoCstr stub_PtoCstr
#define CtoPstr stub_CtoPstr
#define GetIndString stub_GetIndString

/******************* thiefenc (CODE 16 + 0x0004, 2432 B) *********************/
short thiefenc(void)
{
	FILE *fp = NULL;
	DialogPtr win;
	char type, try = 0;
	Boolean first = 0;

	SetCCursor(sword);
	needdungeonupdate = TRUE;
	SetRect(&buttonrect, 0, 0, 0, 0);

	if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch(51);
	fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
	fread(&thief, sizeof(ThiefRecord), 1, fp);
	fclose(fp);

	win = GetNewDialog(162, 0L, (WindowPtr)-1L);
	MoveWindow(win, GlobalLeft + 7, GlobalTop + 7, FALSE);
	ShowWindow(win);
	SetPort(win);
	gCurrent = win;
	BackPixPat(backpat);
	sound(6001);
	in_func();

bigupdate:
	if (thief.sound[0]) sound(thief.sound[0]);
	textbox(-1, -(abs(thief.prompt[0])), 0, 0, 0);
	charselectnew--;
	goto tryover;

update:
	SelectWindow(win);
	SetPort(win);
	gCurrent = win;
	TextFont(defaultfont);
	ForeColor(yellowColor);
	TextFont(font);
	TextSize(14);
	TextFace(bold);
	EraseRect(&thePort->portRect);
	DialogStr(2, "\p");
	DrawDialog(win);
	pict(0, itemRect);
	GetDItem(win, 7, &itemType, &itemHandle, &itemRect);
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
	CtoPstr(c[charselectnew].name);
	DialogStr(41, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	for (t = 24; t < 32; t++) {
		GetDItem(win, t, &itemType, &itemHandle, &itemRect);
		GetDItem(win, t - 16, &itemType, &itemHandle, &buttonrect);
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
		GetDItem(win, t - 8, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
	}

	first = TRUE;
	ForeColor(yellowColor);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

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
						reply33 = thief.codes[type];
						goto out;
					} else goto update;
				} else {
					goto dotrap;
				}
				if (thief.codef[type]) {
					reply33 = thief.codef[type];
					goto out;
				} else goto update;
			} else {
				if (thief.type[9] && type != 2) goto sprungtrap;
				if (picklock(charselectnew, type)) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, 0);
					if (type == 2) thief.type[9] = 0;
					if (thief.codes[type]) {
						reply33 = thief.codes[type];
						if (reply33 != 4)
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
					reply33 = thief.codef[type];
					goto out;
				} else goto update;
			}
		}

		if (itemHit == 5 || itemHit == 1) {
			GetDItem(win, 5, &itemType, &itemHandle, &buttonrect);
			sound(141);
			ploticon3(129, buttonrect);
			reply33 = 0;
		out:
			if (enc2.thiefsuccess) {
				if ((fp = fopen(":Data Files:CT", "r+b")) == NULL) scratch(52);
				fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
				fwrite(&thief, sizeof(ThiefRecord), 1, fp);
				fclose(fp);
			}
			DisposDialog(win);
			centerpict();
			return (reply33);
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
			DrawDialog(win);
			in_func();
			goto update;
		}
	}
}

/**************** encounter (CODE 16 + 0x0984, 642 B) ************************/
short encounter(short id, short mode)
{
	FILE *fp = NULL;
	DialogPtr win;
	long grow;

	freemem = MaxMem(&grow);
	needdungeonupdate = TRUE;
	SetCCursor(sword);
	if (mode) {
		sound(20005);
		if ((fp = fopen(":Data Files Data:CE", "rb")) == NULL) scratch(53);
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
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);

	FlushEvents(everyEvent, 0);
	delay(15);
over:
	SelectWindow(win);
	SetPort(win);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);

	if (itemHit == 9) reply33 = 0;
	else if (enc.choiceresult[itemHit - 1]) reply33 = itemHit;
	else {
		sound(6000);
		goto over;
	}

	DisposDialog(win);
	SetCCursor(sword);
	centerpict();
	EraseRect(&textrect);
	if (reply33) return (enc.choiceresult[reply33 - 1]);
	else return (0);
}
