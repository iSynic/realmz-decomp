/*
 * Realmz 1.2.2 — CODE 3 (0xA0030000, 13,856 bytes) decompilation target (Part 1: 13/14 funcs).
 */

#include "realmz_globals.h"

extern double sqrt(double x);
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

typedef struct {
	Rect bounds;           /* +0x00 .. +0x07 */
	short spellnum;        /* +0x08 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	char powerlevel;       /* +0x10 */
	char rotate;           /* +0x11 */
} QueRecord;

extern char tarindex;
extern char flashflag;
extern Rect errrect;
extern Rect lookrect;
extern Rect chr;
extern BitMap **gbuff1;
extern BitMap maskbits;
extern long floorx;
extern long floory;
extern char inboat;
extern char cl;
extern char cr;
extern char displaytag;
extern char shop;
extern char first;
extern char skip;
extern ControlHandle theControl;
extern ControlHandle rightarrow;
extern ControlHandle leftarrow;
extern ControlHandle shopitemsvert;
extern ControlHandle charitemsvert;
extern ControlHandle rightcharacter;
extern ControlHandle leftcharacter;
extern ControlHandle charmainbut;
extern ControlHandle movelook;
extern char monsterup;
extern char deltay;
extern char behind;
extern char attackloop;
extern short ttt;
extern char trace[3][60];
extern char enemy[12];
extern short key;
extern PicHandle picButton;
extern QueRecord que[20];
extern char spellinfo_queicon;
extern char target[40][2];
extern char rotate;

extern void centermap(short x, short y);
extern void sound(short id);
extern void helper_2c2(short who, short a, short b);
extern void helper_2aa(short who);
extern void helper_15a(void);
extern short confirm(short id);
extern void swapmoney(void);
extern void helper_152(long mask);
extern void loaditem(short id);
extern void removeitem(short who, short id, short slot, short mode);
extern void pict(short id, Rect r);
extern void updatespell(short force);
extern void helper_4a2(void);
extern void upbutton(void);
extern void updatewalls(long x, long y);
extern void xy(short mode);
extern void fastplot(short id, Rect r, short mode, short buf);
extern void ploticon3(short id, Rect r);
extern void Display(void);
extern short attack(short who, short tar);
extern short attack2(short who, short tar, short loop);
extern short Rand(short max);
extern void timeclick(short ticks, short flag);
extern void flashmessage(Str255 msg, short x, short y, short delay);
extern void helper_672(short mode);
extern void helper_66a(short mode);
extern void loadspell2(short id);
extern void cleartarget(void);
extern void spelltargets(short mode, short who);
extern void updatecontrols(void);

void checkkeypad(void);
void centerpict(void);
void nexttarget();
void change(short play, short mode);
short checkforenemy();
short checkforsecret();
Boolean checkfortype();
void checkmoney(void);
Boolean checkrange();
Boolean checkforitem();
void chooseclass(void);
void collide();
void combaterror();

/****************************** checkkeypad (CODE 3 + 0x147A, 418B) **************************/
/* Decode arrow/keypad movement keys, 'c' center-map, and Return character-select shortcut. */
void checkkeypad(void)
{
	deltax = deltay = 0;
	switch (key) {
		case 0x7e1e: deltay = -1; break;
		case 0x5b38: deltay = -1; break;
		case 0x7d1f: deltay = 1; break;
		case 0x5432: deltay = 1; break;
		case 0x7b1c: deltax = -1; break;
		case 0x5634: deltax = -1; break;
		case 0x7c1d: deltax = 1; break;
		case 0x5836: deltax = 1; break;
		case 0x5937: deltax = -1; deltay = -1; break;
		case 0x5c39: deltax = 1; deltay = -1; break;
		case 0x5331: deltax = -1; deltay = 1; break;
		case 0x5533: deltax = 1; deltay = 1; break;
		case 0x0863:
			if (!incombat) {
				centerpict();
				key = 0;
			}
			break;
		case 0x240d:
			point.v = charselectnew * 51;
			theControl = charmainbut;
			key = 0;
			break;
	}
	if (deltax || deltay) theControl = movelook;
}

