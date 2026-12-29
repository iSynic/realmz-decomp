/*
 * Realmz 3.3 -- CODE 15 Part A2 (0xA00F0A30..0xA00F208F).
 *
 * buttonchoice (buttonchoice.c).
 */

#include "realmz_globals.h"

typedef struct {
	unsigned char hd;
	unsigned char bonus;
	unsigned char dx;
	unsigned char pict;
	unsigned char movementmax;
	char ac;
	char magres;
	char dist;
	char traiter;
	char size;
	char type[8];
	char noofattacks;
	char noofmagattacks;
	char attacks[5][4];
	char damplus;
	char castpercent;
	char runpercent;
	char surrenderpercent;
	char misslepercent;
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	short spells[10];
	short items[6];
	short weapon;
	short iconid;
	short spellpoints;
	short exp;
	short stamina;
	short staminamax;
	short underneath[2][2];
	char target;
	char guarding;
	char notonmenu;
	char beenattacked;
	char movement;
	char magtohit;
	char condition[40];
	char lr;
	char up;
	char attacknum;
	char bonusattack;
	short todoondeath;
	short maxspellpoints;
	char monname[40];
} MonsterRec33;

typedef struct {
	Rect randrect[20];
	short percent[20];
	short randdoor[20][3];
	short randdoorpercent[20][3];
} RandLevel33;

extern MonsterRec33 holdover[];
extern short heldover;
extern char indung33;
extern ControlHandle gCurCtrl;
extern ControlHandle movelook, searchbut, torchbut, barbut, showitembut, showconditionbut;
extern ControlHandle campbut, swapbut, charbut, orderbut, equipbut, castbut;
extern Rect backrect;
extern short key_g;
extern char deltay;
extern char lr_party;
extern char inboat;
extern short boatbumps;
extern unsigned char mapstats2[22][2];
extern char revertgame;
extern char needdungeonupdate;
extern char seemless;
extern char viewtype;
extern long floorx, floory;
extern short itemused;
extern short inspell33;
extern char cl, cr;
extern short numitems_g;
extern char track[60];
extern char compcast;
extern RandLevel33 randlevel33;

extern void checkmoneypool(void);
extern void warn(short id);
extern void updatecontrols(void);
extern void moveparty(short m);
extern void timeclick(short a, short b);
extern void updatearrow(short m);
extern void tickcheck(void);
extern short checkdelay(short m);
extern short twixt(short val, short lo, short hi);
extern void sound(short id);
extern short yesno(short id);
extern short newland(long x, long y, short a, short b, short c_arg);
extern short checkforsecret(short m);
extern void ploticon3(short id, Rect r);
extern short checkforitem(short id, short a, short b);
extern void loadspell2(short id);
extern void resolvespell(void);
extern void delay(short ticks);
extern short cancast(short who);
extern void updatecharshort(short who, short m);
extern short Rand(short max);
extern void heal(short who, short amt, short m);
extern void downbutton(short flag);
extern void upbutton(short flag);
extern void showcondition(short a, short b, short c_arg);
extern void updatefat(short a, short b, short c_arg);
extern void music(short id, short flag);
extern short checkfortype(short who, short type, short m);
extern void makescroll(void);
extern void in_func(void);
extern short seeshop(short m);
extern void temple(void);
extern void saveland(long lvl);
extern void viewchar(short who, short m);
extern void UpdateWindow3D(short m);
extern void updatemain(short a, short b);
extern short do_order(void);
extern void updatewalls(long a, long b, long c_arg);
extern void swap_func(void);
extern short getscroll(void);
extern void castspell(void);
extern void prep_spell(void);
extern void textbox(short a, short b, short c_arg, short d, Rect *r);
extern short getchoice(short n, short a, short b);
extern void checkcomputer(void);

short buttonchoice(short skipin);

