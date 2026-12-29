/*
 * Realmz 1.2.2 — CODE 9 (0xA0090000, 13,258 bytes) decompilation target.
 *
 * Save/load helpers, scenario initialization, shop window setup,
 * dialog value helpers, popup party/monster inspectors, combat result
 * overlays, spell-field rendering, and target-line display.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern char rec1_0b38[0x6A];
extern char rec2_0b38[0xA0];
extern unsigned char f70e_a, f70f_b;
extern unsigned char f712_a, f712_b, f714_a, f714_b, f716_a, f716_b, f718_a, f718_b, f71a_a, f71a_b;
extern char f721_off;
extern char flag_e74c, flag_e74d;
extern char *buf_ed1c;
extern char swapchar;
extern char orderlist[10];
extern Rect maprect, resultrect;
extern char cl, cr, flag_2240;
extern Handle gShopMenuBar;
extern short var_20ee;
extern ControlHandle gCurCtrl;
extern ControlHandle ctrl_2182, ctrl_2186, ctrl_21be, ctrl_21c2, ctrl_217a, ctrl_217e;
extern ControlHandle ctrl_213a, ctrl_213e, ctrl_2146, ctrl_2142, ctrl_21ba, ctrl_2192, ctrl_21b6;
extern ControlHandle ctrl_214e, ctrl_2152, ctrl_2156, ctrl_215e, ctrl_215a;
extern MenuHandle gMenu2216;
extern char flag_3343;
extern char map_e808[10], map_e812[10];
extern char lastspell[6][2];
extern long reclevel[5];
extern char quest[128];

extern void scratch(void);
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
extern short removeitem(short who, short slot, short a, short b);
extern short wear(short who, short slot, short mode);
extern void updatecharshort(short who, short mode);
extern void stub_2aa(short who);
extern void stub_0aa(short who);
extern void savelog(short mode, char *s);
extern short fileprep(short mode);
extern void centerpict(short mode);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void setfiletype(char *name, char *type);
extern void loadland(long lvl, short mode);
extern void loadpixmap(void);
extern void getfilename(char *name);
extern void stub_seg15_048(short v);

void savegame(void);
void saveland(long num);
short direction();
void order(void);
void save_0b38(short id, short mode);
void initscenario(void);
void dividemoney(void);
short Rand(short max);
void DialogNumLong(short item, long val);
void DialogNum(short item, short val);
void DialogStr(short item, Str255 str);
short seg09_15ae(short who);
void scatter();
void showcharge();
void showcharge2(short ch);
short showpartyinfo();
void showmoninfo();
void showresult(short target, short iconid, short val);
void seg09_2396(short id);
void openshop();
void showspecial(void);
void drawspellfields(void);
void showtargets(void);

/****************************** savegame (CODE 9 + 0x0004, 2028B) ****************************/
/* Copies active :Current: working files and party state into :Save:Game A..E: */
void savegame(void)
{
	FILE *fp, *op;
	short choice, t;
	char hold[80];
	char fname[80];

	saveland(landlevel);
	if (inshop) savelog(1, "");
	strcpy(hold, ":Save:Game ");
	choice = fileprep(0);
	centerpict(0);
	if (!choice) return;

	flashmessage((char *)"\pSaving Game ~ Please Wait.", 30, 100, -1, 0);
	if (indung) saveland(dunglevel);
	else saveland(landlevel);

	switch (choice) {
		case 1: strcat(hold, "A:"); break;
		case 2: strcat(hold, "B:"); break;
		case 3: strcat(hold, "C:"); break;
		case 4: strcat(hold, "D:"); break;
		case 5: strcat(hold, "E:"); break;
	}

	/* Save notes (DN->D1, WN->C1), treasure (CT->H1), encounters (CE->F1, CE2->G1) */
	strcpy(fname, hold);
	strcat(fname, "Data D1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:DN", "rb");
	while (fread(&note_buf, sizeof(note_buf), 1, fp) == 1) {
		if (!fwrite(&note_buf, sizeof(note_buf), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data C1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:WN", "rb");
	while (fread(&note_buf, sizeof(note_buf), 1, fp) == 1) {
		if (!fwrite(&note_buf, sizeof(note_buf), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data H1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:CT", "rb");
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, op)) scratch();
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data F1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:CE", "rb");
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, op)) scratch();
		for (t = 0; t < 4; t++) {
			if (!fwrite(str_buf[t], 80, 1, op)) scratch();
		}
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data G1");
	op = fopen(fname, "w+b");
	fp = fopen(":Current:CE2", "rb");
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, op)) scratch();
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, op)) scratch();
		}
	}
	fclose(fp);
	fclose(op);
	setfiletype(fname, "save");

	/* Save core game state & 6-character party array (0xC30 = 6 * 520B) -> Data I1 */
	strcpy(fname, hold);
	strcat(fname, "Data I1");
	op = fopen(fname, "w+b");
	fwrite(&currentscenario, 2, 13, op);
	fwrite(&percent, 4, 2, op);
	fwrite(&deltax, 1, 240, op);
	fwrite(&x, 4, 19, op);
	fwrite(&tyme, 18, 1, op);
	fwrite(c, 0xC30, 1, op);
	fclose(op);
	setfiletype(fname, "save");

	/* Save dungeon (CD->B1) & land (CL->A1) map levels, then reload current level */
	strcpy(fname, hold);
	strcat(fname, "Data B1");
	fp = fopen(fname, "w+b");
	op = fopen(":Current:CD", "rb");
	while (fread(&door, sizeof(door), 1, op) == 1) {
		fread(&field, sizeof(field), 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		if (!fwrite(&door, sizeof(door), 1, fp)) scratch();
		if (!fwrite(&field, sizeof(field), 1, fp)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp)) scratch();
	}
	fclose(op);
	fclose(fp);
	setfiletype(fname, "save");

	strcpy(fname, hold);
	strcat(fname, "Data A1");
	op = fopen(":Current:CL", "rb");
	fp = fopen(fname, "w+b");
	while (fread(&door, sizeof(door), 1, op) == 1) {
		fread(&field, sizeof(field), 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		if (!fwrite(&door, sizeof(door), 1, fp)) scratch();
		if (!fwrite(&field, sizeof(field), 1, fp)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp)) scratch();
	}
	fclose(op);
	fclose(fp);
	setfiletype(fname, "save");

	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 0);

	strcpy(fname, hold);
	strcat(fname, "Data E1");
	savelog(2, fname);
	flashmessage("", 30, 100, -1, 0);
}

