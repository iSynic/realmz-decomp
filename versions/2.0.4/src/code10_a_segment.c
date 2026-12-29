/*
 * Realmz 2.0.4 - CODE 10 Part A (Functions 0-6: 0x0004..0x1F6E).
 *
 * showresults, showspellinfo, spellinfoupdate, ShowStats, showtargets_10,
 * spelllist, spelleffect.
 */

#include "realmz_globals.h"

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char type0;
	char type1;
	char pad2a_0[8];
	char attacks[6][4];
	char pad2a_post[2];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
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
} MonsterRecord204;

extern MonsterRecord204 monster204[];
extern MonsterRecord204 monpick204;
extern short incombat204;
extern short inspell204;
extern short defaultfont;
#define monster monster204
#define monpick monpick204
#define incombat incombat204
#define inspell inspell204

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
extern char *stub_strncat(char *dst, char *src, short n);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr
#define strncat stub_strncat

extern GrafPtr thePort;
extern Rect spellrect2;
extern Rect bigspellrect;
extern Rect bodyrect;
extern Rect infosmall;
extern Rect lookrect;
extern BitMap gmaps;
extern short itemused;
extern short damage, specdamage, oldspeed;
extern short winx, winy;
extern short canundo;
extern short poisoned, regenerate;
extern char behind, attackloop, rotate;
extern char target[20][2];

extern void string(short val);
extern void DialogNumLong(short item, long val);
extern void DialogNum(short item, short val);
extern void DialogStr(short item, Str255 str);
extern void fastplot(short tile, Rect r, short a, short b);
extern void sound(short id);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void delay(short ticks);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void updatecontrols(void);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);
extern void centeronwho(short who);
extern void showresult(short target, short iconid, short val);
extern void plotportrait(short id, Rect r, short caste);
extern void downbutton();
extern void upbutton();

void showresults(short tar, short special, short from);
void showspellinfo(void);
void spellinfoupdate(void);
void ShowStats(void);
void showtargets_10();
void spelllist();
void spelleffect(short t);

