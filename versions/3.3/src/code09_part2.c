/*
 * Realmz 2.0.4 — CODE 9 part 2 (initscenario, shareware, showpartyinfo, warn).
 *
 * Split from code09_segment.c to stay safely under THINK C 5.0.1's 32 KB per-file limit.
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern Str255 versionstr;
extern short font2;
extern MenuHandle gMenu2216;
extern char flag_3343;
extern char map_e808[10], map_e812[10];
extern char lastspell[6][2];
extern long reclevel[5];
extern char quest[128];
extern char dotime_buf[0x28];
extern short leftshift, topshift;
extern short inspell204;
extern DialogPtr about_dlg, dummy_dlg;
extern Rect icon;
extern RGBColor greencolor;
extern PicHandle picLightYellow;
extern char seen[2][90];
extern char flag_3c71, flag_07c1, flag_07cc, var_51a8, flag_67d2;
extern short var_56a6[2], var_3b48;
extern long regnum, regserial;
extern char regname_buf[40];
extern FILE *reg_fp;
extern PixPatHandle backpat;
extern short spell_caste_idx, spell_lvl_idx, spell_num_idx;
extern PicHandle picLightYellow2;

extern short Rand(short max);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern short getselection(short id);
extern void textbox(short a, short b, short c, short d, Rect r);
extern void ploticon2(short id);
extern void stub_seg15_286(short vref, char *volname, short *vref2, long *freebytes);
extern void stub_seg11_175(short code);
extern short checkscenarios(void);
extern void loadspell(short id);
extern short item_icon_lookup(short iconid, short ident);
extern void stub_seg14_262(void);
extern void stub_seg14_263(void);
extern void stub_seg14_264(void);
extern short stub_seg14_265(short mode);
extern void stub_seg14_266(void);
extern void stub_seg02_015(long val);
extern void seg09_2396(short id);
extern void warn(short str);
extern void scratch(short code);
extern void loadpixmap(void);
extern void getfilename(char *name);
extern void stub_seg15_048(short v);
extern void loadland(long lvl, short mode);
extern void sound(short id);
extern void saveback(void);
extern void setfiletype(char *name, char *type);
extern void ploticon3(short id, Rect r);
extern void delay(short ticks);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void reg_helper_seg07(short mode);
extern void updatemain(short a, short b);
extern void loaditem(short id);
extern short getitemstr(short id);
extern short removeitem(short who, short slot, short a, short b);
extern short wear(short who, short slot, short mode);
extern void updatecharshort(short who, short mode);
extern void stub_2aa(short who);
extern void stub_0aa(short who);
extern void stub_seg05_061(void);
extern void stub_seg11_197(long val);

void initscenario(void);
void shareware(void);
short showpartyinfo();
void iteminfo(short id, short ident, short charge, short flag);
void warn(short str);

/****************************** initscenario (CODE 9 + 0x1166, 2492B) ************************/
/* Stages fresh scenario map/shop/treasure/encounter files into :Current: and resets state */
void initscenario(void)
{
	FILE *fp1 = NULL, *fp2 = NULL, *fp3 = NULL, *fp4 = NULL;

	DrawDialog(background);
	gCurrent = background;
	SetPort(background);
	TextFont(font2);
	TextSize(32);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "\pBuilding.....Please wait.");
	EnableItem(gSpellMenu, 0);
	EnableItem(gMenu2216, 0);
	DisableItem(gMenu2216, 5);
	/* Added in 3.3: clear 90x90 seen fog-of-war map and check free disk space */
	for (t = 0; t < 90; t++) {
		for (tt = 0; tt < 90; tt++) seen[t][tt] = 0;
	}
	flag_3c71 = 0;
	stub_seg15_286(0, (char *)tempstr, &temp, &templong);
	if (templong < 512000L) flag_3c71 = 1;
	flag_3343 = 0;
	nummon = 0;
	for (t = 0; t < 10; t++) {
		partycondition[t] = 0;
		map_e808[t] = 0;
		map_e812[t] = 0;
	}
	map_e808[0] = 1;
	var_3b48 = 1;
	seg09_2396(0);
	loadpixmap();

	if ((fp1 = fopen(":Current:DN", "w+b")) == NULL) stub_seg11_175(156);
	fclose(fp1);
	if ((fp1 = fopen(":Current:WN", "w+b")) == NULL) scratch(157);
	fclose(fp1);

	/* Merge scenario land (DD+LD+RD -> CL, plus 90x90 seen map) and dungeon (DDD+DL+RDD -> CD) */
	if ((fp2 = fopen(":Current:CL", "w+b")) == NULL) scratch(158);
	getfilename("Data DD");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(159);
	getfilename("Data LD");
	if ((fp3 = fopen(filename, "rb")) == NULL) scratch(160);
	getfilename("Data RD");
	if ((fp4 = fopen(filename, "rb")) == NULL) scratch(161);
	while (fread(&door, 4000, 1, fp1) == 1) {
		fread(&field, 0x3F48, 1, fp3);
		fread(&randlevel, sizeof(randlevel), 1, fp4);
		if (!fwrite(&door, 4000, 1, fp2)) scratch(162);
		if (!fwrite(&field, 0x3F48, 1, fp2)) scratch(163);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp2)) scratch(164);
		if (!fwrite(seen, 0x1FA4, 1, fp2)) scratch(164);
	}
	fclose(fp1);
	fclose(fp3);
	fclose(fp4);
	fclose(fp2);

	if ((fp2 = fopen(":Current:CD", "w+b")) == NULL) scratch(165);
	getfilename("Data DDD");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(166);
	getfilename("Data DL");
	if ((fp3 = fopen(filename, "rb")) == NULL) scratch(167);
	getfilename("Data RDD");
	if ((fp4 = fopen(filename, "rb")) == NULL) scratch(168);
	while (fread(&door, 4000, 1, fp1) == 1) {
		fread(&field, 0x3F48, 1, fp3);
		fread(&randlevel, sizeof(randlevel), 1, fp4);
		if (!fwrite(&door, 4000, 1, fp2)) scratch(169);
		if (!fwrite(&field, 0x3F48, 1, fp2)) scratch(170);
		if (!fwrite(&randlevel, sizeof(randlevel), 1, fp2)) scratch(171);
	}
	fclose(fp1);
	fclose(fp3);
	fclose(fp4);
	fclose(fp2);

	/* Copy scenario shops (SD->CS), treasure (TD2->CT), timed enc (TD3->CTD3), enc (ED/ED2) */
	getfilename("Data SD");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(172);
	if ((fp2 = fopen(":Current:CS", "w+b")) == NULL) scratch(173);
	while (fread(&logdata, 3002, 1, fp1) == 1) {
		if (!fwrite(&logdata, 3002, 1, fp2)) scratch(174);
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data TD2");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(175);
	if ((fp2 = fopen(":Current:CT", "w+b")) == NULL) scratch(176);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp1) == 1) {
		if (!fwrite(&treasure_buf, sizeof(treasure_buf), 1, fp2)) scratch(177);
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data TD3");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(178);
	if ((fp2 = fopen(":Current:CTD3", "w+b")) == NULL) scratch(179);
	while (fread(&dotime_buf, sizeof(dotime_buf), 1, fp1) == 1) {
		if (!fwrite(&dotime_buf, sizeof(dotime_buf), 1, fp2)) scratch(180);
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data ED");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(181);
	if ((fp2 = fopen(":Current:CE", "w+b")) == NULL) scratch(182);
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp1) == 1) {
		for (tt = 0; tt < 4; tt++) {
			GetIndString((unsigned char *)str_buf[tt], 3, 1);
			fread(str_buf[tt], 80, 1, fp1);
		}
		if (!fwrite(&enc_buf, sizeof(enc_buf), 1, fp2)) scratch(183);
		for (tt = 0; tt < 4; tt++) {
			if (!fwrite(str_buf[tt], 80, 1, fp2)) scratch(184);
		}
	}
	fclose(fp1);
	fclose(fp2);

	getfilename("Data ED2");
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(185);
	if ((fp2 = fopen(":Current:CE2", "w+b")) == NULL) scratch(186);
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp1)) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp1);
		if (!fwrite(&enc2_buf, sizeof(enc2_buf), 1, fp2)) scratch(187);
		for (t = 0; t < 9; t++) {
			if (!fwrite(str_buf[t], 40, 1, fp2)) scratch(188);
		}
	}
	fclose(fp1);
	fclose(fp2);

	for (t = 0; t < 6; t++) {
		lastspell[t][0] = 0;
		lastspell[t][1] = 0;
		c[t].inbattle = 1;
	}
	flag_3c71 = 0;

	/* Read scenario header (reclevel[5]), initialize quest flags, and load starting land */
	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	if ((fp1 = fopen(filename, "rb")) == NULL) scratch(189);
	fread(reclevel, 4, 5, fp1);
	fclose(fp1);

	for (t = 0; t < 128; t++) {
		if (t <= templong) quest[t] = 0;
		else quest[t] = -1;
	}
	quest[0] = -1;
	stub_seg15_048(currentscenario);
	fat = 4;
	flag_07cc = 1;
	flag_07c1 = 1;
	campavail = 1;
	var_56a6[0] = 0;
	indung = 0;
	editon = 0;
	killparty = 0;
	incombat = 0;
	incamp = 0;
	inspell204 = 0;
	logloaded = 0;
	canshop = 0;
	looky = 0;
	var_51a8 = 0;
	lookx = 0;
	loadland(landlevel, 1);
	BackColor(blackColor);
	ForeColor(yellowColor);
	DialogStr(2, "\p");
	BackColor(whiteColor);
	ForeColor(blackColor);
}