/****************************** saveland (CODE 9 + 0x07F0, 152B) *****************************/
/* Writes the current 20,844-byte (0x516C) land or dungeon map level back to disk */
void saveland(long num)
{
	FILE *fp;

	if (indung) fp = fopen(":Data Files:Data MD", "r+b");
	else fp = fopen(":Data Files:Data M", "r+b");
	fseek(fp, num * 0x516cL, 0);
	fwrite(&door, 4000, 1, fp);
	fwrite(&field, sizeof(field), 1, fp);
	fwrite(&randlevel, sizeof(randlevel), 1, fp);
	fclose(fp);
}

/****************************** direction (CODE 9 + 0x0888, 488B) ****************************/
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

/****************************** order (CODE 9 + 0x0A70, 200B) ********************************/
/* Prompts player to reorder party marching slots and redraws the party roster */
void order(void)
{
	CharRecord tempc[6];
	short i;

	textmsg(3, 33, 0, 0);
	getorder(charnum + 1, 1, 1);
	for (i = 0; i <= charnum; i++) tempc[i] = c[i];
	for (i = 0; i <= charnum; i++) c[orderlist[i] - 1] = tempc[i];
	SetPort(mainwin);
	EraseRect(&maprect);
	drawparty(0);
	updatecontrols();
}

/****************************** save_0b38 (CODE 9 + 0x0B38, 174B) ****************************/
/* Writes an editor/data record back to :Data Files:Data Q (mode 1) or Data P */
void save_0b38(short id, short mode)
{
	FILE *fp;

	if (mode == 1) {
		fp = fopen(":Data Files:Data Q", "r+b");
		if (!fp) scratch();
		fseek(fp, (long)id * 0x1aa, 0);
		fwrite(rec1_0b38, 0x6a, 1, fp);
		fclose(fp);
	} else {
		fp = fopen(":Data Files:Data P", "r+b");
		if (!fp) scratch();
		fseek(fp, (long)id * 0x208, 0);
		fwrite(rec2_0b38, 0xa0, 1, fp);
		fclose(fp);
	}
}