/****************************** showresults (CODE 10 + 0x0004, 2548B) **************************/
void showresults(short tar, short special, short from)
{
	short t = 0;
	short type = 0;
	Rect monrect;

	iconhand = 0L;
	canundo = rotate = 0;
	SetPort(mainwin);
	if (incombat) {
		if (damage) HideCursor();
		pict(156, infosmall);
		monrect = spellrect;
		if ((spellinfo[23] != 9) && (spellinfo[23] != 10) && (spellinfo[23] != 6))
			centeronwho(tar);
		if (tar > 9) {
			temp = monster[tar - 10].f62;
			if (monster[tar - 10].lr == 1) temp += 308;
			iconhand = GetCIcon(temp);
			size = monster[tar - 10].size;
		} else {
			size = 0;
			iconhand = GetCIcon(c[tar].iconid);
		}
		if ((size == 2) || (size == 0)) {
			monrect.top += 16;
			monrect.bottom -= 16;
		}
		if ((size == 1) || (size == 0)) {
			monrect.left += 16;
			monrect.right -= 16;
		}
		EraseRect(&spellrect);
		if (iconhand) {
			PlotCIcon(&monrect, iconhand);
			DisposCIcon(iconhand);
		}
	} else {
		TextFace(bold);
		RGBBackColor(&greycolor);
		EraseRect(&textrect);
	}
	TextMode(1);
	TextSize(21);
	TextFont(font);
	if (incombat) MoveTo(420, 440);
	else MoveTo(30, 400);
	ForeColor(yellowColor);

	switch (special) {
		case 0:
			string(abs(damage));
			ForeColor(redColor);
			if (poisoned) {
				sound(684);
				DrawString("\p Pts From Poison");
				specdamage = damage;
				type = 165;
				goto bypass;
			}
			if (regenerate) {
				sound(626);
				regenerate = FALSE;
				DrawString("\p Pts Regeneration");
				goto bypass;
			}
			if ((!inspell) && (incombat)) {
				SetPort(mainwin);
				if (from > 9) {
					if (monster[from - 10].weapon) {
						sound(item.sound + 600);
						type = 160;
					} else {
						type = 161;
						if (behind) sound(monster[from - 10].attacks[0][2] + 600);
						else {
							if (monster[from - 10].attacks[attackloop][0])
								sound(monster[from - 10].attacks[attackloop][2] + 600);
							else
								sound(monster[from - 10].attacks[0][2] + 600);
						}
					}
				} else {
					if (behind > 0) {
						if (behind == 2) DrawString("\p Pts Critical Hit");
						else DrawString("\p Pts From Behind");
						behind = 0;
					} else if (behind < 0) {
						switch (behind) {
							case -1: DrawString("\p Pts Backstabing"); break;
							case -2: DrawString("\p Pts Critical Hit"); break;
							default: behind = 0; goto dmg_text;
						}
					}
					sound(c[from].weaponsound + 600);
					if (c[from].armor[2]) type = 160;
					else type = 161;
					if (behind == 1) {
						DrawString("\p Pts From Behind");
						goto bypass;
					}
				}
			}
		dmg_text:
			if (damage > -1) DrawString("\p Points Damage");
			else if (damage < 0) {
				DrawString("\p Points Healing");
				if ((tar > 9) && (monster[tar - 10].stamina > monster[tar - 10].staminamax)) {
					monster[tar - 10].stamina = monster[tar - 10].staminamax;
				}
			}
		bypass:
			if (damage) {
				if (tar < 9) {
					c[tar].pad1a = TRUE;
					updatecharshort(tar, 0);
					if (tar == q[lightthresh]) updatecontrols();
				} else {
					monster[tar - 10].pad4_c = TRUE;
				}
			}
			break;
		case -33:
			DrawString("\pFrightened!");
			sound(651);
			type = 166;
			break;
		case -32:
			DrawString("\pParalyzed!");
			sound(651);
			type = 166;
			break;
		case -31:
			DrawString("\pCursed");
			sound(651);
			type = 166;
			break;
		case -30:
			DrawString("\pStupid");
			sound(651);
			type = 166;
			break;
		case -29:
			DrawString("\pEntangled");
			sound(651);
			type = 166;
			break;
		case -28:
			DrawString("\pYou are poisoned");
			sound(651);
			type = 165;
			break;
		case -27:
			DrawString("\pConfused");
			sound(651);
			type = 166;
			break;
		case -26:
			DrawString("\pCharmed");
			sound(651);
			type = 166;
			break;
		case -25:
			DrawString("\pResists Spell");
			sound(133);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			delay(0);
			delay(20);
			if (!incombat) EraseRect(&textrect);
			break;
		case -24:
			DrawString("\pSave Vs Successful");
			sound(133);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			delay(0);
			delay(20);
			if (!incombat) EraseRect(&textrect);
			break;
		case -23:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Mental Damage");
			type = 166;
			break;
		case -22:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Chemical Burn");
			type = 165;
			break;
		case -21:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Shock Damage");
			type = 164;
			break;
		case -20:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Cold Damage");
			type = 163;
			break;
		case -19:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Fire Damage");
			type = 162;
			break;
		case -18:
			DrawString("\p Lost Experience");
			sound(693);
			delay(40);
			break;
		case -17:
			DrawString("\p Lost Spell Points");
			sound(693);
			delay(40);
			break;
		case 29:
			string(damage);
			ForeColor(redColor);
			DrawString("\p Pts from Disease");
			sound(10122);
			if (tar < 9) updatecharshort(tar, 1);
			delay(0);
			break;
		case -15:
			DrawString("\pNeed Stronger Magic!");
			sound(698);
			delay(60);
			break;
		case -14:
			sound(132);
			DrawString("\p Destroyed");
			break;
		case -13:
			DrawString("\p Turned");
			spellinfo[20] = 8;
			break;
		case -12:
			DrawString("\p Summoned");
			break;
		case -11:
			ForeColor(yellowColor);
			if (!initems) DrawString("\p Unconscious");
			sound(132);
			if (tar < 9) {
				c[tar].traiter = 0;
				updatecharshort(tar, 1);
			}
			break;
		case -10:
			DrawString("\p Dodged Missile");
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			break;
		case -9:
			DrawString("\p Spell Failed");
			break;
		case -8:
			DrawString("\p Flees From Battle");
			break;
		case -7:
			DrawString("\p Surrenders");
			break;
		case -6:
			DrawString("\p Running Away");
			break;
		case -5:
			DrawString("\p Guarding");
			break;
		case -4:
			DrawString("\p Immune");
			sound(133);
			bodyground(t, 0);
			drawbody(t, 0, 0);
			break;
		case -3:
			DrawString("\p Resisted Magic");
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			break;
		case -2:
			DrawString("\p Death");
			sound(132);
			if (tar < 9) updatecharshort(tar, 1);
			break;
		case -1:
			DrawString("\p Miss");
			if (behind) {
				ForeColor(redColor);
				DrawString("\p From Behind");
				ForeColor(blackColor);
			}
			sound(650);
			break;
		default:
			if (!initems) {
				GetIndString(tempstr, 134, special);
				DrawString(tempstr);
				delay(0);
				if (!incombat) EraseRect(&textrect);
			}
			break;
	}

	if ((!inspell) && (incombat)) {
		if (type) {
			if (type > 161) showresult(tar, type, specdamage);
			else showresult(tar, type, damage);
			delay(0);
			delay(30 - oldspeed * 2);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
		} else {
			delay(0);
		}
	}
	poisoned = behind = type = 0;
	ShowCursor();
}

