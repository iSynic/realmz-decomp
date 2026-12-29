/*
 * Realmz 3.3 - CODE 11 Part C2 (0xA00B4620..0xA00B58C7, 4 functions).
 * Special ability initializer/level-up, spell target HUD, character viewer, and wear.
 */

#include "realmz_globals.h"

#define incombat incombat_33
#define reply reply_33
extern short incombat_33;
extern short reply_33;

extern PixPatHandle greypat;
extern char allowdup;
extern char reducesound;
extern short GlobalLeft;
extern short GlobalTop;
extern short holdval;
extern char gotword[256];

extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum

extern void ploticon3(short id, Rect r);
extern void plotportrait(short id, Rect r, short caste);
extern void pict(short id, Rect r);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void movecalc(short mon);
extern void string(short val);
extern void checkrange(short mon, short x, short y);
extern short checkforitem(short id, short mode, short who);
extern void sound(short id);
extern void ShowStats(void);
extern short showcondition(short a, short b, short mode);
extern void showspecial(void);
extern short Rand(short max);
extern void loaditem(short id);
extern void warn(short id);
extern void calcw(short who);
extern void flashmessage(unsigned char *msg, short x, short y, short a, short b);
extern void getnumber(void);
extern void savecharacter(short who, short mode);

void updatespec(short caste, short mode);
void updatespell();
void viewcharacter();
short wear();

/****************************** updatespec (CODE 11 + 0x4620, 734B) **************************/
/* Initializes (mode 1) or levels up (default) a character's 14 special ability percentages */
void updatespec(short caste, short mode)
{
	char cbase[14][8] = {
		0,0,0,0,2,0,0,0,
		3,3,0,8,20,0,0,0,
		0,0,0,0,0,0,0,0,
		5,3,3,3,0,0,0,0,
		1,2,3,5,15,5,5,10,
		6,5,6,6,8,2,5,3,
		2,3,2,10,20,3,2,5,
		0,5,0,0,15,0,0,0,
		5,6,5,7,12,5,4,5,
		12,10,10,10,0,0,10,0,
		3,10,3,10,25,10,3,4,
		0,10,0,0,25,0,0,0,
		0,10,0,0,30,0,0,0,
		0,0,100,0,-15,100,100,100
	};
	char cgain[14][8] = {
		0,0,0,0,1,0,0,0,
		2,2,0,2,3,0,0,0,
		0,0,0,0,0,0,0,0,
		0,1,0,0,0,0,0,0,
		0,0,0,0,3,2,1,2,
		0,0,0,0,3,0,0,0,
		2,3,2,4,4,0,0,0,
		0,2,0,0,3,0,0,0,
		0,3,0,0,3,0,0,0,
		0,0,0,0,0,0,0,0,
		2,4,2,3,4,0,0,0,
		0,1,0,0,3,0,0,0,
		0,1,0,0,3,0,0,0,
		0,0,0,0,8,0,0,0
	};
	char rbase[14][9] = {
		0,2,2,-2,2,-3,-4,1,-1,
		0,15,-10,10,0,5,5,-5,5,
		85,75,75,90,80,90,95,80,90,
		0,0,0,0,0,0,0,0,0,
		0,10,10,-5,5,5,15,2,-2,
		0,5,0,3,0,4,5,0,2,
		0,5,-3,8,3,0,0,0,4,
		0,2,-5,5,1,0,0,0,2,
		0,0,0,10,0,0,0,0,5,
		0,0,0,0,0,0,0,0,0,
		0,5,5,-5,10,-3,-5,2,-2,
		0,3,3,-5,10,-3,-5,1,-2,
		0,-10,3,-15,15,0,0,10,-3,
		0,0,0,0,0,0,0,0,0
	};
	char demodif[14][9] = {
		-5,-4,-3,-2,-1,1,2,3,4,
		-12,-8,-6,-4,-2,2,4,6,8,
		0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,
		-20,-15,-10,-5,-2,5,8,11,15,
		0,0,0,0,0,0,0,0,0,
		-25,-20,-15,-10,-5,5,10,15,20,
		0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,
		-10,-8,-6,-4,-2,5,10,15,20,
		-25,-20,-15,-10,-5,5,10,15,20,
		-25,-20,-15,-10,-5,5,10,15,20,
		0,0,0,0,0,0,0,0,0
	};
	char range1[10] = { 3,4,5,6,7,17,18,19,20,21 };
	char range2[9] = { 3,4,5,6,7,17,18,19,20 };
	char stmodif[14][10] = {
		-6,-5,-4,-3,-2,1,1,2,3,4,
		-5,-4,-3,-2,-1,1,2,3,4,5,
		0,0,0,0,0,0,0,0,0,0,
		-5,-4,-3,-2,-1,1,2,3,4,5,
		0,0,0,0,0,0,0,0,0,0,
		-75,-60,-45,-30,-15,5,10,15,20,25,
		0,0,0,0,0,0,0,0,0,0,
		-10,-8,-6,-4,-2,2,4,6,8,10,
		0,0,0,0,0,0,0,0,0,0,
		-75,-60,-45,-30,-15,5,10,15,20,25,
		-5,-4,-3,-2,-1,1,2,3,4,5,
		0,0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,0,0
	};

	switch (mode) {
		case 1:
			t = 0;
			while (t < 14) {
				characterl.spec[t] = rbase[t][characterl.race - 1] + cbase[t][caste - 1];
				t++;
			}
			for (tt = 0; tt < 10; tt++) {
				if (range1[tt] == characterl.st) {
					for (t = 0; t < 14; t++) characterl.spec[t] += stmodif[t][tt];
				}
			}
			for (tt = 0; tt < 9; tt++) {
				if (range2[tt] == characterl.de) {
					for (t = 0; t < 14; t++) characterl.spec[t] += demodif[t][tt];
				}
			}
			characterl.spec[2] += characterl.co;
			break;
		default:
			for (t = 0; t < 14; t++) {
				if (cgain[t][caste - 1]) characterl.spec[t] += Rand(cgain[t][caste - 1]);
			}
			break;
	}
	if ((caste != 5) && (caste != 2)) {
		characterl.spec[12] = 0;
		characterl.spec[11] = 0;
		characterl.spec[7] = 0;
		characterl.spec[0] = 0;
	}
	if (caste > 4) characterl.spec[3] = 0;
	for (t = 0; t < 14; t++) {
		if (characterl.spec[t] > 100) characterl.spec[t] = 100;
	}
	/* Added in 3.3: clamp combat/resist stats to 100 */
	if (characterl.dodge > 100) characterl.dodge = 100;
	if (characterl.missile > 100) characterl.missile = 100;
	if (characterl.pad0c > 100) characterl.pad0c = 100;
	if (characterl.magres > 100) characterl.magres = 100;
	if (characterl.damage > 100) characterl.damage = 100;
	if (characterl.f1ef > 100) characterl.f1ef = 100;
}

