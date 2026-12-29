/*
 * Realmz 1.2.2 -- CODE 7 Part A (0xA0070004 .. 0xA007117F, functions 1-18).
 *
 * Menu bar initialization, lock-picking minigame, experience table lookup,
 * targeting/drawing/math utilities, party portrait strip prep, movement
 * calculation, strength bonus table, dialog/coordinate helpers, character
 * portrait/icon modification, spellcasting check, and shop item cost scaling.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

/* Additional globals specific to CODE 7 Part A */
extern Handle copywright;
extern Handle myMenuBar;
extern MenuHandle gApple;
extern MenuHandle gFile;
extern MenuHandle gOptions;
extern MenuHandle gParty;
extern MenuHandle gBeast;
extern MenuHandle prefer;
extern MenuHandle gSound;
extern MenuHandle gSpeed;
extern short oldspeed;
extern short soundvol;
extern char pref_a2, pref_a3, pref_a4, pref_a5;
extern char pref_9a, pref_9b, pref_9c, pref_9f, pref_a0, pref_a1;
extern short thief_tumblers;
extern char thief_mod[8];
extern char pick;
extern char target[7][2];
extern char track[60];
extern short extracode[5];
extern short damage;
extern long tempvalue;
extern long floorx, floory;
extern short shop_inflation;

extern char numenemy, killmon;

/* Cross-segment helpers */
extern short checkscen(char *name, short mode);
extern void delay(short ticks);
extern void sound(short id);
extern void DialogNum(short item, short val);
extern short Rand(short max);
extern void getfilename(char *name);
extern void scratch(void);
extern void updatepictbox(short who, short mode);
extern void in(void);
extern void portrait(void);
extern void iconpicture(void);
extern void warn(short id);
extern void updatemain(short a, short b);

void number(void);
void MenuInit(void);
short picklock(short who, short type);
void getexp();
void cleartarget(void);
void pict(short id, Rect frame);
void string(short number);
void loadextracode(short id);
short tween(short val, short left, short right);
short twixt(short val, short left, short right);
short randrange(short low, short high);
void updateprep(void);
void movecalc();
void strength(short unused, short st);
short GetDialogNum(short number);
void xy(short mode);
void modify(short mode);
short cancast(short who);

/****************************** number (0xA0075A26, 86B) *******************************/
/* Draws the "Enemies Left" counter during combat when not targeting a spell. */
void number(void)
{
	if (inspell) return;
	TextSize(24);
	ForeColor(yellowColor);
	TextMode(1);
	TextFont(font);
	MoveTo(430, 440);
	DrawString("\pEnemies Left");
	MoveTo(580, 440);
	string(numenemy - killmon);
}

/****************************** MenuInit (0xA0070004, 656B) ****************************/
/* Initializes menu bars, scenario list, speed/sound marks, and preference checkmarks. */
void MenuInit(void)
{
	short t;
	long unused;

	t = 0;
	copywright = GetNewMBar(129);
	myMenuBar = GetNewMBar(128);
	SetMenuBar(myMenuBar);
	gSpellMenu = GetMHandle(200);
	gApple = GetMHandle(128);
	gFile = GetMHandle(129);
	gGame = GetMHandle(130);
	gOptions = GetMHandle(139);
	gParty = GetMHandle(136);
	gBeast = GetMHandle(132);
	prefer = GetMHandle(137);
	currentscenario = 5;
	CheckItem(gGame, 5, 1);
	gSound = GetMenu(135);
	InsertMenu(gSound, -1);
	gSpeed = GetMenu(134);
	InsertMenu(gSpeed, -1);
	AddResMenu(gApple, 'DRVR');

	for (t = 1; t < 20; t++) {
		AppendMenu(gSpellMenu, "\p------------");
		DisableItem(gSpellMenu, t + 2);
	}

	for (t = 6; t < 20; t++) {
		GetIndString(tempstr, 3, 1);
		GetIndString(tempstr, 6000, t - 5);
		if (StringWidth(tempstr)) {
			AppendMenu(gGame, tempstr);
			PtoCstr(tempstr);
			if (checkscen((char *)tempstr, 0))
				EnableItem(gGame, t);
			else
				DisableItem(gGame, t);
		}
	}

	SetItemMark(gSpeed, oldspeed, 19);
	SetItemMark(gSound, soundvol + 1, 19);
	if (!pref_a2) CheckItem(prefer, 9, 0);
	if (!pref_a3) CheckItem(prefer, 10, 0);
	if (!pref_a4) CheckItem(prefer, 11, 0);
	if (!pref_a5) CheckItem(prefer, 12, 0);
	if (!pref_9a) CheckItem(prefer, 3, 0);
	if (!pref_9b) CheckItem(prefer, 4, 0);
	if (!pref_9c) CheckItem(prefer, 5, 0);
	if (!pref_9f) CheckItem(prefer, 6, 0);
	if (!pref_a0) CheckItem(prefer, 7, 0);
	if (!pref_a1) CheckItem(prefer, 8, 0);
}

