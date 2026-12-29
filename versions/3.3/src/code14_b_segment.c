/*
 * Realmz 3.3 CODE 14 Part B (Segment 1):
 *   Copy_Part_Of_String, printstat, orderform, getappname,
 *   savepref, getpref, checkserial, createpref, openpref
 *   (0x28D8..0x3CEF, 5,144 bytes)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <PrintTraps.h>
#include <Folders.h>
#include <Script.h>
#include "realmz_globals.h"

#define LINE_SPACING_TEXT 15
#define PREF_RES_ID 128

typedef struct {
	short delayspeed;
	short oldspeed;
	short oldvolume;
	short volume;
	char defaultspell;
	char showcast;
	char usehashmarks;
	char numchannel;
	char lastgame;
	char horseicon;
	char dropitemprotection;
	char forgettreasure;
	char fasttrade;
	char autocash;
	char autojoin;
	char autoid;
	char usedefaultfont;
	char colormenus;
	char showcaste;
	char reducesound;
	char showdescript;
	char quickshow;
	char hidedesktop;
	char manualbandage;
	char showbleedmessage;
	char shownextroundmessage;
	char auto256;
	char iteminfo;
	char autoweapswitch;
	char nomusic;
	char usenpc;
	char castonfriends;
	char allowfumble;
	char allowunique;
	short defaultfont;
	long serial;
	Str255 name_str;
	char autonote;
	char blank1;
	char blank2;
	char blank3;
	short blank4;
	short blank5;
	short blank6;
	short blank7;
	short blank8;
	short blank9;
	short blank10;
} PrefRecord33, *PrefPtr33, **PrefHandle33;

extern char *stub_PtoCstr(unsigned char *s);
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
extern pascal void stub_NumToString(long theNum, Str255 theString);
extern pascal OSErr stub_FindFolder(short vRefNum, OSType folderType, Boolean createFolder, short *foundVRefNum, long *foundDirID);
extern pascal OSErr stub_FSClose(short refNum);
#define PtoCstr stub_PtoCstr
#define GetIndString stub_GetIndString
#define NumToString stub_NumToString
#define FindFolder stub_FindFolder
#define FSClose stub_FSClose

extern Rect backrect;
extern short gStop33;
extern short reply33;
extern Str255 theString;
extern long serial;
extern long showserial;
extern long appnum;
extern short regflag;
extern FILE *gfp;
extern short Appl_Rsrc_Fork_Ref_Num;
extern Str255 Name_String;
extern short defaultfont;

extern short oldspeed;
extern short oldvolume;
extern short volume;
extern char defaultspell;
extern char showcast;
extern char usehashmarks;
extern char numchannel33;
extern char lastgame;
extern char horseicon;
extern char dropitemprotection;
extern char forgettreasure;
extern char fasttrade;
extern char autocash;
extern char autojoin;
extern char autoid;
extern char usedefaultfont;
extern char colormenus;
extern char showcaste;
extern char reducesound33;
extern char showdescript;
extern char quickshow;
extern char hidedesktop;
extern char manualbandage;
extern char showbleedmessage;
extern char shownextroundmessage;
extern char auto256;
extern char iteminfo;
extern char autoweapswitch;
extern char nomusic;
extern char usenpc;
extern char castonfriends;
extern char allowfumble;
extern char allowunique;
extern char autonote;
extern char blank1, blank2, blank3;
extern short blank4, blank5, blank6, blank7, blank8, blank9, blank10;

extern void DialogStr(short item, StringPtr str);
extern void DialogNum(short item, short num);
extern void DialogNumLong(short item, long num);
extern short GetDialogNum(short item);
extern short doreg(void);
extern void warn(short id);
extern void pict(short id, Rect r);
extern short Rand(short n);
extern void fatalerr(short id);

void Copy_Part_Of_String(Str255 dst, Str255 src, short start_char, short end_char);
void printstat(short dlog_item, short text_y);
void orderform(void);
void getappname(void);
void savepref(void);
void getpref(void);
void checkserial(void);
short createpref(FSSpec pref_FSSpec, short mode);
short openpref(short mode);

/******************** Copy_Part_Of_String (CODE 14 + 0x28D8, 60B) ************************/
void Copy_Part_Of_String(Str255 dst, Str255 src, short start_char, short end_char)
{
	short i, j;

	j = 1;
	for (i = start_char; i <= end_char; i++) {
		dst[j] = src[i];
		j++;
	}
	dst[0] = (end_char - start_char) + 1;
}