/************************** buttonchoice (CODE 15 + 0x0A30, 5728B) ***********************/
short buttonchoice(short skipin)
{
	short hit, t, tt, temp;
	Boolean usedscroll = 0, nosound = 0;
	Point test;
	short reply_v;

	if ((!indung33) && (gCurCtrl == movelook)) {
		checkmoneypool();
		if (fat > 134) {
			warn(54);
			return 0;
		}
		lastdir = 20;
		if (incamp) {
			incamp = 0;
			updatecontrols();
			moveparty(0);
			timeclick(5, 0);
			timeclick(10, 1);
			if (revertgame) return 0;
		}
		do {
			GetMouse(&point);
			if (PtInRect(point, &backrect))
				updatearrow(1);
			else {
				SetCCursor(sword);
				lastdir = 20;
			}
			tickcheck();
			if (checkdelay(1)) {
				if (!key_g) {
					deltax = deltay = 0;
					if (point.v < looky * 32) deltay--;
					if (point.v > looky * 32 + 32) deltay++;
					if (point.h < lookx * 32) deltax--;
					if (point.h > lookx * 32 + 32) deltax++;
					if ((!deltax) && (!deltay)) return 0;
				}
				if (deltax == -1) lr_party = -1;
				else if (deltax == 1) lr_party = 0;

				if ((partyx + lookx + deltax < 0) || (partyx + lookx + deltax > 89)) return 0;
				if ((partyy + looky + deltay < 0) || (partyy + looky + deltay > 89)) return 0;

				hit = field[partyx + lookx + deltax][partyy + looky + deltay];
				nosound = (hit < 0);
				if (nosound) hit = abs(hit);
				if ((hit > 168) && (hit < 180) && (lastpix != 4))
					BitSet(&field[partyx + lookx + deltax][partyy + looky + deltay], 2L);
				BitClr(&hit, 1L);
				BitClr(&hit, 2L);
				if ((lastpix != 4) && (hit > 179) && (hit < 186)) hit = 60;
				if ((hit > 2999) || (hit < -2999)) {
					if (hit > 2999) hit -= 3000;
					else hit += 3000;
				}
				if (hit > 999) {
					temp = hit - 1000;
					if (temp > 999) temp -= 1000;
					if (temp > 999) temp -= 1000;
					if ((hit > 168) && (hit < 180) && (lastpix != 4))
						BitSet(&field[partyx + lookx + deltax][partyy + looky + deltay], 2L);
					fieldx = partyx + lookx;
					fieldy = partyy + looky;
					moveparty(1);
					for (t = 1; t < 9; t++) {
						if (twixt(temp, mapstats2[t][0], mapstats2[t][1])) {
							if (!nosound) sound(t + 81);
							timeclick(t, 1);
							if (revertgame) return 0;
							goto door_done;
						}
					}
					if (!nosound) sound(82);
door_done:
					if (nosound) sound(82);
					nosound = 0;
					if (hit < 2999)
						newland(partyx + lookx, partyy + looky, 0, 0, 0);
					if (((hit == 147) || (hit == 1147)) && (lastpix != 4)) goto askboat;
				} else {
					if (twixt(hit, mapstats2[0][0] + inboat, mapstats2[0][1])) {
						sound(-148);
					} else if (deltax || deltay) {
						if (inboat) {
							if (twixt(hit, 35, 33)) {
								sound(-148);
								deltax = deltay = 0;
							}
							if ((hit < 33) || (hit > 104)) {
								sound(-148);
								deltax = deltay = 0;
								hit = 61;
								boatbumps++;
								if (boatbumps > 2) {
									boatbumps = 0;
									if (yesno(14)) {
										key_g = 0;
										inboat = 0;
										field[partyx + lookx][partyy + looky] = 147;
									}
								}
							}
						} else if (((hit == 147) || (hit == 1147)) && (lastpix != 4)) {
askboat:
							if (yesno(15)) {
								inboat = 1;
								field[partyx + lookx + deltax][partyy + looky + deltay] = 60;
							}
						}
						if ((deltax) || (deltay)) boatbumps = 0;
						moveparty(1);
						for (t = 1; t < 9; t++) {
							if (twixt(hit, mapstats2[t][0], mapstats2[t][1])) {
								if (!nosound) sound(t + 81);
								timeclick(t, 1);
								if (revertgame) return 0;
								goto move_done;
							}
						}
						if (!nosound) sound(82);
					}
				}
move_done:
				if (nosound) sound(82);
				key_g = 0;
				if (checkforsecret(0))
					newland(partyx + lookx, partyy + looky, 0, 1, 0);
			}
		} while (((StillDown()) || (key_g)) && (fat < 135));
	}

	SetPort(mainwin);

	if (gCurCtrl == searchbut) {
		sound(141);
		if (partycondition[5]) {
			partycondition[5] = 0;
			SetPort(mainwin);
			ploticon3(128, (**searchbut).contrlRect);
		} else {
			partycondition[5] = -1;
		}
	}

	if (gCurCtrl == torchbut) {
		if (checkforitem(805, 1, -1)) {
			loadspell2(item.sp2);
			powerlevel = abs(item.sp1);
			sound(600 + spellinfo[22]);
			resolvespell();
		}
	}

	if (gCurCtrl == barbut) {
		ploticon3(129, (**barbut).contrlRect);
		if (fat > 134) {
			warn(54);
			ploticon3(130, (**barbut).contrlRect);
			return 0;
		}
		sound(10105);
		do {
			delay(2);
			timeclick(1 + 4 * (unsigned short)indung33, 1);
			if (revertgame) return 0;
			tickcheck();
			for (t = 0; t <= charnum; t++) {
				if (((c[t].caste == 3) || (c[t].caste == 7) || (c[t].caste == 6)) && cancast(t)) {
					for (tt = 0; tt <= charnum; tt++) {
						if ((c[tt].stamina < c[tt].staminamax) && (c[tt].stamina > -10) &&
							(c[t].spellpoints > 9) &&
							((c[t].caste != 6) || (c[t].spellbook[4][2]))) {
							c[t].spellpoints -= 10;
							updatecharshort(t, 0);
							heal(tt, Rand(8), 0);
						}
					}
					for (tt = 0; tt < heldover; tt++) {
						if ((holdover[tt].stamina < holdover[tt].staminamax) && (holdover[tt].stamina > -10) &&
							(c[t].spellpoints > 9) &&
							((c[t].caste != 6) || (c[t].spellbook[4][2]))) {
							c[t].spellpoints -= 10;
							heal(tt, Rand(8), 0);
							holdover[tt].stamina += Rand(8);
							if (holdover[tt].stamina > holdover[tt].staminamax)
								holdover[tt].stamina = holdover[tt].staminamax;
						}
					}
				}
			}
		} while ((Button()) && (fat < 135));
		ploticon3(130, (**barbut).contrlRect);
	}

	if (gCurCtrl == showitembut) {
		buttonrect = (**showitembut).contrlRect;
		downbutton(1);
		showcondition(charselectnew, charselectnew, 1);
		upbutton(1);
	}

	if (gCurCtrl == showconditionbut) {
		buttonrect = (**showconditionbut).contrlRect;
		downbutton(1);
		showcondition(charselectnew, charselectnew, 0);
		upbutton(1);
	}

	if (gCurCtrl == rest) {
		ploticon3(129, (**rest).contrlRect);
		sound(6001);
		do {
			tickcheck();
			delay(1);
			updatefat(0, -2, 0);
			timeclick(3, 0);
			timeclick(2, 1);
			if (revertgame) return 0;
		} while (StillDown());
		ploticon3(130, (**rest).contrlRect);
	}

	if (gCurCtrl == campbut) {
		if (!indung33) EraseRect(&textrect);
		ploticon3(129, (**campbut).contrlRect);
		if (!incamp) {
			sound(10001);
			music(9, -2);
			incamp = 1;
			currentlog = 0;
			logloaded = 0;
			templeavail = 0;
			intemple = 0;
			inshop = 0;
			deltay = 0;
			deltax = 0;
			moveparty(0);
			ploticon3(130, (**campbut).contrlRect);
			timeclick(3, 0);
			timeclick(2, 1);
			if (revertgame) return 0;
			updatecontrols();
		} else {
			sound(141);
			incamp = 0;
			moveparty(0);
			ploticon3(130, (**campbut).contrlRect);
			timeclick(2, 0);
			if (revertgame) return 0;
			updatecontrols();
		}
	}

	if (gCurCtrl == overviewbut) {
		ploticon3(129, (**overviewbut).contrlRect);
		if ((incamp) && (c[charselectnew].stamina > 0)) {
			if ((c[charselectnew].caste < 6) && (c[charselectnew].caste != 3)) {
				warn(15);
			} else {
				sound(6001);
				if (checkfortype(charselectnew, 13, 1)) {
					makescroll();
					goto moveon;
				}
				warn(16);
			}
		} else if (!incamp) {
			if (fat > 134) {
				warn(54);
				ploticon3(130, (**overviewbut).contrlRect);
				return 0;
			}
			sound(6001);
			while ((Button()) && (fat < 135)) {
				delay(1);
				if (checkforsecret(1))
					newland(partyx + lookx, partyy + looky, 0, 1, 0);
				if (revertgame) return 0;
				timeclick(1, 1);
				if (revertgame) return 0;
				tickcheck();
			}
		}
		SetPort(mainwin);
		ploticon3(130, (**overviewbut).contrlRect);
	}

moveon:
	if (gCurCtrl == shopbut) {
		sound(141);
		if (logloaded) {
			ploticon3(129, (**shopbut).contrlRect);
			characterl = c[charselectnew];
			cl = charselectnew;
			cr = -1;
			numitems_g = 200;
			if (!skipin) in_func();
			music(8, -2);
			reply_v = seeshop(0);
			return reply_v;
		} else if (templeavail) {
			intemple = 1;
			ploticon3(129, (**shopbut).contrlRect);
			in_func();
			temple();
			return 0;
		} else {
			ploticon3(129, (**shopbut).contrlRect);
			if (!indung33) {
				test.h = lookx + partyx;
				test.v = looky + partyy;
			} else {
				test.h = floorx;
				test.v = floory;
			}
			temp = 0;
			for (t = 19; t > -1; t--) {
				if ((PtInRect(test, &randlevel33.randrect[t])) && (randlevel33.percent[t] < 0)) {
					for (tt = 0; tt < 3; tt++) {
						if (Rand(100) <= abs(randlevel33.randdoorpercent[t][tt])) {
							temp = randlevel33.randdoor[t][tt];
							if (randlevel33.randdoorpercent[t][tt] > 0)
								randlevel33.randdoorpercent[t][tt] = 0;
						}
					}
				}
			}
			if (!indung33) saveland(landlevel);
			else saveland(dunglevel);
			ploticon3(130, (**shopbut).contrlRect);
			needdungeonupdate = 1;
			seemless = 1;
			reply_v = newland(0L, 0L, 1, temp, 0);
			seemless = 0;
			if (reply_v == -1) goto godooritem;
			return 0;
		}
	}

	if ((gCurCtrl == swapbut) && (charnum)) {
		sound(141);
		ploticon3(129, (**swapbut).contrlRect);
		if (!skipin) in_func();
		characterl = c[charselectnew];
		cl = charselectnew;
		cr = charselectnew + 1;
		if (cr > charnum) cr = 0;
		characterr = c[cr];
		numitems_g = characterr.numitems;
		reply_v = seeshop(0);
		return reply_v;
	}

	if (gCurCtrl == charbut) {
		if (abs(point.v / 50) <= charnum) {
			charselectnew = point.v / 50;
			itemRect.top = charselectnew * 50;
			itemRect.left = 330;
			itemRect.bottom = itemRect.top + 50;
			itemRect.right = 380;
			ploticon3(129, itemRect);
			sound(141);
			if (charselectnew == charselectold) {
				ploticon3(130, itemRect);
				in_func();
				viewchar(charselectnew, 0);
				if ((indung33) && (viewtype == 1)) UpdateWindow3D(0);
				updatemain(0, -1);
			} else {
				updatecontrols();
				charselectnew = point.v / 50;
				itemRect.top = charselectnew * 50;
				itemRect.left = 330;
				itemRect.bottom = itemRect.top + 50;
				itemRect.right = 380;
				ploticon3(130, itemRect);
			}
		}
	}

	if (gCurCtrl == orderbut) {
		sound(141);
		if (!skipin) in_func();
		if (skipin != -1) ploticon3(129, (**orderbut).contrlRect);
		reply_v = do_order();
		if (reply_v < -99) {
			updatemain(0, -1);
godooritem:
			newland(0L, 0L, 1, abs(itemused) - 100, 0);
			goto move_done;
		}
		if (reply_v < 0) return reply_v;
		if (!indung33) {
			updatemain(0, -1);
		} else {
			updatemain(1, -1);
			updatewalls(-1L, 0L, 0L);
		}
		return 0;
	}

	if (gCurCtrl == equipbut) {
		sound(141);
		in_func();
		ploticon3(129, (**equipbut).contrlRect);
		swap_func();
		characterl = c[charselectnew];
		updatemain(0, -1);
	}

	if (gCurCtrl == viewspellsbut) {
		ploticon3(129, (**viewspellsbut).contrlRect);
		if (!getscroll()) {
			ploticon3(130, (**viewspellsbut).contrlRect);
			return 0;
		}
		usedscroll = 1;
		ploticon3(130, (**viewspellsbut).contrlRect);
	} else {
		if (gCurCtrl != castbut) goto done_check;
		if (!compcast) {
			sound(141);
			if (!cancast(charselectnew)) return 0;
			scribing = 1;
			if (!inspell33) {
				ploticon3(129, (**castbut).contrlRect);
				castspell();
			}
		} else {
			ploticon3(129, (**castbut).contrlRect);
		}
	}

	if (castnum < 0) {
		updatemain(1, -1);
	} else {
		if (!usedscroll) updatemain(1, -1);
		updatecharshort(charselectnew, 0);
		prep_spell();
		t = 0;
		if (spellinfo[23] > 2) t = charnum;
		if (spellinfo[23] == 0) t = powerlevel - 1;
		if (spellinfo[23] == 5) {
			track[charselectnew] = 1;
		} else if (t < charnum) {
			textbox(3, 47, 0, 0, &textrect);
			if (!getchoice(t, 0, 1)) return 0;
		} else {
			for (t = 0; t <= charnum; t++) track[t] = 1;
		}
		EraseRect(&textrect);
		sound(-(spellinfo[21] + 600));
		resolvespell();
		if (spellinfo[23] == 11) sound(spellinfo[22] + 600);
		EraseRect(&textrect);
		inspell33 = 0;
		updatecontrols();
	}

done_check:
	checkcomputer();
	return 0;
}