/****************************** updatespell (CODE 11 + 0x48FE, 304B) *************************/
/* Updates spell targeting range readout and remaining-targets cursor (crsr 147+) */
void updatespell(force)
char force;
{
	static short oldrange;
	Rect box;
	CCrsrHandle compassnew;
	short range;

	checkrange(charup, spellx, spelly);
	range = currange;
	if ((oldrange != range) || (force)) {
		SetPort(mainwin);
		TextSize(18);
		TextFace(bold);
		/* Changed in 3.3: whiteColor instead of redColor */
		ForeColor(whiteColor);
		box.top = 427;
		box.bottom = 445;
		box.left = 479;
		box.right = box.left + 25;
		MoveTo(479, 443);
		EraseRect(&box);
		string(range);
		MoveTo(605, 443);
		string(spellrange);
		compassnew = GetCCursor(147 + numoftar - targetnum);
		SetCCursor(compassnew);
		DisposCCursor(compassnew);
		SetPort(look);
	}
	oldrange = currange;
}

/****************************** viewcharacter (CODE 11 + 0x4A2E, 1760B) **********************/
/* Modal character sheet viewer (DLOG 138) with portrait strip, stat validation, & popups */
void viewcharacter(view, mode)
char view, mode;
{
	short oldchar;
	long grow;
	char *statptr;

	oldchar = charselectnew;
	if (!reducesound) sound(647);
	gGeneration = GetNewDialog(138, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	/* Added in 3.3: BackPixPat, EraseRect, and SetCCursor(sword) */
	BackPixPat(greypat);
	MoveWindow(gGeneration, GlobalLeft + 24, GlobalTop + 15, false);
	ShowWindow(gGeneration);
	EraseRect(&gGeneration->portRect);
	DrawDialog(gGeneration);
	BeginUpdate(gGeneration);
	EndUpdate(gGeneration);
	gCurrent = gGeneration;
	SetCCursor(sword);
	calcw(view);
	characterl = c[view];
	templong = MaxMem(&grow);
	GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
	plotportrait(c[view].portrait, itemRect, c[view].caste);
	for (t = 0; t <= charnum; t++) {
		GetDItem(gGeneration, 73 + t, &itemType, &itemHandle, &itemRect);
		if (t == view) ploticon3(129, itemRect);
		InsetRect(&itemRect, 9, 9);
		plotportrait(c[t].portrait, itemRect, c[t].caste);
	}
	ShowStats();
	charselectnew = view;

recheck:
	statptr = &characterl.st;
	for (t = 0; t < 7; t++) {
		holdval = *statptr++;
		if ((holdval < 3) || (holdval > 25)) {
			switch (t) {
				case 0:
					flashmessage("\pThis characters strength is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 1:
					flashmessage("\pThis characters intelligence is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 2:
					flashmessage("\pThis characters wisdom is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 3:
					flashmessage("\pThis characters dexterity is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 4:
					flashmessage("\pThis characters constitution is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 5:
					flashmessage("\pThis characters karisma is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
				case 6:
					flashmessage("\pThis characters luck is not valid.  Please enter what it should be.  Between 3 and 25", 30, 330, 0, 6000);
					break;
			}
			getnumber();
			StringToNum((StringPtr)gotword, &templong);
			if ((templong > 2) && (templong < 26)) {
				holdval = *statptr--;
				*statptr++ = templong;
				c[charselectnew] = characterl;
				ShowStats();
				savecharacter(charselectnew, 0);
			} else {
				warn(86);
				goto recheck;
			}
		}
	}
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
		/* Changed in 3.3: gate condition/special buttons on look != NULL */
		if (itemHit == 3 && look) {
			downbutton(0);
			if (showcondition(charselectnew, charselectnew, 1) > -1) {
				characterl = c[charselectnew];
				ShowStats();
			}
			upbutton(0);
		}
		if (itemHit == 2 && look) {
			downbutton(0);
			showcondition(charselectnew, charselectnew, 0);
			upbutton(0);
		}
		if (itemHit == 4 && look) {
			downbutton(0);
			characterl = c[charselectnew];
			showspecial();
			gCurrent = gGeneration;
			ShowStats();
		}
		if (itemHit == 5 && look) {
			downbutton(0);
			showcondition(charselectnew, charselectnew, 2);
			upbutton(0);
		}
		SetPort(gGeneration);
		if ((itemHit > 72) && (itemHit < 79) && (mode != 1) && ((itemHit - 73) <= charnum)) {
			GetDItem(gGeneration, 73 + charselectnew, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			ploticon3(129, buttonrect);
			sound(141);
			charselectnew = itemHit - 73;
			GetDItem(gGeneration, 15, &itemType, &itemHandle, &itemRect);
			pict(154, itemRect);
			GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
			plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste);
			calcw(charselectnew);
			characterl = c[charselectnew];
			ShowStats();
			goto recheck;
		}
		if ((itemHit == 72) || (itemHit == 1)) {
			GetDItem(gGeneration, 72, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
		out:
			sound(141);
			DisposDialog(gGeneration);
			charselectnew = oldchar;
			return;
		}
	}
}

/****************************** wear (CODE 11 + 0x510E, 1978B) *******************************/
/* Equips an inventory item if unique/race/caste/slot/hands allow and applies bonuses */
short wear(character, itemnum, play)
short character, itemnum;
char play;
{
	short t;
	Boolean correct;
	short holdtype;
	Rect box2;

	if ((incombat) && (character != q[lightthresh])) {
		warn(10);
		return 0;
	}
	box2.right = 640;
	box2.bottom = 460;
	box2.left = box2.right - 356;
	box2.top = box2.bottom - 119;
	reply = false;
	loaditem(c[character].items[itemnum].id);
	item.type = holdtype = abs(item.type);
	if ((incombat) && (c[character].condition[25])) play = false;
	if (!item.race[c[character].race]) {
		if (play) warn(30);
		goto out;
	}
	if (!item.caste[c[character].caste]) {
		if (play) warn(29);
		goto out;
	}
	/* Changed in 3.3: unique-item check moved after race/caste and gated by !allowdup */
	if ((item.pad1a[1] < 0) && (!allowdup)) {
		for (t = 0; t <= charnum; t++) {
			if (t != character) {
				if (checkforitem(item.itemid, false, t)) {
					if (play) warn(79);
					goto out;
				}
			}
		}
	}
	if (item.type > 19) {
		if (play) warn(48);
		goto out;
	}
	if (item.type > 1) {
		if (c[character].armor[item.type]) {
			correct = false;
			for (t = 0; t <= c[character].numitems; t++) {
				loaditem(c[character].items[t].id);
				if ((abs(item.type) == holdtype) && (c[character].items[t].equip)) correct = true;
			}
			if (correct) {
				warn(9);
				goto out;
			} else {
				loaditem(c[character].items[itemnum].id);
				item.type = holdtype = abs(item.type);
				c[character].armor[item.type] = 0;
				if (item.nohands) c[character].nohands = 0;
			}
		}
	}
	switch (item.type) {
		case 2:
			if ((c[character].nohands < 2) && (!c[character].armor[2])) {
				if (item.nohands + c[character].nohands > 2) {
					if (play) warn(8);
					goto out;
				}
				c[character].armor[2] = item.itemid;
				c[character].weaponsound = item.sound;
				c[character].nohands += item.nohands;
				if (c[character].items[itemnum].ident) c[character].weaponnum = 1;
				else c[character].weaponnum = 0;
				reply = true;
				*((char *)&c[character].pad6a2) = false;
			}
			break;
		case 15:
			if (!c[character].armor[15]) {
				c[character].armor[15] = item.itemid;
				if (c[character].items[itemnum].ident) c[character].missilenum = 1;
				else c[character].missilenum = 0;
				*((char *)&c[character].pad6a2) = true;
				reply = true;
			}
			break;
		case 3:
			if (c[character].nohands + item.nohands > 2) {
				if (play) warn(8);
				goto out;
			}
			c[character].armor[3] = item.itemid;
			c[character].nohands++;
			reply = true;
			break;
		case 0:
			if ((c[character].armor[0] == 0) || (c[character].armor[1] == 0)) {
				reply = true;
				if (c[character].armor[0] == 0) c[character].armor[0] = item.itemid;
				else c[character].armor[1] = item.itemid;
				if (c[character].armor[0] == c[character].armor[1]) {
					c[character].armor[1] = 0;
					reply = false;
					if (play) warn(31);
					goto out;
				}
			} else {
				warn(9);
				goto out;
			}
			break;
		default:
			c[character].armor[item.type] = item.itemid;
			reply = true;
			break;
	}
	if (reply) {
		c[character].items[itemnum].equip = true;
		characterr = c[character];
		c[character].magst += item.st;
		c[character].ac += item.ac;
		c[character].maglu += item.lu;
		c[character].magres += item.magres;
		c[character].spellpointsmax += item.spellpoints;
		c[character].spellpoints += item.spellpoints;
		c[character].damage += item.damage;
		c[character].movebonus += item.movement;
		movecalc(character);
		if ((item.sp1 > 59) && (item.sp1 < 100)) c[character].condition[item.sp2] = 0;
		if ((item.sp1 > 19) && (item.sp1 < 60)) {
			if (c[character].condition[item.sp1 - 20] > -1) c[character].condition[item.sp1 - 20] = 0;
			c[character].condition[item.sp1 - 20] += item.sp2;
		}
		if (item.sp3) {
			if (item.sp3 < 0) c[character].special[abs(item.sp3) - 1] += item.sp5;
			else if (item.sp3 < 16) c[character].spec[item.sp3 - 1] += item.sp5;
			else partycondition[item.sp3 - 30] -= item.sp5;
		}
		if (item.sp4) {
			if (item.sp4 < 0) c[character].special[abs(item.sp4) - 1] += item.sp5;
			else if (item.sp4 < 16) c[character].spec[item.sp4 - 1] += item.sp5;
			else partycondition[item.sp4 - 30] -= item.sp5;
		}
	}
	if (reply) if ((item.sound) && (play)) sound(600 + item.sound);
out:
	select[character] = reply;
	return reply;
}