/****************************** centerpict (CODE 3 + 0x0004, 1634B) **************************/
/* Center and redraw the overland 10x10 tile viewport (or dungeon walls if indung). */
void centerpict(void)
{
	Boolean isnote = 0;
	Boolean issecret = 0;
	long tempy;
	register short tt, t;
	short tempicon, ten, single;
	Rect source, bitrect, copyrect;

	lookrect.left = 0;
	if (indung) {
		if (editon == 1) {
			templong = themap.startx;
			tempy = themap.starty;
			updatewalls(templong, tempy);
			editon = 0;
		} else {
			updatewalls(floorx - 10, floory - 10);
		}
		SetPort(mainwin);
		return;
	}

	/********** recenter party viewport on (5,5) and clamp to [0..80] **********/
	partyx += lookx - 5;
	partyy += looky - 5;
	lookx = 5;
	looky = 5;

	if (partyx < 0) {
		lookx += partyx;
		partyx = 0;
	} else if (partyx > 80) {
		lookx += partyx - 80;
		partyx = 80;
	}
	if (partyy < 0) {
		looky += partyy;
		partyy = 0;
	} else if (partyy > 80) {
		looky += partyy - 80;
		partyy = 80;
	}
	if (looky > 9) looky = 9;
	else if (looky < 0) looky = 0;
	if (lookx > 9) lookx = 9;
	else if (lookx < 0) lookx = 0;

	xy(0);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	/********** render 10x10 overland tile grid into offscreen gbuff1 **********/
	icon.top = -32;
	icon.bottom = 0;
	for (tt = 0; tt < 10; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = 0; t < 10; t++) {
			icon.left += 32;
			icon.right += 32;
			tempicon = field[partyx + t][partyy + tt];
			if (tempicon < 0) {
				if (tempicon < -1999) tempicon += 2000;
				else if (tempicon < -999) tempicon += 1000;
				fastplot(155, icon, 0, 1);
				iconhand = 0L;
				iconhand = GetCIcon(tempicon);
				SetPort(mainwin);
				if (iconhand) PlotCIcon(&icon, iconhand);
				SetPort(look);
				if (iconhand) {
					CopyBits((BitMap *)*iconhand, *gbuff1, &(**iconhand).iconPMap.bounds, &icon, 36, 0L);
					DisposCIcon(iconhand);
				}
			} else {
				if (BitTst(&tempicon, 1L)) {
					BitClr(&tempicon, 1L);
					isnote = 1;
				}
				if (tempicon > 999) {
					tempicon -= 1000;
					if (tempicon > 999) {
						tempicon -= 1000;
						issecret = 1;
						if (tempicon > 999) {
							tempicon -= 1000;
							issecret = 0;
						}
					}
				}
				ten = (tempicon - 1) / 20;
				single = tempicon - (ten * 20) - 1;
				source.top = ten * 32;
				source.left = single * 32;
				source.right = source.left + 32;
				source.bottom = source.top + 32;
				CopyBits((BitMap *)*gthePixels, *gbuff1, &source, &icon, 0, 0L);
				if (issecret) {
					fastplot(184, icon, 36, 1);
					issecret = 0;
				}
				if (isnote) {
					fastplot(185, icon, 36, 1);
					isnote = 0;
				}
			}
		}
	}

	/********** compute darkness lantern mask rect if area is dark **********/
	icon.top = looky * 32;
	icon.left = lookx * 32;
	icon.right = icon.left + 32;
	icon.bottom = icon.top + 32;
	if (randlevel.tail_odd) {
		copyrect.top = looky * 32 - 128;
		copyrect.bottom = copyrect.top + 288;
		copyrect.left = lookx * 32 - 128;
		copyrect.right = copyrect.left + 288;
		SectRect(&lookrect, &copyrect, &copyrect);
		SetRect(&bitrect, 0, 0, 288, 288);
		temp = copyrect.bottom - copyrect.top;
		if (temp < 288) {
			if (looky > 5) bitrect.bottom = temp;
			else bitrect.top = 288 - temp;
		}
		temp = copyrect.right - copyrect.left;
		if (temp < 288) {
			if (lookx > 5) bitrect.right = temp;
			else bitrect.left = 288 - temp;
		}
	}

	/********** draw party/camp/boat icon on top of tile buffer **********/
	iconhand = 0L;
	if (charnum > 5) charnum = 5;
	if (charnum < 0) charnum = 0;
	if (incamp) iconhand = GetCIcon(178);
	else if (inboat) iconhand = GetCIcon(175);
	else iconhand = GetCIcon(13000 + charnum - killparty);

	icon.top = looky * 32;
	icon.left = lookx * 32;
	icon.bottom = icon.top + 32;
	icon.right = icon.left + 32;
	SetPort(mainwin);
	if (iconhand) PlotCIcon(&icon, iconhand);
	SetPort(look);
	if (iconhand) {
		CopyBits((BitMap *)*iconhand, *gbuff1, &(**iconhand).iconPMap.bounds, &icon, 36, 0L);
		DisposCIcon(iconhand);
	}

	/********** blit offscreen buffer to look window (with dark mask if needed) **********/
	if (!randlevel.tail_odd) {
		CopyBits(*gbuff1, &look->portBits, &lookrect, &lookrect, 0, 0L);
	} else {
		source.bottom = 320;
		source.top = 288;
		source.left = 192;
		source.right = source.left + 32;
		CopyBits((BitMap *)*gthePixels, *gbuff2, &source, &lookrect, 0, 0L);
		CopyMask(*gbuff1, &maskbits, *gbuff2, &copyrect, &bitrect, &copyrect);
		CopyBits(*gbuff2, &look->portBits, &lookrect, &lookrect, 0, 0L);
	}
	SetPort(mainwin);
}

