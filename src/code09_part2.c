/*
 * Realmz 1.2.2 — CODE 9 part 2 (0xA009182A & 0xA0092BCA) decompilation target.
 *
 * Split from src/code09_segment.c to stay safely under THINK C 5.0.1's 32 KB
 * per-file source limit. Contains shareware/registration dialog (DLOG 166)
 * and combat/spell result banner (showresults).
 */

#include "realmz_globals.h"

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr

extern Str255 versionstr;
extern Rect infosmall;
extern char targettype, spelllook2, behind, poisoned, regenerate, attackloop;
extern short damage, specdamage;

extern short Rand(short max);
extern void showresult(short target, short iconid, short val);
extern void sound(short id);
extern void scratch(void);
extern void setfiletype(char *name, char *type);
extern void ploticon3(short id, Rect r);
extern void delay(short ticks);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatemain(short a, short b);
extern void saveback(void);
extern void reg_helper_seg07(short mode);
extern short openscenario(char *name, short mode);
extern void pict(short id, Rect r);
extern void centeronwho(short who);
extern void string(short val);
extern void updatecharshort(short who, short mode);
extern void updatecontrols(void);
extern void bodyground(short who, short mode);
extern void drawbody(short who, short a, short b);

void shareware(void);
void showresults();

/****************************** shareware (CODE 9 + 0x182A, 1240B) ***************************/
/* Displays the registration/about dialog (DLOG 166) and validates serial code in Data D */
void shareware(void)
{
	GrafPtr oldport;
	long unused;
	long num;
	DialogPtr dlg;
	FILE *fp;
	Boolean created = 0;

	sound(10107);
	GetPort(&oldport);
	if (look) saveback();
	num += Rand(32000);
	templong = num;
	fp = fopen(":Data Files:Data D", "rb");
	if (!fp) {
		fp = fopen(":Data Files:Data D", "w+b");
		if (!fp) scratch();
		created = 1;
	}
	if (!fread(&templong, 4, 1, fp)) {
		BitSet(&templong, 8);
		NumToString(templong, tempstr);
		fwrite(&templong, 4, 1, fp);
		ParamText(tempstr, "\pUnregistered Copy", versionstr, "\p");
	} else {
		if (BitTst(&templong, 8)) {
			NumToString(templong, tempstr);
			ParamText(tempstr, "\pUnregistered Copy", versionstr, "\p");
		} else {
			BitSet(&templong, 8);
			NumToString(templong, tempstr);
			fread(demodata, 40, 1, fp);
			ParamText(tempstr, (StringPtr)demodata, versionstr, "\p");
		}
	}
	fclose(fp);
	if (created) setfiletype(":Data Files:Data D", "data");

	dlg = GetNewDialog(166, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	ForeColor(yellowColor);
	GetDItem(dlg, 3, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	ploticon3(417, itemRect);
	sound(30000);
	delay(20);
	sound(10141);
	FlushEvents(everyEvent, 0);

	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent)) {
			if (DialogSelect(&gTheEvent, &gCurrent, &itemHit)) {
				if (itemHit == 11) {
					reg_helper_seg07(1);
					GetDItem(dlg, 16, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					StringToNum(tempstr, &num);
					fp = fopen(":Data Files:Data D", "rb");
					if (!fp) scratch();
					fread(&templong, 4, 1, fp);
					fclose(fp);
					BitSet(&templong, 8);
					templong /= 24;
					templong += 24;
					templong *= 15;
					templong -= 256;
					if (num == templong) {
						fp = fopen(":Data Files:Data D", "rb");
						if (!fp) scratch();
						fread(&templong, 4, 1, fp);
						fclose(fp);
						flashmessage((char *)"\pThanks for supporting Realmz!", 50, 50, 180, 20004);
						fp = fopen(":Data Files:Data D", "rb");
						if (!fp) scratch();
						fread(&templong, 4, 1, fp);
						fclose(fp);
						BitClr(&templong, 8);
						fp = fopen(":Data Files:Data D", "w+b");
						if (!fp) scratch();
						fwrite(&templong, 4, 1, fp);
						fwrite(demodata, 40, 1, fp);
						fclose(fp);
						for (t = 6; t < 20; t++) {
							GetIndString(tempstr, 3, 1);
							GetIndString(tempstr, 6000, t - 5);
							PtoCstr(tempstr);
							if (openscenario((char *)tempstr, 0)) EnableItem(gGame, t);
						}
						DrawMenuBar();
						break;
					} else {
						flashmessage((char *)"\pSorry That is incorrect", 50, 50, 400, 6000);
					}
				}
				if (itemHit == 12) break;
			}
		}
	}
	DisposDialog(dlg);
	SetPort(oldport);
	if (!look) {
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
	} else {
		updatemain(1, 1);
	}
	FlushEvents(everyEvent, 0);
}

/****************************** showresults (CODE 9 + 0x2BCA, 1938B) *************************/
/* Displays combat/spell outcome banner, target sprite, sound effect, and damage overlay */
void showresults(tar, special, from)
short tar;
char special, from;
{
	short type = 0;
	Rect monrect;

	iconhand = 0L;
	SetPort(mainwin);
	if (incombat) {
		if (damage) ObscureCursor();
		pict(156, infosmall);
		monrect = spellrect;
		if ((targettype != 9) && (targettype != 10) && (targettype != 6)) centeronwho(tar);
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
	}
	TextMode(1);
	TextSize(21);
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
						if (behind) sound(monster[from - 10].attacks[0][0] + 600);
						else sound(monster[from - 10].attacks[attackloop][0] + 600);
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
			if ((tar < 9) && (damage)) {
				updatecharshort(tar, 0);
				if (tar == q[lightthresh]) updatecontrols();
			}
			break;
		case -25:
			DrawString("\p Resisted Casters Spell");
			sound(133);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			break;
		case -24:
			DrawString("\p Save Vs Successfull");
			sound(133);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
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
			break;
		case -17:
			DrawString("\p Lost Spell Points");
			sound(693);
			delay(10);
			break;
		case 29:
			string(damage);
			ForeColor(redColor);
			DrawString("\p Pts from Disease");
			sound(10122);
			if (tar < 9) updatecharshort(tar, 1);
			delay(10);
			break;
		case -15:
			DrawString("\p No Effect");
			sound(698);
			delay(10);
			break;
		case -14:
			sound(132);
			DrawString("\p Destroyed");
			break;
		case -13:
			DrawString("\p Turned");
			spelllook2 = 8;
			break;
		case -12:
			DrawString("\p Summoned");
			break;
		case -11:
			ForeColor(yellowColor);
			DrawString("\p Unconscious");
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
			GetIndString(tempstr, 134, (char)special);
			DrawString(tempstr);
			break;
	}

	if ((!inspell) && (incombat)) {
		if (type) {
			if (type > 161) showresult(tar, type, specdamage);
			else showresult(tar, type, damage);
			delay(0);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
		} else {
			delay(0);
		}
	}
	ShowCursor();
}
