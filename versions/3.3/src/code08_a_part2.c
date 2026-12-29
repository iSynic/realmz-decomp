/*
 * Realmz 3.3 -- CODE 8 Part A2 (0xA0081744 .. 0xA0082DD7).
 *
 * partyselect.
 */

#define gStop _old_gStop
#define incombat _old_incombat
#define inspell _old_inspell
#define reply _old_reply
#include "realmz_globals.h"
#undef gStop
#undef incombat
#undef inspell
#undef reply

extern short gStop, incombat, inspell, reply;

extern pascal OSErr stub_GetFInfo(Str255 name, short vRefNum, FInfo *fndrInfo);
#define GetFInfo stub_GetFInfo
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *d, char *s, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern DialogPtr party;
extern long reclevel, maxlevel;
extern short howhard;
extern char speedmode;
extern float hardpercent;
extern PicHandle picLightGreen, picLightYellow;
extern RGBColor greycolor;
extern PixPatHandle gBackPat;
extern short GlobalLeft, GlobalTop;
extern GrafPtr thePort;
extern char demo;
extern char needdungeonupdate;
extern FInfo fileinfo;

extern void scratch(short err);
extern void sound(short id);
extern void loaditem(short id);
extern void getfilename(char *name);
extern void downbutton(short mode);
extern short doreg(void);
extern void pict(short id, Rect r);
extern void shortupdate(short mode);
extern void DialogNum(short item, short num);
extern void DialogNumLong(short item, long num);
extern void DialogStr(short item, Str255 str);
extern void flashmessage(Str255 msg, short x, short y, short dur, short snd);
extern void warn(short id);
extern void viewcharacter(short who, short mode);
extern void savecharacter(short who, short mode);
extern short GetDialogNum(short item);
extern void updatechar(short who, short mode);
extern short yesno(short id);
extern void ploticon3(short id, Rect r);
extern void addcharlist(char *name, short level);
extern void deletechar(char *name, short mode);
extern void setfiletype(char *path, char *type);
extern void saveprefs(void);

void partyselect(short mode);

/****************************** partyselect (CODE 8 + 0x1744, 5780B) *********************/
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
	SetCCursor(mouse);
	oldcharpick = newcharpick = index = filepick = totallevel = required = 0;
	needdungeonupdate = 1;
	party = GetNewDialog(145, 0L, (WindowPtr)-1L);
	if (!demo) sound(10004);
	MoveWindow(party, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(party);
	SetPort(party);
	BackPixPat(gBackPat);
	EraseRect(&thePort->portRect);

	/* Added in 3.3: ensure :Character Files:Data CD exists */
	if ((fp = fopen(":Character Files:Data CD", "rb")) == NULL) {
		if ((fp = fopen(":Character Files:Data CD", "wb")) == NULL) scratch(131);
		fclose(fp);
		setfiletype(":Character Files:Data CD", "CDat");
		flashmessage((StringPtr)"\pYour Data CD file may be damaged or missing. You need to IMPORT your PCs.", 15, 60, 0, 6000);
	}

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
	BackPixPat(gBackPat);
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
	/* Added in 3.3: item 60 button */
	GetDItem(party, 60, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	for (i = 80; i < 85; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		pict(179, itemRect);
	}
	/* Added in 3.3: speed/mode radio buttons 54..56 */
	for (i = 54; i < 57; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		pict(179, itemRect);
	}
update:
	SetPort(party);
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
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
	/* Added in 3.3: draw green indicator for speedmode */
	GetDItem(party, 55 + speedmode, &itemType, &itemHandle, &itemRect);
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
	if ((fp = fopen(":Character Files:Data CD", "rb")) == NULL) scratch(131);
	fseek(fp, index * 32, SEEK_SET);
	/* Changed in 3.3: 12 visible roster slots (items 2..13) */
	for (i = 2; i < 14; i++) {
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
			/* Added in 3.3: registration gate for difficulty > 83 */
			if (itemHit > 83) {
				if (!doreg()) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(103);
					goto update;
				}
			}
			sound(144);
			GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(picLightYellow, &itemRect);
			howhard = itemHit - 82;
			goto shortupdate;
		}
		/* Added in 3.3: speedmode radio group 54..56 */
		if (itemHit > 53 && itemHit < 57) {
			if (itemHit == 56 || itemHit == 54) {
				if (!doreg()) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(103);
					goto update;
				}
			}
			sound(144);
			GetDItem(party, 55 + speedmode, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(picLightYellow, &itemRect);
			speedmode = itemHit - 55;
			GetDItem(party, 55 + speedmode, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(picLightGreen, &itemRect);
			saveprefs();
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
		if (itemHit < 14) {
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
			charselectnew = 0;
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
					goto update;
				}
				fread(&characterl, sizeof(characterl), 1, fp);
				fclose(fp);
				if (characterl.level > 3 && !doreg()) {
					charnum--;
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(76);
					goto update;
				}
				c[charnum] = characterl;
				deletechar(c[charnum].name, 1);
				filepick = 0;
				GetDItem(party, charnum + 22, &itemType, &itemHandle, &itemRect);
				itemRect.left -= 10;
				pict(1, itemRect);
				updatechar(charnum, 5);
				ploticon3(130, buttonrect);
				if (c[charnum].stamina < 1 || c[charnum].condition[25]) killparty++;
				goto shortupdate;
			} else {
				ploticon3(130, buttonrect);
			}
		}
	}
}
