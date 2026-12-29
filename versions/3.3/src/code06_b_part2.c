/*
 * Realmz 3.3 -- CODE 06 Unit B part 2 (loadlog..showmap, 11 functions).
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_b_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

typedef struct {
	char data[30];
} SpellRec;

extern SpellRec spellinfo_s;
extern SpellRec allspells[][7][15];
extern char landmap[];
extern ItemRecord allweapons[];
extern ItemRecord allarmor[];
extern ItemRecord allhelms[];
extern ItemRecord allmagic[];
extern ItemRecord allsupply[];
extern char numchannel;
extern char reducesound;
extern short GlobalLeft;
extern short GlobalTop;
extern short defaultfont;
extern char viewtype;
extern short scribing_w;
extern short gStop_w;
extern Boolean inscroll_b;
extern short inspell_w;
extern PixPatHandle gBackPat;

extern void getfilename(char *name);
extern void scratch(short err);
extern void setftype(char *fname, char *ftype);
extern void stub_seg11_187(void);
extern void stub_seg11_175(short v);
extern void stub_seg07_079(short a, short b, short c);
extern void sound(short id);
extern void fastplot(short tile, Rect r, short a, long b);
extern void ploticon3(short id, Rect r);
extern void in_func(void);
extern void saveland(long lvl);
extern void xy(short mode);
extern void centerpict(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatemain(short a, short b);
extern void DialogStr(short item, char *str);
extern void viewcharacter(short who);
extern void warn(short id);
extern void castspell(void);
extern void dropitem(short who, short id, short slot, short mode);
extern void quiet(short ch);
extern void pict(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void UpdateWindow(short flag);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString

void loadlog(short id);
void savelog();
void loaditem(short id);
void loadland();
short loadpixmap(short id);
void loadspell2(short id);
void loadspell();
void makescroll(void);
short fastplotmap(short id, Rect destrect);
void setspellsmenu(void);
void showmap(short mapnumber);

/****************************** loadlog (CODE 06 + 0x48BC, 156B) *****************************/
/* Load party log entry `id` (or currentlog if id == 0) from :Data Files:Log. */
void loadlog(short id)
{
	FILE *fp = NULL;

	if (id) currentlog = id;
	if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch(99);
	fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
	fread(&logdata, sizeof(logdata), 1, fp);
	fclose(fp);
	if (!id) logloaded = 1;
	if (look && !id) {
		stub_seg11_187();
		sound(30005);
	}
}

/****************************** savelog (CODE 06 + 0x4958, 300B) *****************************/
/* mode 1: write current log record into :Data Files:Log; mode 2: export entire log file. */
void savelog(mode, destname)
char mode;
char *destname;
{
	FILE *fp = NULL, *fp2;

	if (mode == 1) {
		if ((fp = fopen(":Data Files:Log", "r+b")) == NULL) scratch(100);
		fseek(fp, currentlog * (long)sizeof(logdata), SEEK_SET);
		fwrite(&logdata, sizeof(logdata), 1, fp);
		fclose(fp);
	}
	if (mode == 2) {
		if ((fp = fopen(":Data Files:Log", "rb")) == NULL) scratch(101);
		if ((fp2 = fopen(destname, "wb")) == NULL) scratch(102);
		while (fread(&logdata, sizeof(logdata), 1, fp)) {
			if (!fwrite(&logdata, sizeof(logdata), 1, fp2)) scratch(103);
		}
		fclose(fp);
		fclose(fp2);
		setftype(destname, "TEXT");
		if (logloaded) loadlog(0);
	}
}

/****************************** loaditem (CODE 06 + 0x4A84, 252B) ****************************/
/* Copy 100-byte ItemRecord `id` from in-memory item tables (allweapons..allsupply) into `item`. */
void loaditem(short id)
{
	short temp;

	id = abs(id);
	temp = (id / 200) * 200;
	switch (temp) {
		case 0:
			item = allweapons[id - temp];
			break;
		case 200:
			item = allarmor[id - temp];
			break;
		case 400:
			item = allhelms[id - temp];
			break;
		case 600:
			item = allmagic[id - temp];
			break;
		case 800:
			item = allsupply[id - temp];
			break;
	}
}