/****************************** initscenario (CODE 9 + 0x0BE6, 1952B) ************************/
/* Stages fresh scenario map/shop/treasure/encounter files into :Current: and resets state */
void initscenario(void)
{
	FILE *fp1, *fp2, *fp3, *fp4;

	DrawDialog(background);
	gCurrent = background;
	SetPort(background);
	TextFont(font);
	TextSize(32);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "\pBuilding.....Please wait.");
	EnableItem(gSpellMenu, 0);
	EnableItem(gMenu2216, 0);
	DisableItem(gMenu2216, 5);
	flag_3343 = 0;
	nummon = 0;
	for (t = 0; t < 10; t++) {
		partycondition[t] = 0;
		map_e808[t] = 0;
		map_e812[t] = 0;
	}
	map_e808[0] = 1;
	seg09_2396(0);
	loadpixmap();

	fp1 = fopen(":Current:DN", "w+b");
	fclose(fp1);
	fp1 = fopen(":Current:WN", "w+b");
	fclose(fp1);

	/* Merge scenario land (DD+LD+RD -> CL) and dungeon (DDD+DL+RDD -> CD) layers */
	fp2 = fopen(":Current:CL", "w+b");
	getfilename("Data DD");
	fp1 = fopen(filename, "rb");
	getfilename("Data LD");
	fp3 = fopen(filename, "rb");
	getfilename("Data RD");
	fp4 = fopen(filename, "rb");
	while (fread(&door, sizeof(door), 1, fp1) == 1) {
		fread(&field, sizeof(field), 1, fp3);
		fread(&randlevel, sizeof(randlevel), 1, fp4);
		if (!fwrite(&door, sizeof(door), 1, fp2)) scratch();
		if (!fwrite(&field, sizeof(field), 1, fp2)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp2)) scratch();
	}
	fclose(fp1);
	fclose(fp3);
	fclose(fp4);
	fclose(fp2);

	fp2 = fopen(":Current:CD", "w+b");
	getfilename("Data DDD");
	fp1 = fopen(filename, "rb");
	getfilename("Data DL");
	fp3 = fopen(filename, "rb");
	getfilename("Data RDD");
	fp4 = fopen(filename, "rb");
	while (fread(&door, sizeof(door), 1, fp1) == 1) {
		fread(&field, sizeof(field), 1, fp3);
		fread(&randlevel, sizeof(randlevel), 1, fp4);
		if (!fwrite(&door, sizeof(door), 1, fp2)) scratch();
		if (!fwrite(&field, sizeof(field), 1, fp2)) scratch();
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp2)) scratch();
	}
	fclose(fp1);
	fclose(fp3);
	fclose(fp4);
	fclose(fp2);

	/* Copy scenario shops (SD->CS), treasure (TD2->CT), and encounters (ED->CE, ED2->CE2) */
	getfilename("Data SD");
	fp1 = fopen(filename, "rb");
	fp2 = fopen(":Current:CS", "w+b");
	while (fread(&logdata, sizeof(logdata), 1, fp1) == 1) {
		if (!fwrite(&logdata, sizeof(logdata), 1, fp2)) scratch();
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data TD2");
	fp1 = fopen(filename, "rb");
	fp2 = fopen(":Current:CT", "w+b");
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp1) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, fp2)) scratch();
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data ED");
	fp1 = fopen(filename, "rb");
	fp2 = fopen(":Current:CE", "w+b");
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp1) == 1) {
		for (tt = 0; tt < 4; tt++) {
			GetIndString((unsigned char *)str_buf[tt], 3, 1);
			fread(str_buf[tt], 80, 1, fp1);
		}
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, fp2)) scratch();
		for (tt = 0; tt < 4; tt++) {
			if (!fwrite(str_buf[tt], 80, 1, fp2)) scratch();
		}
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data ED2");
	fp1 = fopen(filename, "rb");
	fp2 = fopen(":Current:CE2", "w+b");
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp1)) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp1);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, fp2)) scratch();
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, fp2)) scratch();
		}
	}
	fclose(fp1);
	fclose(fp2);

	for (t = 0; t < 6; t++) {
		lastspell[t][0] = 0;
		lastspell[t][1] = 0;
	}

	/* Read scenario header (reclevel[5]), initialize quest flags, and load starting land */
	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	fp1 = fopen(filename, "rb");
	fread(reclevel, 4, 5, fp1);
	fclose(fp1);

	for (t = 0; t < 128; t++) {
		if (t <= templong) quest[t] = 0;
		else quest[t] = -1;
	}
	quest[0] = -1;
	stub_seg15_048(currentscenario);
	fat = 4;
	campavail = 1;
	indung = 0;
	editon = 0;
	killparty = 0;
	incombat = 0;
	incamp = 0;
	inspell = 0;
	logloaded = 0;
	canshop = 0;
	lookx = looky = (unsigned char)0;
	loadland(landlevel, 1);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "\p");
	BackColor(whiteColor);
	ForeColor(blackColor);
}