/****************************** nexttarget (CODE 3 + 0x0666, 302B) ***************************/
/* Cycle through the combat turn queue (q[1..56]) in direction `dir` and center on target. */
void nexttarget(dir)
char dir;
{
	char who, target;

	/********** find next active combatant in queue ***************/
	do {
		tarindex += dir;
		if (tarindex > 56) tarindex = 1;
		if (tarindex < 1) tarindex = 56;
		who = q[tarindex];
	} while (who == -1);
	target = who;
	/********** center combat viewport on party member or monster **********/
	if (target < 9) {
		centermap(pos[target][0] - (spellx - 5) * inspell, pos[target][1] - (spelly - 5) * inspell);
	} else {
		centermap(monpos[target - 10][0] - (spellx - 5) * inspell, monpos[target - 10][1] - (spelly - 5) * inspell);
	}
	if (dir) sound(147);
	helper_2c2(target, 1, 0);
	flashflag = 1; /* flash selection reticle on target */
	helper_2aa(target);
	flashflag = 0;
}

/****************************** change (CODE 3 + 0x0794, 934B) *******************************/
/* Switch left/right character portraits and item scroll lists in the shop/trade window. */
void change(short play, short mode)
{
	Rect shade;

	chr.left = 17;
	chr.top = 402;
	chr.bottom = chr.top + 32;
	characterl = c[cl];
	characterr = c[cr];
	RGBBackColor(&greycolor);
	if (mode) displaytag = 1;
	if (play) sound(141);

	if (theControl == rightarrow) {
		chr.left = 375;
		shop = 1;
		chr.right = chr.left + 32;
		theControl = shopitemsvert;
		if (!mode) {
			SetCtlMax(shopitemsvert, 0);
			SetCtlValue(shopitemsvert, 0);
			MoveTo(421, 447);
			DrawString("\p                                   ");
			MoveTo(423, 447);
			ForeColor(yellowColor);
			if (cr == -1) {
				SetCtlMax(shopitemsvert, 191);
				shade = (**rightcharacter).contrlRect;
				pict(0, shade);
				ploticon3(2005, chr);
				DrawString("\pShop Keeper");
			} else {
				CtoPstr(c[cr].name);
				DrawString((StringPtr)c[cr].name);
				PtoCstr((StringPtr)c[cr].name);
			}
		}
		if (cr > -1) {
			shop = 0;
			shade = (**rightcharacter).contrlRect;
			pict(0, shade);
			ploticon3(characterr.portrait, chr);
			if (characterr.stamina < 1) ploticon3(2019, shade);
			if (characterr.stamina < -9) ploticon3(2015, chr);
			if (characterr.numitems > 9) SetCtlMax(shopitemsvert, characterr.numitems - 9);
		}
		Display();
	} else {
		chr.right = chr.left + 32;
		shade = (**leftcharacter).contrlRect;
		pict(0, shade);
		ploticon3(characterl.portrait, chr);
		if (characterl.stamina < 1) ploticon3(2019, shade);
		if (characterl.stamina < -9) ploticon3(2015, chr);
	}

	if (!mode) {
		SetCtlValue(charitemsvert, 0);
		SetCtlMax(charitemsvert, 0);
	}
	if (!first || theControl == leftarrow) {
		if (characterl.numitems > 9) SetCtlMax(charitemsvert, characterl.numitems - 9);
		theControl = charitemsvert;
		first = 1;
		skip = 1;
		TextSize(16);
		ForeColor(yellowColor);
		MoveTo(71, 447);
		DrawString("\p                                   ");
		MoveTo(73, 447);
		CtoPstr(characterl.name);
		DrawString((StringPtr)characterl.name);
		PtoCstr((StringPtr)characterl.name);
		Display();
		skip = 0;
		theControl = 0L;
	}
}