/****************************** showspellinfo (CODE 10 + 0x09F8, 520B) ****************************/
void showspellinfo(void)
{
	short tempint;

	spellrect2 = spellrect;
	tempint = 10000;
	switch (spellinfo[23]) {
	case 5:
		if (spellinfo[24])
			tempint = 9999 + spellinfo[24];
		else
			tempint = 10215;
		break;
	case 9:
		tempint = 10211;
		break;
	case 10:
		tempint = 10210;
		break;
	case 11:
		tempint = 10212;
		break;
	case 6:
		tempint = 10213;
		break;
	case 4:
		tempint = 9999 + powerlevel;
		break;
	case 3:
		tempint = 9999 + spellinfo[24];
		break;
	case 7:
		tempint = 10214;
		break;
	}
	if (spellinfo[25] == 58)
		tempint = 10013 + spellinfo[24];

	SetPort(mainwin);
	BackColor(whiteColor);
	iconhand = 0L;
	iconhand = GetCIcon(tempint);
	if (iconhand) {
		PlotCIcon(&spellrect, iconhand);
		CopyBits(&(**iconhand).iconBMap, &gmaps,
			&(**iconhand).iconPMap.bounds, &bigspellrect, 0, 0L);
		DisposeCIcon(iconhand);
	}
	if (spellinfo[0] + spellinfo[1] > 0) {
		itemRect = spellrect;
		itemRect.bottom -= 32;
		itemRect.right -= 32;
		OffsetRect(&itemRect, 0, -5);
		iconhand = GetCIcon(14022);
		PlotCIcon(&itemRect, iconhand);
		DisposeCIcon(iconhand);
	}
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	TextSize(14);
	MoveTo(369, 402);

	itemused = 0;
	GetIndString(tempstr, 1000 * (castcaste + 1) + castlevel, castnum + 1);
	DrawString(tempstr);
	TextMode(1);
	TextSize(16);
	ForeColor(redColor);
	MoveTo(548, 385);
	string(powerlevel);
}