/****************************** dividemoney (CODE 9 + 0x1386, 288B) **************************/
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

/****************************** Rand (CODE 9 + 0x14A6, 56B) **********************************/
/* Returns a uniform random integer in [1, range] using QuickDraw Random() */
short Rand(register short range)
{
	long rawResult;

	rawResult = Random();
	if (rawResult < 0) rawResult *= -1;
	return(1 + (rawResult * range) / 32768);
}

/****************************** DialogNumLong (CODE 9 + 0x14DE, 78B) *************************/
/* Formats a 32-bit integer into a dialog text item in gCurrent */
void DialogNumLong(register short item, register long val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogNum (CODE 9 + 0x152C, 80B) *****************************/
/* Formats a 16-bit integer into a dialog text item in gCurrent */
void DialogNum(register short item, register short val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogStr (CODE 9 + 0x157C, 50B) *****************************/
/* Writes a Pascal string into a dialog text item in gCurrent */
void DialogStr(short item, Str255 str)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, str);
}

/****************************** seg09_15ae (CODE 9 + 0x15AE, 226B) ***************************/
/* Tallies ranged/line-of-sight obstruction weight for target tile */
short seg09_15ae(short who)
{
	char cnt = 0;

	if (check_43a(who, f712_a, f712_b)) cnt++;
	if (check_43a(who, f714_a, f714_b)) cnt++;
	if (check_43a(who, f716_a, f716_b)) cnt++;
	if (check_43a(who, f718_a, f718_b)) cnt += 2;
	if (check_43a(who, f71a_a, f71a_b + f721_off)) cnt++;
	if (flag_e74c) cnt++;
	if (flag_e74d) cnt++;
	return cnt;
}

/****************************** scatter (CODE 9 + 0x1690, 410B) ******************************/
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

/****************************** showcharge (CODE 9 + 0x1D02, 110B) ***************************/
/* Draws remaining item charge count in red if item is identified and charged */
void showcharge(n)
char n;
{
	if ((c[charselectnew].items[n].charge > 0) && (c[charselectnew].items[n].ident)) {
		ForeColor(redColor);
		DrawString("\p - ");
		string(c[charselectnew].items[n].charge);
		ForeColor(blackColor);
	}
}

/****************************** showcharge2 (CODE 9 + 0x1D70, 44B) ***************************/
/* Draws a red charge suffix (" - N") when charge count >= 1 */
void showcharge2(short ch)
{
	if (ch < 1) return;
	ForeColor(redColor);
	DrawString("\p - ");
	string(ch);
	ForeColor(blackColor);
}

