/*
 * Realmz 2.0.4 — CODE 9 (0xA0090000, 15,048 bytes, 27 functions) decompilation target.
 *
 * Save/load helpers, shop event loop, dialog value helpers, popup monster
 * inspector, combat result overlays, spell-field rendering, and target lines.
 * Companion file code09_part2.c holds initscenario, shareware, showpartyinfo, and warn.
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) monster record in Realmz 2.0.4 */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[10];      /* +0x0C .. +0x15 */
	char attacks[6][4];    /* +0x16 .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short pad64[2];        /* +0x64 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4_a;           /* +0x75 */
	char pad4_b;           /* +0x76 */
	char pad4_c;           /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char pad6[6];          /* +0xA4 .. +0xA9 */
	char name[40];         /* +0xAA .. +0xD1 */
} MonsterRecord204;

extern MonsterRecord204 monster204[];

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern char note_buf204[0x10C];
extern char dotime_buf[0x28];
extern char extra_save_a9d2[10];
extern char rec1_0b38[0x6A];
extern char rec2_0b38[0xA0];
extern unsigned char f70e_a, f70f_b;
extern unsigned char f712_a, f712_b, f714_a, f714_b, f716_a, f716_b, f718_a, f718_b;
extern char f721_off;
extern char flag_e74c, flag_e74d;
extern char *buf_ed1c;
extern char swapchar;
extern char orderlist[10];
extern Rect maprect, resultrect;
extern char cl, cr, flag_2240;
extern Handle gShopMenuBar;
extern short font2, var_20ee;
extern ControlHandle gCurCtrl, ctrl_f17e;
extern ControlHandle ctrl_2182, ctrl_2186, ctrl_21be, ctrl_21c2, ctrl_217a, ctrl_217e;
extern ControlHandle ctrl_213a, ctrl_213e, ctrl_2146, ctrl_2142, ctrl_21ba, ctrl_2192, ctrl_21b6;
extern ControlHandle ctrl_214e, ctrl_2152, ctrl_2156, ctrl_215e, ctrl_215a;
extern short leftshift, topshift;
extern char soundoff, numhandles_a49b;
extern short didattack;
extern WindowPtr mat;
extern DialogPtr dummy_dlg;
extern short thePart;
extern long menuChoice;
extern char hide;
extern char seen[2][90];
extern Rect charrects[2][10];
extern char flag_5198;
extern long pool_add[3];
extern long regnum;
extern char flag_3c71, flag_50e5, flag_07c1;
extern short var_56a6[2];
extern char var_5196[0x1e], var_51ba[4], var_07d8[0x28], var_3560[6], var_081c[4], var_41da[0x28];
extern long regserial;
extern char spellmask[2][7][7];
extern PixPatHandle backpat, whitepat;
extern void stub_seg11_175(short code);
extern short checkscenario_file(char *name, short mode);
extern void stub_seg12_219(void);
extern void stub_seg15_286(short vref, char *volname, short *vref2, long *freebytes);
extern short getselection(short id);

extern void scratch(short code);
extern short check_43a(short who, short a, short b);
extern void string(short val);
extern void sound(short id);
extern void textmsg(short a, short b, short c, short d);
extern void getorder(short a, short b, short c);
extern void drawparty(short mode);
extern void updatecontrols(void);
extern void movecalc(short who);
extern void ploticon3(short id, Rect r);
extern void loaditem(short id);
extern short getitemstr(short id);
extern void fastplot(short tile, Rect r, short a, short b);
extern void stub_seg04_084(short who, short a, short b);
extern void stub_2b2(short who);
extern void pict(short id, Rect r);
extern void stub_222(long v);
extern void savelog(short mode, char *s);
extern short fileprep(short mode);
extern void centerpict(short mode);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void setfiletype(char *name, char *type);
extern void loadland(long lvl, short mode);
extern void dispose_handle_idx(short idx);
extern short shop_choice(short key);
extern void stub_badmount(Point pt, long msg);
extern void warn(short str);