/****************************** spellinfoupdate (CODE 10 + 0x0C00, 834B) **************************/
void spellinfoupdate(void)
{
	short tempint;

	ForeColor(yellowColor);
	DialogNum(13, spellinfo[13] * powerlevel + spellinfo[11]);
	DialogNum(50, spellinfo[14] * powerlevel + spellinfo[12]);

	DialogNum(14, abs(spellinfo[18] * powerlevel + spellinfo[16]));
	DialogNum(15, abs(spellinfo[19] * powerlevel + spellinfo[17]));

	DialogNum(18, abs(spellinfo[15] + spellinfo[22] * powerlevel));

	tempint = 1;
	if (spellinfo[23] < 1)
		tempint = powerlevel;
	DialogNum(19, tempint);

	if (spellinfo[26] < 1) {
		DialogStr(52, "\pVs");
		DialogStr(53, "\p");
	} else {
		if ((spellinfo[8] == 1) || (spellinfo[8] > 2))
			DialogStr(52, "\pNo");
		else if (!spellinfo[9])
			DialogStr(52, "\pYes");
		else
			DialogNum(52, powerlevel * spellinfo[9]);
	}

	if (spellinfo[8] > 1)
		DialogStr(53, "\pNo");
	else if ((!spellinfo[7]) && (!spellinfo[4]))
		DialogStr(53, "\pYes");
	else
		DialogNum(53, spellinfo[4] + powerlevel * spellinfo[7]);

	RGBForeColor(&cyancolor);
	TextSize(26);
	TextFont(font);
	DialogNum(54, powerlevel);
	TextFont(defaultfont);
	TextSize(12);
	ForeColor(yellowColor);

	tempint = 10000;
	switch (spellinfo[23]) {
	case 5:
		if (spellinfo[24])
			tempint = 9999 + spellinfo[24];
		else
			tempint = 10215;
		break;
	case 9:
		tempint = 10211;
		break;
	case 10:
		tempint = 10210;
		break;
	case 11:
		tempint = 10212;
		break;
	case 6:
		tempint = 10213;
		break;
	case 4:
		tempint = 9999 + powerlevel;
		break;
	case 3:
		tempint = 9999 + spellinfo[24];
		break;
	case 7:
		tempint = 10214;
		break;
	}
	GetDItem(gCurrent, 16, &itemType, &itemHandle, &itemRect);
	ploticon3(tempint, itemRect);
	if ((incombat) && (spellinfo[0] + spellinfo[1] > 0)) {
		itemRect.bottom -= 32;
		itemRect.right -= 32;
		OffsetRect(&itemRect, 0, -5);
		iconhand = GetCIcon(14022);
		PlotCIcon(&itemRect, iconhand);
		DisposeCIcon(iconhand);
	}
}