/****************************** loadland (CODE 06 + 0x4B80, 308B) ****************************/
/* Load land (:Data Files:CL) or dungeon (:Data Files:CD) level `id` and optional tileset. */
/* Changed in 3.3: id > 10 guard + 90x90 landmap block for land levels. */
void loadland(id, mode)
long id;
Boolean mode;
{
	FILE *fp = NULL;

	if (id > 10) stub_seg11_175(8);
	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch(106);
		fseek(fp, id * (sizeof(door) + sizeof(field) + sizeof(randlevel)), SEEK_SET);
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch(107);
		fseek(fp, id * (sizeof(door) + sizeof(field) + sizeof(randlevel) + 0x1FA4L), SEEK_SET);
	}
	fread(door, sizeof(door), 1, fp);
	fread(&field, sizeof(field), 1, fp);
	fread(&randlevel, sizeof(randlevel), 1, fp);
	if (!indung) fread(landmap, 0x1FA4, 1, fp);
	fclose(fp);
	if (mode) {
		if (!indung) loadpixmap(randlevel.landlook);
		else loadpixmap(1);
	}
}

/****************************** loadpixmap (CODE 06 + 0x4CB4, 370B) **************************/
/* Load 200KB tile atlas (:Data Files:Data P0..P4) into gthePixels and metadata from Data P BD. */
/* Changed in 3.3: added case 4 (Data P4, scratch 411). */
short loadpixmap(short id)
{
	FILE *fp = NULL;

	if (lastpix == id) return 0;
	switch (id) {
		case 0:
			if ((fp = fopen(":Data Files:Data P0", "rb")) == NULL) scratch(108);
			break;
		case 1:
			if ((fp = fopen(":Data Files:Data P1", "rb")) == NULL) scratch(109);
			break;
		case 2:
			if ((fp = fopen(":Data Files:Data P2", "rb")) == NULL) scratch(110);
			break;
		case 3:
			if ((fp = fopen(":Data Files:Data P3", "rb")) == NULL) scratch(111);
			break;
		case 4:
			if ((fp = fopen(":Data Files:Data P4", "rb")) == NULL) scratch(411);
			break;
	}
	fread((**gthePixels).baseAddr, 0x32000L, 1, fp);
	fclose(fp);
	lastpix = id;
	if ((fp = fopen(":Data Files:Data P BD", "rb")) == NULL) scratch(112);
	fseek(fp, id * (long)sizeof(mapstats), SEEK_SET);
	fread(&mapstats, sizeof(mapstats), 1, fp);
	fclose(fp);
}

/****************************** loadspell2 (CODE 06 + 0x4E26, 140B) **************************/
/* Decode packed spell code (CCLLNN) and copy 30-byte spellinfo from in-memory allspells table. */
/* Changed in 3.3: reads from cached RAM array allspells[][][] instead of Data S on disk. */
void loadspell2(short id)
{
	castcaste = id / 1000;
	id -= 1000 * castcaste;
	castcaste--;
	castlevel = id / 100;
	id -= 100 * castlevel;
	castlevel--;
	castnum = id - 1;
	spellinfo_s = allspells[castcaste][castlevel][castnum];
}

/****************************** loadspell (CODE 06 + 0x4EB2, 66B) ***************************/
/* Copy 30-byte spellinfo by (caste, level, num) from in-memory allspells table. */
/* Changed in 3.3: reads from cached RAM array allspells[][][] instead of Data S on disk. */
void loadspell(ccaste, clevel, cnum)
char ccaste, clevel, cnum;
{
	spellinfo_s = allspells[ccaste][clevel][cnum];
}

