/*
 * Realmz 2.0.4 — CODE 5 Unit B, Part 2 (0xA00535F8..0xA0055448, 4 functions).
 *
 * Menu bar dispatcher (HandleMenuChoice), character heal helper (heal),
 * combat icon picker (iconselect), and viewport bounds check (inwindow).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern long menuChoice;
extern short theMenu, theItem;
extern MenuHandle gApple, gFile, gParty, gBeast, gSpeed, gSound, gScenario, gMusic;
extern short oldspeed, volume, resetvolume, musicvol;
extern short lastshown;
extern short midi_vol[32];
extern char music_off, music_on;
extern short track_disable[10];
extern short journal_idx;
extern char journal_seen[3000];
extern char flag_5197;
typedef struct {
	char pad0[3];
	unsigned char pict;
	char pad1[206];
} CustomMon33;
extern CustomMon33 custom_mon[2];
extern short incombat204, inspell204, gStop204, reply204;
extern char reducesound, needdungeonupdate, revertgame, viewtype;
extern char journalindex2;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern char pref[40];
extern long freemem;
extern DialogPtr info2;
extern char innotes;
extern long floorx204, floory204;
extern char lastspell[6][2];
extern PicHandle pic203;
extern WindowPtr screen;

typedef struct {
	Str255 string;         /* +0x00 .. +0xFF */
	long id;               /* +0x100 .. +0x103 */
	Boolean isdung;        /* +0x104 */
	unsigned char wasdark; /* +0x105 */
	short x;               /* +0x106 */
	short y;               /* +0x108 */
	short level;           /* +0x10A */
} NoteRecord204;           /* 0x10C = 268 bytes */

extern NoteRecord204 note204;

typedef struct {
	short sec, min, hour, mday, mon, year, wday, yday, isdst;
} Tyme204;
extern Tyme204 tyme204;

extern void sound(short id);
extern void pict(short id, Rect r);
extern void delay(short ticks);
extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void loadland(long lvl, short mode);
extern void loaddark(short lvl);
extern void updatetorch(void);
extern void timeclick(short a, short b);
extern short selectscenario(char *name, short mode);
extern void setupnewgame(void);
extern short doreg(void);
extern void scratch(short code);
extern void updatecharshort(short who, short mode);
extern void updatecontrols(void);
extern void updatemain(short a, short b);
extern void UpdateWindow(short flag);
extern void centerpict(void);
extern void centerstage(short a);
extern void centerfield(short fx, short fy);
extern void combatupdate2(short who);
extern void drawline(void);
extern void in_func(void);
extern void out_func(void);
extern void preference(void);
extern void saveland(long lvl);
extern void savegame(short mode);
extern short loadsavedgame(void);
extern void savecharacter(short who, short mode);
extern void quitrealmz(void);
extern void order(void);
extern void modify(short mode);
extern void CharacterGen(void);
extern void partyselect(short mode);
extern void beast(short id, short mode, short pict_id);
extern void aboutrealmz(void);
extern void register_dlg(void);
extern void show_help(short id, short a, short b);
extern void saveprefs(void);
extern short inrange(short val, short lo, short hi);
extern void set_sound_vol(short vol);
extern void stop_music(short a, short b);
extern void music_init(void);
extern void music_start(void);
extern void music_play(void);
extern void makepath(char *name);
extern short GetDialogNum(short item);
extern void showmap(short id);
extern void mainscreeninit(short a);
extern void partyloss(short mode);
extern void killbody(short who, short mode);
extern void spelleffect(short who);
extern short question(short id);
extern void warn(short id);

extern char gotword[256];
extern PicHandle on, non, gen;
extern PixPatHandle greyPat;
extern char partyicon;