/****************************** ShowStats (CODE 10 + 0x0F42, 1322B) ****************************/
void ShowStats(void)
{
	short t;
	char conditionindex = 0;
	char special[50], specialindex;

	gCurrent = gGeneration;
	SetPort(gGeneration);
	TextSize(20);
	TextFace(bold);
	TextFont(font);
	RGBForeColor(&cyancolor);
	DialogNum(19, characterl.st + characterl.magst);
	DialogNum(20, characterl.in);
	DialogNum(21, characterl.wi);
	DialogNum(22, characterl.de);
	DialogNum(23, characterl.co + characterl.magco);
	DialogNum(24, characterl.lu);
	DialogNum(25, characterl.ch + characterl.maglu);
	DialogNum(26, characterl.movementmax + characterl.movebonus);
	templong = characterl.age / 365;
	DialogNumLong(71, templong);

	TextSize(14);
	GetIndString(tempstr, 900 + characterl.caste, characterl.level);
	DialogStr(33, tempstr);
	TextSize(20);
	ForeColor(yellowColor);
	DialogNum(64, characterl.money[0]);
	DialogNum(65, characterl.money[1]);
	DialogNum(66, characterl.money[2]);

	TextSize(16);
	DialogNumLong(45, *(long *)characterl.pad5_44);
	GetIndString(tempstr, 131, characterl.caste);
	DialogStr(46, tempstr);
	GetIndString(tempstr, 129, characterl.race);
	DialogStr(47, tempstr);
	GetIndString(tempstr, 130, characterl.pad3c_b);
	DialogStr(48, tempstr);
	if (characterl.gender == 1)
		DialogStr(49, "\pMale");
	else
		DialogStr(49, "\pFemale");

	TextSize(20);
	DialogNum(50, characterl.load);
	DialogNum(51, characterl.loadmax);
	DialogNum(34, characterl.missile);
	DialogNum(35, characterl.dodge);
	DialogNum(36, characterl.pad0c);

	RGBForeColor(&cyancolor);
	DialogNum(32, characterl.level);
	for (t = 0; t < 8; t++)
		DialogNum(t + 37, characterl.save[t]);

	CtoPstr(characterl.name);
	DialogStr(67, (unsigned char *)characterl.name);
	PtoCstr((unsigned char *)characterl.name);

	RGBForeColor(&cyancolor);
	DialogNum(52, characterl.damage);
	DialogNum(53, characterl.tohit);

	if (((characterl.caste == 3) || (characterl.caste > 5)) && (characterl.spellpointsmax)) {
		DialogNum(54, characterl.spellpoints);
		DialogNum(55, characterl.spellpointsmax);
	} else {
		DialogStr(54, "\p");
		DialogStr(55, "\p");
	}
	DialogNum(56, characterl.stamina);
	DialogNum(57, characterl.staminamax);
	DialogNum(58, characterl.ac);
	DialogNum(59, characterl.magres);

	TextSize(13);
	ForeColor(yellowColor);
	specialindex = 0;
	for (t = 0; t < 4; t++)
		DialogStr(60 + t, "\p");
	for (t = 0; t < 12; t++) {
		if (characterl.special[t]) {
			strcpy(special, "");
			if (characterl.special[t] > 0)
				strcpy(special, "+ ");
			else
				strcpy(special, "");
			NumToString(characterl.special[t], tempstr);
			PtoCstr(tempstr);
			strncat(special, (char *)tempstr, 3);
			GetIndString(tempstr, 132, t + 1);
			PtoCstr(tempstr);
			strncat(special, (char *)tempstr, 45);
			CtoPstr(special);
			if (specialindex < 4)
				DialogStr(60 + specialindex++, (unsigned char *)special);
		}
	}
	TextSize(14);
	for (t = 0; t < 5; t++)
		DialogStr(27 + t, "\p");
	for (t = 0; t < 40; t++) {
		if (characterl.condition[t]) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(27 + conditionindex++, tempstr);
			if (conditionindex == 5)
				return;
		}
	}
}

/****************************** showtargets_10 (CODE 10 + 0x146C, 442B) ****************************/
void showtargets_10(where)
char where;
{
	if (spellinfo[23] > 1)
		return;
	if (!targetnum)
		return;
	SetPort(look);

	for (t = 0; t < targetnum; t++) {
		if (target[t][1] == 1) {
			icon.top = 32 * pos[target[t][0]][1];
			icon.left = 32 * pos[target[t][0]][0];
		} else if (target[t][1] == 2) {
			icon.top = 32 * monpos[target[t][0] - 10][1];
			icon.left = 32 * monpos[target[t][0] - 10][0];
			size = monster[target[t][0] - 10].size;
			if ((size == 1) || (size == 3))
				icon.top -= 16;
			if (size > 1)
				icon.left -= 16;
		} else if (target[t][0] != -1) {
			icon.top = 32 * (target[t][1] - fieldy);
			icon.left = 32 * (target[t][0] - fieldx);
			size = monpick.size;
			if ((size == 1) || (size == 3))
				icon.top -= 16;
			if (size > 1)
				icon.left -= 16;
		}
		icon.bottom = icon.top + 32;
		icon.right = icon.left + 32;
		fastplot(5, icon, 36, where);
	}
}