/****************************** makescroll (CODE 06 + 0x4EF4, 2134B) *************************/
/* Interactive scroll-scribing dialog (DLOG 155): displays 5 scrollcase slots & parchment (ID 806). */
/* Changed in 3.3: BackPixPat + EraseRect + DrawDialog on DLOG 155, inner redraw label. */
void makescroll(void)
{
	GrafPtr oldport;
	Size grow;
	char numparch;
	short t;
	Boolean free;

	scribing_w = inscroll_b = 1;
	for (t = 0; t <= numchannel; t++) quiet(t);
	templong = MaxMem(&grow);
	if (!reducesound) sound(647);
	in_func();
	GetPort(&oldport);
	scroll = GetNewDialog(155, 0L, (WindowPtr)-1L);

bustout:
	gStop_w = numparch = 0;
	SetCCursor(sword);
	SetPort(scroll);
	BackPixPat(gBackPat);
	TextFont(font);
	TextSize(16);
	TextFace(bold);
	RGBBackColor(&greycolor);
	MoveWindow(scroll, GlobalLeft + 356, GlobalTop + 9, 0);
	ShowWindow(scroll);
	EraseRect(&scroll->portRect);
	DrawDialog(scroll);

redraw:
	ForeColor(yellowColor);
	gCurrent = scroll;
	DialogStr(19, "");
	pict(0, itemRect);
	DialogStr(26, "");
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
	CtoPstr(c[charselectnew].name);
	DialogStr(27, c[charselectnew].name);
	PtoCstr((StringPtr)c[charselectnew].name);

	for (t = 0; t < 5; t++) {
		iconhand = 0L;
		GetDItem(scroll, t + 2, &itemType, &itemHandle, &itemRect);
		if (c[charselectnew].scrollcase[t].powerlevel)
			iconhand = GetCIcon(167 + c[charselectnew].scrollcase[t].powerlevel);
		else
			iconhand = GetCIcon(176);
		if (iconhand) {
			PlotCIcon(&itemRect, iconhand);
			DisposCIcon(iconhand);
		}
		if (c[charselectnew].scrollcase[t].powerlevel) {
			GetIndString(tempstr, 1000 * c[charselectnew].scrollcase[t].castcaste + c[charselectnew].scrollcase[t].castlevel, c[charselectnew].scrollcase[t].castnum);
			DialogStr(t + 21, (char *)tempstr);
		} else {
			DialogStr(t + 21, "");
		}
	}

	iconhand = 0L;
	iconhand = GetCIcon(608);
	GetDItem(scroll, 13, &itemType, &itemHandle, &itemRect);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	for (t = 0; t < c[charselectnew].numitems; t++) {
		if (c[charselectnew].items[t].id == 806)
			numparch += c[charselectnew].items[t].charge;
	}
	iconhand = 0L;
	if (numparch > 7) iconhand = GetCIcon(179);
	else if (numparch) iconhand = GetCIcon(167 + numparch);
	else iconhand = GetCIcon(176);
	GetDItem(scroll, 14, &itemType, &itemHandle, &itemRect);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(scroll, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 12 || itemHit == 1) {
			ploticon3(129, buttonrect);
			sound(141);
			goto out;
		}
		if (itemHit == 16 || itemHit == 17) {
			ploticon3(135, buttonrect);
			sound(141);
			do {
				charselectnew++;
				if (itemHit == 16) charselectnew -= 2;
				if (charselectnew > charnum) charselectnew = 0;
				if (charselectnew < 0) charselectnew = charnum;
			} while (!c[charselectnew].armor[13]);
			ploticon3(136, buttonrect);
			goto redraw;
		}
		if (itemHit == 19) {
			ploticon3(129, buttonrect);
			sound(141);
			viewcharacter(charselectnew);
			needupdate = 1;
			updatemain(0, -1);
			SelectWindow(scroll);
			needupdate = 1;
			goto bustout;
		}
		if (itemHit == 15) {
			free = 0;
			for (t = 0; t < 5; t++) {
				if (!c[charselectnew].scrollcase[t].powerlevel) free = 1;
			}
			if (!free) {
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(28);
				SetPort(scroll);
				goto bustout;
			}
			if (!numparch) {
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(14);
				SetPort(scroll);
				goto redraw;
			}
			ploticon3(129, buttonrect);
			scribing_w = 2;
			castspell();
			updatemain(1, 0);
			needupdate = 1;
			if (castnum > -1) {
				for (t = 0; t < 5; t++) {
					if (!c[charselectnew].scrollcase[t].powerlevel) {
						sound(600 + spellinfo[21]);
						c[charselectnew].scrollcase[t].castnum = castnum + 1;
						c[charselectnew].scrollcase[t].castcaste = castcaste + 1;
						c[charselectnew].scrollcase[t].castlevel = castlevel;
						c[charselectnew].scrollcase[t].powerlevel = powerlevel;
						for (tt = 0; tt < c[charselectnew].numitems; tt++) {
							if (c[charselectnew].items[tt].id == 806) {
								c[charselectnew].load--;
								c[charselectnew].items[tt].charge--;
								if (!c[charselectnew].items[tt].charge)
									dropitem(charselectnew, 806, tt, 0);
								goto bustout;
							}
						}
						goto bustout;
					}
				}
			}
			goto bustout;
		}
	}

