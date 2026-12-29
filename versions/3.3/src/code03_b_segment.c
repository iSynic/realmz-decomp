/*
 * Realmz 3.3 -- CODE 3 Unit B (0x29B0..0x4B37, 10 functions).
 */

#include "realmz_globals.h"

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[10];      /* +0x0C .. +0x15 */
	char attacks[6][4];    /* +0x16 .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short pad64[2];        /* +0x64 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4_a;           /* +0x75 */
	char pad4_b;           /* +0x76 */
	char pad4_c;           /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char pad6[45];         /* +0xA5 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord33;

typedef struct {
	short pad0;
	char caste;
	char pad3;
	char level;
	char pad5;
	char num;
	char power;
} QuickSpellSlot;

extern MonsterRecord33 monster33[];
#define monster monster33

extern double sqrt(double x);
extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern char tarindex;
extern short flashflag, reply_s, incombat_s, inspell_s, first_s;
extern short shop_s, skip_s, tile_flag_s;
extern unsigned char quickslot_b;
extern char quickcast_flag, inbank, cur_mode, party_pict, in_horse;
extern char castcaste, castlevel, castnum, spell_allow_camp;
extern short spell_cost;
extern char last_spell[10][2];
extern short last_power[10];
extern QuickSpellSlot quickspells[10][10];
extern char select[10];
extern long bankmoney[3];
extern char explored[90][90];
extern Rect lookrect, chr, dark_src_rect;
extern BitMap **gbuff1, **gbuff2;
extern BitMap **gdarkPixels;
extern BitMap maskbits;
extern PixPatHandle gBackPixPat;
extern long floorx, floory;
extern char inboat, cl, cr, displaytag;
extern WindowPtr otherwin_a43c;
extern ControlHandle theControl;
extern ControlHandle rightarrow, leftarrow, shopitemsvert, charitemsvert;
extern ControlHandle rightcharacter, leftcharacter, charmainbut, movelook, shopctl_f17e;
extern ControlHandle btn_a3ac, btn_a3bc, btn_a3c0, btn_a3c4, btn_a3cc, btn_a3d0;
extern ControlHandle btn_a3e4, btn_a3e8, btn_a3ec, btn_a3f0;
extern char monsterup, deltay, behind, attackloop;
extern char keypad_flag_a947, keypad_flag_a89f;
extern char dung_flag_95d4, dung_flag_98c8, secret_abort_98c9, party_icon_9927;
extern char flag_5105;
extern short ttt, key;
extern char trace[3][110];
extern short enemy[12];
extern short item_weight, item_drop;

extern void centerfield(short x, short y);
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
extern void updatewalls(long x, long y);
extern void helper_220_seg17(short a);
extern void helper_114_seg08(short a, short b);
extern void helper_113_seg08(short portrait, Rect r, short caste);
extern void xy(short mode);
extern void fastplot(short id, Rect r, short mode, short buf, short extra);
extern void ploticon3(short id, Rect r);
extern void Display(short mode);
extern short attack(short who, short tar);
extern short attack2(short who, short tar, short loop);
extern short Rand(short max);
extern void timeclick(short ticks, short flag);
extern void flashmessage(Str255 msg, short x, short y, short delay);
extern void helper_217_seg12(void);
extern void helper_273_seg15(long x, long y);
extern void show_shop_name_pos(short mode, short flag);
extern void loadspell(short id);
extern void helper_147_seg10(short a, short b);

void centerpict(void);
short nexttarget();
void change(short play, short mode);
short checkforenemy();
short checkforsecret();
short checkfortype();
char checkkeypad(short opt_mode);
short checkmoney(void);
Boolean checkrange(short body, short targetx, short targety);
short checkforitem(short id, short use, short who);

/****************************** centerpict (CODE 3 + 0x29B0, 2044B) **************************/
/* Center and redraw the overland 10x10 tile viewport (or dungeon walls if indung). */
void centerpict(void)
{
	Boolean isnote = 0;
	Boolean isflag3 = 0;
	Boolean issecret = 0;
	long tempy;
	register short tt, t;
	short tempicon;
	Rect tile32, source, bitrect, copyrect;

	/* Added in 3.3: init 32x32 rect and pre-draw hook */
	SetRect(&tile32, 0, 0, 32, 32);
	helper_217_seg12();
	tile_flag_s = 0;
	lookrect.left = 0;

	if (indung) {
		if (editon == 1) {
			templong = themap.startx;
			tempy = themap.starty;
			updatewalls(templong, tempy);
			editon = 0;
		} else if (dung_flag_95d4 == 1 && dung_flag_98c8) {
			helper_220_seg17(0);
		} else {
			updatewalls(floorx - 10, floory - 10);
		}
		SetPort(mainwin);
		return;
	}

	if (FrontWindow() != look && FrontWindow() != otherwin_a43c) {
		SelectWindow(look);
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

	/* Added in 3.3: update fog-of-war visibility around party */
	helper_273_seg15(lookx, looky);
	xy(0);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	/********** render 10x10 overland tile grid into offscreen gbuff1 **********/
	icon.top = -32;
	icon.bottom = 0;
	for (tt = partyy; tt < partyy + 10; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = partyx; t < partyx + 10; t++) {
			icon.left += 32;
			icon.right += 32;
			/* Added in 3.3: fog-of-war unexplored tile in mode 4 */
			if (!explored[t][tt] && cur_mode == 4) {
				fastplot(52, icon, 0, 1, 1);
				continue;
			}
			tempicon = field[t][tt];
			if (tempicon >= 0) {
				if (BitTst(&tempicon, 1L)) {
					BitClr(&tempicon, 1L);
					isnote = 1;
				}
				if (BitTst(&tempicon, 2L)) {
					BitClr(&tempicon, 2L);
					isflag3 = 1;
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
				if (tempicon < 201) {
					tempicon--;
					source.top = (tempicon / 20) * 32;
					source.left = (tempicon % 20) * 32;
					source.right = source.left + 32;
					source.bottom = source.top + 32;
					CopyBits((BitMap *)*gthePixels, *gbuff1, &source, &icon, 0, 0L);
					if (issecret) {
						fastplot(51, icon, 36, 1, 1);
						issecret = 0;
					}
					if (isnote) {
						fastplot(168, icon, 36, 1, 0);
						isnote = 0;
					}
					if (isflag3) {
						if (cur_mode != 4) fastplot(53, icon, 36, 1, 1);
						isflag3 = 0;
					}
					continue;
				}
			} else {
				if (tempicon < -1999) tempicon += 2000;
				else if (tempicon < -999) tempicon += 1000;
			}
			fastplot(155, icon, 0, 1, 0);
			iconhand = GetCIcon(tempicon);
			if (iconhand) {
				SetPort(mainwin);
				PlotCIcon(&icon, iconhand);
				SetPort(look);
				/* Added in 3.3: support oversized (>32px) CIcon tiles */
				if ((**iconhand).iconPMap.bounds.right > 32) icon.left -= 32;
				if ((**iconhand).iconPMap.bounds.bottom > 32) icon.top -= 32;
				CopyBits((BitMap *)*iconhand, *gbuff1, &(**iconhand).iconPMap.bounds, &icon, 36, 0L);
				if ((**iconhand).iconPMap.bounds.right > 32) icon.left += 32;
				if ((**iconhand).iconPMap.bounds.bottom > 32) icon.top += 32;
				DisposCIcon(iconhand);
			}
		}
	}

	/********** compute darkness lantern mask rect if area is dark **********/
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
	if (charnum > 5) charnum = 5;
	if (charnum < 0) charnum = 0;
	if (party_icon_9927) iconhand = GetCIcon(145);
	else if (in_horse) iconhand = GetCIcon(13006 - killparty);
	else if (inboat) iconhand = GetCIcon(178);
	else if (cur_mode == 4) iconhand = GetCIcon(9000 + party_pict);
	else iconhand = GetCIcon(175);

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
		CopyBits(*gdarkPixels, *gbuff2, &dark_src_rect, &lookrect, 0, 0L);
		CopyMask(*gbuff1, &maskbits, *gbuff2, &copyrect, &bitrect, &copyrect);
		CopyBits(*gbuff2, &look->portBits, &lookrect, &lookrect, 0, 0L);
	}
	SetPort(mainwin);
}

