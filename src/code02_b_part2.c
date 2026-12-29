/*
 * Realmz 1.2.2 -- CODE 2b part 2 (0xA0025DDA..0xA0027DE3).
 *
 * Line-of-sight check, spell casting dialog, spell list rendering,
 * combat field centering, and spell projectile animation.
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern unsigned char f70e_a, f70f_b;
extern char encountflag;
extern Rect backrect;
extern BitMap **gbuff1;
extern char blankround;
extern char showcast;
extern short curControlValue;
extern short loop_g;
extern char monsterup;
extern char target_g[20][2];
extern char track[60];
extern char defaultspell;
extern char lastcaste;
extern char lastspell[6][2];

extern short check_43a(short tile, short a, short b);
extern void loadspell(short caste, short lvl, short num);
extern void upbutton(short flag);
extern void downbutton(short flag);
extern void DialogStr(short item, Str255 str);
extern void DialogNum(short item, short val);
extern void bodyground(short who, ...);
extern void showque(void);
extern void drawbody(short who, short a, short b);
extern void showtargets(short mode);
extern void ploticon3(short id, Rect r);
extern void pict(short id, Rect r);
extern void center_who(short who);
extern void sound(short id);
extern void fastplot(short tile, Rect r, short a, short b);
extern void resolvespell(void);
extern void spelltargets(short lp, short m);
extern void in_func(void);
extern void out_func(void);
extern short cancast(short who);
extern void warn(short id);
extern void spellinfoupdate(void);

short cansee();
short castspell(void);
void showspelllist(void);
void centerfield();
void centerpict();

/***************************** cansee (CODE 2 + 0x5DDA, 630B) *******************************/
/* Raycasts between two combat grid tiles to test line-of-sight */
short cansee(fromx, fromy, tox, toy)
char fromx, fromy, tox, toy;
{
	register short t;
	register char newhit;
	Rect orig, dest, pad;
	float deltx, delty, stepx, stepy, partx, party, steps;

	orig.top = fromy * 32;
	orig.left = fromx * 32;

	dest.top = toy * 32;
	dest.left = tox * 32;

	deltx = dest.left - orig.left;
	delty = dest.top - orig.top;

	steps = delayspeed + 128;
	stepx = deltx / steps;
	stepy = delty / steps;

	partx = orig.left;
	party = orig.top;

	for (t = 0; t < delayspeed + 128; t++) {
		newhit = field[fieldx + (orig.left + 16) / 32][fieldy + (orig.top + 16) / 32];
		if (check_43a(newhit, f70e_a, f70f_b))
			return 0;

		party += stepy;
		partx += stepx;

		orig.top = party;
		orig.left = partx;
	}
	return 1;
}

