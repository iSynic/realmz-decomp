/* Realmz 1.2.2 -- buttonchoice.c */

/************************** buttonchoice (CODE 2 + 0x4E8E, 3916B) ***************************/
/* Dispatches main-screen control clicks: outdoor movement, camp, rest, heal, shop, spells */
void buttonchoice(void)
{
	short hit, t, tt, temp;
	Boolean nosound, usedscroll;
	Rect pad_r;
	short reply = 0;

	usedscroll = 0;

	if ((!indung) && (gCurCtrl == movelook)) {
		checkmoneypool();
		if (fat > 134) {
			warn(54);
			return;
		}
		lastdir = 20;
		if (incamp) {
			incamp = 0;
			updatecontrols();
			moveparty(0);
			timeclick(5, 0);
			timeclick(10, 1);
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
					if ((!deltax) && (!deltay)) return;
				}
				hit = field[partyx + lookx + deltax][partyy + looky + deltay];
				nosound = (hit < 0);
				if (nosound) hit = abs(hit);
				BitClr(&hit, 1L);
				if ((hit > 179) && (hit < 184)) hit = 60;
				if ((hit > 2999) || (hit < -2999)) {
					if (hit > 2999) hit -= 3000;
					else hit += 3000;
				}
				if (hit > 999) {
					temp = hit - 1000;
					if (temp > 999) temp -= 1000;
					if (temp > 999) temp -= 1000;
					fieldx = partyx + lookx;
					fieldy = partyy + looky;
					moveparty(1);
					for (t = 1; t < 9; t++) {
						if (check_43a(temp, mapstats2[t][0], mapstats2[t][1])) {
							if (!nosound) sound(t + 81);
							timeclick(t, 1);
							goto door_done;
						}
					}
					if (!nosound) sound(82);
door_done:
					if (nosound) sound(82);
					nosound = 0;
					if (hit < 2999)
						newland(partyx + lookx, partyy + looky, 0, 0);
				} else {
					if (check_43a(hit, mapstats2[0][0], mapstats2[0][1])) {
						sound(-148);
					} else if (deltax || deltay) {
						moveparty(1);
						for (t = 1; t < 9; t++) {
							if (check_43a(hit, mapstats2[t][0], mapstats2[t][1])) {
								if (!nosound) sound(t + 81);
								timeclick(t, 1);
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
					newland(partyx + lookx, partyy + looky, 0, 1);
			}
		} while (((StillDown()) || (key_g)) && (fat < 135));
	}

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
			return;
		}
		sound(10105);
		do {
			delay(2);
			timeclick(1 + 4 * (unsigned char)indung, 1);
			tickcheck();
			for (t = 0; t <= charnum; t++) {
				if (((c[t].caste == 3) || (c[t].caste == 7)) && cancast(t)) {
					for (tt = 0; tt <= charnum; tt++) {
						if ((c[tt].stamina < c[tt].staminamax) && (c[tt].stamina > -10) &&
							(c[t].spellpoints > 9)) {
							c[t].spellpoints -= 10;
							updatecharshort(t, 0);
							heal(tt, Rand(8), 0);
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
		} while (StillDown());
		ploticon3(130, (**rest).contrlRect);
	}

	if (gCurCtrl == campbut) {
		if (!indung) EraseRect(&textrect);
		ploticon3(129, (**campbut).contrlRect);
		if (!incamp) {
			sound(10001);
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
			updatecontrols();
		} else {
			sound(141);
			incamp = 0;
			moveparty(0);
			ploticon3(130, (**campbut).contrlRect);
			timeclick(2, 0);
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
				return;
			}
			sound(6001);
			while ((Button()) && (fat < 135)) {
				delay(1);
				if (checkforsecret(1))
					newland(partyx + lookx, partyy + looky, 0, 1);
				timeclick(1, 1);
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
			in_func();
			seeshop(0);
			return;
		} else if (templeavail) {
			intemple = 1;
			ploticon3(129, (**shopbut).contrlRect);
			in_func();
			temple();
			return;
		}
	}

#ifdef REALMZ_UNIFIED_BUILD
	if ((gCurCtrl == tradebut) && (charnum)) {
		sound(141);
		ploticon3(129, (**tradebut).contrlRect);
#else
	if ((gCurCtrl == swapbut) && (charnum)) {
		sound(141);
		ploticon3(129, (**swapbut).contrlRect);
#endif
		in_func();
		characterl = c[charselectnew];
		cl = charselectnew;
		cr = charselectnew + 1;
		if (cr > charnum) cr = 0;
		characterr = c[cr];
		numitems_g = characterr.numitems;
		seeshop(0);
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
		ploticon3(129, (**orderbut).contrlRect);
		in_func();
		do_order();
		if (!indung) {
			updatemain(0, -1);
		} else {
			updatemain(1, -1);
			updatewalls(-1L, 0L, 0L);
		}
	}

	if (gCurCtrl == equipbut) {
		sound(141);
		in_func();
		ploticon3(129, (**equipbut).contrlRect);
		do_equip();
		characterl = c[charselectnew];
		updatemain(0, -1);
	}

	if (gCurCtrl == viewspellsbut) {
		ploticon3(129, (**viewspellsbut).contrlRect);
		if (!do_scroll()) {
			ploticon3(130, (**viewspellsbut).contrlRect);
			return;
		}
		usedscroll = 1;
		ploticon3(130, (**viewspellsbut).contrlRect);
	} else {
		if (gCurCtrl != castbut) return;
		sound(141);
		if (!cancast(charselectnew)) return;
		scribing = 1;
		if (!inspell) {
			ploticon3(129, (**castbut).contrlRect);
			castspell();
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
			if (!gettargets(t, 0, 1)) return;
		} else {
			for (t = 0; t <= charnum; t++) track[t] = 1;
		}
		EraseRect(&textrect);
		sound(-(spellinfo[21] + 600));
		resolvespell();
		if (spellinfo[23] == 11) sound(spellinfo[22] + 600);
		EraseRect(&textrect);
		inspell = 0;
		updatecontrols();
	}
}