/****************************** nexttarget (CODE 3 + 0x31AC, 328B) ***************************/
/* Cycle through the combat turn queue (q[1..109]) in direction `dir` and center on target. */
short nexttarget(dir)
char dir;
{
	char who, target;

	/********** find next active combatant in queue ***************/
	/* Changed in 3.3: queue size expanded to 109 (was 56) */
	do {
		tarindex += dir;
		if (tarindex > 109) tarindex = 1;
		if (tarindex < 1) tarindex = 109;
		who = q[tarindex];
	} while (who == -1);
	target = who;
	/********** center combat viewport on party member or monster **********/
	/* Changed in 3.3: check stamina > 0 before centering */
	if (target < 9 && c[target].stamina > 0) {
		centerfield(pos[target][0] - (spellx - 5) * inspell_s, pos[target][1] - (spelly - 5) * inspell_s);
	} else if (monster[target - 10].stamina > 0) {
		centerfield(monpos[target - 10][0] - (spellx - 5) * inspell_s, monpos[target - 10][1] - (spelly - 5) * inspell_s);
	}
	if (dir) sound(147);
	helper_2c2(target, 1, 0);
	flashflag = 1;
	helper_2aa(target);
	flashflag = 0;
	return 0;
}

/****************************** change (CODE 3 + 0x32F4, 1070B) ******************************/
/* Switch left/right character portraits and item scroll lists in the shop/trade window. */
void change(short play, short mode)
{
	Rect shade;

	chr.left = 17;
	chr.top = 402;
	chr.bottom = chr.top + 32;
	SetPort(gshop);
	helper_114_seg08(cl, cr);
	characterl = c[cl];
	characterr = c[cr];
	RGBBackColor(&greycolor);
	if (mode) displaytag = 1;
	if (play) sound(141);

	if (theControl == rightarrow) {
		chr.left = 375;
		shop_s = 1;
		chr.right = chr.left + 32;
		theControl = shopitemsvert;
		if (!mode) {
			SetCtlMax(shopitemsvert, 0);
			SetCtlValue(shopitemsvert, 0);
			/* Changed in 3.3: use TextSize/TextMode + show_shop_name_pos */
			TextSize(16);
			TextMode(srcOr);
			show_shop_name_pos(1, 1);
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
				pict(0, (**shopctl_f17e).contrlRect);
			}
		}
		if (cr > -1) {
			shop_s = 0;
			shade = (**rightcharacter).contrlRect;
			pict(0, shade);
			helper_113_seg08(characterr.portrait, chr, characterr.caste);
			if (characterr.stamina < 1) ploticon3(2019, shade);
			if (characterr.stamina < -9) ploticon3(2015, chr);
			if (characterr.numitems > 9) SetCtlMax(shopitemsvert, characterr.numitems - 9);
		}
		Display(mode);
	} else {
		chr.right = chr.left + 32;
		shade = (**leftcharacter).contrlRect;
		pict(0, shade);
		helper_113_seg08(characterl.portrait, chr, characterl.caste);
		if (characterl.stamina < 1) ploticon3(2019, shade);
		if (characterl.stamina < -9) ploticon3(2015, chr);
		if (!mode) {
			SetCtlValue(charitemsvert, 0);
			SetCtlMax(charitemsvert, 0);
		}
	}

	if (!first_s || theControl == leftarrow) {
		if (characterl.numitems > 9) SetCtlMax(charitemsvert, characterl.numitems - 9);
		theControl = charitemsvert;
		first_s = 1;
		skip_s = 1;
		TextSize(16);
		ForeColor(yellowColor);
		show_shop_name_pos(0, 1);
		CtoPstr(characterl.name);
		DrawString((StringPtr)characterl.name);
		PtoCstr((StringPtr)characterl.name);
		Display(0);
		skip_s = 0;
		theControl = 0L;
	}
}