out:
	DisposDialog(scroll);
	scribing_w = inspell_w = inscroll_b = 0;
	updatemain(1, -1);
	scroll = 0L;
	SetPort(oldport);
}

/****************************** fastplotmap (CODE 06 + 0x574A, 404B) *************************/
/* Blit 32x32 terrain tile `id` from gthePixels into `destrect` (negative id = overlay cicn). */
/* Changed in 3.3: Data P4 (lastpix == 4) uses tile 111 base, BitClr(2), id > 200 guard. */
short fastplotmap(short id, Rect destrect)
{
	FILE *fp = NULL;

	if (id < 0) {
		if (id < -999) id += 1000;
		if (id < -999) id += 1000;
		if (id < -999) id += 1000;
		if (lastpix == 4) fastplot(111, destrect, 0, 0L);
		else fastplot(155, destrect, 0, 0L);
		ploticon3(id, destrect);
		return 0;
	}
	if (id > 999) {
		BitClr(&id, 1);
		BitClr(&id, 2);
		if (id > 999) id -= 1000;
		if (id > 999) id -= 1000;
		if (id > 999) id -= 1000;
	}
	if (id > 200) {
		if (lastpix == 4) fastplot(111, destrect, 0, 0L);
		else fastplot(155, destrect, 0, 0L);
		return 0;
	}
	tempid = (id - 1) / 20;
	temp = id - (tempid * 20) - 1;
	itemRect.top = 32 * tempid;
	itemRect.left = 32 * temp;
	itemRect.right = itemRect.left + 32;
	itemRect.bottom = itemRect.top + 32;
	CopyBits((BitMap *)*gthePixels, &look->portBits, &itemRect, &destrect, 0, 0L);
}

/****************************** setspellsmenu (CODE 06 + 0x58DE, 264B) ***********************/
/* Update Spell menu items from haveitem[] and preload scenario Data NI (or Data A supply slice). */
/* Changed in 3.3: loads Data NI into allsupply, falling back to Data A at offset 80000. */
void setspellsmenu(void)
{
	FILE *fp = NULL;
	short t;

	for (t = 1; t < 20; t++) {
		if (haveitem[t]) GetIndString(tempstr, -102, t);
		else GetIndString(tempstr, -101, t);
		SetItem(gSpellMenu, t + 3, tempstr);
		DisableItem(gSpellMenu, t + 3);
		if (haveitem[t]) EnableItem(gSpellMenu, t + 3);
	}
	getfilename("Data NI");
	if ((fp = fopen(filename, "rb")) == NULL) {
		getfilename("Data A");
		if ((fp = fopen(filename, "rb")) == NULL) scratch(104);
		fseek(fp, 80000L, SEEK_SET);
		fread(allsupply, 20000L, 1, fp);
	} else {
		fread(allsupply, 20000L, 1, fp);
	}
	fclose(fp);
}