/************************* printstat (CODE 14 + 0x2914, 176B) ****************************/
void printstat(short dlog_item, short text_y)
{
	Handle hand;
	short type;
	Rect box;
	Str255 dlog_string;
	short str_length;
	short start_char;
	short end_char;
	short i;
	short count;
	char the_chr;
	Str255 line_string;

	GetDItem(gCurrent, dlog_item, &type, &hand, &box);
	GetIText(hand, dlog_string);

	str_length = dlog_string[0];
	count = 0;
	start_char = 1;

	for (i = 1; i <= str_length; i++) {
		++count;
		the_chr = dlog_string[i];
		if (the_chr == 13) {
			end_char = i;
			Copy_Part_Of_String(line_string, dlog_string, start_char, end_char);
			start_char = end_char + 1;
			MoveTo(itemRect.left, text_y);
			DrawString(line_string);
			text_y += LINE_SPACING_TEXT;
			count = 0;
		}
	}
	Copy_Part_Of_String(line_string, dlog_string, start_char, i - 1);
	MoveTo(itemRect.left, text_y);
	DrawString(line_string);
}

/************************* orderform (CODE 14 + 0x29C4, 2712B) ***************************/
void orderform(void)
{
	THPrint Print_Record;
	TPPrPort printer_port;
	long total = 0;
	Handle item1, item2;
	float exchange = 1.0;
	Boolean disk = FALSE;
	Boolean set = FALSE;
	DialogPtr regscreen, countryscreen;

	regscreen = GetNewDialog(146, 0L, (WindowPtr)-1L);
	gCurrent = regscreen;
	MoveWindow(regscreen, backrect.left + 42, backrect.top + 1, FALSE);
	ShowWindow(regscreen);
	SetPort(regscreen);

	gStop33 = reply33 = FALSE;

	DialogStr(34, theString);
	NumToString(showserial, tempstr);
	DialogStr(36, tempstr);

	SelIText(regscreen, 3, 0, 250);
	SetPort(regscreen);
	SelIText(regscreen, 3, 0, 250);
	DrawDialog(regscreen);

	if (!doreg()) {
		GetDItem(regscreen, 12, &itemType, &itemHandle, &itemRect);
		SetCtlValue((ControlHandle)itemHandle, TRUE);
		DialogNum(33, 25);
	}

	BeginUpdate(regscreen);
	EndUpdate(regscreen);

	while (!gStop33) {
keepgoing:
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if (itemHit == 49) {
			countryscreen = GetNewDialog(171, 0L, (WindowPtr)-1L);
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			DisposDialog(countryscreen);

			GetIndString(tempstr, 4, itemHit);
			DialogStr(45, tempstr);
			switch (itemHit) {
				case 1:  exchange = 1.0;    break;
				case 2:  exchange = 1.35;   break;
				case 3:  exchange = 32.0;   break;
				case 4:  exchange = 0.66;   break;
				case 5:  exchange = 1.4;    break;
				case 6:  exchange = 6.0;    break;
				case 7:  exchange = 5.15;   break;
				case 8:  exchange = 240.0;  break;
				case 9:  exchange = 1.55;   break;
				case 10: exchange = 1650.0; break;
				case 11: exchange = 0.0;    break;
				case 12: exchange = 1.7;    break;
				case 13: exchange = 1.5;    break;
				case 14: exchange = 6.55;   break;
				case 15: exchange = 1.45;   break;
				case 16: exchange = 7.0;    break;
				case 17: exchange = 1.25;   break;
				case 18: exchange = 27.5;   break;
				case 19: exchange = 25.55;  break;
			}
			itemHit = 0;
			goto update;
		}

		if (itemHit == 39) goto out;
		if (itemHit == 2) reply33 = gStop33 = TRUE;

		GetDItem(regscreen, itemHit, &itemType, &itemHandle, &itemRect);

		if (itemType == 6) {
			GetDItem(regscreen, 20, &itemType, &itemHandle, &itemRect);
			SetCtlValue((ControlHandle)itemHandle, 0);
			GetDItem(regscreen, 21, &itemType, &itemHandle, &itemRect);
			SetCtlValue((ControlHandle)itemHandle, 0);
			GetDItem(regscreen, itemHit, &itemType, &itemHandle, &itemRect);
			SetCtlValue((ControlHandle)itemHandle, 1);

			if (itemHit == 20) {
				warn(94);
				exchange = 1.0;
				goto update;
			}
		}

		if (itemType == 5) {
			GetDItem(regscreen, itemHit, &itemType, &itemHandle, &itemRect);
			set = GetCtlValue((ControlHandle)itemHandle);
			if (set) set = 0;
			else set = 1;
			SetCtlValue((ControlHandle)itemHandle, set);

update:
			total = disk = temp = 0;

			GetDItem(regscreen, 12, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 25;

			GetDItem(regscreen, 13, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 15;

			GetDItem(regscreen, 14, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 15;

			GetDItem(regscreen, 19, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 10;

			GetDItem(regscreen, 52, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 12;

			GetDItem(regscreen, 15, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				total += 10;
				disk = TRUE;
			}

			GetDItem(regscreen, 16, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				total += 5;
				disk = TRUE;
			}

			GetDItem(regscreen, 17, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				total += 5;
				disk = TRUE;
			}

			GetDItem(regscreen, 45, &itemType, &itemHandle, &itemRect);
			if ((GetDialogNum(45) > 1) && (disk)) {
				total += 3;
				DialogStr(26, (StringPtr)"\p   Overseas disk postage  $");
				DialogNum(25, 2);
			} else {
				DialogStr(26, (StringPtr)"\p");
				DialogStr(25, (StringPtr)"\p");
			}

			GetDItem(regscreen, 18, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				temp = total * 0.055;
				DialogNum(32, temp);
				total *= 1.055;
				DialogStr(27, (StringPtr)"\pSales Tax");
				DialogStr(29, (StringPtr)"\p$");
			} else {
				DialogStr(27, (StringPtr)"\p");
				DialogStr(29, (StringPtr)"\p");
				DialogStr(32, (StringPtr)"\p");
			}

			if (exchange != 1.0) {
				DialogStr(43, (StringPtr)"\pExchange Rate");
				DialogStr(44, (StringPtr)"\px");
				DialogStr(46, (StringPtr)"\pSub Total");
				DialogStr(47, (StringPtr)"\p$");
				DialogStr(30, (StringPtr)"\p");
				DialogNumLong(48, total);
			} else {
				DialogStr(43, (StringPtr)"\p");
				DialogStr(44, (StringPtr)"\p");
				DialogStr(45, (StringPtr)"\p");
				DialogStr(30, (StringPtr)"\p$");
				DialogStr(46, (StringPtr)"\p");
				DialogStr(47, (StringPtr)"\p");
				DialogStr(48, (StringPtr)"\p");
			}

			total *= exchange;
			DialogNumLong(33, total);
		}
	}

	GetDItem(regscreen, 20, &itemType, &item1, &itemRect);
	GetDItem(regscreen, 21, &itemType, &item2, &itemRect);

	if ((!GetCtlValue((ControlHandle)item1)) && (!GetCtlValue((ControlHandle)item2))) {
		warn(93);
		gStop33 = FALSE;
		goto keepgoing;
	}

	if (reply33) {
		Print_Record = (THPrint)NewHandleClear(sizeof(TPrint));
		PrOpen();
		PrintDefault(Print_Record);
		PrStlDialog(Print_Record);

		if (PrJobDialog(Print_Record)) {
			printer_port = PrOpenDoc(Print_Record, 0L, 0L);
			PrOpenPage(printer_port, 0L);

			for (t = 3; t < 12; t++) {
				GetDItem(regscreen, t, &itemType, &itemHandle, &itemRect);
				if ((itemType == statText) || (itemType == editText))
					printstat(t, itemRect.top + 40);
			}

			for (t = 12; t < 22; t++) {
				GetDItem(regscreen, t, &itemType, &itemHandle, &itemRect);
				if ((itemType == 5) || (itemType == 6)) {
					if (GetCtlValue((ControlHandle)itemHandle)) {
						GetCTitle((ControlHandle)itemHandle, tempstr);
						MoveTo(itemRect.left, itemRect.top + 40);
						DrawString(tempstr);
					}
				}
			}

			GetDItem(regscreen, 52, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				GetCTitle((ControlHandle)itemHandle, tempstr);
				MoveTo(itemRect.left, itemRect.top + 40);
				DrawString(tempstr);
			}

			for (t = 22; t < 100; t++) {
				itemHandle = 0L;
				GetDItem(regscreen, t, &itemType, &itemHandle, &itemRect);
				if (itemHandle != 0L) {
					if ((itemType == statText) || (itemType == editText))
						printstat(t, itemRect.top + 40);
				}
			}

			itemRect.top = 20;
			itemRect.left = 0;
			itemRect.right = itemRect.left + 277;
			itemRect.bottom = itemRect.top + 110;
			pict(164, itemRect);

			PrClosePage(printer_port);
			PrCloseDoc(printer_port);
		}
		PrClose();
out:
		DisposDialog(regscreen);
	} else {
		DisposDialog(regscreen);
	}
}

/************************* getappname (CODE 14 + 0x345C, 34B) ****************************/
void getappname(void)
{
	short refNum;
	Handle appParam;

	GetAppParms(tempstr, &refNum, &appParam);
	PtoCstr(tempstr);
}

/************************* savepref (CODE 14 + 0x347E, 608B) *****************************/
void savepref(void)
{
	short pref_ref_num;
	Handle old_data_handle;
	Handle new_data_handle;
	short res_ID;
	ResType res_type;
	Str255 res_name;
	short res_attributes;
	StringPtr source_str;
	Size byte_count;
	short oldresfile;

	oldresfile = CurResFile();
	pref_ref_num = openpref(0);
	UseResFile(pref_ref_num);

	new_data_handle = NewHandleClear(sizeof(PrefRecord33));
	HLock(new_data_handle);

	(**(PrefHandle33)new_data_handle).delayspeed = delayspeed;
	(**(PrefHandle33)new_data_handle).oldspeed = oldspeed;
	(**(PrefHandle33)new_data_handle).oldvolume = oldvolume;
	(**(PrefHandle33)new_data_handle).volume = volume;
	(**(PrefHandle33)new_data_handle).defaultspell = defaultspell;
	(**(PrefHandle33)new_data_handle).showcast = showcast;
	(**(PrefHandle33)new_data_handle).usehashmarks = usehashmarks;
	(**(PrefHandle33)new_data_handle).numchannel = numchannel33;
	(**(PrefHandle33)new_data_handle).lastgame = lastgame;
	(**(PrefHandle33)new_data_handle).horseicon = horseicon;
	(**(PrefHandle33)new_data_handle).dropitemprotection = dropitemprotection;
	(**(PrefHandle33)new_data_handle).forgettreasure = forgettreasure;
	(**(PrefHandle33)new_data_handle).fasttrade = fasttrade;
	(**(PrefHandle33)new_data_handle).autocash = autocash;
	(**(PrefHandle33)new_data_handle).autojoin = autojoin;
	(**(PrefHandle33)new_data_handle).autoid = autoid;
	(**(PrefHandle33)new_data_handle).usedefaultfont = usedefaultfont;
	(**(PrefHandle33)new_data_handle).colormenus = colormenus;
	(**(PrefHandle33)new_data_handle).showcaste = showcaste;
	(**(PrefHandle33)new_data_handle).reducesound = reducesound33;
	(**(PrefHandle33)new_data_handle).showdescript = showdescript;
	(**(PrefHandle33)new_data_handle).quickshow = quickshow;
	(**(PrefHandle33)new_data_handle).hidedesktop = hidedesktop;
	(**(PrefHandle33)new_data_handle).manualbandage = manualbandage;
	(**(PrefHandle33)new_data_handle).showbleedmessage = showbleedmessage;
	(**(PrefHandle33)new_data_handle).shownextroundmessage = shownextroundmessage;
	(**(PrefHandle33)new_data_handle).auto256 = auto256;
	(**(PrefHandle33)new_data_handle).iteminfo = iteminfo;
	(**(PrefHandle33)new_data_handle).autoweapswitch = autoweapswitch;
	(**(PrefHandle33)new_data_handle).nomusic = nomusic;
	(**(PrefHandle33)new_data_handle).usenpc = usenpc;
	(**(PrefHandle33)new_data_handle).castonfriends = castonfriends;
	(**(PrefHandle33)new_data_handle).allowfumble = allowfumble;
	(**(PrefHandle33)new_data_handle).allowunique = allowunique;
	(**(PrefHandle33)new_data_handle).defaultfont = defaultfont;
	(**(PrefHandle33)new_data_handle).serial = serial;
	(**(PrefHandle33)new_data_handle).autonote = autonote;
	(**(PrefHandle33)new_data_handle).blank1 = 0;
	(**(PrefHandle33)new_data_handle).blank2 = 0;
	(**(PrefHandle33)new_data_handle).blank3 = 0;
	(**(PrefHandle33)new_data_handle).blank4 = 0;
	(**(PrefHandle33)new_data_handle).blank5 = 0;
	(**(PrefHandle33)new_data_handle).blank6 = 0;
	(**(PrefHandle33)new_data_handle).blank7 = 0;
	(**(PrefHandle33)new_data_handle).blank8 = 0;
	(**(PrefHandle33)new_data_handle).blank9 = 0;
	(**(PrefHandle33)new_data_handle).blank10 = 0;

	showserial = serial;
	BitSet(&showserial, 8);

	source_str = Name_String;
	byte_count = Name_String[0] + 1;
	BlockMove(source_str, (**(PrefHandle33)new_data_handle).name_str, byte_count);

	old_data_handle = Get1Resource('PRFN', PREF_RES_ID);
	GetResInfo(old_data_handle, &res_ID, &res_type, res_name);
	res_attributes = GetResAttrs(old_data_handle);
	RmveResource(old_data_handle);

	AddResource(new_data_handle, res_type, res_ID, res_name);
	WriteResource(new_data_handle);
	HUnlock(new_data_handle);
	ReleaseResource(new_data_handle);

	CloseResFile(pref_ref_num);
	UseResFile(oldresfile);
}

/************************* getpref (CODE 14 + 0x36DE, 638B) ******************************/
void getpref(void)
{
	short pref_ref_num;
	Handle data_handle;
	PrefRecord33 *prefs;
	StringPtr source_str;
	Size byte_count;
	short oldresfile;

	oldresfile = CurResFile();
	pref_ref_num = openpref(0);
	UseResFile(pref_ref_num);

	data_handle = Get1Resource('PRFN', PREF_RES_ID);
	prefs = *(PrefHandle33)data_handle;

	delayspeed = prefs->delayspeed;
	oldspeed = prefs->oldspeed;
	oldvolume = prefs->oldvolume;
	volume = prefs->volume;
	defaultspell = prefs->defaultspell;
	showcast = prefs->showcast;
	usehashmarks = prefs->usehashmarks;
	numchannel33 = prefs->numchannel;
	lastgame = prefs->lastgame;
	horseicon = prefs->horseicon;
	dropitemprotection = prefs->dropitemprotection;
	forgettreasure = prefs->forgettreasure;
	fasttrade = prefs->fasttrade;
	autocash = prefs->autocash;
	autojoin = prefs->autojoin;
	autoid = prefs->autoid;
	usedefaultfont = prefs->usedefaultfont;
	colormenus = prefs->colormenus;
	showcaste = prefs->showcaste;
	reducesound33 = prefs->reducesound;
	showdescript = prefs->showdescript;
	quickshow = prefs->quickshow;
	hidedesktop = prefs->hidedesktop;
	manualbandage = prefs->manualbandage;
	showbleedmessage = prefs->showbleedmessage;
	shownextroundmessage = prefs->shownextroundmessage;
	auto256 = prefs->auto256;
	iteminfo = prefs->iteminfo;
	autoweapswitch = prefs->autoweapswitch;
	nomusic = prefs->nomusic;
	usenpc = prefs->usenpc;
	castonfriends = prefs->castonfriends;
	allowfumble = prefs->allowfumble;
	allowunique = prefs->allowunique;
	defaultfont = prefs->defaultfont;
	serial = prefs->serial;

	source_str = prefs->name_str;
	byte_count = prefs->name_str[0] + 1;
	BlockMove(source_str, Name_String, byte_count);

	autonote = prefs->autonote;
	blank1 = prefs->blank1;
	blank2 = prefs->blank2;
	blank3 = prefs->blank3;
	blank4 = prefs->blank4;
	blank5 = prefs->blank5;
	blank6 = prefs->blank6;
	blank7 = prefs->blank7;
	blank8 = prefs->blank8;
	blank9 = prefs->blank9;
	blank10 = prefs->blank10;

	if (!serial) {
		serial = Rand(32000);
		serial *= Rand(1000);
		serial += Rand(30000);
		BitSet(&serial, 8);
		appnum = serial;

		getappname();
		if ((gfp = fopen((char *)tempstr, "r+b")) != NULL) {
			fwrite(&appnum, sizeof(appnum), 1, gfp);
			fclose(gfp);
		}
	}

	showserial = serial;
	BitSet(&showserial, 8);

	CloseResFile(pref_ref_num);
	UseResFile(oldresfile);
}

/************************* checkserial (CODE 14 + 0x395C, 274B) **************************/
void checkserial(void)
{
	Boolean same = FALSE;

	getappname();
	if ((gfp = fopen((char *)tempstr, "rb")) != NULL) {
		fread(&appnum, sizeof(appnum), 1, gfp);
		fclose(gfp);
	} else {
		fatalerr(7);
	}

	if (serial == appnum) {
		same = TRUE;
	} else {
		if (openpref(1)) {
			appnum = serial;
		} else if (appnum < 1) {
			goto writeit;
		}
		same = FALSE;
		serial = appnum;
		BitSet(&serial, 8);
		regflag = 0;
		showserial = appnum;
	}

writeit:
	appnum = showserial;
	getappname();
	if ((gfp = fopen((char *)tempstr, "r+b")) != NULL) {
		fwrite(&appnum, sizeof(appnum), 1, gfp);
		fclose(gfp);
	}
	if (!same) savepref();
}

/************************* createpref (CODE 14 + 0x3A6E, 194B) ***************************/
short createpref(FSSpec pref_FSSpec, short mode)
{
	short file_ref_num;
	Handle app_handle;
	short res_ID;
	ResType res_type;
	Str255 res_name;
	short res_attributes;
	short oldresfile;

	oldresfile = CurResFile();
	UseResFile(Appl_Rsrc_Fork_Ref_Num);
	app_handle = Get1Resource('PRFN', PREF_RES_ID);

	GetResInfo(app_handle, &res_ID, &res_type, res_name);
	res_attributes = GetResAttrs(app_handle);
	DetachResource(app_handle);

	if (!mode) FSpCreateResFile(&pref_FSSpec, 'RLMZ', 'PREF', smSystemScript);
	else FSpCreateResFile(&pref_FSSpec, 'MACS', 'pref', smSystemScript);

	file_ref_num = FSpOpenResFile(&pref_FSSpec, fsCurPerm);
	UseResFile(file_ref_num);

	AddResource(app_handle, res_type, res_ID, res_name);
	SetResAttrs(app_handle, res_attributes);
	ChangedResource(app_handle);
	WriteResource(app_handle);
	ReleaseResource(app_handle);

	UseResFile(oldresfile);
	return file_ref_num;
}

/************************* openpref (CODE 14 + 0x3B30, 448B) *****************************/
short openpref(short mode)
{
	Str255 pref_file_name;
	short vol_ref;
	long dir_ID;
	FSSpec pref_FSSpec;
	short file_ref_num;
	short dummyrefnum = 0;

	GetIndString(pref_file_name, 129, 114);
	FindFolder(kOnSystemDisk, kPreferencesFolderType, kDontCreateFolder, &vol_ref, &dir_ID);

	if (!mode) {
		FSMakeFSSpec(vol_ref, dir_ID, pref_file_name, &pref_FSSpec);
		file_ref_num = FSpOpenResFile(&pref_FSSpec, fsCurPerm);
	} else if (mode == 1) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pC&N Prefs", &pref_FSSpec);
		FSpOpenDF(&pref_FSSpec, fsRdPerm, &dummyrefnum);
		FSClose(dummyrefnum);
	} else if (mode == 2) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pC&N Prefs", &pref_FSSpec);
		FSpDelete(&pref_FSSpec);
		return 0;
	} else if (mode == 3) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pFinder File Tags", &pref_FSSpec);
		file_ref_num = FSpOpenResFile(&pref_FSSpec, fsCurPerm);
	} else if (mode == 4) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pFinder File Tags", &pref_FSSpec);
		FSpOpenDF(&pref_FSSpec, fsRdPerm, &dummyrefnum);
		FSClose(dummyrefnum);
	} else if (mode == 5) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pFinder File Tags", &pref_FSSpec);
		FSpDelete(&pref_FSSpec);
		return 0;
	}

	if ((file_ref_num == -1) && ((!mode) || (mode == 3)))
		file_ref_num = createpref(pref_FSSpec, mode);

	if (mode) return dummyrefnum;
	return file_ref_num;
}