/****************************** checkforenemy (CODE 3 + 0x3722, 1656B) ***********************/
/* Scan adjacent tiles for hostile combatants; trigger opportunity/guarding attacks and melee. */
short checkforenemy(code)
char code;
{
	char num, t, tt, loopx, loopy, monx, mony, sz;
	Boolean bad, tag, kill;
	short temp;

	tag = 0;
	sz = 0;
	kill = 0;
	behind = 0;

newenemy:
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

	num = 0;
	/* Changed in 3.3: clear enemy[0..11] and trace[code][0..109] */
	for (t = 0; t < 12; t++) enemy[t] = 0;
	for (t = 0; t < 110; t++) trace[code][t] = 0;
	loopx = loopy = -1;
	if (sz == 1 || sz == 3) loopy = -2;
	if (sz == 2 || sz == 3) loopx = -2;

	/********** scan surrounding tiles for hostile combatants **********/
	for (tt = loopy; tt < 2; tt++) {
		for (t = loopx; t < 2; t++) {
			temp = abs(field[fieldx + monx + t][fieldy + mony + tt]);
			if (temp < 110) {
				bad = 0;
				if (q[lightthresh] < 9) {
					if ((temp < 9 && c[charup].traiter != c[temp].traiter && c[temp].inbattle) ||
					    (temp > 9 && c[charup].traiter != monster[temp - 10].traiter && monster[temp - 10].stamina > 0)) {
						bad = 1;
					}
				} else {
					if ((monster[temp - 10].stamina > 0 && monster[temp - 10].traiter != monster[monsterup].traiter && temp > 9 && q[lightthresh] != temp) ||
					    (c[temp].traiter != monster[monsterup].traiter && temp < 9 && c[temp].inbattle)) {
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
			for (t = 0; t < 110; t++) {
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
		for (attackloop = monster[monsterup].attacknum; attackloop < monster[monsterup].pad2a_0[6]; attackloop++) {
			monster[monsterup].attacknum++;
			monster[monsterup].pad4_a = 0;
			monster[monsterup].movement -= 3;
			if (attack2(monsterup + 10, monster[monsterup].target, attackloop)) {
				num = 0;
				goto newenemy;
			}
		}
	}
	return kill;
}

/****************************** checkforsecret (CODE 3 + 0x3D9A, 626B) ***********************/
/* Search the 3x3 area around the party for hidden secrets (overland) or secret doors (dungeon). */
short checkforsecret(force)
char force;
{
	short t, tt, chancesecret = 0;
	short secretcheck = 3840;

	reply_s = 0;
	if (!indung) {
		fieldx = partyx + lookx - 1;
		fieldy = partyy + looky - 1;
	} else {
		fieldy = floorx - 1;
		fieldx = floory - 1;
	}

	/* Changed in 3.3: average party secret-detection skill instead of max */
	for (t = 0; t <= charnum; t++) {
		chancesecret += c[t].spec[3];
	}
	chancesecret /= (charnum + 1);
	if (partycondition[2]) chancesecret = 100;
	if (partycondition[5] || force) {
		chancesecret = 100;
		timeclick(4, true);
		if (secret_abort_98c9) return 0;
	}

	for (tt = fieldy; tt < fieldy + 3; tt++) {
		for (t = fieldx; t < fieldx + 3; t++) {
			if (t > -1 && tt > -1 && tt < 90 && t < 90) {
				reply_s++;
				if (!indung) {
					temp = abs(field[t][tt]);
					BitClr(&temp, 1L);
					BitClr(&temp, 2L);
					if (temp > 2999) {
						if (Rand(100) <= chancesecret) {
							if (field[t][tt] > 0) field[t][tt] -= 1000;
							else field[t][tt] += 1000;
							centerpict();
							GetIndString(tempstr, 138, reply_s);
							flashmessage(tempstr, 30, 375, 5000);
							if (t == fieldx + 1 && tt == fieldy + 1) return 1;
						}
					}
				} else {
					if (BitAnd(field[t][tt], secretcheck) && !BitTst(&field[t][tt], 9L)) {
						if (Rand(100) <= chancesecret) {
							BitSet(&field[t][tt], 9L);
							BitSet(&field[t][tt], 2L);
							GetIndString(tempstr, 139, reply_s);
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

/****************************** checkfortype (CODE 3 + 0x400C, 128B) *************************/
/* Check whether character `who` (or any party member if who == -1) has armor/equip slot `type`. */
short checkfortype(who, type, alive)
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

/****************************** checkkeypad (CODE 3 + 0x408C, 1966B) *************************/
/* Decode arrow/keypad movement keys, action shortcuts, and 3.3 quick-cast spell hotkeys 1-0. */
char checkkeypad(short opt_mode)
{
	quickcast_flag = 0;
	quickslot_b = 0;
	deltax = deltay = 0;
	switch (key) {
		case 0x1231: quickslot_b = 1; break;
		case 0x1332: quickslot_b = 2; break;
		case 0x1433: quickslot_b = 3; break;
		case 0x1534: quickslot_b = 4; break;
		case 0x1735: quickslot_b = 5; break;
		case 0x1636: quickslot_b = 6; break;
		case 0x1a37: quickslot_b = 7; break;
		case 0x1c38: quickslot_b = 8; break;
		case 0x1939: quickslot_b = 9; break;
		case 0x1d30: quickslot_b = 10; break;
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
		case 0x240d:
			point.v = charselectnew * 51;
			theControl = charmainbut;
			key = 0;
			break;
	}
	if (!opt_mode) {
		if (!incombat_s) {
			switch (key) {
				case 0x0061:
					if (!inboat) theControl = btn_a3c0;
					break;
				case 0x0173:
					theControl = btn_a3e4;
					break;
				case 0x0468:
					theControl = btn_a3f0;
					break;
				case 0x0567:
					if (!inboat && (incamp || keypad_flag_a947)) theControl = btn_a3ac;
					break;
				case 0x0863:
					theControl = btn_a3cc;
					break;
				case 0x0e65:
					if (!inboat && !incamp && !keypad_flag_a947) theControl = btn_a3ac;
					break;
				case 0x0f72:
					if (inboat == 1) theControl = btn_a3ec;
					break;
				case 0x1174:
					if (charnum) theControl = btn_a3bc;
					break;
				case 0x2269:
					theControl = btn_a3d0;
					break;
				case 0x256c:
					if (!inspell_s && checkfortype(-1, 13, 1)) theControl = btn_a3e8;
					break;
				case 0x286b:
					if (!inspell_s && checkfortype(-1, 13, 1) && inboat && c[charselectnew].stamina > 0)
						theControl = btn_a3c0;
					break;
				case 0x2e6d:
					theControl = btn_a3c4;
					break;
			}
		}
		if (!incombat_s) {
			if (partyx + lookx + deltax < 0 || partyx + lookx + deltax > 89)
				deltax = deltay = 0;
			if (partyy + looky + deltay < 0 || partyy + looky + deltay > 89)
				deltax = deltay = 0;
		}
		if (deltax || deltay) theControl = movelook;
	} else if (!incombat_s && quickslot_b) {
		/* Added in 3.3: quick-cast spell hotkey handler */
		castcaste = quickspells[charselectnew][quickslot_b].caste;
		castlevel = quickspells[charselectnew][quickslot_b].level;
		castnum = quickspells[charselectnew][quickslot_b].num;
		powerlevel = quickspells[charselectnew][quickslot_b].power;
		loadspell(castlevel);
		if (c[charselectnew].spellpoints < abs(spell_cost)) {
			SetPort(mainwin);
			BackPixPat(gBackPixPat);
			flag_5105 = 1;
			helper_147_seg10(1, 0);
			flag_5105 = 0;
			TextMode(srcOr);
			TextSize(18);
			ForeColor(yellowColor);
			MoveTo(30, 350);
			DrawString("\pNot Enough Spell Points");
			sound(-143);
		} else if (!spell_allow_camp || !powerlevel) {
			sound(-143);
		} else {
			c[charselectnew].spellpoints -= abs(spell_cost);
			last_spell[charselectnew][0] = castlevel;
			last_spell[charselectnew][1] = castnum;
			last_power[charselectnew] = powerlevel;
			quickcast_flag = 1;
			select[charselectnew] = 1;
			theControl = btn_a3e4;
		}
	}
	return quickcast_flag;
}

/****************************** checkmoney (CODE 3 + 0x483A, 150B) ***************************/
/* Prompt to distribute any unallocated gold/gems/jewelry remaining in moneypool[0..2]. */
short checkmoney(void)
{
	if (moneypool[0] || moneypool[1] || moneypool[2]) {
		/* Added in 3.3: deposit into bank if inbank */
		if (inbank) {
			bankmoney[0] += moneypool[0];
			bankmoney[1] += moneypool[1];
			bankmoney[2] += moneypool[2];
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			inbank = 0;
		} else {
			helper_15a();
			if (confirm(6)) swapmoney();
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			helper_152(0xFFFFL);
		}
	}
	return 0;
}

/****************************** checkrange (CODE 3 + 0x48D0, 342B) ***************************/
/* Compute Euclidean distance from combatant `body` to (targetx, targety) vs `spellrange`. */
Boolean checkrange(short body, short targetx, short targety)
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

/****************************** checkforitem (CODE 3 + 0x4A26, 274B) *************************/
/* Search party (or single character `who`) for item `id`, optionally consuming 1 charge. */
short checkforitem(short id, short use, short who)
{
	short start = 0;
	short end = charnum;
	short i, j;

	if (who != -1) start = end = who;
	for (i = start; i <= end; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == id) {
				if (!use) return i + 1;
				if (c[i].items[j].charge > 0) {
					loaditem(id);
					c[i].items[j].charge--;
					if (item_weight) c[i].load -= item_weight;
					if (c[i].items[j].charge == 0 && item_drop) {
						removeitem(i, id, j, 1);
					}
				}
				return i + 1;
			}
		}
	}
	return 0;
}
