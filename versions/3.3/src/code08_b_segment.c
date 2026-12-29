/*
 * Realmz 3.3 -- CODE 8 Part B1 (0xA00816EE, 0xA0082DD8 .. 0xA0083911).
 *
 * number, partyloss, placemonster, ploticon, ploticon3, plotitem,
 * plotportrait, updateport, addcharlist, deletechar, poolmoney.
 */

#define initems _old_initems
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#define canshop _old_canshop
#define MonsterRecord _old_MonsterRecord
#define monster _old_monster
#define SpellField _old_SpellField
#define spellfield _old_spellfield
#include "realmz_globals.h"
#undef initems
#undef gStop
#undef incombat
#undef inspell
#undef reply
#undef canshop
#undef MonsterRecord
#undef monster
#undef SpellField
#undef spellfield

extern short gStop, incombat, inspell, reply, canshop;
extern unsigned char initems;

typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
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
	short underneath[2][2];
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[46];
} MonsterRecord;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	short pad10;
	char active2;
	char pad13;
} SpellField;

extern MonsterRecord monster[];
extern SpellField spellfield[];

extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern short identified;
extern short itemstr_offset;
extern MenuHandle gParty, gBeast, gFile, gMapMenu;
extern RGBColor greycolor;
extern PixPatHandle gBackPat, gBackPat2;
extern GrafPtr thePort;
extern short GlobalLeft, GlobalTop;
extern char showcaste;
extern char numenemy;
extern char demo;
extern char extra_loss_flag;

extern void scratch(short err);
extern void movecalc(short who);
extern void sound(short id);
extern void loaditem(short id);
extern short getitemstr(short id);
extern short getitemicon(short iconid, short ident);
extern void string(short n);
extern void cleartarget(void);
extern void MainLoop(void);

void number(void);
void partyloss(short mode);
void placemonster();
void ploticon(short id);
void ploticon3(short id, Rect r);
void plotitem(short id, short showcurse);
void plotportrait();
void updateport(void);
void addcharlist(char *name, short race);
void deletechar();
void poolmoney(void);

/****************************** number (CODE 8 + 0x16EE, 86B) ********************************/
/* Draws the "Enemies Left" counter during combat when not targeting a spell. */
void number(void)
{
	if (inspell) return;
	TextSize(20);
	ForeColor(yellowColor);
	TextMode(1);
	TextFont(font);
	MoveTo(430, 440);
	DrawString("\pEnemies Left");
	MoveTo(580, 440);
	string(numenemy - killmon);
}

/****************************** partyloss (CODE 8 + 0x2DD8, 600B) ****************************/
/* Reset game state, close windows, disable adventure menus, and optionally return to MainLoop. */
void partyloss(short mode)
{
	WindowPtr tempwindow;
	long grow;

	templong = MaxMem(&grow);
	if (!mode) {
		background = GetNewDialog(129, 0L, (WindowPtr)-1L);
		MoveWindow(background, GlobalLeft + 1, GlobalTop + 1, FALSE);
		ShowWindow(background);
		DrawDialog(background);
		for (t = 0; t < 20; t++) {
			/* Added in 3.3: clear partycondition[] */
			partycondition[t] = 0;
			tempwindow = 0L;
			tempwindow = FrontWindow();
			if (tempwindow != background) DisposeWindow(tempwindow);
		}
		look = 0L;
		gshop = 0L;
	}
	/* Changed in 3.3: spellfield expanded from 20 to 60 */
	for (t = 0; t < 60; t++) {
		spellfield[t].active2 = 0;
		spellfield[t].active = 0;
	}
	DisableItem(gSpellMenu, 0);
	/* Added in 3.3: disable map menu and enable party menu header */
	DisableItem(gMapMenu, 0);
	EnableItem(gParty, 0);
	DisableItem(gParty, 1);
	DisableItem(gParty, 2);
	DisableItem(gParty, 3);
	DisableItem(gParty, 7);
	EnableItem(gParty, 5);
	EnableItem(gGame, 1);
	DisableItem(gBeast, 0);
	DisableItem(gGame, 3);
	EnableItem(gFile, 1);
	DisableItem(gFile, 3);
	DisableItem(gFile, 4);
	DisableItem(gFile, 2);
	DrawMenuBar();
	/* Changed in 3.3: mouse cursor instead of sword */
	SetCCursor(mouse);
	if (!demo && !mode) sound(26260);
	charselectnew = incombat = initems = intemple = inbooty = inscroll = inswap = indung = editon = incamp = inspell = killparty = extra_loss_flag = killmon = logloaded = campavail = canshop = 0;
	charnum = -1;
	fat = 4;
	cleartarget();
	for (t = 1; t < 20; t++) DisableItem(gSpellMenu, t + 3);
	if (!mode) MainLoop();
}

