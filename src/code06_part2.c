/*
 * Realmz 1.2.2 — CODE 06 (0xA0060000, 10,342 bytes) decompilation target.
 *
 * Compiled into CODE 2 using THINK C 5.0.1 (--multi-segment with ANSI + code06_stubs.c in CODE 3).
 */

#include "realmz_globals.h"

extern void getfilename(char *name);
extern void scratch(void);
extern void setftype(char *fname, char *ftype);
extern void stub_seg11_017(void);
extern void stub_seg15_030(short val);
extern void fastplot(short tile, Rect r, short a, short b);
extern void ploticon3(short id, Rect r);
extern void in_func(void);
extern void saveland(long lvl);
extern void xy(short mode);
extern void centerpict(void);
extern void showdialogtext(short itemno, char *txt);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatemain(short a, short b);
extern void center(short mon);
extern void updatelight(short mon, short flag);
extern void showresults(short mon, short code);
extern void bodyground(short mon, short flag);
extern void bodyfield(short mon);
extern void sound(short id);
extern void updatecharshort(short mon, short flag);
extern void delay(short t);
extern void updatecontrols(void);
extern void partyloss(void);
extern void spelleffect(short mon);
extern short Rand(short n);
extern short stub_seg07_132(short a, short b);
extern void addspells(short caste, short level);
extern void DialogStr(short item, char *str);
extern void DialogNum(short item, short val);
extern void updatespec(short caste, short mode);
extern void viewcharacter(short who);
extern void warn(short id);
extern void castspell(void);
extern void dropitem(short who, short id, short slot, short mode);
extern short fileprep(short mode);
extern short checkdemo(void);
extern short checksave(char *s, short mode);
extern void stub_seg09_175(short v);
extern void stub_seg15_048(short v);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
extern pascal void _GetIndString(StringPtr theString, short strListID, short index);
#define GetIndString _GetIndString

short killbody();
short levelup();
void savelog();
void loadlog(short id);
short loadsavedgame(void);
void loaditem(short id);
void loadland();
void loadpixmap(short id);
void loadspell2(short id);
void loadspell();
void makescroll(void);
/****************************** loaditem (CODE 06 + 0x170C, 120B) ****************************/
/* Load 100-byte ItemRecord `id` from scenario Data I1 into global `item`. */
void loaditem(short id)
{
	FILE *fp;

	id = abs(id);
	getfilename("Data I1");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, id * (long)sizeof(item), SEEK_SET);
	if (!fread(&item, sizeof(item), 1, fp)) scratch();
	fclose(fp);
}

/****************************** loadland (CODE 06 + 0x1784, 212B) ****************************/
/* Load land (:Data Files:CL) or dungeon (:Data Files:CD) level `id` and optional tileset. */
void loadland(id, mode)
long id;
Boolean mode;
{
	FILE *fp;

	if (indung) {
		if ((fp = fopen(":Data Files:CD", "rb")) == NULL) scratch();
	} else {
		if ((fp = fopen(":Data Files:CL", "rb")) == NULL) scratch();
	}
	fseek(fp, id * (sizeof(door) + sizeof(field) + sizeof(randlevel)), SEEK_SET);
	fread(door, sizeof(door), 1, fp);
	fread(&field, sizeof(field), 1, fp);
	fread(&randlevel, sizeof(randlevel), 1, fp);
	fclose(fp);
	if (mode) {
		if (!indung) loadpixmap(randlevel.landlook);
		else loadpixmap(1);
	}
}

/****************************** loadpixmap (CODE 06 + 0x1858, 282B) **************************/
/* Load 200KB tile atlas (:Data Files:Data P0..P3) into gthePixels and metadata from Data P BD. */
void loadpixmap(short id)
{
	FILE *fp;

	if (lastpix == id) return;
	switch (id) {
		case 0:
			if ((fp = fopen(":Data Files:Data P0", "rb")) == NULL) scratch();
			break;
		case 1:
			if ((fp = fopen(":Data Files:Data P1", "rb")) == NULL) scratch();
			break;
		case 2:
			if ((fp = fopen(":Data Files:Data P2", "rb")) == NULL) scratch();
			break;
		case 3:
			if ((fp = fopen(":Data Files:Data P3", "rb")) == NULL) scratch();
			break;
	}
	fread((**gthePixels).baseAddr, 0x32000L, 1, fp);
	fclose(fp);
	lastpix = id;
	if ((fp = fopen(":Data Files:Data P BD", "rb")) == NULL) scratch();
	fseek(fp, id * (long)sizeof(mapstats), SEEK_SET);
	fread(&mapstats, sizeof(mapstats), 1, fp);
	fclose(fp);
}

/****************************** loadspell2 (CODE 06 + 0x1972, 202B) **************************/
/* Decode packed spell code (CCLLNN) and read 30-byte spellinfo from scenario Data S. */
void loadspell2(short id)
{
	FILE *fp;

	castcaste = id / 1000;
	id -= 1000 * castcaste;
	castcaste--;
	castlevel = id / 100;
	id -= 100 * castlevel;
	castlevel--;
	castnum = id - 1;

	getfilename("Data S");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, (castcaste * 105 + castlevel * 15 + castnum) * (long)sizeof(spellinfo), SEEK_SET);
	fread(&spellinfo, sizeof(spellinfo), 1, fp);
	fclose(fp);
}