/******************************** getword (CODE 05 + 0x328C, 224B) ***********/
/* Prompt player for a keyword in DLOG 157 and store Pascal string in gotword. */
void getword(void)
{
	DialogPtr win;
	CCrsrHandle edit;

	edit = GetCCursor(155);
	SetCCursor(edit);
	DisposCCursor(edit);

	win = GetNewDialog(157, 0L, (WindowPtr)-1L);
	SetPort(win);
	BackPixPat(greyPat);
	TextFont(defaultfont);
	TextSize(18);
	ForeColor(yellowColor);
	MoveWindow(win, GlobalLeft + 30, GlobalTop + 110, FALSE);
	ShowWindow(win);
	EraseRect(&thePort->portRect);

	do {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
	} while (itemHit != 4);

	GetDItem(win, 4, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);
	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, (unsigned char *)gotword);
	DisposDialog(win);
	SetCCursor(sword);
}

/***************************** Gender (CODE 05 + 0x336C, 652B) ***************/
/* Character generation gender picker dialog (DLOG 133). */
void Gender(void)
{
	short oldhit;

	oldhit = 2;
	gGeneration = GetNewDialog(133, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	BackPixPat(greyPat);
	TextSize(22);
	ForeColor(yellowColor);
	TextFont(font);
	gStop204 = FALSE;
	MoveWindow(gGeneration, GlobalLeft + 147, GlobalTop + 125, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);

	GetDItem(gGeneration, 2, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	DrawPicture(gen, &itemRect);
	MoveTo(itemRect.left + 30, itemRect.top + 25);
	DrawString("\pMale");

	GetDItem(gGeneration, 3, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	DrawPicture(gen, &itemRect);
	MoveTo(itemRect.left + 30, itemRect.top + 25);
	DrawString("\pFemale");

	while (gStop204 == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if (itemHit != 6 && itemHit != 1) {
			GetDItem(gGeneration, itemHit + 5, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
			sound(130);
			GetDItem(gGeneration, oldhit + 2, &itemType, &itemHandle, &itemRect);
			DrawPicture(non, &itemRect);
			characterl.gender = itemHit - 1;
			GetDItem(gGeneration, itemHit + 2, &itemType, &itemHandle, &itemRect);
			DrawPicture(on, &itemRect);
			oldhit = itemHit;
			upbutton(FALSE);
		} else if ((itemHit == 6 || itemHit == 1) && characterl.gender != 0) {
			GetDItem(gGeneration, 6, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			sound(6001);
			gStop204 = TRUE;
		} else if (itemHit == 6 || itemHit == 1) {
			sound(6000);
		}
	}

	DisposDialog(gGeneration);
}

/***************************** HandleMenuChoice (CODE 05 + 0x35F8, 5622B) ****/
/* Dispatch Apple, File, Game, Beast, Speed, Volume, Prefs, Party, Map/Notes menus. */
short HandleMenuChoice(void)
{
	CCrsrHandle edit;
	FILE *fp = NULL;
	long noteid;
	short notenum, orignoteid, accNumber, tempdx, tempdy;
	short temppartyx, temppartyy, templevel, tempdunglevel, tempdung, tempx, tempy;
	short old_journal;
	Rect mainrect;

	theMenu = HiWord(menuChoice);
	theItem = LoWord(menuChoice);
	HiliteMenu(0);
	if (menuChoice < 0) return (0);

	switch (theMenu) {
	case 136: /* Character / Party menu */
		switch (theItem) {
		case 1:
			order();
			break;
		case 2:
			modify(1);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			break;
		case 3:
			modify(2);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			break;
		case 5:
			characterl.race = characterl.caste = characterl.gender = characterl.pad3c_b = 0;
			CharacterGen();
			break;
		case 7:
			partyselect(1);
			updatemain(FALSE, 0);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			warn(20);
			break;
		}
		break;

	case 146: /* Added in 3.3: Custom Beastiary menu */
		in_func();
		beast(0, 1, custom_mon[theItem - 1].pict);
		goto beast_done;

	case 145: /* Added in 3.3: Music / CD Audio menu */
		switch (theItem) {
		case 1:
			if (!music_off) {
				music_off = TRUE;
				music_on = FALSE;
				stop_music(-2, 1);
			} else {
				music_off = FALSE;
				music_on = TRUE;
				music_init();
				music_start();
				music_play();
			}
			CheckItem(gMusic, 1, music_on);
			return (0);
		case 2:
			show_help(1134, 129, 0);
			return (0);
		}
		if (theItem > 7) {
			if (!track_disable[theItem - 8]) track_disable[theItem - 8] = 1;
			else track_disable[theItem - 8] = 0;
		}
		for (t = 0; t < 10; t++) {
			if (!track_disable[t]) CheckItem(gMusic, t + 8, TRUE);
			else CheckItem(gMusic, t + 8, FALSE);
		}
		break;

	case 132: /* Beastiary menu */
		in_func();
		beast(theItem, 1, 0);
	beast_done:
		if (indung && viewtype == 1) UpdateWindow(FALSE);
		if (charnum > -1) updatemain(FALSE, -1);
		else DrawDialog(background);
		if (incombat204) {
			centerstage(0);
			combatupdate2(lastshown);
			updatecontrols();
		}
		break;

	case 128: /* Apple menu */
		in_func();
		switch (theItem) {
		case 1:
			aboutrealmz();
			break;
		case 2:
			register_dlg();
			break;
		case 4:
			show_help(1128, 128, 1);
			break;
		case 5:
			show_help(1129, 129, 0);
			break;
		case 6:
			show_help(1130, 129, 0);
			break;
		case 7:
			show_help(1131, 129, 0);
			break;
		case 8:
			show_help(1132, 129, 0);
			break;
		case 9:
			show_help(1133, 128, 1);
			break;
		default:
			GetItem(gApple, theItem, tempstr);
			accNumber = OpenDeskAcc(tempstr);
			break;
		}
		if (incombat204) {
			updatemain(TRUE, 0);
			combatupdate2(charup);
			centerfield(pos[charup][0], pos[charup][1]);
			updatecontrols();
			if (inspell204) drawline();
			FlushEvents(everyEvent, 0);
		} else if (FrontWindow() == look) {
			updatemain(FALSE, 0);
		} else if (indung && viewtype == 1) {
			updatemain(FALSE, 0);
			UpdateWindow(FALSE);
		} else if (FrontWindow() == background) {
			DrawDialog(background);
		}
		break;

	case 134: /* Speed menu */
		SetItemMark(gSpeed, oldspeed, 0);
		SetItemMark(gSpeed, theItem, 19);
		oldspeed = theItem;
		delayspeed = theItem * 5 - 5;
		saveprefs();
		break;

	case 135: /* Volume menu */
		if (inrange(theItem, 2, 9)) {
			SetItemMark(gSound, volume + 2, 0);
			SetItemMark(gSound, theItem, 19);
			volume = theItem - 2;
			set_sound_vol(volume);
			sound(642);
		} else if (inrange(theItem, 12, 19)) {
			SetItemMark(gSound, musicvol + 12, 0);
			SetItemMark(gSound, theItem, 19);
			musicvol = theItem - 12;
			for (t = 0; t < 32; t++) midi_vol[t] = musicvol * 9;
		}
		saveprefs();
		break;

	case 137: /* Preferences menu */
		switch (theItem) {
		case 3:
			in_func();
			preference();
			if (indung && viewtype == 1) {
				updatemain(FALSE, 0);
				UpdateWindow(FALSE);
			}
			if (incombat204) {
				out_func();
				centerstage(0);
				combatupdate2(lastshown);
				updatecontrols();
			}
			break;
		case 4:
			if (FrontWindow() == look) updatemain(FALSE, 0);
			if (indung && viewtype == 1) {
				updatemain(FALSE, 0);
				UpdateWindow(FALSE);
			}
			break;
		}
		break;

	case 129: /* File menu */
		switch (theItem) {
		case 6: /* Quit Realmz */
			if (!background) {
				if (incombat204) {
					if (question(10)) return;
				} else if (question(1)) {
					savegame(0);
				}
			}
			quitrealmz();
			break;
		case 3: /* Save Current Game */
			savegame(0);
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			break;
		case 4: /* Fast Save */
			savegame(-1);
			break;
		case 2: /* Revert */
			if (!loadsavedgame()) {
				if (incombat204) centerstage(0);
				else centerpict();
				in_func();
				return (0);
			}
			revertgame = TRUE;
			goto playsaved;
		case 1: /* Play Saved Game */
			if (!loadsavedgame()) {
				DialogStr(2, "\p");
				DialogStr(3, "\p");
				return;
			}
		playsaved:
			EnableItem(gScenario, 0);
			EnableItem(gParty, 0);
			EnableItem(gParty, 1);
			EnableItem(gParty, 2);
			EnableItem(gParty, 3);
			EnableItem(gParty, 7);
			DisableItem(gParty, 5);
			EnableItem(gGame, 3);
			DisableItem(gGame, 1);
			EnableItem(gBeast, 0);
			EnableItem(gFile, 3);
			EnableItem(gFile, 4);
			EnableItem(gFile, 2);
			DisableItem(gFile, 1);
			TextFont(defaultfont);
			DrawMenuBar();
			if (partycondition[0]) loaddark((partycondition[0] / 30) + 1);
			else loaddark(0);
			if (!revertgame) mainscreeninit(0);
			break;
		}
		break;

	case 200: /* Scenario Maps, Notes & Journal menu */
		if (theItem > 2) {
			showmap(theItem - 4);
			CheckItem(gScenario, theItem, FALSE);
		} else if (theItem == 1) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);

			edit = GetCCursor(155);
			SetCCursor(edit);
			DisposCCursor(edit);
			if (!reducesound) sound(647);
			innotes = TRUE;
			info2 = GetNewDialog(164, 0L, (WindowPtr)-1L);
			SetPort(info2);
			BackPixPat(greyPat);
			gCurrent = info2;
			TextFont(defaultfont);
			ForeColor(yellowColor);
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			MoveWindow(info2, GlobalLeft - 1, GlobalTop + 321, FALSE);
			ShowWindow(info2);
			EraseRect(&thePort->portRect);

			temppartyx = partyx;
			temppartyy = partyy;
			tempdung = indung;
			templevel = landlevel;
			tempdunglevel = dunglevel;
			tempx = lookx;
			tempy = looky;
			tempdx = floorx204;
			tempdy = floory204;

			if (indung) {
				if ((fp = fopen(":Current:DN", "r+b")) == NULL) scratch(61);
				noteid = 10000L * dunglevel + floorx204 * 90 + floory204;
			} else {
				if ((fp = fopen(":Current:WN", "r+b")) == NULL) scratch(62);
				noteid = 10000L * landlevel + ((lookx + partyx) * 90) + looky + partyy;
			}

			notenum = -1;
			orignoteid = -1;
			do {
				notenum++;
				orignoteid++;
				if (notenum > 500) goto newnote;
				if (!fread(&note204, sizeof(NoteRecord204), 1, fp)) goto newnote;
				if (!StringWidth(note204.string)) {
					if (!BitTst(&field[partyx + lookx][partyy + looky], 1)) {
						note204.id = noteid;
						if (indung) {
							note204.isdung = TRUE;
							note204.level = dunglevel;
							note204.wasdark = FALSE;
							note204.x = floorx204;
							note204.y = floory204;
						} else {
							note204.isdung = FALSE;
							note204.level = landlevel;
							if (randlevel.tail_odd) note204.wasdark = partycondition[0] / 30 + 1;
							else note204.wasdark = 0;
							note204.x = lookx + partyx;
							note204.y = looky + partyy;
						}
						goto gotnote;
					}
				}
			} while (note204.id != noteid);
			goto gotnote;

		newnote:
			fclose(fp);
			note204.id = noteid;
			if (indung) {
				note204.isdung = TRUE;
				note204.level = dunglevel;
				note204.wasdark = FALSE;
				note204.x = floorx204;
				note204.y = floory204;
			} else {
				note204.isdung = FALSE;
				note204.level = landlevel;
				if (randlevel.tail_odd) note204.wasdark = partycondition[0] / 30 + 1;
				else note204.wasdark = 0;
				note204.x = lookx + partyx;
				note204.y = looky + partyy;
			}
			if (indung) {
				if ((fp = fopen(":Current:DN", "a+b")) == NULL) scratch(63);
			} else {
				if ((fp = fopen(":Current:WN", "a+b")) == NULL) scratch(64);
			}
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, note204.string);

		gotnote:
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			SetIText(itemHandle, note204.string);
			itemHit = 0;
			indung = note204.isdung;
			dunglevel = landlevel = note204.level;
			templong = note204.level;
			loadland(templong, TRUE);
			DialogNum(6, notenum + 1);
			if (note204.wasdark) loaddark(note204.wasdark);
			else loaddark(0);

			lookx = looky = 0;
			floorx204 = partyx = note204.x;
			floory204 = partyy = note204.y;
			SetPort(look);
			centerpict();
			SelectWindow(info2);
			SetPort(info2);

			while (itemHit != 1 && itemHit != 3) {
				FlushEvents(everyEvent, 0);
				ModalDialog(0L, &itemHit);
				if (itemHit == 2 && orignoteid != notenum) {
					DialogStr(2, "\pSorry....You can only edit a note you are standing on.");
					sound(6000);
					delay(60);
					DialogStr(2, note204.string);
				}
				if (itemHit == 4 || itemHit == 5) {
					SetPort(info2);
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					ploticon3(135, itemRect);
					sound(141);
					if (notenum == orignoteid) {
						GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
						GetIText(itemHandle, note204.string);
						fseek(fp, notenum * sizeof(NoteRecord204), SEEK_SET);
						if (!fwrite(&note204, sizeof(NoteRecord204), 1, fp)) scratch(65);
					}
					notenum--;
					if (itemHit == 5) notenum += 2;
					if (notenum < 0) notenum = 0;
				backupabit:
					fseek(fp, notenum * sizeof(NoteRecord204), SEEK_SET);
					if (!fread(&note204, sizeof(NoteRecord204), 1, fp)) {
						notenum--;
						goto backupabit;
					}
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					ploticon3(136, itemRect);
					goto gotnote;
				}
			}

			innotes = FALSE;
			indung = tempdung;
			landlevel = templevel;
			dunglevel = tempdunglevel;
			lookx = tempx;
			looky = tempy;
			floorx204 = tempdx;
			floory204 = tempdy;
			partyx = temppartyx;
			partyy = temppartyy;

			if (indung) loadland(dunglevel, TRUE);
			else loadland(landlevel, TRUE);
			if (randlevel.tail_odd) loaddark(partycondition[0] / 30 + 1);

			SetPort(info2);
			GetDItem(info2, 3, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			sound(141);

			if (notenum == orignoteid) {
				GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, note204.string);
				if (indung) {
					if (StringWidth(note204.string)) BitSet(&field[floory204][floorx204], 10);
					else BitClr(&field[floory204][floorx204], 10);
				} else {
					if (StringWidth(note204.string)) BitSet(&field[partyx + lookx][partyy + looky], 1);
					else BitClr(&field[partyx + lookx][partyy + looky], 1);
				}
				fseek(fp, notenum * sizeof(NoteRecord204), SEEK_SET);
				if (indung) {
					note204.isdung = TRUE;
					note204.level = dunglevel;
					note204.wasdark = FALSE;
					note204.x = floorx204;
					note204.y = floory204;
				} else {
					note204.isdung = FALSE;
					note204.level = landlevel;
					if (randlevel.tail_odd) note204.wasdark = partycondition[0] / 30 + 1;
					else note204.wasdark = 0;
					note204.x = lookx + partyx;
					note204.y = looky + partyy;
				}
				if (!StringWidth(note204.string)) note204.id = 0;
				if (!fwrite(&note204, sizeof(NoteRecord204), 1, fp)) scratch(65);
				if (indung) {
					saveland(dunglevel);
					loadland(dunglevel, 0);
				} else {
					saveland(landlevel);
				}
			}

		blownotes:
			fclose(fp);
			DisposDialog(info2);
			SetCCursor(sword);
			SetPort(screen);
			mainrect.top = 321;
			mainrect.left = 0;
			mainrect.bottom = 460;
			mainrect.right = 640;
			DrawPicture(pic203, &mainrect);
			updatetorch();
			updatecontrols();
			centerpict();
			timeclick(0, FALSE);
			if (revertgame) return;
		} else { /* Changed in 3.3: Scenario Journal reader (Data MD) */
			SetCCursor(sword);
			if (!reducesound) sound(647);
			info2 = GetNewDialog(164, 0L, (WindowPtr)-1L);
			SetPort(info2);
			gCurrent = info2;
			ForeColor(yellowColor);
			GetDItem(info2, 2, &itemType, &itemHandle, &itemRect);
			MoveWindow(info2, GlobalLeft - 1, GlobalTop + 321, FALSE);
			ShowWindow(info2);
			GetIndString(tempstr, 3, 1);
			makepath("Data MD");
			if ((fp = fopen(filename, "rb")) == NULL) scratch(200);
			fseek(fp, abs(journal_idx) * 256L, SEEK_SET);
			fread(tempstr, 256, 1, fp);
			DialogStr(2, tempstr);
			DialogNum(6, journal_idx + 1);
		journal_loop:
			itemHit = 0;
			while (itemHit != 1 && itemHit != 3) {
				FlushEvents(everyEvent, 0);
				ModalDialog(0L, &itemHit);
				GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
				if (itemHit == 6) {
					if (!journal_seen[GetDialogNum(6) - 1]) goto journal_loop;
					journal_idx = GetDialogNum(6) - 1;
				} else if (itemHit == 4 || itemHit == 5) {
					ploticon3(135, itemRect);
					old_journal = journal_idx;
					do {
						if (itemHit == 4) journal_idx--;
						else journal_idx++;
					} while (!journal_seen[journal_idx] && journal_idx >= 0 && journal_idx < 3000);
				}
				if (journal_idx < 1) journal_idx = 1;
				if (journal_idx > 2999) journal_idx = 2999;
				if (journal_idx == 1 || journal_idx == 2999) {
					journal_idx = old_journal;
					sound(147);
				} else if (itemHit == 4 || itemHit == 5) {
					sound(141);
				}
				GetIndString(tempstr, 3, 1);
				fseek(fp, abs(journal_idx) * 256L, SEEK_SET);
				fread(tempstr, 256, 1, fp);
				DialogStr(2, tempstr);
				DialogNum(6, journal_idx + 1);
				if (itemHit == 4 || itemHit == 5) {
					GetDItem(info2, itemHit, &itemType, &itemHandle, &itemRect);
					ploticon3(136, itemRect);
				}
			}
			goto blownotes;
		}
		break;

	case 130: /* Game / Scenario menu */
		switch (theItem) {
		case 1: /* Start New Game */
			charnum = -1;
			fat = 4;
			if (currentscenario < 5) currentscenario = 5;
			reply204 = (currentscenario != 5);
			GetItem(gGame, currentscenario, tempstr);
			PtoCstr(tempstr);
			strcpy(filename, (char *)tempstr);
			if (selectscenario(filename, reply204)) {
				flag_5197 = 0;
				partyselect(0);
				SetPort(background);
				BackColor(blackColor);
				DrawDialog(background);
				if (charnum < 0) return;
				EnableItem(gBeast, 0);
				EnableItem(gScenario, 0);
				EnableItem(gParty, 0);
				EnableItem(gParty, 1);
				EnableItem(gParty, 2);
				EnableItem(gParty, 3);
				EnableItem(gParty, 7);
				DisableItem(gParty, 5);
				EnableItem(gFile, 3);
				EnableItem(gFile, 4);
				EnableItem(gFile, 2);
				DisableItem(gFile, 1);
				DisableItem(gGame, 1);
				EnableItem(gGame, 3);
				tyme204.sec = 0;
				tyme204.min = 0;
				tyme204.hour = 0;
				tyme204.mday = 1;
				tyme204.mon = 0;
				tyme204.year = 100;
				tyme204.yday = 1;
				tyme204.isdst = -1;
				setupnewgame();
				for (t = 0; t <= charnum; t++) {
					if (c[t].stamina < 1) killparty++;
					for (tt = 0; tt < 12; tt++) {
						lastspell[t][0] = 0;
						if (c[t].spellbook[0][tt]) lastspell[t][1] = tt;
					}
				}
				mainscreeninit(0);
				return (1);
			}
			break;

		case 3: /* End Current Game */
			if (!incombat204) {
				if (question(1)) savegame(0);
			} else if (question(10)) {
				return;
			}
			for (t = 0; t <= charnum; t++) savecharacter(t, 0);
			partyloss(0);
			break;

		default: /* Select Scenario */
			if (FrontWindow() != background) {
				SetPort(look);
				warn(63);
				return;
			}
			if (theItem > 4) {
				GetItem(gGame, theItem, tempstr);
				PtoCstr(tempstr);
				strcpy(filename, (char *)tempstr);
			}
			if (doreg()) {
				CheckItem(gGame, currentscenario, FALSE);
				CheckItem(gGame, theItem, TRUE);
				currentscenario = theItem;
				selectscenario(filename, FALSE);
			}
			break;
		}
		break;
	}
	return;
}

/********************************** heal (CODE 05 + 0x4BEE, 372B) ************/
/* Adjust party member stamina, handling revival, unconsciousness, and death. */
void heal(who, howmuch, show)
char who;
short howmuch;
char show;
{
	Boolean canrevive;
	Boolean dead;
	Boolean ok;

	canrevive = FALSE;
	dead = FALSE;
	ok = TRUE;
	if (show) {
		spellinfo[20] = 15;
		spelleffect(who);
	}

	if (c[who].stamina < 1) ok = FALSE;
	if (c[who].stamina < -9) dead = TRUE;
	if (c[who].stamina < 1 && !dead) canrevive = TRUE;

	if (!dead) c[who].stamina += howmuch;
	if (c[who].stamina < -10) c[who].stamina = -10;
	if (c[who].stamina > 0 && canrevive) killparty--;
	if (c[who].stamina > c[who].staminamax) c[who].stamina = c[who].staminamax;

	if (c[who].stamina < -9 && !dead && !ok) {
		updatecharshort(who, TRUE);
		sound(132);
	}

	if (c[who].stamina < 1 && ok) {
		show = FALSE;
		killbody(who, 0);
		if (!incombat204) centerpict();
	} else if (c[who].stamina > 0 && !ok) {
		updatecharshort(who, TRUE);
	} else {
		updatecharshort(who, FALSE);
	}

	if (killparty > charnum) partyloss(0);
	if (initems) select[who] = -1;
}

/****************************** iconselect (CODE 05 + 0x4D62, 1636B) *********/
/* Character combat icon picker dialog (DLOG 170, CIcon IDs 9000..9064). */
void iconselect(short mode)
{
	GrafPtr oldport;
	DialogPtr win;
	short curicon, oldicon;
	long grow;

	freemem = MaxMem(&grow);
	curicon = characterl.iconid;
	GetPort(&oldport);
	if (mode != 2) ParamText("\pSelect Character Combat Icon", "\p", "\p", "\p");
	win = GetNewDialog(170, 0L, (WindowPtr)-1L);
	gCurrent = win;
	SetPort(win);
	BackPixPat(greyPat);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	needdungeonupdate = TRUE;
	MoveWindow(win, GlobalLeft + 15, GlobalTop, FALSE);
	ShowWindow(win);
	EraseRect(&thePort->portRect);
	DrawDialog(win);

	for (t = 3; t < 68; t++) {
		GetDItem(win, t, &itemType, &itemHandle, &buttonrect);
		iconhand = GetCIcon(t + 8997);
		if (iconhand) {
			if ((*iconhand)->iconBMap.bounds.bottom == 32)
				InsetRect(&buttonrect, 6, 6);
			PlotCIcon(&buttonrect, iconhand);
			if ((*iconhand)->iconBMap.bounds.bottom == 32)
				InsetRect(&buttonrect, -6, -6);
			DisposeCIcon(iconhand);
		}
		upbutton(FALSE);
		if (t + 8997 == characterl.iconid) {
			downbutton(FALSE);
			oldicon = t;
		}
	}

	gStop204 = FALSE;
	if (!mode) {
		for (t = 0; t <= charnum; t++) {
			GetDItem(win, t + 87, &itemType, &itemHandle, &itemRect);
			plotportrait(c[t].portrait, itemRect, c[t].caste);
			GetDItem(win, t + 81, &itemType, &itemHandle, &itemRect);
			ploticon3(c[t].iconid, itemRect);
			if (charselectnew == t) {
				GetDItem(win, t + 69, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
			}
			CtoPstr(c[t].name);
			ForeColor(yellowColor);
			DialogStr(t + 100, (unsigned char *)c[t].name);
			PtoCstr((unsigned char *)c[t].name);
			GetDItem(win, t + 93, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
		}
	} else if (mode != 2) {
		GetDItem(win, 69, &itemType, &itemHandle, &itemRect);
		pict(154, itemRect);
		GetDItem(win, 81, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.iconid, itemRect, characterl.caste);
		CtoPstr(characterl.name);
		ForeColor(yellowColor);
		DialogStr(100, (unsigned char *)characterl.name);
		PtoCstr((unsigned char *)characterl.name);
		GetDItem(win, 93, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
	} else {
		GetDItem(win, 87, &itemType, &itemHandle, &itemRect);
		ploticon3(partyicon + 9000, itemRect);
	}

	BeginUpdate(win);
	EndUpdate(win);

	while (gStop204 == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit < 3) {
			GetDItem(win, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			gStop204 = TRUE;
		}

		if (itemHit > 2 && itemHit < 68) {
			if (mode == 2) {
				GetDItem(win, partyicon + 3, &itemType, &itemHandle, &buttonrect);
				upbutton(FALSE);
				GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
				downbutton(FALSE);
				sound(130);
				partyicon = itemHit - 3;
				GetDItem(win, 87, &itemType, &itemHandle, &itemRect);
				EraseRect(&itemRect);
				ploticon3(partyicon + 9000, itemRect);
			} else {
				GetDItem(win, characterl.iconid - 8997, &itemType, &itemHandle, &buttonrect);
				upbutton(FALSE);
				GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
				downbutton(FALSE);
				sound(130);
				characterl.iconid = itemHit + 8997;
				GetDItem(win, charselectnew + 69, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				GetDItem(win, charselectnew + 81, &itemType, &itemHandle, &itemRect);
				plotportrait(characterl.iconid, itemRect, characterl.caste);
			}
			oldicon = itemHit;
		}

		if (itemHit > 68 && itemHit < 75 && !mode) {
			sound(141);
			GetDItem(win, oldicon, &itemType, &itemHandle, &buttonrect);
			upbutton(FALSE);
			GetDItem(win, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			GetDItem(win, itemHit, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			c[charselectnew] = characterl;
			charselectnew = itemHit - 69;
			characterl = c[charselectnew];
			GetDItem(win, characterl.iconid - 8997, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
			oldicon = characterl.iconid - 8997;
		}
	}

	sound(141);
	if (mode != 2) c[charselectnew] = characterl;
	DisposDialog(win);
	SetPort(oldport);
}

/************************* inwindow (CODE 05 + 0x53C6, 130B) *****************/
/* Return 1 if combatant (party 0..8 or monster 10+) is inside the 1..8 viewport. */
short inwindow(who)
char who;
{
	Rect window;
	Point where;

	window.top = window.left = 1;
	window.bottom = window.right = 8;

	if (who < 9) {
		where.h = pos[who][0];
		where.v = pos[who][1];
	} else {
		where.h = monpos[who - 10][0];
		where.v = monpos[who - 10][1];
	}

	if (PtInRect(where, &window)) return (1);
	else return (0);
}