/****************************** picklock (0xA0070294, 836B) ****************************/
/* Interactive tumbler lock-picking dialog with countdown timer and color progress bars. */
short picklock(short who, short type)
{
	GrafPtr oldPort;
	Rect r1, temprect;
	short one[6];
	long start, limit;
	short temp2, jump, delta;
	register short temp, tumblers, chance, yellow, green;

	tumblers = thief_tumblers;
	chance = c[who].spec[type] + thief_mod[type];
	jump = 20 - c[who].de;
	if (chance > 90) chance = 90;
	if (jump < 5) jump = 5;

	GetPort(&oldPort);
	yellow = 200 - 2 * chance;
	green = 200 - chance;
	for (t = 0; t < 6; t++) one[t] = 8 + yellow / 2;

	gGeneration = GetNewDialog(142, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	gCurrent = gGeneration;
	ForeColor(yellowColor);
	SizeWindow(gGeneration, 215, 35 + 35 * tumblers, FALSE);
	MoveWindow(gGeneration, 35, 25, TRUE);
	DrawDialog(gGeneration);
	GetDItem(gGeneration, 1, &itemType, &itemHandle, &temprect);

	FlushEvents(everyEvent, 0);
	start = TickCount();
	limit = (start + tumblers * 120) + 120;

	while (!Button()) {
		delay(2);
		sound(10074);
		temp = (unsigned long)(limit - TickCount()) / 60;
		ForeColor(yellowColor);
		if (temp != temp2) {
			DialogNum(15, temp);
			sound(10129);
		}
		temp2 = temp;
		if (!temp) goto out;

		for (t = 0; t < tumblers; t++) {
			if (one[t] < green) {
				GetDItem(gGeneration, 1 + t, &itemType, &itemHandle, &r1);
				temprect = r1;
				RGBForeColor(&greycolor);
				delta = Rand(jump);
				if (Rand(100) <= 55) {
					one[t] += delta;
					if (one[t] > 208) one[t] = 208;
				} else {
					one[t] -= delta;
					if (one[t] < 10) one[t] = 10;
					temprect.left = one[t];
					EraseRect(&temprect);
				}

				ForeColor(redColor);
				r1.right = 8 + one[t];
				if (r1.right > yellow) r1.right = yellow;
				PaintRect(&r1);

				if (one[t] > yellow) {
					ForeColor(yellowColor);
					r1.right = 8 + one[t];
					if (r1.right > green) r1.right = green;
					r1.left = yellow;
					PaintRect(&r1);
				}

				if (one[t] >= green) {
					ForeColor(greenColor);
					r1.right = 208;
					r1.left = green;
					PaintRect(&r1);
				}
			}
		}
	}

out:
	delay(50);
	reply = TRUE;
	for (t = 0; t < tumblers; t++) {
		if (one[t] < yellow) reply = FALSE;
	}
	DisposDialog(gGeneration);
	SetPort(oldPort);
	return reply;
}

/****************************** getexp (0xA00705D8, 112B) ******************************/
/* Sets experience threshold from the 8x12 caste/level table onto characterl or c[who]. */
void getexp(level, casteid, who)
char level;
char casteid;
char who;
{
	FILE *fp;
	long table[8][12] = {
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,0,0,0,0}
	};
	long val;

	if (level > 12) level = 12;
	val = table[casteid - 1][level - 1];
	if (who == -1)
		*(long *)characterl.pad5_44 = val;
	else
		*(long *)c[who].pad5_44 = val;
}

/****************************** cleartarget (0xA0070648, 68B) **************************/
/* Clears active spell/combat target slots and tracking buffer. */
void cleartarget(void)
{
	char i;

	pick = 0;
	for (i = 0; i < 7; i++) target[i][0] = target[i][1] = -1;
	for (i = 0; i < 60; i++) track[i] = 0;
}

/****************************** pict (0xA007068C, 30B) *********************************/
/* Loads a PICT resource by ID and draws it into frame. */
void pict(short id, Rect frame)
{
	PicHandle picturehandle;

	picturehandle = GetPicture(id);
	DrawPicture(picturehandle, &frame);
}

/****************************** string (0xA00706AA, 32B) *******************************/
/* Converts a short integer to a Pascal string and draws it at the current pen. */
void string(short number)
{
	NumToString(number, tempstr);
	DrawString(tempstr);
}

/****************************** loadextracode (0xA00706CA, 94B) ************************/
/* Reads a 10-byte Data EDCD record by index into extracode[]. */
void loadextracode(short id)
{
	FILE *fp;

	getfilename("Data EDCD");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, (long)id * 10, 0);
	fread(&extracode, 10, 1, fp);
	fclose(fp);
}

/****************************** tween (0xA0070728, 30B) ********************************/
/* Exclusive range test: returns 1 if left < val < right. */
short tween(short val, short left, short right)
{
	if ((val > left) && (val < right)) return TRUE;
}

/****************************** twixt (0xA0070746, 50B) ********************************/
/* Inclusive range test: sets reply = 1 if left <= val <= right. */
short twixt(short val, short left, short right)
{
	reply = FALSE;
	if ((val >= left) && (val <= right)) reply = TRUE;
	return reply;
}