/**************************** castspell (CODE 2 + 0x6050, 4158B) ****************************/
/* Modal spell selection dialog: caster cycling, level/spell/power choice, and SP deduction */
short castspell(void)
{
	Rect light, pad_rect, typerect;
	short pad_s;
	short tempcaste;
	char type;
	Boolean loop, nopower;
	char def;
	unsigned char tries, t;
	Boolean oldred;

	tries = 0;
	oldred = 0;
	in_func();

	if (incombat) charselectnew = charup;
	powerlevel = 1;
	nopower = 0;
	def = 2;

selectagain:
	if (!cancast(charselectnew)) {
		charselectnew++;
		if (charselectnew > charnum + 1) {
			charselectnew = 0;
			tries++;
			if (tries > 2) {
				warn(13);
				return 1100;
			}
		}
		goto selectagain;
	}

	inspell = 1;
	spellwindow = GetNewDialog(144, 0L, (WindowPtr)-1L);
	sound(20002);
	gCurrent = spellwindow;
	SetPort(spellwindow);

	if ((incombat) || (!charnum)) {
		DialogStr(45, (StringPtr)"\p");
		ploticon3(0, itemRect);
	}

	DialogStr(49, (StringPtr)"\p");
	ploticon3(c[charselectnew].portrait, itemRect);

	light.top = -50;
	light.bottom = -20;
	light.left = -20;
	light.right = -10;

	SetCCursor(sword);
	ForeColor(yellowColor);

	CtoPstr(c[charselectnew].name);
	DialogStr(43, (StringPtr)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);
	DialogNum(44, c[charselectnew].spellpoints);
	DialogStr(51, (StringPtr)"\p");
	SetRect(&typerect, 0, 0, 0, 0);

wayback:
	tempcaste = c[charselectnew].caste;
	if (tempcaste == 3) tempcaste = 7;

	if (defaultspell) {
		castlevel = lastspell[charselectnew][0];
		castnum = lastspell[charselectnew][1];
		if ((castnum > -1) || (lastcaste != tempcaste)) {
			if (castnum > -1) SetPort(spellwindow);
			showspelllist();
			if (castnum > -1) {
				loadspell(tempcaste - 6, castlevel, castnum);
				GetDItem(spellwindow, 17, &itemType, &itemHandle, &light);
				if (def == 2) SetIText(itemHandle, (StringPtr)"\p");
				pict(131, light);

				light.top += 17 * castnum + 2;
				light.left += 2;
				light.right -= 2;
				light.bottom = light.top + 9;

				if (((incombat) && (spellinfo[28])) || ((!incombat) && (spellinfo[29])) ||
					((unsigned char)scribing == 2) || (encountflag)) {
					DrawPicture(picLightGreen, &light);
					RGBForeColor(&cyancolor);
					GetDItem(spellwindow, castnum + 1, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					DialogStr(castnum + 1, tempstr);
					ForeColor(yellowColor);
				} else {
					DrawPicture(picLightRed, &light);
					oldred = 1;
				}

				GetDItem(spellwindow, 46, &itemType, &itemHandle, &itemRect);
				if (def == 2) SetIText(itemHandle, (StringPtr)"\p");
				pict(130, itemRect);

				GetDItem(spellwindow, 23 + castlevel, &itemType, &itemHandle, &buttonrect);
				downbutton(0);

				if (spellinfo[10] < 0) nopower = 1;
				DialogStr(16, (StringPtr)"\p");
				ForeColor(yellowColor);
				DialogNum(41, abs(spellinfo[10] * (unsigned char)scribing));
				DialogNum(42, abs(spellinfo[10] * (unsigned char)scribing));
				spellinfoupdate();
				def = 0;
			}
		}
	} else {
		castnum = -1;
		castlevel = 0;
		showspelllist();
	}

back:
	tempcaste = c[charselectnew].caste;
	if (tempcaste == 3) tempcaste = 7;

	SetPort(spellwindow);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	GetDItem(spellwindow, itemHit, &itemType, &itemHandle, &buttonrect);

	if (itemHit == 37) {
		loadspell(tempcaste - 6, castlevel, castnum);
		if (castnum == -1) {
			warn(12);
			ploticon3(130, buttonrect);
			goto back;
		} else {
			ploticon3(129, buttonrect);
			if (abs(spellinfo[10] * powerlevel * (unsigned char)scribing) > c[charselectnew].spellpoints) {
				warn(18);
				ploticon3(130, buttonrect);
				goto back;
			}
			goto cast;
		}
	}

	if (itemHit == 38) {
		ploticon3(129, buttonrect);
		castcaste = 0;
		castlevel = 0;
		inspell = 0;
		castnum = -1;
		goto out;
	}

	if (((itemHit == 39) || (itemHit == 40)) && (!incombat) && (charnum - killparty > 0)) {
		def = 1;
		loop = 1;
		ploticon3(135, buttonrect);
		while (loop) {
			if (itemHit == 39) {
				charselectnew--;
				if (charselectnew < 0) charselectnew = charnum;
				if (cancast(charselectnew)) loop = 0;
			} else {
				charselectnew++;
				if (charselectnew > charnum) charselectnew = 0;
				if (cancast(charselectnew)) loop = 0;
			}
		}
		sound(141);
		GetDItem(spellwindow, 49, &itemType, &itemHandle, &itemRect);
		EraseRect(&itemRect);
		ploticon3(c[charselectnew].portrait, itemRect);
		CtoPstr(c[charselectnew].name);
		DialogStr(43, (StringPtr)c[charselectnew].name);
		PtoCstr((unsigned char *)c[charselectnew].name);
		DialogNum(44, c[charselectnew].spellpoints);
		castlevel = -1;
		ploticon3(136, buttonrect);
		itemHit = 23;
		goto newjump;
	}

	if ((itemHit > 22) && (itemHit < 37)) {
		if (itemHit < 30) {
			if (itemHit - 23 == castlevel) goto back;
			GetDItem(spellwindow, 46, &itemType, &itemHandle, &itemRect);
			pict(130, itemRect);
			downbutton(0);
			sound(10129);
newjump:
			DrawPicture(picLightYellow, &light);
			DialogStr(41, (StringPtr)"\p");
			DialogStr(42, (StringPtr)"\p");
			DialogStr(13, (StringPtr)"\p");
			DialogStr(14, (StringPtr)"\p");
			DialogStr(50, (StringPtr)"\p");
			DialogStr(15, (StringPtr)"\p");
			DialogStr(18, (StringPtr)"\p");
			DialogStr(19, (StringPtr)"\p");
			DialogStr(16, (StringPtr)"\p");
			DrawPicture(picLightYellow, &typerect);
			if (def) {
				def = 0;
				goto wayback;
			}
			castnum = -1;
			castlevel = itemHit - 23;
			showspelllist();
			goto back;
		} else {
			if (nopower) {
				itemHit = 30;
				goto maxpower2;
			}
			if ((castnum == -1) || (itemHit - 29 == powerlevel)) goto back;
			if (abs((itemHit - 29) * spellinfo[10] * (unsigned char)scribing) <= c[charselectnew].spellpoints) {
maxpower2:
				ForeColor(yellowColor);
				sound(137);
				powerlevel = itemHit - 29;
				if (castnum > -1)
					DialogNum(42, abs(spellinfo[10] * powerlevel * (unsigned char)scribing));
				if (nopower) {
					itemHit = castnum + 1;
					GetDItem(spellwindow, 48, &itemType, &itemHandle, &itemRect);
					OffsetRect(&itemRect, 25, 6);
					ploticon3(2019, itemRect);
					GetDItem(spellwindow, 30, &itemType, &itemHandle, &buttonrect);
					downbutton(0);
				} else {
					GetDItem(spellwindow, 48, &itemType, &itemHandle, &itemRect);
					pict(129, itemRect);
					GetDItem(spellwindow, 29 + powerlevel, &itemType, &itemHandle, &buttonrect);
					downbutton(0);
				}
				goto updateinfo;
			} else {
maxout:
				sound(612);
				itemHit = (c[charselectnew].spellpoints / abs(spellinfo[10] * (unsigned char)scribing)) + 29;
				if (itemHit < 30) itemHit = 30;
				goto maxpower2;
			}
		}
	}

	if (itemHit < 13) {
		GetDItem(spellwindow, itemHit, &itemType, &itemHandle, &itemRect);
		GetIText(itemHandle, tempstr);
		if (StringWidth(tempstr)) {
			if (nopower) {
				GetDItem(spellwindow, 48, &itemType, &itemHandle, &itemRect);
				pict(129, itemRect);
				GetDItem(spellwindow, 30, &itemType, &itemHandle, &buttonrect);
				downbutton(0);
				nopower = 0;
			}
			GetDItem(spellwindow, itemHit, &itemType, &itemHandle, &buttonrect);
			buttonrect.left -= 2;
			buttonrect.right += 2;
			buttonrect.top--;
			loadspell(tempcaste - 6, castlevel, itemHit - 1);
			if (((incombat) && (spellinfo[28])) || ((!incombat) && (spellinfo[29])) ||
				((unsigned char)scribing == 2) || (encountflag)) {
				sound(141);
				GetDItem(spellwindow, castnum + 1, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				if (oldred) RGBForeColor(&greycolor);
				else ForeColor(yellowColor);
				oldred = 0;
				if (castnum + 1 != itemHit) DialogStr(castnum + 1, tempstr);
				castnum = itemHit - 1;
				DrawPicture(picLightYellow, &light);
				GetDItem(spellwindow, 17, &itemType, &itemHandle, &light);
				light.top += 17 * castnum + 2;
				light.left += 2;
				light.right -= 2;
				light.bottom = light.top + 9;
				downbutton(0);
				ForeColor(yellowColor);
				DrawPicture(picLightGreen, &light);
				RGBForeColor(&cyancolor);
				GetIndString(tempstr, 1000 * (tempcaste - 5) + castlevel, itemHit);
				DialogStr(itemHit, tempstr);
				ForeColor(yellowColor);
				DialogNum(41, abs(spellinfo[10] * (unsigned char)scribing));
				DialogNum(42, abs(powerlevel * spellinfo[10] * (unsigned char)scribing));
				upbutton(0);
				if (abs(spellinfo[10] * powerlevel * (unsigned char)scribing) > c[charselectnew].spellpoints)
					goto maxout;
			} else {
				sound(6000);
				goto back;
			}
		}

updateinfo:
		type = abs(spellinfo[26] - 1);
		DrawPicture(picLightYellow, &typerect);
		if ((type > -1) && (type < 6)) {
			if ((type > -1) && (type < 2)) {
				typerect.top = type * 19 + 293;
				typerect.left = 134;
			}
			if ((type > 1) && (type < 4)) {
				typerect.top = type * 19 + 255;
				typerect.left = 209;
			}
			if ((type > 3) && (type < 6)) {
				typerect.top = type * 19 + 217;
				typerect.left = 273;
			}
			typerect.right = typerect.left + 9;
			typerect.bottom = typerect.top + 9;
			DrawPicture(picLightGreen, &typerect);
		}
		spellinfoupdate();
		if (spellinfo[10] < 0) {
			spellinfo[10] = abs(spellinfo[10]);
			nopower = 1;
			itemHit = 30;
			goto maxpower2;
		}
	}
	goto back;

cast:
	if ((incombat) && (!spellinfo[28]) && (!encountflag)) {
		warn(23);
		ploticon3(130, buttonrect);
		goto back;
	}
	if ((!incombat) && (!spellinfo[29]) && ((unsigned char)scribing != 2) && (!encountflag)) {
		warn(22);
		ploticon3(130, buttonrect);
		goto back;
	}
	castcaste = tempcaste - 6;

out:
	DisposDialog(spellwindow);
	out_func();
	if (encountflag) {
		for (t = 0; t < 8; t++) track[t] = 0;
		track[charselectnew] = 1;
	}
	if (castnum > -1) {
		c[charselectnew].spellpoints -= abs(spellinfo[10] * powerlevel * (unsigned char)scribing);
		lastspell[charselectnew][0] = castlevel;
		lastspell[charselectnew][1] = castnum;
		select[charselectnew] = 1;
	}
	spellwindow = 0L;
	return (castcaste * 1000 + castlevel * 100 + 1101 + castnum);
}

/************************** showspelllist (CODE 2 + 0x708E, 322B) ***************************/
/* Draws the 12 spell slots for the active caster and spell level */
void showspelllist(void)
{
	short caste, t, base;

	caste = c[charselectnew].caste;
	if (caste == 3) caste = 7;
	caste -= 6;

	for (t = 0, base = 1000 * (caste + 1); t < 12; t++) {
		GetDItem(gCurrent, t + 1, &itemType, &itemHandle, &buttonrect);
		buttonrect.left -= 2;
		buttonrect.right += 2;
		buttonrect.top--;
		if (c[charselectnew].spellbook[castlevel][t]) {
			loadspell(caste, castlevel, t);
			GetIndString(tempstr, base + castlevel, t + 1);
			if (((incombat) && (spellinfo[22])) || ((!incombat) && (spellinfo[23])) ||
				(scribing == 2) || (encountflag)) {
				upbutton(0);
				ForeColor(yellowColor);
				DialogStr(t + 1, tempstr);
			} else {
				downbutton(0);
				DialogStr(t + 1, tempstr);
			}
		} else {
			downbutton(0);
			DialogStr(t + 1, (StringPtr)"\p");
		}
	}
}

/*************************** centerfield (CODE 2 + 0x71D0, 634B) ****************************/
/* Centers the 11x11 combat viewport on (x, y) and redraws terrain, bodies, and targets */
void centerfield(x, y)
char x, y;
{
	short t, tt;
	char newx, newy;
	short tempicon, ten, single;
	char bq[60];

	backrect.left = 0;
	for (t = 0; t < 60; t++) bq[t] = 0;

	newx = fieldx + x - 5;
	newy = fieldy + y - 5;

	if (newx < 0) x -= newx;
	if (newy < 0) y -= newy;

	if (newx > 79) x -= (newx - 79);
	if (newy > 79) y -= (newy - 79);

	fieldx += (x - 5);
	fieldy += (y - 5);

	for (t = 0; t <= charnum; t++) {
		pos[t][0] -= (x - 5);
		pos[t][1] -= (y - 5);
	}

	for (t = 0; t < nummon; t++) {
		monpos[t][0] -= (x - 5);
		monpos[t][1] -= (y - 5);
	}

	SetPort(look);
	icon.top = -32;
	icon.bottom = 0;
	ForeColor(blackColor);
	BackColor(whiteColor);

	for (tt = fieldy; tt < fieldy + 11; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = fieldx; t < fieldx + 11; t++) {
			icon.left += 32;
			icon.right += 32;
			tempicon = field[t][tt];
			if (tempicon > 59) {
				ten = (tempicon - 1) / 20;
				single = tempicon - (ten * 20) - 1;
				itemRect.top = 32 * ten;
				itemRect.left = 32 * single;
				itemRect.right = itemRect.left + 32;
				itemRect.bottom = itemRect.top + 32;
				CopyBits((BitMap *)*gthePixels, *gbuff1, &itemRect, &icon, 0, 0L);
			} else if (tempicon > -1) {
				bodyground(tempicon, 1);
				bq[tempicon] = 1;
			}
		}
	}

	showque();
	itemRect.top = itemRect.left = -32;
	itemRect.bottom = itemRect.right = 0;
	for (t = 0; t < 60; t++)
		if (bq[t]) drawbody(t, 0, 1);

	if (inspell) showtargets(1);

	CopyBits(*gbuff1, &look->portBits, &backrect, &backrect, 0, 0L);
	SetPort(mainwin);
}

/**************************** centerpict (CODE 2 + 0x744A, 2458B) ***************************/
/* Animates spell projectile travel across the combat field and resolves hits (cast.c) */
void centerpict(tnum, who)
char tnum;
unsigned char who;
{
	char newhit;
	short t, targetx, targety;
	short times = 128;
	Rect orig, dest, oldorig, store, test, copyrect;
	float deltx, delty, stepx, stepy, partx, party;
	Boolean first, bad;

	store.left = 576;
	store.top = 32;
	store.right = 608;
	store.bottom = 64;

	SetRect(&copyrect, 32, 32, 288, 288);
	blankround = 0;

	center_who(who);

	SetPort(mainwin);
	ForeColor(blackColor);

	if (spellinfo[27] != 9) ploticon3(11992 + spellinfo[19] * 8, spellrect);
	times = 128 + delayspeed;

	if ((showcast) && (spellinfo[23] != 6) && (spellinfo[27] != 9) && (tnum > 1))
		times = 30 + delayspeed;

	curControlValue = spellinfo[10] * powerlevel;
	if (spellinfo[23] == 9) curControlValue = 0;
	if (powerlevel < 1) powerlevel = 1;
	if (spellinfo[23] == 0) curControlValue /= powerlevel;

	for (loop_g = 0; loop_g < tnum; loop_g++) {
		first = bad = 0;
		SetPort(look);
		ForeColor(blackColor);
		BackColor(whiteColor);

recalc:
		if (who < 9) {
			orig.top = pos[charup][1] * 32;
			orig.left = pos[charup][0] * 32;
		} else {
			orig.top = monpos[monsterup][1] * 32;
			orig.left = monpos[monsterup][0] * 32;
			if ((monster[monsterup].size == 1) || (monster[monsterup].size == 3))
				orig.top -= 16;
			if (monster[monsterup].size > 1)
				orig.left -= 16;
		}
		orig.bottom = orig.top + 32;
		orig.right = orig.left + 32;

		if (first) {
			orig.top += stepy * t;
			orig.left += stepx * t;
			partx = orig.left;
			party = orig.top;
			orig.bottom = orig.top + 32;
			orig.right = orig.left + 32;
			goto returncalc;
		}

		if ((spellinfo[23] > 1) || ((spellinfo[24]) && (spellinfo[23] < 2))) {
			dest.top = target_g[loop_g][1] * 32 - 32 * fieldy;
			dest.left = target_g[loop_g][0] * 32 - 32 * fieldx;
			goto bypass;
		} else {
			if (target_g[loop_g][1] == 2) {
				temp = target_g[loop_g][0] - 10;
				dest.top = monpos[temp][1] * 32;
				dest.left = monpos[temp][0] * 32;
				temp = monster[temp].size;
				if ((temp == 1) || (temp == 3)) dest.top -= 16;
				if (temp > 1) dest.left -= 16;
			} else {
				dest.top = pos[target_g[loop_g][0]][1] * 32;
				dest.left = pos[target_g[loop_g][0]][0] * 32;
			}
		}

bypass:
		targetx = dest.left / 32;
		targety = dest.top / 32;

		dest.bottom = dest.top + 32;
		dest.right = dest.left + 32;

		sound(600 + spellinfo[21]);

		deltx = dest.left - orig.left;
		delty = dest.top - orig.top;

		stepx = deltx / times;
		stepy = delty / times;

		partx = orig.left;
		party = orig.top;

		if (SectRect(&orig, &copyrect, &test))
			CopyBits(&thePort->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);

		oldorig = orig;

		for (t = 0; t < times; t++) {
			newhit = abs(field[fieldx + (orig.left + 16) / 32][fieldy + (orig.top + 16) / 32]);

			if ((spellinfo[23] == 6) && (spellinfo[0] + spellinfo[1] > 0)) {
				if (check_43a(newhit, f70e_a, f70f_b)) {
					sound(-10082);
					if (target_g[loop_g][1] < 3) {
						bodyground(target_g[loop_g][0]);
						drawbody(target_g[loop_g][0], 0, 0);
					}
					target_g[loop_g][0] = target_g[loop_g][1] = -1;
					t = 1000;
					bad = 1;
				}
			}

			if (spellinfo[23] == 6) {
				if ((newhit <= 60) && (newhit != q[lightthresh])) {
					if (!track[newhit]) {
						track[newhit] = 1;
						if (SectRect(&oldorig, &copyrect, &test))
							CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);
						resolvespell();
						if (SectRect(&orig, &copyrect, &test))
							CopyBits(&look->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);
						track[newhit] = -1;
					}
				}
			}

			party += stepy;
			partx += stepx;

			orig.top = party;
			orig.left = partx;
			orig.right = orig.left + 32;
			orig.bottom = orig.top + 32;

			if (SectRect(&oldorig, &copyrect, &test))
				CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);

			if (!SectRect(&orig, &copyrect, &test)) {
				if (!first) {
					centerfield(targetx, targety);
					SetPort(look);
					showtargets(0);
					first = 1;
					oldorig = orig;
					goto recalc;
				}
				goto pushon;
			}

returncalc:
			if (SectRect(&orig, &copyrect, &test)) {
				CopyBits(&look->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);
				fastplot(spellinfo[19], orig, 36, 0);
			}
pushon:
			oldorig = orig;
		}

		if (SectRect(&oldorig, &copyrect, &test))
			CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);

		if ((spellinfo[23] != 6) && (!bad)) spelltargets(loop_g, -1);

		target_g[loop_g][0] = target_g[loop_g][1] = -1;
		for (t = 0; t < 60; t++) track[t] = 0;
	}
	SetPort(look);
}