/****************************** checkforenemy (CODE 3 + 0x0B3A, 1640B) ***********************/
/* Scan adjacent tiles for hostile combatants; trigger opportunity/guarding attacks and melee. */
short checkforenemy(code)
char code;
{
	Boolean bad, tag, kill;
	char num, t, tt, loopx, loopy, monx, mony, sz, attacknum;
	short temp;

	tag = 0;
	num = 0;
	kill = 0;
	behind = 0;
	attacknum = 0;

	if (q[lightthresh] > 9) {
		monx = monpos[monsterup][0];
		mony = monpos[monsterup][1];
		sz = monster[monsterup].size;
	} else {
		monx = pos[charup][0];
		mony = pos[charup][1];
	}

	if (code == 2) {
		monx += deltax;
		mony += deltay;
	}

newenemy:
	for (t = 0; t < 60; t++) trace[code][t] = 0;
	loopx = loopy = -1;
	if (sz == 1 || sz == 3) loopy = -2;
	if (sz == 2 || sz == 3) loopx = -2;

	/********** scan surrounding tiles for hostile combatants **********/
	for (tt = loopy; tt < 2; tt++) {
		for (t = loopx; t < 2; t++) {
			temp = abs(field[fieldx + monx + t][fieldy + mony + tt]);
			if (temp < 61) {
				bad = 0;
				if (q[lightthresh] < 9) {
					if ((temp < 9 && c[charup].traiter != c[temp].traiter && c[temp].inbattle) ||
					    (temp > 9 && c[charup].traiter != monster[temp - 10].traiter && monster[temp - 10].stamina > 0)) {
						bad = 1;
					}
				} else {
					if ((monster[temp - 10].stamina > 0 && monster[temp - 10].traiter != monster[monsterup].traiter && temp > 9 && q[lightthresh] != temp) ||
					    (c[temp].traiter != monster[monsterup].traiter && temp < 9 && monster[monsterup].stamina > 0)) {
						bad = 1;
					}
				}
				if (bad && !trace[code][temp]) {
					enemy[num++] = temp;
					trace[code][temp] = 1;
				}
			}
		}
	}

	if (code == 1) return num;
	if (code == 2) {
		num = 0;
		if ((q[lightthresh] < 9 && !c[charup].condition[24]) ||
		    (q[lightthresh] > 9 && !monster[monsterup].condition[24])) {
			for (t = 0; t < 60; t++) {
				if (trace[1][t] && !trace[2][t]) enemy[num++] = t;
			}
			if (num) behind = 1;
		}
	}

	/********** resolve guarding / disengagement opportunity attacks **********/
	for (ttt = 0; ttt < num; ttt++) {
		if (enemy[ttt] < 9) {
			if ((c[enemy[ttt]].pad1b || code == 2) && !c[enemy[ttt]].condition[1]) {
				tag = 1;
				helper_2aa(enemy[ttt]);
				c[enemy[ttt]].pad1b = 0;
				if (attack(enemy[ttt], q[lightthresh])) {
					num = tag = 0;
					kill = 1;
				}
			}
		} else {
			if ((monster[enemy[ttt] - 10].pad4_a || code == 2) && !monster[enemy[ttt] - 10].condition[1]) {
				tag = 1;
				helper_2aa(enemy[ttt]);
				monster[enemy[ttt] - 10].pad4_a = 0;
				attackloop = 0;
				if (attack2(enemy[ttt], q[lightthresh], 0)) {
					num = tag = 0;
					kill = 1;
				}
			}
		}
	}
	if (tag) helper_2aa(q[lightthresh]);

	/********** active monster executes its melee attacks **********/
	if (num && q[lightthresh] > 9 && code != 2) {
		monster[monsterup].target = enemy[Rand(num) - 1];
		for (attackloop = attacknum; attackloop < monster[monsterup].pad2a_0[6]; attackloop++) {
			monster[monsterup].pad4_a = 0;
			monster[monsterup].movement = 0;
			attacknum++;
			if (attack2(monsterup + 10, monster[monsterup].target, attackloop)) {
				num = 0;
				goto newenemy;
			}
		}
	}
	return kill;
}