/****************************** spelllist (CODE 10 + 0x1626, 1772B) ****************************/
void spelllist(lockflag)
Boolean lockflag;
{
	short spelllevel, oldlevel;
	short oldhit, t;
	Rect light;
	DialogPtr spellwin;
	CharRecord lock;
	Boolean skiptest;

	sound(3000);
	oldlevel = 0;
	lock = characterl;
	spellwin = GetNewDialog(135, 0L, (WindowPtr)-1L);
	MoveWindow(spellwin, winx + 1, winy + 1, FALSE);
	ShowWindow(spellwin);
	SetPort(spellwin);
	gCurrent = spellwin;
	ForeColor(yellowColor);
	DrawDialog(spellwin);
	BeginUpdate(spellwin);
	EndUpdate(spellwin);
	GetDItem(spellwin, 34, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste);
	TextSize(20);
	TextFont(font);
	CtoPstr(characterl.name);
	DialogStr(33, (unsigned char *)characterl.name);
	PtoCstr((unsigned char *)characterl.name);
	TextSize(12);
	TextFont(defaultfont);

	for (t = 0; t < 7; t++)
		DialogNum(24 + t, characterl.pad3b[t]);

	spelllevel = 0;
	oldhit = 10;
	GetDItem(spellwin, 23, &itemType, &itemHandle, &light);
	pict(131, light);
	GetDItem(spellwin, 9, &itemType, &itemHandle, &itemRect);
	pict(130, itemRect);
	GetDItem(spellwin, 2, &itemType, &itemHandle, &buttonrect);
	downbutton(FALSE);

	light.top += 3;
	light.left = 152;
	light.right = 161;
	light.bottom = light.top + 9;
	DialogStr(36, "\p");

	for (t = 0; t < 12; t++) {
		GetDItem(spellwin, 10 + t, &itemType, &itemHandle, &buttonrect);
		buttonrect.left -= 2;
		buttonrect.top--;
		if (characterl.spellbook[spelllevel][t]) {
			DrawPicture(picLightGreen, &light);
			downbutton(FALSE);
			if (lockflag)
				DrawPicture(picLightRed, &light);
		} else {
			upbutton(FALSE);
			ForeColor(yellowColor);
		}
		GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, t + 1);
		DialogStr(10 + t, tempstr);
		light.top += 17;
		light.bottom += 17;
	}

	for (;;) {
over:
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(spellwin, itemHit, &itemType, &itemHandle, &buttonrect);
		if ((itemHit == 1) || (itemHit == 32)) {
			for (t = 0; t < 7; t++) {
				if (characterl.pad3b[t]) {
					sound(6000);
					goto over;
				}
			}
			ploticon3(129, buttonrect);
			goto out;
		}
		if ((itemHit < 9) && (itemHit > 1)) {
			GetDItem(spellwin, 9, &itemType, &itemHandle, &itemRect);
			pict(130, itemRect);
			downbutton(FALSE);
			sound(137);
			spelllevel = itemHit - 2;
			GetDItem(spellwin, 23, &itemType, &itemHandle, &light);
			pict(131, light);
			light.top += 2;
			light.bottom = light.top + 9;
			light.left = 152;
			light.right = 161;
			ForeColor(yellowColor);
			for (t = 0; t < 12; t++) {
				GetDItem(spellwin, 10 + t, &itemType, &itemHandle, &buttonrect);
				buttonrect.left -= 2;
				buttonrect.top--;
				if (characterl.spellbook[spelllevel][t])
					downbutton(FALSE);
				else {
					upbutton(FALSE);
					ForeColor(yellowColor);
				}
				if ((lock.spellbook[spelllevel][t]) && (lockflag))
					DrawPicture(picLightRed, &light);
				else if (characterl.spellbook[spelllevel][t])
					DrawPicture(picLightGreen, &light);
				light.top += 17;
				light.bottom += 17;
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, t + 1);
				DialogStr(10 + t, tempstr);
			}
		}
		if ((itemHit > 9) && (itemHit < 22)) {
			ForeColor(yellowColor);
			GetIndString(tempstr, -(1000 * (characterl.caste - 5) + spelllevel), itemHit - 9);
			DialogStr(39, tempstr);
			GetIText(itemHandle, tempstr);
			skiptest = FALSE;
			if (((!lock.spellbook[spelllevel][itemHit - 10]) &&
				(characterl.spellbook[spelllevel][itemHit - 10]) && (lockflag)) ||
				((!lockflag) && (characterl.spellbook[spelllevel][itemHit - 10]))) {
				buttonrect.left -= 2;
				buttonrect.top--;
				upbutton(FALSE);
				ForeColor(yellowColor);
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, itemHit - 9);
				DialogStr(itemHit, tempstr);
				sound(144);
				light.top = 204 + (itemHit - 10) * 17;
				light.left = 152;
				light.right = 161;
				light.bottom = light.top + 9;
				DrawPicture(picLightYellow, &light);
				characterl.spellbook[spelllevel][itemHit - 10] = 0;
				characterl.pad3b[spelllevel]++;
				DialogNum(24 + spelllevel, characterl.pad3b[spelllevel]);
				skiptest = TRUE;
			}
			if ((characterl.spellbook[spelllevel][itemHit - 10] == 0) &&
				(characterl.pad3b[spelllevel] > 0) && (!skiptest)) {
				buttonrect.left -= 2;
				buttonrect.top--;
				downbutton(FALSE);
				GetIndString(tempstr, 1000 * (characterl.caste - 5) + spelllevel, itemHit - 9);
				DialogStr(itemHit, tempstr);
				ForeColor(yellowColor);
				sound(145);
				light.top = 204 + (itemHit - 10) * 17;
				light.bottom = light.top + 9;
				light.left = 152;
				light.right = 161;
				DrawPicture(picLightGreen, &light);
				characterl.spellbook[spelllevel][itemHit - 10] = 1;
				characterl.pad3b[spelllevel]--;
				DialogNum(24 + spelllevel, characterl.pad3b[spelllevel]);
			}
		}
	}