/****************************** showmap (CODE 06 + 0x59E6, 1370B) ****************************/
/* Render overview map dialog for `mapnumber` using Data MD2 metadata. */
/* Changed in 3.3: negative themap.show delegates to stub_seg07_079; BackPixPat + EraseRect on DLOG 169. */
void showmap(short mapnumber)
{
	FILE *fp = NULL;
	PicHandle picture;
	DialogPtr show;
	Rect temprect;
	short t, tt, mtemp;
	char tempisdung, oldview;
	Boolean tag;

	tag = 0;

	tempisdung = indung;
	oldview = viewtype;

	in_func();
	getfilename("Data MD2");
	if ((fp = fopen(filename, "rb")) == NULL) scratch(115);
	fseek(fp, mapnumber * (long)sizeof(themap), SEEK_SET);
	fread(&themap, sizeof(themap), 1, fp);
	fclose(fp);

	SelectWindow(look);
	viewtype = -1;

	if (themap.show < 0) {
		stub_seg07_079(themap.show, 129, 0);
	} else {
		if (themap.pictid) {
			picture = GetPicture(themap.pictid);
			itemRect = (**picture).picFrame;
			SetPort(look);
			itemRect.left = (320 - itemRect.right) / 2;
			itemRect.right += itemRect.left;
			itemRect.top = (320 - itemRect.bottom) / 2;
			itemRect.bottom += itemRect.top;
			DrawPicture(picture, &itemRect);
		} else {
			mtemp = 320 / themap.iconsize;
			if (mtemp * themap.iconsize < 320) mtemp++;
			if (!indung) saveland(landlevel);
			else saveland(dunglevel);
			templong = themap.level;
			indung = themap.isdungeon;
			loadland(templong, 1);
			xy(1);
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			temprect.top = temprect.left = 0;
			temprect.right = temprect.bottom = themap.iconsize;

			if (!indung) {
				for (t = themap.starty; t < mtemp + themap.starty; t++) {
					for (tt = themap.startx; tt < themap.startx + mtemp; tt++) {
						fastplotmap(field[tt][t], temprect);
						OffsetRect(&temprect, themap.iconsize, 0);
					}
					OffsetRect(&temprect, -(themap.iconsize * mtemp), themap.iconsize);
				}
			} else {
				SetPort(look);
				ForeColor(blackColor);
				BackColor(whiteColor);
				editon = 1;
				centerpict();
				xy(1);
				editon = 0;
				SetPort(look);
				tag = 1;
			}

			for (t = 0; t < 10; t++) {
				if (themap.icon[t][0]) {
					mtemp = themap.icon[t][2];
					temprect.top = mtemp * themap.iconsize;
					temprect.bottom = temprect.top + themap.iconsize;
					mtemp = themap.icon[t][1];
					temprect.left = mtemp * themap.iconsize;
					temprect.right = temprect.left + themap.iconsize;
					iconhand = 0L;
					iconhand = GetCIcon(themap.icon[t][0]);
					if (iconhand) {
						PlotCIcon(&temprect, iconhand);
						DisposeCIcon(iconhand);
					}
				}
			}
		}

		point.h = partyx + lookx;
		point.v = partyy + looky;
		itemRect.left = themap.startx - 1;
		itemRect.top = themap.starty - 1;
		itemRect.right = itemRect.left + 320 / themap.iconsize + 1;
		itemRect.bottom = itemRect.top + 320 / themap.iconsize + 1;

		if (themap.isdungeon == tempisdung) {
			if (((themap.isdungeon) && (themap.level == dunglevel)) ||
			    ((!themap.isdungeon) && (themap.level == landlevel))) {
				if (PtInRect(point, &itemRect)) {
					icon.left = (point.h - themap.startx) * themap.iconsize - 20;
					icon.top = (point.v - themap.starty) * themap.iconsize - 24;
					icon.right = icon.left + 64;
					icon.bottom = icon.top + 64;
					ploticon3(138, icon);
				}
			}
		}

		show = GetNewDialog(169, 0L, (WindowPtr)-1L);
		SetPort(show);
		BackPixPat(gBackPat);
		TextFont(defaultfont);
		MoveWindow(show, GlobalLeft - 1, GlobalTop + 321, 0);
		ForeColor(yellowColor);
		gCurrent = show;
		ShowWindow(show);
		EraseRect(&thePort->portRect);
		TextMode(1);
		DrawDialog(show);
		DialogStr(2, themap.note);

		indung = tempisdung;
		if (!indung) loadland(landlevel, 1);
		else loadland(dunglevel, 1);

		flashmessage("Click Mouse", 350, 100, 0, 30005);
		xy(0);
		DisposeDialog(show);
	}
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	viewtype = oldview;
	if (indung && viewtype == 1) UpdateWindow(0);
	updatemain(0, -1);
}