/****************************** shareware (CODE 9 + 0x2250, 1546B) ***************************/
/* Displays registration/about dialog (DLOG 166); Changed in 3.3 to use seg14 reg helpers. */
void shareware(void)
{
	GrafPtr oldport;
	long num = 0;

	for (;;) {
		sound(10107);
		GetPort(&oldport);
		if (look) saveback();
		stub_seg14_264();
		stub_seg14_266();
		NumToString(regserial, tempstr);
		if (BitTst(&regnum, 8)) {
			ParamText(tempstr, "\pUnregistered Copy", versionstr, "\p");
		} else {
			ParamText(tempstr, (StringPtr)regname_buf, versionstr, "\p");
		}

		about_dlg = GetNewDialog(166, 0L, (WindowPtr)-1L);
		SetPort(about_dlg);
		BackPixPat(backpat);
		TextFont(font);
		ForeColor(yellowColor);
		MoveWindow(about_dlg, leftshift, topshift + 20, 0);
		ShowWindow(about_dlg);
		EraseRect(&thePort->portRect);
		DrawDialog(about_dlg);
		GetDItem(about_dlg, 3, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		gCurrent = about_dlg;
		ploticon3(732, itemRect);
		sound(30000);
		delay(20);
		sound(10141);
		BeginUpdate(about_dlg);
		EndUpdate(about_dlg);
		FlushEvents(everyEvent, 0);

		for (;;) {
			SystemTask();
			GetNextEvent(everyEvent, &gTheEvent);
			if (IsDialogEvent(&gTheEvent)) {
				if (BitAnd(gTheEvent.message, 0xFF) == 13) {
					FlushEvents(everyEvent, 0);
					itemHit = 0;
					gTheEvent.what = 0;
					gTheEvent.message = 0;
					gTheEvent.when = 0;
				}
				t = DialogSelect(&gTheEvent, &dummy_dlg, &itemHit);
				if (itemHit == 13) {
					stub_seg14_262();
					itemHit = 0;
					DisposDialog(about_dlg);
					about_dlg = 0L;
					goto restart;
				}
				if (itemHit == 11) {
					GetDItem(about_dlg, 16, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					StringToNum(tempstr, &num);
					if (StringWidth(tempstr) != 0) break;
				}
				if (itemHit == 12) goto done;
			}
		}

		if (num == 911) {
			flashmessage((char *)"\pEnter the SERIAL NUMBER, (Not registration code) of your old copy.", 40, 30, -1, 0);
			stub_seg05_061();
			flashmessage("", 40, 30, -1, 0);
			StringToNum((StringPtr)demodata, &templong);
			stub_seg02_015(templong);
			if (!BitTst(&templong, 8)) {
				warn(77);
				DisposDialog(about_dlg);
				about_dlg = 0L;
				continue;
			}
			FlushEvents(everyEvent, 0);
			GetNextEvent(everyEvent, &gTheEvent);
			regnum = templong;
			BitSet(&regnum, 8);
			regserial = templong;
			stub_seg14_263();
			if ((reg_fp = fopen((char *)tempstr, "w+b")) != NULL) {
				fwrite(&regserial, 4, 1, reg_fp);
				fclose(reg_fp);
			}
			stub_seg14_264();
			stub_seg14_266();
			flashmessage((char *)"\pResetting this copy to the old serial number.  You may now register with your old registration code.", 40, 30, 0, 0);
			flashmessage((char *)"\pYou will now have to run Realmz again.", 40, 30, 0, 0);
			exit(0);
		} else if (num == 123) {
			flashmessage((char *)"\pEnter the code you got from Fantasoft.", 40, 30, -1, 0);
			stub_seg05_061();
			flashmessage("", 40, 30, -1, 0);
			StringToNum((StringPtr)demodata, &templong);
			if (regserial / 666 == templong) {
				stub_seg14_265(5);
				flashmessage((char *)"\pStay Honest.", 40, 30, 60, 0);
			}
			exit(0);
		}

		reg_helper_seg07(1);
		templong = (regserial / 24 + 24) * 15 - 256;
		if (num == templong) {
			FlushEvents(everyEvent, 0);
			GetNextEvent(everyEvent, &gTheEvent);
			if (stub_seg14_265(1)) {
				if (BitAnd(gTheEvent.modifiers, alphaLock)) stub_seg14_265(2);
				else stub_seg11_175(6);
			}
			BitClr(&regnum, 8);
			checkscenarios();
			stub_seg14_264();
			rename(":Data Files:CU", ":Data Files:CL");
			flashmessage((char *)"\pCopy down your Serial Number and Registration Code.  You will need them to re-register future versions.", 150, 50, 0, 1101);
			flashmessage((char *)"\pWe are really serious. You will NEED those codes. Copy them down and put them under your pillow.", 150, 50, 0, 10141);
			break;
		} else {
			GetIndString(tempstr, 3, 1);
			GetIndString(tempstr, 6002, 2);
			flashmessage((char *)tempstr, 150, 50, 400, 6000);
			DisposDialog(about_dlg);
			about_dlg = 0L;
		}
restart:;
	}

done:
	SetPort(oldport);
	if (!look) {
		SetPort(background);
		BackColor(blackColor);
		gCurrent = background;
		DialogStr(2, "\p");
		DialogStr(3, "\p");
		DisposDialog(about_dlg);
		about_dlg = 0L;
		DrawDialog(background);
	} else {
		DisposDialog(about_dlg);
		about_dlg = 0L;
		if (!incombat) updatemain(1, 1);
	}
	FlushEvents(everyEvent, 0);
}

/****************************** showpartyinfo (CODE 9 + 0x2832, 956B) ************************/
/* Popup menu (MENU 131) showing conditions (0), inventory (1), or special abilities (2) */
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
	char buf[50];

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
						getselection(item.itemid);
						if ((!item.pad1a[3]) || (c[tt].items[t].equip)) {
							GetIndString(tempstr, tempselection + c[tt].items[t].ident, item.itemid - tempselection + 1);
						} else {
							GetIndString(tempstr, tempselection + c[tt].items[t].ident, item.pad1a[3]);
						}
						AppendMenu(menu, tempstr);
						if (c[tt].items[t].equip) SetItemMark(menu, count, 19);
					}
				}
				break;
			case 2:
				for (t = 0; t < 12; t++) {
					if (c[tt].special[t]) {
						strcpy(buf, "");
						count++;
						if (c[tt].special[t] > 0) strcpy(buf, "+ ");
						else strcpy(buf, "- ");
						NumToString(c[tt].special[t], tempstr);
						PtoCstr(tempstr);
						strcat(buf, (char *)tempstr);
						GetIndString(tempstr, 132, t + 1);
						PtoCstr(tempstr);
						strcat(buf, (char *)tempstr);
						CtoPstr(buf);
						AppendMenu(menu, (StringPtr)buf);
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
	if ((mode == 1) && (count > 1) && (single)) {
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

/***************************** iteminfo (CODE 9 + 0x35C2, 1290B) ****************************/
/* Show item properties, bonuses, and class/race restrictions in DLOG 149. */
/* Changed in 3.3: moved from CODE 6; adds BackPixPat, spell/special-ability display, icon lookup. */
void iteminfo(short id, short ident, short charge, short flag)
{
	DialogPtr info;
	char buf[256];

	loaditem(id);

	info = GetNewDialog(149, 0L, (WindowPtr)-1L);
	SetPort(info);
	gCurrent = info;
	ForeColor(yellowColor);

	GetDItem(info, 2, &itemType, &itemHandle, &icon);
	MoveWindow(info, leftshift + 285, topshift, 0);
	ShowWindow(info);
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);
	DrawDialog(info);

	if (item.pad1a[3] && !flag) {
		textbox(getselection(item.itemid) + (2 * ident), item.pad1a[3], 0, 1, icon);
	} else {
		getselection(item.itemid);
		textbox(tempselection + (2 * ident), item.itemid - tempselection + 1, 0, 1, icon);
	}

	RGBForeColor(&greencolor);
	DialogNum(16, item.pad1a[0] + item.pad60[0] * charge);
	if (item.nohands) DialogNum(19, item.nohands);

	RGBForeColor(&cyancolor);
	if (item.caste[9]) DialogNum(5, item.caste[9]);
	if (item.caste[10]) DialogNum(6, item.caste[10]);

	if (ident && !item.pad1a[3]) {
		ForeColor(yellowColor);
		if (item.sp1 > 19) {
			GetIndString(tempstr, 136, item.sp1 - 19);
			DialogStr(23, tempstr);
		}
		if (item.sp1 < 9) {
			loadspell(item.pad60[1]);
			GetIndString(tempstr, (spell_caste_idx + 1) * 1000 + spell_lvl_idx, spell_num_idx + 1);
			DialogStr(23, tempstr);
		}
		if (item.pad60[2] < 0) {
			strcpy(buf, "");
			if (item.pad60[4] > 0) strcpy(buf, "+ ");
			else strcpy(buf, "- ");
			NumToString(item.pad60[4], tempstr);
			PtoCstr(tempstr);
			strcat(buf, (char *)tempstr);
			GetIndString(tempstr, 132, abs(item.pad60[2]));
			PtoCstr(tempstr);
			strcat(buf, (char *)tempstr);
			CtoPstr(buf);
			DialogStr(23, (StringPtr)buf);
		}
		RGBForeColor(&greencolor);
		if (item.st) DialogNum(14, item.st);
		if (item.lu) DialogNum(15, item.lu);
		if (item.ac) DialogNum(17, item.ac);
		if (item.movement) DialogNum(18, item.movement);
		if (item.magres) DialogNum(20, item.magres);
		if (item.spellpoints) DialogNum(21, item.spellpoints);
		if (item.damage) DialogNum(13, item.damage);

		RGBForeColor(&cyancolor);
		if (item.caste[14]) DialogNum(11, item.caste[14]);
		if (item.caste[15]) DialogNum(12, item.caste[15]);
		if (item.caste[16]) DialogNum(10, item.caste[16]);
		if (item.caste[11]) DialogNum(7, item.caste[11]);
		if (item.caste[12]) DialogNum(8, item.caste[12]);
		if (item.caste[13]) DialogNum(9, item.caste[13]);

		GetDItem(info, 26, &itemType, &itemHandle, &icon);
		if (item.pad1a[1] < 0) DrawPicture(picLightYellow2, &icon);
	}

	for (t = 27; t < 44; t++) {
		GetDItem(info, t, &itemType, &itemHandle, &icon);
		if (item.race[t - 26] == 0) DrawPicture(picLightYellow, &icon);
	}

	GetDItem(info, 4, &itemType, &itemHandle, &icon);
	ploticon2(item_icon_lookup(item.icon, ident));

	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (gTheEvent.what == mouseDown || gTheEvent.what == keyDown) break;
	}
	DisposDialog(info);
	FlushEvents(everyEvent, 0);
}

/****************************** warn (CODE 9 + 0x3856, 626B) *********************************/
/* Saves screen rect into gbuff2, shows modal warning DLOG 140 (STR# 3), and restores screen */
void warn(short str)
{
	FILE *fp = NULL;
	RGBColor fore, back;
	GrafPtr oldport;
	Rect blit, itemRect;
	DialogPtr warning;

	GetPort(&oldport);
	GetForeColor(&fore);
	GetBackColor(&back);
	SetCCursor(sword);
	blit.top = 0;
	blit.bottom = 62;
	blit.left = 0;
	blit.right = 261;
	itemRect.top = 40;
	itemRect.left = 30;
	itemRect.right = 291;
	itemRect.bottom = 102;
	OffsetRect(&itemRect, leftshift, topshift);
	if (look) SetPort(mainwin);
	if (inswap) SetPort(gswap);
	else if (inbooty) SetPort(bootywindow);
	else if (initems) SetPort(itemswindow);
	else if (inshop) SetPort(gshop);
	else if (intemple) SetPort(templewindow);
	else if (spellwindow) SetPort(spellwindow);
	else if (inscroll) SetPort(scroll);
	else if (background) SetPort(background);
	else if (about_dlg) SetPort(about_dlg);
	else if (mainwin) SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&screenBits, *gbuff2, &itemRect, &blit, 0, 0L);
	GetIndString(tempstr, 3, abs(str));
	ParamText(tempstr, "\p", "\p", "\p");
	warning = GetNewDialog(140, 0L, (WindowPtr)-1L);
	SetPort(warning);
	BackPixPat(backpat);
	TextFont(font);
	SetCCursor(mouse);
	ForeColor(yellowColor);
	MoveWindow(warning, leftshift + 31, topshift + 41, 0);
	ShowWindow(warning);
	EraseRect(&thePort->portRect);
	DrawDialog(warning);
	sound(6000);
	delay(10);
	FlushEvents(everyEvent, 0);
	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if ((gTheEvent.what == mouseDown) || (gTheEvent.what == keyDown)) break;
	}
	DisposDialog(warning);
	SetCCursor(sword);
	itemHit = inspell204 = flag_67d2 = 0;
	ForeColor(blackColor);
	BackColor(whiteColor);
	SetPort(oldport);
	CopyBits(*gbuff2, &screenBits, &blit, &itemRect, 0, 0L);
	RGBBackColor(&back);
	RGBForeColor(&fore);
	FlushEvents(everyEvent, 0);
}
