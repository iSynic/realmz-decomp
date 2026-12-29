/*
 * Realmz 2.0.4 — CODE 8 part 1 (0xA0080004..0xA00828FB).
 */

#define initems _old_initems
#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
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
#undef MonsterRecord
#undef monster
#undef SpellField
#undef spellfield

extern short gStop, incombat, inspell, reply;
extern unsigned char initems;

/* 210-byte (0xD2) monster record in Realmz 2.0.4 */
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

/* 20-byte (0x14) active spell field record in Realmz 2.0.4 */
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

extern pascal OSErr stub_GetFInfo(Str255 name, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern pascal void stub_GetIndString(Str255 s, short id, short idx);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *d, char *s, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern char cl, cr;
extern ControlHandle gCurCtrl, gRightCtrl;
extern short identified;
extern MenuHandle gParty, gBeast, gFile;
extern DialogPtr party;
extern long reclevel, maxlevel;
extern short howhard;
extern float hardpercent;
extern PicHandle picLightGreen, picLightYellow;
extern RGBColor greycolor;
extern GrafPtr thePort;
extern short GlobalLeft, GlobalTop;
extern char showcaste;
extern char numenemy;
extern char demo;
extern char needdungeonupdate;
extern short thief_tumblers;
extern char thief_mod[6];
extern FInfo fileinfo;

extern void scratch(short err);
extern void movecalc(short who);
extern void sound(short id);
extern void loaditem(short id);
extern short getitemstr(short id);
extern void string(short n);
extern void delay(short t);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void cleartarget(void);
extern void MainLoop(void);
extern short doreg(void);
extern void pict(short id, Rect r);
extern void shortupdate(short mode);
extern void DialogNum(short item, short num);
extern void DialogNumLong(short item, long num);
extern void DialogStr(short item, Str255 str);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void getword(void);
extern void warn(short id);
extern void viewcharacter(short who, short mode);
extern void savecharacter(short who, short mode);
extern short GetDialogNum(short item);
extern void updatechar(short who, short mode);
extern short Rand(short range);
extern short yesno(short id);

void number(void);
void partyselect(short mode);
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
void pickportrait(short mode);
short picklock(short who, short type);

/****************************** number (CODE 8 + 0x0004, 86B) ********************************/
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

/****************************** partyselect (CODE 8 + 0x005A, 5212B) *************************/
/* Party selection and difficulty dialog (DLOG 145): add/drop/import/inspect characters. */
void partyselect(short mode)
{
	register Boolean danger = FALSE;
	register short filepick, index, newcharpick, i;
	short level, totallevel;
	float total, required;
	FILE *fp = NULL;
	SFReply SFReplyRecord;
	short oldcharpick;
	char name[30];
	SFTypeList types;
	Point where;

	strcpy((char *)types, "APPL");
	oldcharpick = newcharpick = index = filepick = totallevel = required = 0;
	needdungeonupdate = 1;
	party = GetNewDialog(145, 0L, (WindowPtr)-1L);
	if (!demo) sound(10004);
	MoveWindow(party, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(party);
	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	if ((fp = fopen(filename, "rb")) == NULL) scratch(130);
	fread(&reclevel, sizeof(long), 1, fp);
	fread(&maxlevel, sizeof(long), 1, fp);
	fclose(fp);
	if (doreg()) maxlevel = 999;
	charselectnew = 0;
	for (i = 0; i <= charnum; i++) c[i].inbattle = 1;
bigupdate:
	SetPort(party);
	TextSize(17);
	TextFace(bold);
	gCurrent = party;
	for (i = 85; i < 88; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
	}
	GetDItem(party, 67, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(party, 69, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	for (i = 80; i < 85; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		pict(179, itemRect);
	}
update:
	SetPort(party);
	if (mode || charnum > 1) DialogStr(89, "\p");
	shortupdate(1);
shortupdate:
	gCurrent = party;
	SetPort(party);
	TextMode(1);
	TextFont(font);
	GetDItem(party, 86, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(party, 87, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	ForeColor(yellowColor);
	DialogStr(35, "\p");
	pict(160, itemRect);
	if (charnum > 4) {
		ploticon3(2019, itemRect);
		charnum = 5;
	}
	GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(picLightGreen, &itemRect);
	GetDItem(party, newcharpick + 28, &itemType, &itemHandle, &itemRect);
	DrawPicture(marker, &itemRect);
	totallevel = 0;
	for (i = 0; i <= charnum; i++) {
		DialogNum(61 + i, c[i].level);
		totallevel += c[i].level;
		deletechar(c[i].name, 1);
	}
	DialogNum(75, totallevel);
	DialogNumLong(74, reclevel);
	if (maxlevel == 999) DialogStr(77, "\pNone");
	else DialogNumLong(77, maxlevel);
	total = totallevel;
	required = reclevel;
	hardpercent = 1 + (howhard * 0.33L);
	if (total) {
		percent = (hardpercent * (required / total)) * 100;
		if (percent < 20) percent = 20;
		if (percent > 250) percent = 250;
		temp = percent;
		DialogNum(72, temp);
	} else {
		DialogStr(72, "\p");
	}
	percent /= 100;
	if ((fp = fopen(":Data Files:Data CD", "rb")) == NULL) scratch(131);
	fseek(fp, index * 32, SEEK_SET);
	for (i = 2; i < 21; i++) {
		if (i == filepick) ForeColor(yellowColor);
		else ForeColor(blackColor);
		fread(name, 30, 1, fp);
		fread(&level, 2, 1, fp);
		CtoPstr(name);
		if (!feof(fp)) {
			DialogStr(i, (StringPtr)name);
			if (StringWidth((StringPtr)name)) DialogNum(i + 40, level);
			else DialogStr(i + 40, "\p");
		} else {
			DialogStr(i, "\p");
			DialogStr(i + 40, "\p");
		}
	}
	fclose(fp);
	ForeColor(yellowColor);
	for (;;) {
over:
		gCurrent = party;
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(party, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit > 79 && itemHit < 85) {
			sound(144);
			GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(picLightYellow, &itemRect);
			howhard = itemHit - 82;
			goto shortupdate;
		}
		if (itemHit > 37 && itemHit < 40) {
			ploticon3(129, buttonrect);
			sound(141);
			index -= 5;
			if (itemHit == 39) index += 10;
			if (index < 0) index = 0;
			ploticon3(130, buttonrect);
			goto update;
		}
		if (itemHit == 37 && filepick) {
			ploticon3(129, buttonrect);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			ploticon3(130, buttonrect);
			if (!StringWidth(tempstr)) goto update;
			if (yesno(3)) {
				GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				PtoCstr(tempstr);
				deletechar((char *)tempstr, 0);
				SetPort(party);
			}
			filepick = 0;
			goto update;
		}
		if (itemHit == 88) {
			SFGetFile(where, tempstr, 0L, -1, types, 0L, &SFReplyRecord);
			if (!SFReplyRecord.good) goto over;
			GetFInfo(SFReplyRecord.fName, SFReplyRecord.vRefNum, &fileinfo);
			if (fileinfo.fdType == 'Pala' || fileinfo.fdType == 'Figh' || fileinfo.fdType == 'Monk' ||
				fileinfo.fdType == 'Rang' || fileinfo.fdType == 'Thie' || fileinfo.fdType == 'Magi' ||
				fileinfo.fdType == 'Cler' || fileinfo.fdType == 'Ench') {
				ploticon3(129, buttonrect);
				PtoCstr((StringPtr)demodata);
				PtoCstr(SFReplyRecord.fName);
				strcpy(demodata, (char *)SFReplyRecord.fName);
				strcpy(filename, ":Character Files:");
				strncat(filename, demodata, 30);
				ploticon3(130, buttonrect);
				deletechar((char *)SFReplyRecord.fName, 1);
				if ((fp = fopen(filename, "rb")) == NULL) {
charerror:
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					SetPort(party);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
				} else {
					fread(&characterl, sizeof(characterl), 1, fp);
					fclose(fp);
					addcharlist(characterl.name, characterl.level);
				}
				goto update;
			} else {
				goto charerror;
			}
		}
		if (itemHit == 34) {
			ploticon3(129, buttonrect);
			if (charnum > -1) sound(26260);
			for (i = 0; i <= charnum; i++) addcharlist(c[i].name, c[i].level);
			DisposDialog(party);
			return;
		}
		if (itemHit < 21) {
			sound(145);
			if (itemHit == filepick) {
				GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				PtoCstr(tempstr);
				strcpy(filename, ":Character Files:");
				strncat(filename, (char *)tempstr, 30);
				if ((fp = fopen(filename, "rb")) == NULL) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					deletechar((char *)tempstr, 1);
					SetPort(party);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					goto update;
				}
				characterr = c[0];
				fread(&c[0], sizeof(c[0]), 1, fp);
				fclose(fp);
				viewcharacter(0, 1);
				filepick = 0;
				c[0] = characterr;
				goto bigupdate;
			}
			if (!filepick) filepick = itemHit;
			ForeColor(blackColor);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(filepick, tempstr);
			GetDItem(party, filepick + 40, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(filepick + 40, tempstr);
			ForeColor(yellowColor);
			GetDItem(party, itemHit + 40, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(itemHit + 40, tempstr);
			GetDItem(party, itemHit, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(itemHit, tempstr);
			ForeColor(blackColor);
			PtoCstr(tempstr);
			strcpy(name, (char *)tempstr);
			filepick = itemHit;
		}
		if (itemHit > 21 && itemHit < 23 + charnum) {
			ploticon3(129, buttonrect);
			sound(141);
			newcharpick = charselectnew = itemHit - 22;
			GetDItem(party, oldcharpick + 28, &itemType, &itemHandle, &itemRect);
			DrawPicture(grey, &itemRect);
			GetDItem(party, newcharpick + 28, &itemType, &itemHandle, &itemRect);
			DrawPicture(marker, &itemRect);
			if (newcharpick == oldcharpick) {
				ForeColor(yellowColor);
				viewcharacter(newcharpick, 0);
				filepick = 0;
				goto bigupdate;
			}
			oldcharpick = newcharpick;
			ploticon3(130, buttonrect);
		}
		if (itemHit == 36 && charnum > -1) {
			if (mode && !charnum) {
				SetPort(party);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(67);
				SetPort(party);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
			} else {
				danger = FALSE;
				for (i = 0; i < c[newcharpick].numitems; i++) {
					loaditem(c[newcharpick].items[i].id);
					if (item.type == 25 || item.type == 23 || item.type < 0) danger = TRUE;
				}
				if (danger) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(100);
					SetPort(party);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					gCurrent = party;
					if (!yesno(13)) goto bigupdate;
					danger = FALSE;
					GetDItem(party, 13, &itemType, &itemHandle, &buttonrect);
				}
				if (!danger) {
					ploticon3(129, buttonrect);
					sound(663);
					addcharlist(c[newcharpick].name, c[newcharpick].level);
					ForeColor(yellowColor);
					savecharacter(newcharpick, 0);
					DialogStr(61 + charnum, "\p");
					if (c[newcharpick].stamina < 1 || c[newcharpick].condition[25]) killparty--;
					for (i = newcharpick; i < charnum; i++) c[i] = c[i + 1];
					GetDItem(party, newcharpick + 22, &itemType, &itemHandle, &itemRect);
					itemRect.top = newcharpick * 50;
					itemRect.bottom = 300;
					itemRect.left -= 10;
					itemRect.right = 640;
					SetPort(party);
					ScrollRect(&itemRect, 0, -50, 0L);
					itemRect.left = 319;
					itemRect.right = 640;
					itemRect.top = 250;
					itemRect.bottom = 300;
					EraseRect(&itemRect);
					charnum--;
					oldcharpick = filepick = 0;
					if (newcharpick > charnum) {
						newcharpick--;
						if (newcharpick < 0) newcharpick++;
					}
					ploticon3(130, buttonrect);
					goto bigupdate;
				}
			}
		}
		if (itemHit == 35 && charnum < 5 && filepick) {
			temp = GetDialogNum(filepick + 40);
			if (total + temp > maxlevel && !mode) {
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(64);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
				goto update;
			}
			ploticon3(129, buttonrect);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			if (StringWidth(tempstr)) {
				PtoCstr(tempstr);
				sound(662);
				strcpy(filename, ":Character Files:");
				strcat(filename, (char *)tempstr);
				charnum++;
				if ((fp = fopen(filename, "rb")) == NULL) {
					charnum--;
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					deletechar((char *)tempstr, 1);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					goto update;
				}
				fread(&characterl, sizeof(characterl), 1, fp);
				fclose(fp);
				if (characterl.level > 3 && !doreg()) {
					charnum--;
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(76);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					goto update;
				}
				c[charnum] = characterl;
				deletechar(c[charnum].name, 1);
				filepick = 0;
				GetDItem(party, 22 + charnum, &itemType, &itemHandle, &itemRect);
				itemRect.left -= 10;
				pict(1, itemRect);
				updatechar(charnum, 5);
				ploticon3(130, buttonrect);
				if (c[charnum].stamina < 1 || c[charnum].condition[25]) killparty++;
				goto shortupdate;
			}
			ploticon3(130, buttonrect);
		}
	}
}

/****************************** partyloss (CODE 8 + 0x14B6, 560B) ****************************/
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
			tempwindow = 0L;
			tempwindow = FrontWindow();
			if (tempwindow != background) DisposeWindow(tempwindow);
		}
		look = 0L;
		gshop = 0L;
	}
	for (t = 0; t < 20; t++) {
		spellfield[t].active2 = 0;
		spellfield[t].active = 0;
	}
	DisableItem(gSpellMenu, 0);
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
	SetCCursor(sword);
	if (!demo && !mode) sound(26260);
	charselectnew = incombat = initems = intemple = inbooty = inscroll = inswap = indung = editon = incamp = inspell = killparty = killmon = logloaded = campavail = canshop = 0;
	charnum = -1;
	fat = 4;
	cleartarget();
	for (t = 1; t < 20; t++) DisableItem(gSpellMenu, t + 3);
	if (!mode) MainLoop();
}

/****************************** placemonster (CODE 8 + 0x16E6, 302B) *************************/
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

/****************************** ploticon (CODE 8 + 0x1814, 86B) ******************************/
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

/****************************** ploticon3 (CODE 8 + 0x186A, 56B) *****************************/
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

/****************************** plotitem (CODE 8 + 0x18A2, 396B) *****************************/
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
	EraseRect(&icon);
	icon.right = icon.left + 32;
	if (item.icon) {
		if (inshop) ploticon3(176, icon);
		iconhand = 0L;
		iconhand = GetCIcon(item.icon);
		if (iconhand) {
			PlotCIcon(&icon, iconhand);
			DisposCIcon(iconhand);
		}
		ForeColor(blackColor);
		GetIndString(tempstr, getitemstr(item.itemid) + identified, item.pad08);
		if (item.pad1a[3] && !inshop && !showcurse) {
			GetIndString(tempstr, getitemstr(item.itemid) + identified, item.pad1a[3]);
		}
		if (!identified) TextFace(outline);
		if (initems) SetPort(itemswindow);
		DrawString(tempstr);
	}
	TextFace(0);
	identified = 0;
}

/****************************** plotportrait (CODE 8 + 0x1A2E, 326B) *************************/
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

/****************************** updateport (CODE 8 + 0x1B74, 280B) ***************************/
/* Redraw left/right party portrait thumbnails in the shop/swap window. */
void updateport(void)
{
	short t;
	CIconHandle portrait;
	Rect checkrect;

	SetPort(gshop);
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
}

/****************************** addcharlist (CODE 8 + 0x1C8C, 204B) **************************/
/* Append (name[30], race) into the first empty 32-byte slot of :Data Files:Data CD (max 500). */
void addcharlist(char *name, short race)
{
	FILE *fp;
	short t;
	char tempname[30];

	if ((fp = fopen(":Data Files:Data CD", "r+b")) == NULL) scratch(132);
	for (t = 0; t < 500; t++) {
		strcpy(tempname, "");
		fread(tempname, 30, 1, fp);
		fread(&itemType, 2, 1, fp);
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

/****************************** deletechar (CODE 8 + 0x1D58, 296B) ***************************/
/* Remove character from :Data Files:Data CD and (if mode == 0) delete :Character Files:<name>. */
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
	if ((fp = fopen(":Data Files:Data CD", "r+b")) == NULL) scratch(133);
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
			}
		} else {
			fclose(fp);
			return;
		}
	}
}

/****************************** poolmoney (CODE 8 + 0x1E80, 222B) ****************************/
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

/****************************** pickportrait (CODE 8 + 0x1F5E, 1636B) ************************/
/* Full character portrait gallery dialog (DLOG 170) with party member switcher. */
void pickportrait(short mode)
{
	DialogPtr portrait;
	short id, lastclick;
	GrafPtr oldport;
	long grow;

	templong = MaxMem(&grow);
	id = characterl.portrait;
	GetPort(&oldport);
	ParamText("\pSelect Character Portrait", "\p", "\p", "\p");
	portrait = GetNewDialog(170, 0L, (WindowPtr)-1L);
	gCurrent = portrait;
	SetPort(portrait);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	needdungeonupdate = 1;
	MoveWindow(portrait, GlobalLeft + 15, GlobalTop, FALSE);
	ShowWindow(portrait);
	DrawDialog(portrait);
	for (t = 3; t < 68; t++) {
		GetDItem(portrait, t, &itemType, &itemHandle, &buttonrect);
		iconhand = GetCIcon(t + 254);
		if (iconhand != 0L) {
			if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, 6, 6);
			PlotCIcon(&buttonrect, iconhand);
			if ((**iconhand).iconBMap.bounds.bottom == 32) InsetRect(&buttonrect, -6, -6);
			DisposCIcon(iconhand);
		}
		upbutton(0);
		if (t + 254 == characterl.portrait) {
			downbutton(0);
			lastclick = t;
		}
	}
	gStop = 0;
	if (!mode) {
		for (t = 0; t <= charnum; t++) {
			GetDItem(portrait, 81 + t, &itemType, &itemHandle, &itemRect);
			plotportrait(c[t].portrait, itemRect, c[t].caste);
			GetDItem(portrait, 87 + t, &itemType, &itemHandle, &itemRect);
			ploticon3(c[t].iconid, itemRect);
			if (t == charselectnew) {
				GetDItem(portrait, 69 + t, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
			}
			CtoPstr(c[t].name);
			ForeColor(yellowColor);
			DialogStr(t + 100, (StringPtr)c[t].name);
			PtoCstr((StringPtr)c[t].name);
			GetDItem(portrait, 93 + t, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
		}
	} else {
		GetDItem(portrait, 69, &itemType, &itemHandle, &itemRect);
		pict(154, itemRect);
		GetDItem(portrait, 81, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.portrait, itemRect, characterl.caste);
		CtoPstr(characterl.name);
		ForeColor(yellowColor);
		DialogStr(100, (StringPtr)characterl.name);
		PtoCstr((StringPtr)characterl.name);
		GetDItem(portrait, 93, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
	}
	BeginUpdate(portrait);
	EndUpdate(portrait);
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(portrait, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit < 3) {
			GetDItem(portrait, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			gStop = 1;
		}
		if (itemHit > 2 && itemHit < 68) {
			GetDItem(portrait, characterl.portrait - 254, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
			GetDItem(portrait, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			sound(130);
			characterl.portrait = itemHit + 254;
			GetDItem(portrait, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			pict(154, itemRect);
			GetDItem(portrait, charselectnew + 81, &itemType, &itemHandle, &itemRect);
			plotportrait(characterl.portrait, itemRect, characterl.caste);
			lastclick = itemHit;
		}
		if (itemHit > 68 && itemHit < 75 && !mode) {
			sound(141);
			GetDItem(portrait, lastclick, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
			GetDItem(portrait, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			GetDItem(portrait, itemHit, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			c[charselectnew] = characterl;
			charselectnew = itemHit - 69;
			characterl = c[charselectnew];
			GetDItem(portrait, characterl.portrait - 254, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			lastclick = characterl.portrait - 254;
		}
	}
	sound(141);
	c[charselectnew] = characterl;
	DisposDialog(portrait);
	SetPort(oldport);
}

/****************************** picklock (CODE 8 + 0x25C2, 826B) *****************************/
/* Interactive tumbler lock-picking dialog with countdown timer and color progress bars. */
short picklock(short who, short type)
{
	GrafPtr oldPort;
	Rect r1, temprect;
	short one[6], delta, jump, temp2;
	long start, limit;
	register short temp, tumblers, chance, yellow, green;

	tumblers = thief_tumblers;
	chance = c[who].spec[type] + thief_mod[type];
	jump = 20;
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
	MoveWindow(gGeneration, GlobalLeft + 35, GlobalTop + 5, FALSE);
	ShowWindow(gGeneration);
	DrawDialog(gGeneration);
	GetDItem(gGeneration, 1, &itemType, &itemHandle, &temprect);

	FlushEvents(everyEvent, 0);
	start = TickCount();
	limit = (start + tumblers * 120) + 180;

	while (!Button()) {
		delay(2);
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