/****************************** randrange (0xA0070778, 30B) ****************************/
/* Returns a uniform random short in [low, high]. */
short randrange(short low, short high)
{
	return Rand(high - low + 1) - 1 + low;
}

/****************************** updateprep (0xA0070796, 236B) **************************/
/* Draws caste-styled portrait frames for all party members along the right strip. */
void updateprep(void)
{
	SetRect(&itemRect, 380, 0, 640, 50);
	for (t = 0; t <= charnum; t++) {
		updatepictbox(t, 0);
		switch (c[t].caste) {
			case 1: temp = 189; break;
			case 2: temp = 190; break;
			case 3:
				if (c[t].level > 6) temp = 192;
				else temp = 189;
				break;
			case 4: temp = 189; break;
			case 5: temp = 191; break;
			default: temp = 192; break;
		}
		pict(temp, itemRect);
		itemRect.top += 50;
		itemRect.bottom += 50;
	}
	RGBBackColor(&greycolor);
}

/****************************** strength (0xA0070B68, 294B) ****************************/
/* Computes to-hit (temp) and damage bonus from strength score and characterl.caste. */
void strength(short unused, short st)
{
	temp = 0;
	damage = 0;
	if (st < 4) { damage = -1; temp = -20; }
	if (st == 4) temp = -15;
	if (st == 5) temp = -10;
	if (st == 6) temp = -5;
	if (st > 15) { damage = 1; temp = 5; }
	if (st > 16) { damage = 2; temp = 5; }
	if (st > 17) { damage = 3; temp = 10; }
	if (characterl.caste == 1 || characterl.caste == 3 || characterl.caste == 4) {
		if (st > 18) damage += st - 15;
		switch (st) {
			case 19: temp = 10; break;
			case 20: temp = 15; break;
			case 21: temp = 15; break;
			case 22: temp = 20; break;
			case 23: temp = 20; break;
			case 24: temp = 25; break;
			case 25: temp = 25; break;
		}
	}
}

/****************************** GetDialogNum (0xA0070D6C, 74B) *************************/
/* Parses a dialog edit-text item as a short via StringToNum. */
short GetDialogNum(short number)
{
	GetDItem(gCurrent, number, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, tempstr);
	StringToNum(tempstr, &tempvalue);
	return (short)tempvalue;
}

/****************************** xy (0xA0070DB6, 318B) **********************************/
/* Draws current party or map start X/Y coordinates in the main window status bar. */
void xy(short mode)
{
	SetPort(mainwin);
	ForeColor(yellowColor);
	MoveTo(352, 314);
	TextSize(16);
	TextMode(0);
	DrawString("\p   ");
	MoveTo(352, 314);
	if (mode) {
		ForeColor(redColor);
		NumToString(themap.startx, tempstr);
		DrawString(tempstr);
		MoveTo(406, 314);
		DrawString("\p   ");
		MoveTo(406, 314);
		NumToString(themap.starty, tempstr);
		DrawString(tempstr);
	} else {
		if (indung) {
			NumToString(floorx, tempstr);
			DrawString(tempstr);
			MoveTo(406, 314);
			DrawString("\p   ");
			MoveTo(406, 314);
			NumToString(floory, tempstr);
			DrawString(tempstr);
		} else {
			NumToString(lookx + partyx, tempstr);
			DrawString(tempstr);
			MoveTo(406, 314);
			DrawString("\p   ");
			MoveTo(406, 314);
			NumToString(looky + partyy, tempstr);
			DrawString(tempstr);
		}
	}
}

/****************************** modify (0xA0070EF4, 302B) ******************************/
/* Loads selected party member's character file, updates portrait or icon, and saves. */
void modify(short mode)
{
	FILE *fp;
	char name[256];

	strcpy(name, c[charselectnew].name);
	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fread(&characterl, sizeof(characterl), 1, fp);
	fclose(fp);
	in();

	switch (mode) {
		case 1:
			portrait();
			c[charselectnew].portrait = characterl.portrait;
			updatepictbox(charselectnew, 0);
			in();
			break;
		case 2:
			iconpicture();
			c[charselectnew].iconid = characterl.iconid;
			break;
	}

	if ((fp = fopen(filename, "w+b")) == NULL) scratch();
	fwrite(&characterl, sizeof(characterl), 1, fp);
	fclose(fp);
	warn(20);
	updatemain(1, -1);
}

/****************************** cancast (0xA0071022, 134B) *****************************/
/* Returns TRUE if party member who is able to cast spells right now. */
short cancast(short who)
{
	Boolean ok = TRUE;

	if (who < 10) {
		if (c[who].condition[29] || c[who].condition[39] || c[who].condition[1] ||
		    c[who].condition[5] || c[who].condition[25] ||
		    c[who].spellpoints < 1 || c[who].stamina < 1)
			ok = FALSE;
		if (incombat && c[who].pad1a)
			ok = FALSE;
	}
	return ok;
}