/****************************** showpartyinfo (CODE 9 + 0x1D9C, 680B) ************************/
/* Popup menu (MENU 131) showing conditions (mode 0) or quick-equip inventory (mode 1) */
short showpartyinfo(start, end, mode)
char start;
char end;
char mode;
{
	short count = 0;
	Boolean changed = 0;
	Boolean single = 1;
	MenuHandle menu;
	short mark;

	sound(609);
	if (BitAnd(gTheEvent.modifiers, cmdKey)) {
		start = 0;
		end = charnum;
		single = 0;
	}
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	for (tt = start; tt <= end; tt++) {
		CtoPstr(c[tt].name);
		AppendMenu(menu, (StringPtr)c[tt].name);
		PtoCstr((StringPtr)c[tt].name);
		count++;
		SetItemIcon(menu, count, c[tt].portrait);
		switch (mode) {
			case 0:
				for (t = 0; t < 40; t++) {
					if (c[tt].condition[t]) {
						count++;
						GetIndString(tempstr, 133, t + 1);
						AppendMenu(menu, tempstr);
						if (c[tt].condition[t] > 0) SetItemMark(menu, count, -41);
						else SetItemMark(menu, count, 19);
					}
				}
				break;
			case 1:
				for (t = 0; t < 30; t++) {
					if (c[tt].items[t].id) {
						count++;
						loaditem(c[tt].items[t].id);
						tempselection = getitemstr(item.itemid) + c[tt].items[t].ident;
						GetIndString(tempstr, tempselection, item.type);
						AppendMenu(menu, tempstr);
						if (c[tt].items[t].equip) SetItemMark(menu, count, 19);
					}
				}
				break;
		}
		AppendMenu(menu, "\p(-");
		count++;
	}
	count = PopUpMenuSelect(menu, 50, 400, 0);
	GetItemMark(menu, count, &mark);
	DeleteMenu(131);
	ReleaseResource((Handle)menu);
	temp = c[start].armor[2];
	if (mode && count > 1 && single) {
		switch (mark) {
			case 19:
				if (removeitem(start, count - 2, 1, 0)) {
					updatecharshort(start, 3);
					changed = 1;
				}
				break;
			case 0:
				if (wear(start, count - 2, 1)) {
					c[start].items[count - 2].equip = 1;
					updatecharshort(start, 3);
					changed = 1;
				}
				break;
		}
	} else {
		sound(607);
	}
	if (incombat && changed) {
		stub_2aa(start);
		stub_0aa(start);
	}
	return count - 2;
}

/****************************** showmoninfo (CODE 9 + 0x2044, 416B) **************************/
/* Popup menu (MENU 131) inspecting a monster's active conditions (0) or carried items (1) */
void showmoninfo(mon, mode)
char mon;
char mode;
{
	short count = 0;
	MenuHandle menu;

	mon -= 10;
	sound(609);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	GetIndString(tempstr, 5000, monster[mon].pict + 1);
	AppendMenu(menu, tempstr);
	count++;
	SetItemIcon(menu, count, monster[mon].f62);
	switch (mode) {
		case 0:
			for (t = 0; t < 40; t++) {
				if (monster[mon].condition[t]) {
					count++;
					GetIndString(tempstr, 133, t + 1);
					AppendMenu(menu, tempstr);
				}
			}
			break;
		case 1:
			for (t = 0; t < 6; t++) {
				if (monster[mon].items[t]) {
					count++;
					loaditem(abs(monster[mon].items[t]));
					GetIndString(tempstr, getitemstr(item.itemid), item.type);
					AppendMenu(menu, tempstr);
					if (monster[mon].items[t] < 0) CheckItem(menu, count, 1);
				}
			}
			break;
	}
	itemHit = PopUpMenuSelect(menu, 40, 400, 0);
	DeleteMenu(131);
	sound(607);
	ReleaseResource((Handle)menu);
}