/****************************** checkforsecret (CODE 3 + 0x11A2, 600B) ***********************/
/* Search the 3x3 area around the party for hidden secrets (overland) or secret doors (dungeon). */
short checkforsecret(force)
char force;
{
	short t, tt, chancesecret = 0;
	short secretcheck = 3840;

	reply = 0;
	if (!indung) {
		fieldx = partyx + lookx - 1;
		fieldy = partyy + looky - 1;
	} else {
		fieldy = floorx - 1;
		fieldx = floory - 1;
	}

	for (t = 0; t <= charnum; t++) {
		if (c[t].spec[3] > chancesecret) chancesecret = c[t].spec[3];
	}
	if (partycondition[2]) chancesecret = 100;
	if (partycondition[5] || force) {
		chancesecret = 100;
		timeclick(4, true);
	}

	for (tt = fieldy; tt < fieldy + 3; tt++) {
		for (t = fieldx; t < fieldx + 3; t++) {
			if (t > -1 && tt > -1 && tt < 90 && t < 90) {
				reply++;
				if (!indung) {
					temp = abs(field[t][tt]);
					BitClr(&temp, 1L);
					if (temp > 2999) {
						if (Rand(100) <= chancesecret) {
							if (field[t][tt] > 0) field[t][tt] -= 1000;
							else field[t][tt] += 1000;
							centerpict();
							GetIndString(tempstr, 138, reply);
							flashmessage(tempstr, 30, 375, 5000);
							if (t == fieldx + 1 && tt == fieldy + 1) return 1;
						}
					}
				} else {
					if (BitAnd(field[t][tt], secretcheck) && !BitTst(&field[t][tt], 9L)) {
						if (Rand(100) <= chancesecret) {
							BitSet(&field[t][tt], 9L);
							GetIndString(tempstr, 139, reply);
							flashmessage(tempstr, 30, 375, 5000);
							return 1;
						}
					}
				}
			}
		}
	}
	return 0;
}

/****************************** checkfortype (CODE 3 + 0x13FA, 128B) *************************/
/* Check whether character `who` (or any party member if who == -1) has armor/equip slot `type`. */
Boolean checkfortype(who, type, alive)
char who, type, alive;
{
	Boolean found = false;
	char start, end;

	start = end = who;
	if (who == -1) {
		start = 0;
		end = charnum;
	}
	for (t = start; t <= end; t++) {
		if (c[t].armor[type]) {
			if (!alive) found = true;
			else if (c[t].stamina > 0) found = true;
		}
	}
	return found;
}

/****************************** checkmoney (CODE 3 + 0x161C, 78B) ****************************/
/* Prompt to distribute any unallocated gold/gems/jewelry remaining in moneypool[0..2]. */
void checkmoney(void)
{
	if (moneypool[0] || moneypool[1] || moneypool[2]) {
		helper_15a();
		if (confirm(6)) swapmoney(); /* STR# 135 #6: divide pooled treasure? */
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
		helper_152(0xFFFFL);
	}
}

/****************************** checkrange (CODE 3 + 0x166A, 356B) ***************************/
/* Compute Euclidean distance from combatant `body` to (targetx, targety) vs `spellrange`. */
Boolean checkrange(body, targetx, targety)
char body, targetx, targety;
{
	char origx, origy;
	float changex, changey;

	if (body > 9) {
		origx = monpos[body - 10][0];
		origy = monpos[body - 10][1];
	} else {
		origx = pos[body][0];
		origy = pos[body][1];
	}
	changex = targetx - origx;
	changey = targety - origy;
	currange = (changex * changex) + (changey * changey);
	currange = sqrt(currange);
	temp = currange;
	if (temp > spellrange) return false;
	else return true;
}

/****************************** checkforitem (CODE 3 + 0x17CE, 278B) *************************/
/* Search party (or single character `who`) for item `id`, optionally consuming 1 charge. */
Boolean checkforitem(id, use, who)
short id;
char use, who;
{
	char start = 0;
	char end = charnum;
	Boolean found = false;
	short i, j;

	if (who != -1) start = end = who;
	for (i = start; i <= end; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == id) {
				found = true;
				if (!use) return found;
				/********** consume one charge and drop if depleted **********/
				if (c[i].items[j].charge > 0) {
					loaditem(id);
					c[i].items[j].charge--;
					if (item.pad60[0]) c[i].load -= item.pad60[0];
					if (c[i].items[j].charge == 0 && item.pad60[1]) {
						removeitem(i, id, j, 1);
					}
				}
				return found;
			}
		}
	}
	return found;
}