/****************************** loadspell (CODE 06 + 0x1A3C, 122B) ***************************/
/* Load 30-byte spellinfo by (caste, level, num) from scenario Data S. */
void loadspell(ccaste, clevel, cnum)
char ccaste, clevel, cnum;
{
	FILE *fp;

	getfilename("Data S");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, (ccaste * 105 + clevel * 15 + cnum) * (long)sizeof(spellinfo), SEEK_SET);
	fread(&spellinfo, sizeof(spellinfo), 1, fp);
	fclose(fp);
}

/****************************** makescroll (CODE 06 + 0x1AB6, 2028B) *************************/
/* Interactive scroll-scribing dialog (DLOG 155): displays 5 scrollcase slots & parchment (ID 806). */
void makescroll(void)
{
	GrafPtr oldport;
	char numparch;
	Boolean free;

	scribing = inscroll = 1;
	sound(647);
	in_func();
	GetPort(&oldport);
	scroll = GetNewDialog(155, 0L, (WindowPtr)-1L);

bustout:
	gCurrent = scroll;
	gStop = numparch = 0;
	SetCCursor(sword);
	SetPort(scroll);
	TextFont(font);
	TextSize(16);
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	DialogStr(26, "");
	ploticon3(c[charselectnew].portrait, itemRect);
	CtoPstr(c[charselectnew].name);
	DialogStr(27, c[charselectnew].name);
	PtoCstr((StringPtr)c[charselectnew].name);

	iconhand = 0L;
	for (t = 0; t < 5; t++) {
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
	if (numparch > 7) numparch = 7;
	if (numparch) iconhand = GetCIcon(167 + numparch);
	else iconhand = GetCIcon(176);
	GetDItem(scroll, 14, &itemType, &itemHandle, &itemRect);
	if (iconhand) {
		PlotCIcon(&itemRect, iconhand);
		DisposCIcon(iconhand);
	}

	while (!gQuit) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(scroll, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit == 12 || itemHit == 1) {
			ploticon3(129, buttonrect);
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
			goto bustout;
		}
		if (itemHit == 19) {
			ploticon3(129, buttonrect);
			viewcharacter(charselectnew);
			needupdate = 1;
			updatemain(0, -1);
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
				goto bustout;
			}
			ploticon3(129, buttonrect);
			scribing = 2;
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
	sound(647);
	DisposDialog(scroll);
	inscroll = 0;
	inspell = 0;
	scribing = 0;
	updatemain(1, -1);
	scroll = 0L;
	SetPort(oldport);
}

/****************************** fastplotmap (CODE 06 + 0x22A2, 274B) *************************/
/* Blit 32x32 terrain tile `id` from gthePixels into `destrect` (negative id = overlay cicn). */
void fastplotmap(short id, Rect destrect)
{
	FILE *fp;
	short unused;

	if (id < 0) {
		if (id < -999) id += 1000;
		if (id < -999) id += 1000;
		if (id < -999) id += 1000;
		fastplot(155, destrect, 0, 0);
		ploticon3(id, destrect);
		return;
	}
	if (id > 999) {
		BitClr(&id, 1);
		if (id > 999) id -= 1000;
		if (id > 999) id -= 1000;
		if (id > 999) id -= 1000;
	}
	tempid = (id - 1) / 20;
	temp = id - (tempid * 20) - 1;
	itemRect.top = 32 * tempid;
	itemRect.left = 32 * temp;
	itemRect.right = itemRect.left + 32;
	itemRect.bottom = itemRect.top + 32;
	CopyBits((BitMap *)*gthePixels, &look->portBits, &itemRect, &destrect, 0, 0L);
}

/****************************** showmap (CODE 06 + 0x23B4, 1084B) ****************************/
/* Render overview map dialog for `mapnumber` using Data M / Data MD metadata. */
void showmap(short mapnumber)
{
	FILE *fp;
	PicHandle picture;
	DialogPtr show;
	Boolean tag;
	Rect temprect;
	short t, tt, mtemp;
	char tempisdung;

	tag = 0;
	tempisdung = indung;

	in_func();
	getfilename("Data MD2");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, mapnumber * (long)sizeof(themap), SEEK_SET);
	fread(&themap, sizeof(themap), 1, fp);
	fclose(fp);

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
		saveland(landlevel);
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
				OffsetRect(&temprect, -320, themap.iconsize);
			}
		} else {
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			editon = 1;
			centerpict();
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
		if (PtInRect(point, &itemRect) && themap.show) {
			icon.left = (point.h - themap.startx) * themap.iconsize - 20;
			icon.top = (point.v - themap.starty) * themap.iconsize - 24;
			icon.right = icon.left + 64;
			icon.bottom = icon.top + 64;
			ploticon3(138, icon);
		}
	}

	show = GetNewDialog(165, 0L, (WindowPtr)-1L);
	SetPort(show);
	DrawDialog(show);
	ForeColor(yellowColor);
	gCurrent = show;
	showdialogtext(2, themap.note);

	indung = tempisdung;
	if (!indung) loadland(landlevel, 1);
	else loadland(dunglevel, 1);

	flashmessage("Click Mouse", 350, 100, 0, 30005);
	xy(0);
	DisposeDialog(show);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);
	updatemain(0, -1);
}

/****************************** setspellsmenu (CODE 06 + 0x27F0, 118B) ***********************/
/* Enable/disable Spell menu items based on active party members' spellcasting castes. */
void setspellsmenu(void)
{
	short t, dummy, dummy2;

	for (t = 1; t < 20; t++) {
		if (haveitem[t]) GetIndString(tempstr, -102, t);
		else GetIndString(tempstr, -101, t);
		SetItem(gSpellMenu, t + 2, tempstr);
		DisableItem(gSpellMenu, t + 2);
		if (haveitem[t]) EnableItem(gSpellMenu, t + 2);
	}
}