/****************************** placemonster (CODE 8 + 0x3030, 302B) *************************/
/* Stamp monster `mon` (1x1, 1x2, 2x1, or 2x2 by size) onto field[][] and save underlying tiles. */
void placemonster(x, y, mon)
char x;
char y;
char mon;
{
	x += fieldx;
	y += fieldy;
	size = monster[mon].size;
	monster[mon].underneath[1][1] = field[x][y];
	field[x][y] = mon + 10;
	if (size == 3) {
		monster[mon].underneath[0][0] = field[x - 1][y - 1];
		field[x - 1][y - 1] = -(mon + 10);
	} else {
		monster[mon].underneath[0][0] = 0;
	}
	if (size == 1 || size == 3) {
		monster[mon].underneath[1][0] = field[x][y - 1];
		field[x][y - 1] = -(mon + 10);
	} else {
		monster[mon].underneath[1][0] = 0;
	}
	if (size > 1) {
		monster[mon].underneath[0][1] = field[x - 1][y];
		field[x - 1][y] = -(mon + 10);
	} else {
		monster[mon].underneath[0][1] = 0;
	}
}

/****************************** ploticon (CODE 8 + 0x315E, 86B) ******************************/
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

/****************************** ploticon3 (CODE 8 + 0x31B4, 56B) *****************************/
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

/****************************** plotitem (CODE 8 + 0x31EC, 476B) *****************************/
/* Draw item icon and name in the shop/swap list (unidentified items use outline TextFace). */
void plotitem(short id, short showcurse)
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
	/* Added in 3.3: restore patterned background before erasing */
	BackPixPat(gBackPat2);
	EraseRect(&icon);
	icon.right = icon.left + 32;
	if (item.icon) {
		/* Changed in 3.3: special background icon 131 for quest/cursed items in shop */
		if (inshop) {
			if (item.type == 25 || item.type == 23 || item.type < 0) ploticon3(131, icon);
			else ploticon3(176, icon);
		}
		iconhand = 0L;
		/* Changed in 3.3: resolve icon via getitemicon(item.icon, identified) */
		iconhand = GetCIcon(getitemicon(item.icon, identified));
		if (iconhand) {
			PlotCIcon(&icon, iconhand);
			DisposCIcon(iconhand);
		}
		ForeColor(blackColor);
		/* Changed in 3.3: string index relative to itemstr_offset */
		GetIndString(tempstr, getitemstr(item.itemid) + identified, item.itemid - itemstr_offset + 1);
		if (item.pad1a[3] && !inshop && !showcurse) {
			GetIndString(tempstr, getitemstr(item.itemid) + identified, item.pad1a[3]);
		}
		if (!identified) TextFace(outline);
		if (initems) SetPort(itemswindow);
		DrawString(tempstr);
	}
	TextFace(0);
}

/****************************** plotportrait (CODE 8 + 0x33C8, 326B) *************************/
/* Draw character portrait cicn (insetting 44px portraits) and optional caste label overlay. */
void plotportrait(id, where, caste)
short id;
Rect where;
char caste;
{
	short oldfont;
	Style oldstyle;
	short oldmode, oldsize;

	where.right = where.left + 32;
	where.bottom = where.top + 32;
	iconhand = 0L;
	iconhand = GetCIcon(id);
	if ((**iconhand).iconBMap.bounds.bottom == 44) InsetRect(&where, -6, -6);
	if (iconhand) {
		PlotCIcon(&where, iconhand);
		DisposCIcon(iconhand);
	}
	if (showcaste) {
		oldfont = thePort->txFont;
		oldstyle = thePort->txFace;
		oldsize = thePort->txSize;
		oldmode = thePort->txMode;
		MoveTo(where.left, where.bottom - 3);
		TextFont(1);
		TextMode(1);
		TextFace(bold);
		TextSize(10);
		ForeColor(whiteColor);
		switch (caste) {
			case 1: DrawString("\pFighter"); break;
			case 2: DrawString("\pMonk"); break;
			case 3: DrawString("\pPaladin"); break;
			case 4: DrawString("\pRanger"); break;
			case 5: DrawString("\pThief"); break;
			case 6: DrawString("\pMagic User"); break;
			case 7: DrawString("\pCleric"); break;
			case 8: DrawString("\pEnchanter"); break;
		}
		TextFont(oldfont);
		TextFace(oldstyle);
		TextSize(oldsize);
		TextMode(oldmode);
	}
}