out:
	DisposDialog(spellwin);
}

/****************************** spelleffect (CODE 10 + 0x1D12, 604B) ****************************/
void spelleffect(short t)
{
	short start, tt, end;
	Rect store, temprect;

	store.top = store.left = 0;
	store.bottom = store.right = 64;

	if (!spellinfo[20])
		start = 12032;
	else
		start = (spellinfo[20] * 8) + 11992;

	if (!incombat) {
		bodyrect.top = 50 * t + 9;
		bodyrect.bottom = bodyrect.top + 32;
		bodyrect.left = 339;
		bodyrect.right = bodyrect.left + 32;
		if ((itemused) && (initems))
			SetPort(itemswindow);
		else
			SetPort(mainwin);
		ForeColor(blackColor);
		BackColor(whiteColor);
		CopyBits(&thePort->portBits, *gbuff2, &bodyrect, &store, 0, 0L);
		tt = start;
		end = start + 8;
		for (; tt < end; tt++) {
			CopyBits(*gbuff2, &thePort->portBits, &store, &bodyrect, 0, 0L);
			ploticon3(tt, bodyrect);
			delay(1 + delayspeed / 30);
		}
		updatechar(t, 1);
		RGBBackColor(&greycolor);
	} else {
		SetPort(look);
		bodyground(t, 0);
		drawbody(t, 0, 0);
		if ((spellinfo[23] == 9) || (spellinfo[23] == 10)) {
			drawbody(t, TRUE, 0);
			delay(10);
			drawbody(t, 0, 0);
			return;
		}
		CopyBits(&look->portBits, *gbuff2, &bodyrect, &store, 0, 0L);
		for (tt = start; tt < start + 8; tt++) {
			if (SectRect(&bodyrect, &lookrect, &temprect))
				CopyBits(*gbuff2, &look->portBits, &store, &bodyrect, 0, 0L);
			ploticon3(tt, bodyrect);
			delay(1 + delayspeed / 30);
		}
		if (SectRect(&bodyrect, &lookrect, &temprect))
			CopyBits(*gbuff2, &look->portBits, &store, &bodyrect, 0, 0L);
	}
}
