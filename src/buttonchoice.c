/* Realmz 5.1.5 -- buttonchoice.c */
/************************** buttonchoice (CODE 15 + 0x0A60, 5850B) ***********************/
short buttonchoice(short skipin)
{
	short hit, rawhit, t, tt, temp;
	Boolean usedscroll = 0, nosound = 0, npcspell = 0, blocked = 0;
	Point test;
	short reply_v;

	if ((!indung33) && (gCurCtrl == movelook)) {
		checkmoneypool();
		if (fat > 134 && !save_flag_88ec) {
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
				if (deltax > 0) party_icon_alt_515 = 1;
				else if (deltax < 0) party_icon_alt_515 = 0;

				rawhit = field[partyx + lookx + deltax][partyy + looky + deltay];
				if (rawhit < 0 && rawhit > -999 && tile_block_515[-rawhit])
					blocked = 1;
				nosound = (rawhit < 1);
				hit = rawhit;
				if (!nosound) {
					BitClr(&hit, 1L);
					BitClr(&hit, 2L);
				}
				if ((hit > 2999) || (hit < -2999)) {
					if (hit > 2999) hit -= 3000;
					else hit += 3000;
				}
				hit = abs(hit);
				if (hit > 999) {
					temp = hit - 1000;
					if (temp > 999) temp = hit - 2000;
					if (temp > 999) temp -= 1000;
					if (temp > 402 || temp < 0) temp = tile_base_515[land_type_515];
					fieldx = partyx + lookx;
					fieldy = partyy + looky;
					moveparty(1);
					if (nosound) sound(82);
					else sound(tiledef_515[temp].sound);
					nosound = 0;
					timeclick(tiledef_515[temp].movecost, 1);
					if (revertgame) return 0;
					if (hit < 2999) {
						newland(partyx + lookx, partyy + looky, 0, 0, 0);
						if (tiledef_515[temp].boatflag == 1)
							goto askboat;
					}
				} else {
					if (deltax || deltay) {
						if (hit > 200 || rawhit < 0)
							hit = tile_base_515[land_type_515];
						if (tiledef_515[hit].secret && !tiledef_515[hit].solid)
							BitSet(&field[partyx + lookx + deltax][partyy + looky + deltay], 2L);
						if (!inboat) {
							if (tiledef_515[hit].boatflag == 1) {
askboat:
								if (custom_party_icon_515[land_type_515]) goto noboat;
								if (yesno(15)) {
									inboat = 1;
									moveparty(1);
									field[partyx + lookx][partyy + looky] = 60;
									centerpict(0);
								}
							}
						} else {
							if (tiledef_515[hit].solid && tiledef_515[hit].boatflag != 2) {
								sound(-148);
								deltax = deltay = 0;
							}
							if (tiledef_515[hit].boatblock) {
								sound(-148);
								deltax = deltay = 0;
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
						}
noboat:
						if (deltax || deltay) boatbumps = 0;
						if (!tiledef_515[hit].solid && !inboat && tiledef_515[hit].boatflag != 2 && !blocked) {
							moveparty(1);
						} else if (inboat && tiledef_515[hit].boatflag == 2) {
							moveparty(1);
						}
						blocked = 0;
						if (nosound) {
							sound(82);
							timeclick(3, 1);
						} else {
							sound(tiledef_515[hit].sound);
							timeclick(tiledef_515[hit].movecost, 1);
						}
						if (revertgame) return 0;
					}
				}
move_done:
				key_g = 0;
				if (checkforsecret(0))
					newland(partyx + lookx, partyy + looky, 0, 1, 0);
			}
		} while (((StillDown()) || (key_g)) && (fat < 135 || save_flag_88ec));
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
			loaditem_515(805);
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
				if (((c[t].spellcaste == 1) || (c[t].spellcaste == 2)) && cancast(t, 0)) {
					for (tt = 0; tt <= charnum; tt++) {
						if ((c[tt].stamina < c[tt].staminamax) && (c[tt].stamina > -10) &&
							(!c[tt].condition[26]) && (c[t].spellpoints > 9) &&
							(c[t].canheal) && cancast(t, 0)) {
							c[t].spellpoints -= 10;
							updatecharshort(t, 0);
							heal(tt, Rand(8), 0);
						}
					}
					for (tt = 0; tt < heldover; tt++) {
						if ((holdover[tt].stamina < holdover[tt].staminamax) && (holdover[tt].stamina > -10) &&
							(c[t].spellpoints > 9) && (c[t].canheal) && cancast(t, 0)) {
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
		showcondition(charselectnew, charselectnew, 1, 0, charselectnew);
		upbutton(1);
	}

	if (gCurCtrl == showconditionbut) {
		buttonrect = (**showconditionbut).contrlRect;
		downbutton(1);
		showcondition(charselectnew, charselectnew, 0, 0, charselectnew);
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
			if (!save_flag_88ec) {
				sound(10001);
				music(-2, 9);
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
				ploticon3(130, (**campbut).contrlRect);
				flashmessage("\pYou may not camp at the present time.", 50, 50, 0, 6001);
			}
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
			if (c[charselectnew].spellcaste == 0) {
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
			do {
				delay(1);
				if (checkforsecret(1))
					newland(partyx + lookx, partyy + looky, 0, 1, 0);
				if (revertgame) return 0;
				timeclick(1, 1);
				if (revertgame) return 0;
				tickcheck();
			} while ((Button()) && (fat < 135));
		}
		SetPort(mainwin);
		ploticon3(130, (**overviewbut).contrlRect);
	}

moveon:
	if (gCurCtrl == shopbut) {
		sound(141);
		if (logloaded) {
			if (globalmacro[4]) {
				reply_v = newland(0L, 0L, 1, globalmacro[4], 0);
			}
			ploticon3(129, (**shopbut).contrlRect);
			characterl = c[charselectnew];
			cl = charselectnew;
			cr = -1;
			numitems_g = 200;
			if (!skipin) in_func();
			music(-2, 8);
			reply_v = seeshop(0);
			return reply_v;
		} else if (templeavail) {
			if (globalmacro[5]) {
				reply_v = newland(0L, 0L, 1, globalmacro[5], 0);
			}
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
			deltax = deltay = 0;
			needdungeonupdate = 1;
			seemless = 1;
			reply_v = newland(0L, 0L, 1, temp, 0);
			seemless = 0;
			if (reply_v == -1) goto godooritem;
			return 0;
		}
	}

	if ((gCurCtrl == tradebut) && (charnum)) {
		sound(141);
		ploticon3(129, (**tradebut).contrlRect);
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
			itemRect.left = 330 + gHOffset;
			itemRect.bottom = itemRect.top + 50;
			itemRect.right = 380 + gHOffset;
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
				itemRect.left = 330 + gHOffset;
				itemRect.bottom = itemRect.top + 50;
				itemRect.right = 380 + gHOffset;
				ploticon3(130, itemRect);
			}
		}
	}

	if (gCurCtrl == orderbut) {
		sound(141);
		if (!skipin) in_func();
		if (skipin != -1) ploticon3(129, (**orderbut).contrlRect);
		reply_v = items();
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
			threed(-1L, 0, 0, 0);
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
		if (!quickcast_flag && !compcast) {
			sound(141);
			if (!cancast(charselectnew, 0)) return 0;
			scribing = 1;
			if (!inspell33) {
				ploticon3(129, (**castbut).contrlRect);
				castspell();
				centerpict(0);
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
		cleartarget();
		t = 0;
		if (spellinfo[23] > 2) t = charnum;
		if (spellinfo[23] == 0) t = powerlevel - 1;
		npcspell = 0;
		if (spellinfo[23] == 5) {
			track[charselectnew] = 1;
		} else if (t < charnum) {
			textbox(3, 47, 0, 0, &textrect);
			if (!getchoice(t, 0, 1)) return 0;
		} else {
			for (tt = 0; tt <= charnum; tt++) track[tt] = 1;
			if ((t > charnum) || (spellinfo[23] == 3) || (spellinfo[23] == 7) || (spellinfo[23] == 9)) {
				for (t = 0; t < heldover; t++) {
					monster33[t] = holdover[t];
					track[t + 10] = 1;
					npcspell = 1;
				}
			}
		}
		SetPort(mainwin);
		EraseRect(&textrect);
		sound(-(spellinfo[21] + 600));
		resolvespell();
		if (npcspell) {
			for (t = 0; t < heldover; t++) {
				holdover[t] = monster33[t];
			}
		}
		if (spellinfo[23] == 11) sound(spellinfo[22] + 600);
		delay(20);
		EraseRect(&textrect);
		memoryspell = 0;
		last_cast_flag_515 = 0;
		quickcast_flag = 0;
		compcast = 0;
		inspell33 = 0;
		updatecontrols();
	}

done_check:
	checkcomputer();
	return 0;
}