/****************************** showresult (CODE 9 + 0x21E4, 434B) ***************************/
/* Overlays a combat hit/damage/heal icon and value on the target's tile in the look window */
void showresult(register short target, short iconid, short val)
{
	char sz = 0;

	if (target > 9) {
		sz = monster[target - 10].size;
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

/****************************** seg09_2396 (CODE 9 + 0x2396, 98B) ****************************/
/* Loads a 0x2880-byte tile/graphic table block from :Data Files:Data X */
void seg09_2396(short id)
{
	long idx = id;
	FILE *fp;

	fp = fopen(":Data Files:Data X", "rb");
	if (!fp) scratch();
	fseek(fp, idx * 0x2880L, 0);
	fread(buf_ed1c, 0x2880, 1, fp);
	fclose(fp);
}

/****************************** openshop (CODE 9 + 0x23F8, 796B) *****************************/
/* Opens and lays out the shop/camp exchange window (WIND 129) and its scrollbar controls */
void openshop(mode)
char mode;
{
	inshop = 1;
	SetMenuBar(gShopMenuBar);
	DrawMenuBar();
	if (!mode) {
		stub_2b2(cl);
		stub_2b2(cr);
		gshop = GetNewCWindow(129, 0L, (WindowPtr)-1L);
		SetPort(gshop);
		TextFace(0);
		ctrl_2182 = GetNewControl(153, gshop);
		ctrl_2186 = GetNewControl(137, gshop);
		ctrl_21be = GetNewControl(138, gshop);
		ctrl_21c2 = GetNewControl(139, gshop);
		ctrl_217a = GetNewControl(200, gshop);
		ctrl_217e = GetNewControl(201, gshop);
		ctrl_213a = GetNewControl(173, gshop);
		ctrl_213e = GetNewControl(174, gshop);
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
	TextFont(font);
	TextMode(0);
	itemRect.top = 387;
	itemRect.bottom = itemRect.top + 73;
	itemRect.left = 0;
	itemRect.right = 640;
	MoveWindow(gshop, 0, 20, 0);
	pict(148, itemRect);
	sound(30005);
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
		EraseRect(&itemRect);
		BackColor(whiteColor);
	}
	if (characterl.numitems - 6) SetCtlMax(ctrl_2146, characterl.numitems - 6);
	if (!mode) var_20ee = 0;
	gCurCtrl = ctrl_217a;
	stub_222(0L);
	gCurCtrl = ctrl_217e;
	stub_222(0L);
}

/****************************** showspecial (CODE 9 + 0x2714, 232B) **************************/
/* Displays a character's non-zero special abilities (STR# 1201) in DLOG 160 */
void showspecial(void)
{
	short count = 1;
	DialogPtr dlg;

	dlg = GetNewDialog(160, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	ForeColor(yellowColor);
	sound(647);
	for (t = 17; t < 31; t++) {
		if (characterl.spec[t - 17]) {
			GetIndString(tempstr, 1201, t - 16);
			DialogStr(count + 16, tempstr);
			DialogNum(count++ + 29, characterl.spec[t - 17]);
		}
	}
	SizeWindow(dlg, 300, count * 32, false);
	MoveWindow(dlg, 30, 150, false);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &temp);
	sound(647);
	DisposDialog(dlg);
}

/****************************** drawspellfields (CODE 9 + 0x27FC, 380B) **********************/
/* Renders all active area-of-effect spell fields using 7x7 shape masks from Data AD */
void drawspellfields(void)
{
	FILE *fp;
	short t, sx, sy;
	char x, y;
	Rect r;
	char mask[7][7];

	if ((fp = fopen(":Data Files:Data AD", "rb")) == NULL) scratch();
	for (t = 0; t < 20; t++) {
		if (spellfield[t].active) {
			fseek(fp, (spellfield[t].shape - 1) * 49L, SEEK_SET);
			fread(mask, 49, 1, fp);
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
					if (mask[y][x]) {
						if (!check_43a(field[sx + x][sy + y], f70e_a, f70f_b)) {
							fastplot(spellfield[t].icon, r, 36, 1);
						}
					}
				}
			}
		}
	}
	fclose(fp);
}

/****************************** showtargets (CODE 9 + 0x2978, 594B) **************************/
/* Draws red (hostile) / cyan (friendly) targeting lines from active combatant until keypress */
void showtargets(void)
{
	short sx, sy, mx, my;
	char sz;

	for (t = 0; t < nummon; t++) {
		if (monster[t].stamina > 0) stub_seg04_084(t + 10, 1, 0);
	}
	for (t = 0; t <= charnum; t++) {
		if (c[t].inbattle) stub_seg04_084(t, 1, 0);
	}
	sx = pos[charup][0] * 32 + 16;
	sy = pos[charup][1] * 32 + 16;
	SetPort(look);
	PenMode(0);
	for (t = 0; t < nummon; t++) {
		if (monster[t].stamina > 0) {
			sz = monster[t].size;
			mx = monpos[t][0] * 32;
			my = monpos[t][1] * 32;
			if (sz < 2) mx += 16;
			if (sz == 2 || sz == 0) my += 16;
			ForeColor(redColor);
			if (!monster[t].traiter) RGBForeColor(&cyancolor);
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