/****************************** updateport (CODE 8 + 0x350E, 296B) ***************************/
/* Redraw left/right party portrait thumbnails in the shop/swap window. */
void updateport(void)
{
	short t;
	CIconHandle portrait;
	Rect checkrect;

	SetPort(gshop);
	/* Added in 3.3: set patterned background */
	BackPixPat(gBackPat);
	checkrect.top = 388;
	checkrect.left = 262;
	checkrect.right = checkrect.left + 22;
	checkrect.bottom = checkrect.top + 22;
	RGBBackColor(&greycolor);
	for (t = 0; t <= charnum; t++) {
		if (t == 3) OffsetRect(&checkrect, 24, -71);
		portrait = 0L;
		portrait = GetCIcon(c[t].portrait);
		if (portrait) {
			EraseRect(&checkrect);
			if (t != cr) PlotCIcon(&checkrect, portrait);
		}
		if (t == cl) ploticon3(145, checkrect);
		OffsetRect(&checkrect, 52, 0);
		if (portrait) {
			EraseRect(&checkrect);
			if (t != cl) PlotCIcon(&checkrect, portrait);
		}
		if (t == cr) ploticon3(145, checkrect);
		if (portrait) DisposCIcon(portrait);
		OffsetRect(&checkrect, -52, 24);
	}
	/* Added in 3.3: restore patterned background */
	BackPixPat(gBackPat2);
}

/****************************** addcharlist (CODE 8 + 0x3636, 206B) **************************/
/* Append (name[30], race) into the first empty 32-byte slot of :Character Files:Data CD. */
void addcharlist(char *name, short race)
{
	FILE *fp;
	short t;
	char tempname[30];
	short zero = 0;

	/* Changed in 3.3: Data CD moved to :Character Files:Data CD */
	if ((fp = fopen(":Character Files:Data CD", "r+b")) == NULL) scratch(2);
	for (t = 0; t < 500; t++) {
		strcpy(tempname, "");
		fread(tempname, 30, 1, fp);
		fread(&zero, 2, 1, fp);
		if (!(short)strlen(tempname)) {
			fseek(fp, (long)(t * 32), SEEK_SET);
			fwrite(name, 30, 1, fp);
			fwrite(&race, 2, 1, fp);
			fclose(fp);
			return;
		}
	}
	fclose(fp);
}

/****************************** deletechar (CODE 8 + 0x3704, 304B) ***************************/
/* Remove character from :Character Files:Data CD and (if mode == 0) delete character file. */
void deletechar(name, mode)
char *name;
char mode;
{
	FILE *fp;
	short t;
	char tempname[30];
	short zero = 0;

	strcpy(filename, ":Character Files:");
	strcat(filename, name);
	if (!mode) remove(filename);
	/* Changed in 3.3: Data CD moved to :Character Files:Data CD */
	if ((fp = fopen(":Character Files:Data CD", "r+b")) == NULL) scratch(2);
	for (t = 0; t < 500; t++) {
		strcpy(tempname, "");
		fseek(fp, (long)(t * 32), SEEK_SET);
		if (fread(tempname, 30, 1, fp)) {
			fread(&zero, 2, 1, fp);
			if (!strcmp(tempname, name)) {
				strcpy(tempname, "");
				fseek(fp, (long)(t * 32), SEEK_SET);
				fwrite(tempname, 30, 1, fp);
				fwrite(&zero, 2, 1, fp);
				fclose(fp);
				return;
			}
		} else {
			fclose(fp);
			return;
		}
	}
	fclose(fp);
}

/****************************** poolmoney (CODE 8 + 0x3834, 222B) ****************************/
/* Pool all party gold/gems/jewelry into moneypool[0..2], adjusting character encumbrance. */
void poolmoney(void)
{
	short t;
	long tempjew;

	for (t = 0; t <= charnum; t++) {
		moneypool[0] += c[t].money[0];
		moneypool[1] += c[t].money[1];
		moneypool[2] += c[t].money[2];
		c[t].load -= c[t].money[0];
		c[t].load -= c[t].money[1];
		tempjew = c[t].money[2] * 15;
		c[t].load -= tempjew;
		c[t].money[0] = c[t].money[1] = c[t].money[2] = 0;
		movecalc(t);
		characterl = c[cl];
		if (cr != -1) characterr = c[cr];
	}
	sound(128);
}