/****************************** chooseclass (CODE 3 + 0x18E4, 656B) **************************/
/* Run character creation caste-selection dialog (DLOG 131) and set staminadice. */
void chooseclass(void)
{
	short oldhit = 2;

	gGeneration = GetNewDialog(131, 0L, (WindowPtr)-1L);
	gStop = false;
	SetPort(gGeneration);
	TextSize(21);
	ForeColor(yellowColor);
	TextFont(font);

	for (t = 2; t < 10; t++) {
		GetDItem(gGeneration, t, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		GetIndString(tempstr, 131, t - 1);
		DrawPicture(picButton, &itemRect);
		MoveTo(itemRect.left + 30, itemRect.top + 25);
		DrawString(tempstr);
	}

	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit != 18 && itemHit != 1) {
			GetDItem(gGeneration, itemHit + 17, &itemType, &itemHandle, &buttonrect);
			helper_672(0);
			sound(130);
			GetDItem(gGeneration, oldhit + 8, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightYellow, &itemRect);
			characterl.caste = itemHit - 1;
			GetDItem(gGeneration, itemHit + 8, &itemType, &itemHandle, &itemRect);
			DrawPicture(picLightGreen, &itemRect);
			oldhit = itemHit;
			helper_66a(0);
		}
		if (itemHit == 18 || itemHit == 1) {
			if (characterl.caste) {
				GetDItem(gGeneration, 18, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				gStop = true;
				sound(6001);
			} else {
				sound(6000);
			}
		}
	}

	if (characterl.caste == 1 || characterl.caste == 3) characterl.staminadice = 10;
	if (characterl.caste == 2 || characterl.caste == 6) characterl.staminadice = 4;
	if (characterl.caste == 4 || characterl.caste > 6) characterl.staminadice = 8;
	if (characterl.caste == 5) characterl.staminadice = 6;
	DisposDialog(gGeneration);
}

/****************************** collide (CODE 3 + 0x1B74, 470B) ******************************/
/* Test combatant `who` against all 20 active spell fields and trigger spell effects on hit. */
void collide(who, checkcontrol)
char who, checkcontrol;
{
	Point tall, wide, hugePoint;
	Rect boxrect;
	char sz;

	if (who < 9) {
		point.v = pos[who][1] + fieldy;
		point.h = pos[who][0] + fieldx;
		tall = wide = hugePoint = point;
	} else {
		sz = monster[who - 10].size;
		point.v = monpos[who - 10][1] + fieldy;
		point.h = monpos[who - 10][0] + fieldx;
		tall = wide = hugePoint = point;
		if (sz == 1) tall.v--;
		if (sz == 2) wide.h--;
		if (sz == 3) {
			hugePoint.v--;
			hugePoint.h--;
			tall.v--;
			wide.h--;
		}
	}

	for (ttt = 0; ttt < 20; ttt++) {
		if (que[ttt].active) {
			boxrect = que[ttt].bounds;
			if (PtInRect(point, &boxrect) || PtInRect(tall, &boxrect) ||
			    PtInRect(wide, &boxrect) || PtInRect(hugePoint, &boxrect)) {
				loadspell2(que[ttt].spellnum);
				powerlevel = que[ttt].powerlevel;
				cleartarget();
				spellinfo_queicon = 0;
				target[0][0] = que[ttt].x + 3;
				target[0][1] = que[ttt].y + 3;
				rotate = que[ttt].rotate;
				spelltargets(0, who);
				checkcontrol = 1;
			}
		}
	}
	if (checkcontrol && q[lightthresh] == charup) updatecontrols();
}

/****************************** combaterror (CODE 3 + 0x3548, 216B) **************************/
/* Flash a combat error message in the bottom-right panel and restore the control panel. */
void combaterror(err)
char err;
{
	SetPort(mainwin);
	TextSize(18);
	TextMode(1);
	MoveTo(420, 440);
	ForeColor(yellowColor);
	pict(156, errrect); /* error banner backdrop */
	switch (err) {
		case 1: DrawString("\pError 1"); break;
		case 2: DrawString("\pError 2"); break;
		case 3: DrawString("\pError 3"); break;
		case 4: DrawString("\pError 4"); break;
		case 5: DrawString("\pError 5"); break;
	}
	sound(-143);
	pict(156 + inspell * 18, errrect); /* restore combat or spell panel */
	if (inspell) updatespell(1);
	else helper_4a2();
	upbutton();
}