void savegame(short mode);
short saveland(long num);
short direction();
void order(void);
void save_0b38(short id, short mode);
short shoploop(short mode);
void dividemoney(void);
short Rand(short max);
void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, Str255 str);
short seg09_15ae(short who);
void scatter();
short checkdemo(void);
short checkscenarios(void);
void showcharge2(short ch, short ident);
void showmoninfo();
void showresult(short target, short iconid, short val);
void seg09_2396(short id);
void openshop(short mode);
void showspecial(void);
void drawspellfields(void);
void showtargets(void);

/****************************** savegame (CODE 9 + 0x0004, 2892B) ****************************/
/* Copies active :Current: working files and party state into :Save:Game A..J: */
/* Changed in 3.3: checks free disk space, drops Journal, saves extra state & land seen map. */
void savegame(short mode)
{
	FILE *op = NULL;
	FILE *fp = NULL;
	short choice = 0;
	char hold[80];

	choice = CountResources('RLMZ') - 1;
	if ((choice != currentscenario) && (choice)) {
		warn(92);
		scratch(-501);
	}
	flag_3c71 = 0;
	stub_seg15_286(0, (char *)tempstr, &temp, &templong);
	if (templong < 512000L) flag_3c71 = 1;
	if (!indung) saveland(landlevel);
	else saveland(dunglevel);
	if (inshop) savelog(1, "");
	saveback();
	choice = fileprep(mode);
	centerpict(0);
	if (!choice) return;

	strcpy(hold, ":Save:Game ");
	flashmessage((char *)"\pSaving Game ~ Please Wait.", 30, 100, -1, 0);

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

	/* Notes (DN->D1, WN->C1), timed encounters (CTD3->TD3), treasure (CT->H1) */
	strcpy(filename, hold);
	strcat(filename, "Data D1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(135);
	if ((fp = fopen(":Current:DN", "rb")) == NULL) scratch(136);
	while (fread(&note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		fwrite(&note_buf204, sizeof(note_buf204), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data C1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(137);
	if ((fp = fopen(":Current:WN", "rb")) == NULL) scratch(138);
	while (fread(&note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		fwrite(&note_buf204, sizeof(note_buf204), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data TD3");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(139);
	if ((fp = fopen(":Current:CTD3", "rb")) == NULL) scratch(140);
	while (fread(&dotime_buf, sizeof(dotime_buf), 1, fp) == 1) {
		fwrite(&dotime_buf, sizeof(dotime_buf), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data H1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(141);
	if ((fp = fopen(":Current:CT", "rb")) == NULL) scratch(142);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		fwrite(&treasure_buf, sizeof(treasure_buf), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	/* Encounters (CE->F1, CE2->G1) */
	strcpy(filename, hold);
	strcat(filename, "Data F1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(143);
	if ((fp = fopen(":Current:CE", "rb")) == NULL) scratch(144);
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		fwrite(&enc_buf, sizeof(enc_buf), 1, op);
		for (t = 0; t < 4; t++) fwrite(str_buf[t], 80, 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data G1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(145);
	if ((fp = fopen(":Current:CE2", "rb")) == NULL) scratch(146);
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		fwrite(&enc2_buf, sizeof(enc2_buf), 1, op);
		for (t = 0; t < 9; t++) fwrite(str_buf[t], 40, 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	/* Core game state & 6-character party array -> Data I1 */
	strcpy(filename, hold);
	strcat(filename, "Data I1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(147);
	fwrite(&currentscenario, 2, 13, op);
	fwrite(&percent, 4, 2, op);
	fwrite(&deltax, 1, 240, op);
	fwrite(&x, 4, 19, op);
	fwrite(&tyme, 18, 1, op);
	fwrite(c, 0xC30, 1, op);
	fwrite(var_5196, 1, 0x1E, op);
	fwrite(var_51ba, 0x4EC, 1, op);
	fwrite(var_56a6, 2, 2, op);
	fwrite(&regserial, 4, 1, op);
	fwrite(&flag_07c1, 1, 1, op);
	fwrite(var_07d8, 0x28, 1, op);
	fwrite(var_3560, 6, 1, op);
	fwrite(charrects, 0x1E0, 1, op);
	fwrite(var_081c, 3000, 1, op);
	if (flag_50e5 == 'B') fwrite(var_41da, 0x28, 1, op);
	fclose(op);
	setfiletype(filename, "save");

	/* Dungeon (CD->B1, max 10 levels) & land (CL->A1, with seen map) */
	strcpy(filename, hold);
	strcat(filename, "Data B1");
	if ((fp = fopen(filename, "w+b")) == NULL) scratch(148);
	if ((op = fopen(":Current:CD", "rb")) == NULL) scratch(149);
	choice = 0;
	while ((fread(&door, 4000, 1, op) == 1) && (choice < 10)) {
		fread(&field, 0x3F48, 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		fwrite(&door, 4000, 1, fp);
		fwrite(&field, 0x3F48, 1, fp);
		fwrite(&randlevel, sizeof(randlevel), 1, fp);
		choice++;
	}
	fclose(op);
	fclose(fp);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data A1");
	if ((op = fopen(":Current:CL", "rb")) == NULL) scratch(150);
	if ((fp = fopen(filename, "w+b")) == NULL) scratch(151);
	while (fread(&door, 4000, 1, op) == 1) {
		fread(&field, 0x3F48, 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		if (!indung) fread(seen, 0x1FA4, 1, op);
		fwrite(&door, 4000, 1, fp);
		fwrite(&field, 0x3F48, 1, fp);
		fwrite(&randlevel, sizeof(randlevel), 1, fp);
		if (!indung) fwrite(seen, 0x1FA4, 1, fp);
	}
	fclose(op);
	fclose(fp);
	setfiletype(filename, "save");

	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 0);

	strcpy(filename, hold);
	strcat(filename, "Data E1");
	savelog(2, filename);
	flashmessage("", 30, 100, -1, 0);
	flag_3c71 = 0;
}

/****************************** saveland (CODE 9 + 0x0B50, 278B) *****************************/
/* Writes land (0x7110B incl. seen[90][90]) or dungeon (0x516CB) map level to :Current: */
/* Changed in 3.3: bounds-checks num > 10 and saves 90x90 seen fog-of-war map for land. */
short saveland(long num)
{
	FILE *fp = NULL;

	if (num > 10) stub_seg11_175(8);
	if (indung) {
		if ((fp = fopen(":Current:CD", "r+b")) == NULL) scratch(152);
	} else {
		if ((fp = fopen(":Current:CL", "r+b")) == NULL) scratch(153);
	}
	if (!indung) fseek(fp, num * 0x7110L, 0);
	else fseek(fp, num * 0x516cL, 0);
	fwrite(&door, 4000, 1, fp);
	fwrite(&field, 0x3F48, 1, fp);
	fwrite(&randlevel, sizeof(randlevel), 1, fp);
	if (!indung) fwrite(seen, 0x1FA4, 1, fp);
	fclose(fp);
	return 0;
}

/****************************** direction (CODE 9 + 0x0B58, 488B) ****************************/
/* Maps (dx, dy) vector to 8-way compass index 0 (N) .. 7 (NW); uses SANE floats */
short direction(dx, dy)
float dx;
float dy;
{
	char dir;

	if (dx > 0 && dy < 0) dir = 1;
	if (dx > 0 && dy == 0) dir = 2;
	if (dx > 0 && dy > 0) dir = 3;
	if (dx == 0 && dy > 0) dir = 4;
	if (dx < 0 && dy > 0) dir = 5;
	if (dx < 0 && dy == 0) dir = 6;
	if (dx < 0 && dy < 0) dir = 7;
	if (dx == 0 && dy < 0) dir = 0;
	return dir;
}

/****************************** order (CODE 9 + 0x0E4E, 270B) ********************************/
/* Prompts player to reorder party marching slots and redraws the party roster */
/* Changed in 3.3: zeroes each character's 10 cached UI rects while reordering. */
void order(void)
{
	CharRecord tempc[6];
	short i, j;

	textmsg(3, 33, 0, 0);
	getorder(charnum + 1, 1, 1);
	for (i = 0; i <= charnum; i++) {
		tempc[i] = c[i];
		for (j = 0; j < 10; j++) {
			charrects[i][j].top = charrects[i][j].left = charrects[i][j].bottom = charrects[i][j].right = 0;
		}
	}
	for (i = 0; i <= charnum; i++) c[orderlist[i] - 1] = tempc[i];
	SetPort(mainwin);
	EraseRect(&maprect);
	drawparty(0);
	updatecontrols();
}

/****************************** save_0b38 (CODE 9 + 0x0E08, 188B) ****************************/
/* Writes an encounter record back to :Current:CE (mode 1) or :Current:CE2 */
void save_0b38(short id, short mode)
{
	FILE *fp = NULL;

	if (mode == 1) {
		fp = fopen(":Current:CE", "r+b");
		if (!fp) scratch(154);
		fseek(fp, (long)id * 0x1aa, 0);
		fwrite(rec1_0b38, 0x6a, 1, fp);
		fclose(fp);
	} else {
		fp = fopen(":Current:CE2", "r+b");
		if (!fp) scratch(155);
		fseek(fp, (long)id * 0x208, 0);
		fwrite(rec2_0b38, 0xa0, 1, fp);
		fclose(fp);
	}
}

/****************************** shoploop (CODE 9 + 0x1018, 736B) *****************************/
/* Main event loop for the shop/camp exchange window (WIND 129) */
/* Changed in 3.3: folds pending pool_add[] into moneypool[] when flag_5198 is set. */
short shoploop(short mode)
{
	WindowPtr whichWindow;
	short a;

	if (flag_5198) {
		moneypool[0] += pool_add[0];
		moneypool[1] += pool_add[1];
		moneypool[2] += pool_add[2];
		pool_add[0] = pool_add[1] = pool_add[2] = 0;
	}
	if (!mode) openshop(0);
	SetPort(gshop);
	for (;;) {
		switch (didattack) {
			case 1:
				ploticon3(130, buttonrect);
				break;
			case 4:
				itemRect.top = 0;
				itemRect.bottom = 387;
				itemRect.left = 263;
				itemRect.right = itemRect.left + 114;
				pict(170, itemRect);
				HideControl(ctrl_2146);
				HideControl(ctrl_2142);
				ShowControl(ctrl_2146);
				ShowControl(ctrl_2142);
				break;
		}
		didattack = 0;
		if (BitAnd(gTheEvent.modifiers, alphaLock)) warn(21);
		SystemTask();
		a = GetNextEvent(everyEvent, &gTheEvent);
		if (IsDialogEvent(&gTheEvent)) {
			a = DialogSelect(&gTheEvent, &dummy_dlg, &itemHit);
		} else {
			switch (gTheEvent.what) {
				case updateEvt:
					BeginUpdate(gshop);
					EndUpdate(gshop);
					if (mat) {
						BeginUpdate(mat);
						EndUpdate(mat);
					}
					break;
				case mouseDown:
					thePart = FindWindow(gTheEvent.where, &whichWindow);
					switch (thePart) {
						case inMenuBar:
							templong = MaxMem(&templong);
							menuChoice = MenuSelect(gTheEvent.where);
							HiliteMenu(0);
							break;
						case inContent:
							reply = shop_choice(0);
							if (reply) return reply;
							break;
					}
					break;
				case diskEvt:
					if (HiWord(gTheEvent.message) != noErr) {
						SysBeep(0);
						SetPt(&point, 30, 40);
						stub_badmount(point, gTheEvent.message);
					}
					break;
				case keyDown:
					t = gTheEvent.message;
					gCurCtrl = 0L;
					reply = shop_choice(t);
					if (reply) return reply;
					break;
				case osEvt:
					if ((gTheEvent.message >> 24) == 1) {
						if (hide) {
							templong = MaxMem(&templong);
							hide = 0;
							openshop(1);
							FlushEvents(everyEvent, 0);
						} else {
							hide = 1;
						}
					}
					break;
			}
		}
	}
}

/****************************** dividemoney (CODE 9 + 0x1B22, 288B) **************************/
/* Distributes pooled gems/jewelry/gold round-robin across party members within load limits */
void dividemoney(void)
{
	char kind = 2;
	char moved = 1;

	for (kind = 2; kind > -1; kind--) {
		while (moneypool[kind] > 0) {
			moved = 0;
			for (t = 0; t <= charnum; t++) {
				if ((c[t].load < c[t].loadmax) && (moneypool[kind])) {
					moved = 1;
					if (kind == 2) c[t].load += 15;
					else c[t].load++;
					c[t].money[kind]++;
					moneypool[kind]--;
				}
			}
			if (!moved) break;
		}
	}
	characterl.money[0] = c[swapchar].money[0];
	characterl.money[1] = c[swapchar].money[1];
	characterl.money[2] = c[swapchar].money[2];
	characterl.load = c[swapchar].load;
	for (t = 0; t <= charnum; t++) movecalc(t);
	sound(128);
}

/****************************** Rand (CODE 9 + 0x1C42, 56B) **********************************/
/* Returns a uniform random integer in [1, range] using QuickDraw Random() */
short Rand(register short range)
{
	long rawResult;

	rawResult = Random();
	if (rawResult < 0) rawResult *= -1;
	return(1 + (rawResult * range) / 32768);
}

/****************************** DialogNumLong (CODE 9 + 0x1C7A, 78B) *************************/
/* Formats a 32-bit integer into a dialog text item in gCurrent */
void DialogNumLong(register short item, register long val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogNum (CODE 9 + 0x1CC8, 80B) *****************************/
/* Formats a 16-bit integer into a dialog text item in gCurrent */
void DialogNum(register short item, register short val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogStr (CODE 9 + 0x1D18, 50B) *****************************/
/* Writes a Pascal string into a dialog text item in gCurrent */
void DialogStr(short item, Str255 str)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, str);
}

/****************************** seg09_15ae (CODE 9 + 0x1FA6, 202B) ***************************/
/* Tallies ranged/line-of-sight obstruction weight for target tile */
/* Changed in 3.3: normalizes tile IDs > 999 by subtracting 1000. */
short seg09_15ae(short who)
{
	char cnt = 0;

	if (who > 999) who -= 1000;
	if (check_43a(who, f712_a, f712_b)) cnt++;
	if (check_43a(who, f714_a, f714_b)) cnt++;
	if (check_43a(who, f716_a, f716_b)) cnt += 2;
	if (check_43a(who, f718_a, f718_b + f721_off)) cnt++;
	if (flag_e74c) cnt++;
	if (flag_e74d) cnt++;
	return cnt;
}

/****************************** scatter (CODE 9 + 0x1E0A, 410B) ******************************/
/* Randomizes missed missile/spell scatter offset (flag_e74c, flag_e74d) around target */
void scatter(x, y, who)
char x, y, who;
{
	char tx, ty, dx, dy;
	short r;

	if (who < 9) {
		tx = pos[who][0];
		ty = pos[who][1];
	} else {
		tx = monpos[who - 10][0];
		ty = monpos[who - 10][1];
	}
	dx = abs(tx - x);
	dy = abs(ty - y);
	if (dx > dy) {
		if (flag_e74d) {
			if (Rand(2) == 1) {
				flag_e74d = 0;
				return;
			}
		}
		flag_e74d = -1;
		r = Rand(3);
		if (r == 1) flag_e74d = 1;
		if (r == 2) flag_e74d = 0;
		r = Rand(3);
		if (r == 1) flag_e74c = -1;
		if (r == 2) flag_e74c = 1;
		if ((r == 3) && (flag_e74d)) {
			flag_e74c = 0;
			return;
		}
		flag_e74c = 1;
		if (Rand(2) == 1) flag_e74c = -flag_e74c;
	} else {
		if (flag_e74c) {
			flag_e74c = 0;
			return;
		}
		flag_e74c = -1;
		r = Rand(3);
		if (r == 1) flag_e74c = 1;
		if (r == 2) flag_e74c = 0;
		r = Rand(3);
		if (r == 1) flag_e74d = -1;
		if (r == 2) flag_e74d = 1;
		if (r == 3) flag_e74d = 0;
	}
}

/****************************** checkdemo (CODE 9 + 0x220A, 70B) *****************************/
/* Changed in 3.3: checks in-memory regnum bit 8 directly instead of reading Data D. */
short checkdemo(void)
{
	if (BitTst(&regnum, 8) || !regnum) return 0;
	if (!BitTst(&regnum, 8) && regnum) return 1;
	exit(0);
}

/****************************** checkscenarios (CODE 9 + 0x285A, 138B) ***********************/
/* Added in 3.3: enables/disables scenario items 5..19 in gGame menu if scenario files exist. */
short checkscenarios(void)
{
	for (t = 5; t < 20; t++) {
		GetIndString(tempstr, 3, 1);
		GetItem(gGame, t, tempstr);
		if (StringWidth(tempstr)) {
			PtoCstr(tempstr);
			if (checkscenario_file((char *)tempstr, 0)) EnableItem(gGame, t);
			else DisableItem(gGame, t);
		}
	}
	return 0;
}

/****************************** showcharge2 (CODE 9 + 0x28E4, 54B) ***************************/
/* Changed in 3.3: takes (ch, ident); draws red "  X N" when ident && ch > 0. */
void showcharge2(short ch, short ident)
{
	if (ident) {
		if (ch > 0) {
			ForeColor(redColor);
			DrawString("\p  X ");
			string(ch);
		}
		ForeColor(blackColor);
		stub_seg12_219();
	}
}

/****************************** showmoninfo (CODE 9 + 0x2BEE, 466B) **************************/
/* Popup menu (MENU 131) inspecting a monster's active conditions (0) or carried items (1) */
void showmoninfo(mon, mode)
char mon;
char mode;
{
	short count = 0;
	MenuHandle menu;

	mon -= 10;
	for (t = 0; t <= numhandles_a49b; t++) dispose_handle_idx(t);
	templong = MaxMem(&templong);
	sound(609);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	strcpy(demodata, monster204[mon].name);
	CtoPstr(demodata);
	AppendMenu(menu, (StringPtr)demodata);
	count++;
	SetItemIcon(menu, count, monster204[mon].f62);
	switch (mode) {
		case 0:
			for (t = 0; t < 40; t++) {
				if (monster204[mon].condition[t]) {
					GetIndString(tempstr, 133, t + 1);
					AppendMenu(menu, tempstr);
				}
			}
			break;
		case 1:
			for (t = 0; t < 6; t++) {
				if (monster204[mon].items[t]) {
					count++;
					loaditem(monster204[mon].items[t]);
					GetIndString(tempstr, getselection(item.itemid), item.itemid - tempselection + 1);
					AppendMenu(menu, tempstr);
					if (monster204[mon].items[t] < 0) CheckItem(menu, count, 1);
				}
			}
			break;
	}
	itemHit = PopUpMenuSelect(menu, 40, 400, 0);
	DeleteMenu(131);
	sound(607);
	ReleaseResource((Handle)menu);
}

/****************************** showresult (CODE 9 + 0x2DC0, 434B) ***************************/
/* Overlays a combat hit/damage/heal icon and value on the target's tile in the look window */
void showresult(register short target, short iconid, short val)
{
	char sz = 0;

	if (target > 9) {
		sz = monster204[target - 10].size;
		resultrect.top = monpos[target - 10][1] * 32;
		resultrect.left = monpos[target - 10][0] * 32;
	} else {
		resultrect.top = pos[target][1] * 32;
		resultrect.left = pos[target][0] * 32;
	}
	if ((sz == 1) || (sz == 3)) resultrect.top -= 16;
	if (sz > 1) resultrect.left -= 16;
	resultrect.bottom = resultrect.top + 32;
	resultrect.right = resultrect.left + 32;
	SetPort(look);
	ploticon3(iconid, resultrect);
	ForeColor(whiteColor);
	switch (iconid) {
		case 159:
			ForeColor(redColor);
			break;
		case 162:
			ForeColor(blackColor);
			sound(645);
			break;
		case 163:
			ForeColor(blackColor);
			sound(686);
			break;
		case 164:
			sound(681);
			break;
		case 165:
			sound(640);
			break;
		case 166:
			sound(630);
			break;
		case 167:
			ForeColor(blackColor);
			sound(644);
			break;
	}
	MoveTo(resultrect.left + (resultrect.right - resultrect.left) / 2 - 8,
	       resultrect.top + (resultrect.bottom - resultrect.top) / 2 + 3);
	TextSize(12);
	TextFace(bold);
	if (val > 9) TextSize(10);
	string(val);
}

/****************************** seg09_2396 (CODE 9 + 0x2F72, 106B) ***************************/
/* Loads a 0x2880-byte tile/graphic table block from :Data Files:Data BM */
void seg09_2396(short id)
{
	FILE *fp = NULL;
	long idx = id;

	fp = fopen(":Data Files:Data BM", "rb");
	if (!fp) scratch(196);
	fseek(fp, idx * 0x2880L, 0);
	fread(buf_ed1c, 0x2880, 1, fp);
	fclose(fp);
}

/****************************** openshop (CODE 9 + 0x2FDC, 924B) *****************************/
/* Opens and lays out the shop/camp exchange window (WIND 129) and its scrollbar controls */
void openshop(short mode)
{
	inshop = 1;
	SetMenuBar(gShopMenuBar);
	DrawMenuBar();
	SetCCursor(sword);
	for (t = 0; t <= numhandles_a49b; t++) dispose_handle_idx(t);
	templong = MaxMem(&templong);
	if (!mode) {
		stub_2b2(cl);
		stub_2b2(cr);
		gshop = GetNewCWindow(129, 0L, (WindowPtr)-1L);
		SetPort(gshop);
		TextFace(0);
		ctrl_f17e = GetNewControl(144, gshop);
		ctrl_2182 = GetNewControl(153, gshop);
		ctrl_2186 = GetNewControl(137, gshop);
		ctrl_21be = GetNewControl(138, gshop);
		ctrl_21c2 = GetNewControl(139, gshop);
		ctrl_217a = GetNewControl(200, gshop);
		ctrl_217e = GetNewControl(201, gshop);
		ctrl_2146 = GetNewControl(128, gshop);
		ctrl_2142 = GetNewControl(129, gshop);
		ctrl_21ba = GetNewControl(141, gshop);
		ctrl_2192 = GetNewControl(136, gshop);
		ctrl_21b6 = GetNewControl(133, gshop);
		if (logloaded) {
			ctrl_214e = GetNewControl(131, gshop);
			ctrl_2152 = GetNewControl(130, gshop);
			ctrl_2156 = GetNewControl(132, gshop);
			ctrl_215e = GetNewControl(134, gshop);
			ctrl_215a = GetNewControl(135, gshop);
		}
	}
	flag_2240 = 1;
	SetPort(gshop);
	TextSize(14);
	TextFont(font2);
	TextMode(0);
	itemRect.top = 387;
	itemRect.bottom = itemRect.top + 73;
	itemRect.left = 0;
	itemRect.right = 640;
	MoveWindow(gshop, leftshift, topshift, 0);
	ShowWindow(gshop);
	if (mode != 2) pict(148, itemRect);
	if (!soundoff) sound(30005);
	itemRect.top = 0;
	itemRect.bottom = 387;
	itemRect.left = 263;
	itemRect.right = itemRect.left + 114;
	HideControl(ctrl_2146);
	HideControl(ctrl_2142);
	pict(170, itemRect);
	ShowControl(ctrl_2146);
	ShowControl(ctrl_2142);
	if (!logloaded) {
		RGBBackColor(&greycolor);
		itemRect.bottom -= 50;
		itemRect.left += 32;
		itemRect.right -= 32;
		BackPixPat(backpat);
		EraseRect(&itemRect);
		BackPixPat(whitepat);
		BackColor(whiteColor);
	}
	if (characterl.numitems - 9 > 0) SetCtlMax(ctrl_2146, characterl.numitems - 9);
	else SetCtlMax(ctrl_2146, 0);
	if (!mode) var_20ee = 0;
	if (mode == 2) {
		gCurCtrl = ctrl_217e;
		stub_222(2L);
	} else {
		gCurCtrl = ctrl_217a;
		stub_222(0L);
		gCurCtrl = ctrl_217e;
		stub_222(0L);
	}
}

/****************************** showspecial (CODE 9 + 0x3378, 268B) **************************/
/* Displays a character's non-zero special abilities (STR# 1201) in DLOG 160 */
void showspecial(void)
{
	short count = 1;
	DialogPtr dlg;

	dlg = GetNewDialog(160, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	TextFont(font);
	gCurrent = dlg;
	BackPixPat(backpat);
	ForeColor(yellowColor);
	if (!soundoff) sound(647);
	for (t = 17; t < 31; t++) {
		if (characterl.spec[t - 17]) {
			GetIndString(tempstr, 1201, t - 16);
			DialogStr(count + 16, tempstr);
			DialogNum(count++ + 29, characterl.spec[t - 17]);
		}
	}
	SizeWindow(dlg, 300, count * 32, false);
	MoveWindow(dlg, leftshift + 150, topshift + 10, false);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &temp);
	sound(141);
	DisposDialog(dlg);
}

/****************************** drawspellfields (CODE 9 + 0x3ACC, 326B) **********************/
/* Renders up to 60 active area-of-effect spell fields using in-memory 7x7 shape masks */
/* Changed in 3.3: 60 spellfields (up from 20) and uses preloaded spellmask[][7][7] array. */
void drawspellfields(void)
{
	short t, sx, sy;
	char x, y;
	Rect r;

	for (t = 0; t < 60; t++) {
		if (spellfield[t].active) {
			sx = spellfield[t].x;
			sy = spellfield[t].y;
			r.top = ((sy - fieldy) * 32) - 32;
			r.bottom = r.top + 32;
			for (y = 0; y < 7; y++) {
				r.top += 32;
				r.bottom += 32;
				r.left = ((sx - fieldx) * 32) - 32;
				r.right = r.left + 32;
				for (x = 0; x < 7; x++) {
					r.left += 32;
					r.right += 32;
					if (spellmask[spellfield[t].shape - 1][y][x]) {
						if (!check_43a(field[sx + x][sy + y], f70e_a, f70f_b)) {
							fastplot(spellfield[t].icon, r, 36, 1);
						}
					}
				}
			}
		}
	}
}

/****************************** showtargets (CODE 9 + 0x3608, 590B) **************************/
/* Draws red (hostile) / cyan (friendly) targeting lines from active combatant until keypress */
void showtargets(void)
{
	short sx, sy, mx, my;
	char sz;

	for (t = 0; t < nummon; t++) {
		if (monster204[t].stamina > 0) stub_seg04_084(t + 10, 1, 0);
	}
	for (t = 0; t <= charnum; t++) {
		if (c[t].inbattle) stub_seg04_084(t, 1, 0);
	}
	sx = pos[charup][0] * 32 + 16;
	sy = pos[charup][1] * 32 + 16;
	SetPort(look);
	PenMode(0);
	for (t = 0; t < nummon; t++) {
		if (monster204[t].stamina > 0) {
			sz = monster204[t].size;
			mx = monpos[t][0] * 32;
			my = monpos[t][1] * 32;
			if (sz < 2) mx += 16;
			if (sz == 2 || sz == 0) my += 16;
			ForeColor(redColor);
			if (!monster204[t].traiter) RGBForeColor(&cyancolor);
			MoveTo(sx, sy);
			LineTo(mx, my);
		}
	}
	for (t = 0; t <= charnum; t++) {
		if (c[t].inbattle) {
			RGBForeColor(&cyancolor);
			if (c[t].traiter) ForeColor(redColor);
			MoveTo(sx, sy);
			LineTo(pos[t][0] * 32 + 16, pos[t][1] * 32 + 16);
		}
	}
	ForeColor(blackColor);
	PenMode(2);
	sound(137);
	FlushEvents(everyEvent, 0);
	do {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
	} while (gTheEvent.what == updateEvt || gTheEvent.what == nullEvent);
}
