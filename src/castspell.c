/* Realmz 3.3 -- castspell.c */
/**************************** castspell (CODE 3 + 0x0004, 6976B) ****************************/
/* Modal spell selection dialog with 3.3 keyboard navigation and quick-cast hotkeys 1-0.    */
short castspell(void)
{
	Rect light, typerect;
	short oldcol[3], curcol[3];
	short tempcaste, dir;
	char type, auto_sel;
	Boolean loop, nopower, fromquick, def, oldred;
	unsigned char tries, t_u;
	DialogPtr spellhelp;

	spellhelp = 0L;
	fromquick = 0;
	oldcol[0] = oldcol[1] = 0;
	oldcol[2] = 1;
	curcol[0] = curcol[1] = 0;
	curcol[2] = 1;
	tries = 0;
	def = 0;
	oldred = 0;
	quickmode = 0;
	nopower = 0;
	auto_sel = 0;

	/* Changed in 3.3: 110 combatant track slots (was 60) */
	for (t = 0; t < 110; t++) track[t] = 0;
	for (t = 0; t <= cast_count_a49b; t++) quiet(t);
	MaxMem(&templong);
	templong = cast_count_a49b;
	in_func(templong);

	if (incombat_s) charselectnew = charup;
	powerlevel = 1;
	dir = 1;

selectagain:
	if (!cancast(charselectnew, 1)) {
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

	inspell_s = 1;
	/* Dual-res: DLOG 1144 (800x600) vs DLOG 144 (640x480) */
	spellwindow = GetNewDialog(screensize ? 1144 : 144, 0L, (WindowPtr)-1L);
	if (!mute_a4a7) sound(20002);
	gCurrent = spellwindow;
	SetPort(spellwindow);
	/* Added in 3.3: background PixPat and EraseRect */
	BackPixPat(gBackPixPat);
	TextFont(defaultfont);
	MoveWindow(spellwindow, winx_a4c8 + (screensize ? 469 : 350), winy_a4c6, false);
	ShowWindow(spellwindow);
	EraseRect(&thePort->portRect);
	DrawDialog(spellwindow);

redraw_all:
	if ((incombat_s) || (!charnum)) {
		GetDItem(spellwindow, 45, &itemType, &itemHandle, &itemRect);
		ploticon3(0, itemRect);
	}

	GetDItem(spellwindow, 49, &itemType, &itemHandle, &itemRect);
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste, -1);
	ForeColor(yellowColor);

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
	SetRect(&typerect, 0, 0, 0, 0);
	BeginUpdate(spellwindow);
	EndUpdate(spellwindow);

	/* Changed in 5.1.5: use 1-based c[].spellcaste directly */
	tempcaste = c[charselectnew].spellcaste;

	if (defaultspell) {
		if (!fromquick) {
			castlevel = lastspell[charselectnew][0];
			castnum = lastspell[charselectnew][1];
			powerlevel = (char)lastpower[charselectnew];
		}
		fromquick = 0;
		curcol[1] = castnum;
		curcol[0] = castlevel;
		curcol[2] = powerlevel;
		if (!powerlevel) powerlevel = 1;
		GetDItem(spellwindow, 29 + powerlevel, &itemType, &itemHandle, &buttonrect);
		downbutton(0);

		if ((castnum > -1) || (lastcaste != tempcaste - 1)) {
			if (castnum > -1) SetPort(spellwindow);
			showspelllist();
			if (castnum > -1) {
				loadspell(tempcaste - 1, castlevel, castnum);
				GetDItem(spellwindow, 17, &itemType, &itemHandle, &light);

				light.top += 17 * castnum + 1;
				light.left += 2;
				light.right -= 2;
				light.bottom = light.top + 9;

				if (((incombat_s) && (spellinfo[28])) || ((!incombat_s) && (spellinfo[29])) ||
					(scribing_s == 2) || (encountflag)) {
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

				GetDItem(spellwindow, 23 + castlevel, &itemType, &itemHandle, &buttonrect);
				downbutton(0);

				if (spellinfo[10] < 0) nopower = 1;
				ForeColor(yellowColor);
				DialogNum(41, abs(spellinfo[10] * scribing_s * powerlevel));
				DialogNum(42, abs(spellinfo[10] * scribing_s * powerlevel));
				spellinfoupdate();
			}
		}
	} else {
		castnum = -1;
		castlevel = 0;
		GetDItem(spellwindow, 23, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
		showspelllist();
	}

	if (showspellhelp_a4a8 && castnum > -1) {
		/* Dual-res: DLOG 1169 (800x600) vs DLOG 169 (640x480) */
		if (!spellhelp) spellhelp = GetNewDialog(screensize ? 1169 : 169, 0L, (WindowPtr)-1L);
		SetPort(spellhelp);
		TextFont(defaultfont);
		BackPixPat(gBackPixPat);
		ForeColor(yellowColor);
		GetIndString(tempstr, -(castlevel + tempcaste * 1000), castnum + 1);
		GetDItem(spellhelp, 2, &itemType, &itemHandle, &itemRect);
		MoveWindow(spellhelp, winx_a4c8 - 1, winy_a4c6 + 321 + gVOffset, false);
		ShowWindow(spellhelp);
		EraseRect(&thePort->portRect);
		DrawDialog(spellhelp);
		SetIText(itemHandle, tempstr);
		BeginUpdate(spellhelp);
		EndUpdate(spellhelp);
	}
	SetPort(spellwindow);
	SelectWindow(spellwindow);

back:
	FlushEvents(everyEvent, 0);
	drawquickslot(1);

eventloop:
	/* Added in 3.3: custom event loop supporting keyboard navigation & quick-cast hotkeys */
	for (;;) {
		SystemTask();
		t = GetNextEvent(everyEvent, &gTheEvent);
		if (gTheEvent.what == keyDown) goto handle_key;
		if (IsDialogEvent(&gTheEvent)) {
			if (DialogSelect(&gTheEvent, &whichDialog, &itemHit)) break;
		} else {
			if (gTheEvent.what == keyDown) goto handle_key;
		}
	}

	GetDItem(spellwindow, itemHit, &itemType, &itemHandle, &buttonrect);
	tempcaste = c[charselectnew].spellcaste;

	if (itemHit == 37) {
do_cast:
		GetDItem(spellwindow, 37, &itemType, &itemHandle, &buttonrect);
		loadspell(tempcaste - 1, castlevel, castnum);
		if (castnum == -1) {
			warn(12);
			GetDItem(spellwindow, 37, &itemType, &itemHandle, &buttonrect);
			DrawDialog(spellwindow);
			goto redraw_all;
		}
		ploticon3(129, buttonrect);
		if (abs(spellinfo[10] * powerlevel * scribing_s) > c[charselectnew].spellpoints) {
			warn(18);
			GetDItem(spellwindow, 37, &itemType, &itemHandle, &buttonrect);
			DrawDialog(spellwindow);
			goto redraw_all;
		}
		if ((spellinfo[29] < 0) && (!encountflag) && (scribing_s != 2)) {
			warn(91);
			DrawDialog(spellwindow);
			goto redraw_all;
		}
		if ((incombat_s) && (!spellinfo[28]) && (!encountflag)) {
			warn(23);
			DrawDialog(spellwindow);
			goto redraw_all;
		}
		if ((!incombat_s) && (!spellinfo[29]) && (scribing_s != 2) && (!encountflag)) {
			warn(22);
			DrawDialog(spellwindow);
			goto redraw_all;
		}
		castcaste = tempcaste - 1;
		goto out;
	}

	if (itemHit == 38) {
do_cancel:
		ploticon3(129, buttonrect);
		castcaste = 0;
		castlevel = 0;
		inspell_s = 0;
		castnum = -1;
		goto out;
	}

	if (((itemHit == 39) || (itemHit == 40)) && (!incombat_s) && (charnum - killparty > 0)) {
		def = 1;
		loop = 1;
		GetDItem(spellwindow, castlevel + 23, &itemType, &itemHandle, &buttonrect);
		upbutton(0);
		GetDItem(spellwindow, powerlevel + 29, &itemType, &itemHandle, &buttonrect);
		upbutton(0);
		GetDItem(spellwindow, itemHit, &itemType, &itemHandle, &itemRect);
		ploticon3(135, itemRect);
		while (loop) {
			if (itemHit == 39) {
				charselectnew--;
				if (charselectnew < 0) charselectnew = charnum;
				if (cancast(charselectnew, 1)) loop = 0;
			} else {
				charselectnew++;
				if (charselectnew > charnum) charselectnew = 0;
				if (cancast(charselectnew, 1)) loop = 0;
			}
		}
		sound(141);
		GetDItem(spellwindow, 55, &itemType, &itemHandle, &itemRect);
		pict(154, itemRect);
		GetDItem(spellwindow, 49, &itemType, &itemHandle, &itemRect);
		plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste, -1);
		ForeColor(yellowColor);
		CtoPstr(c[charselectnew].name);
		DialogStr(43, (StringPtr)c[charselectnew].name);
		PtoCstr((unsigned char *)c[charselectnew].name);
		DialogNum(44, c[charselectnew].spellpoints);
		castlevel = -1;
		GetDItem(spellwindow, itemHit, &itemType, &itemHandle, &itemRect);
		ploticon3(136, itemRect);
		itemHit = 23;
		goto newjump;
	}

	if ((itemHit > 22) && (itemHit < 37)) {
		if (itemHit < 30) {
do_level:
			if (quickmode != 0) {
				drawquickslot(0);
				quickmode = 0;
				drawquickslot(1);
			}
			if (itemHit - 23 == castlevel) goto back;
			GetDItem(spellwindow, castlevel + 23, &itemType, &itemHandle, &buttonrect);
			upbutton(0);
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
			DrawPicture(picLightYellow, &typerect);
			if (def) {
				def = 0;
				goto redraw_all;
			}
			castnum = -1;
			curcol[1] = 0;
			castlevel = itemHit - 23;
			curcol[0] = castlevel;
			GetDItem(spellwindow, castlevel + 23, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			showspelllist();
			itemHit = 1;
			auto_sel = 1;
			goto do_spell;
		} else {
			if (nopower) {
				itemHit = 30;
				goto maxpower2;
			}
			if ((castnum == -1) || (itemHit - 29 == powerlevel)) goto back;
			if (abs((itemHit - 29) * spellinfo[10] * scribing_s) <= c[charselectnew].spellpoints) {
do_power:
				if (quickmode != 2) {
					drawquickslot(0);
					quickmode = 2;
					drawquickslot(1);
				}
maxpower2:
				ForeColor(yellowColor);
				sound(137);
				powerlevel = itemHit - 29;
				curcol[2] = powerlevel;
				if (castnum > -1)
					DialogNum(42, abs(spellinfo[10] * powerlevel * scribing_s));
				if (nopower) {
					itemHit = castnum + 1;
					curcol[2] = castnum - 28;
					GetDItem(spellwindow, 57, &itemType, &itemHandle, &itemRect);
					ploticon3(2019, itemRect);
					GetDItem(spellwindow, 30, &itemType, &itemHandle, &buttonrect);
					downbutton(0);
				} else {
					GetDItem(spellwindow, 48, &itemType, &itemHandle, &itemRect);
					pict(129, itemRect);
					GetDItem(spellwindow, 29 + powerlevel, &itemType, &itemHandle, &buttonrect);
					downbutton(0);
				}
				drawquickslot(1);
				goto updateinfo;
			} else {
maxout:
				sound(612);
				itemHit = (c[charselectnew].spellpoints / abs(spellinfo[10] * scribing_s)) + 29;
				if (itemHit < 30) itemHit = 30;
				goto maxpower2;
			}
		}
	}

	if (itemHit < 13) {
		if (quickmode != 1) {
			drawquickslot(0);
			quickmode = 1;
			drawquickslot(1);
		}
do_spell:
		for (;;) {
			curcol[1] = itemHit - 1;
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
				loadspell(tempcaste - 1, castlevel, itemHit - 1);
				if (showspellhelp_a4a8 && spellhelp) {
					GetIndString(tempstr, -(castlevel + c[charselectnew].spellcaste * 1000), itemHit);
					GetDItem(spellhelp, 2, &itemType, &itemHandle, &itemRect);
					SetIText(itemHandle, tempstr);
				}
				if (((incombat_s) && (spellinfo[28])) || ((!incombat_s) && (spellinfo[29])) ||
					(scribing_s == 2) || (encountflag)) {
					if (!auto_sel) sound(141);
					auto_sel = 0;
					GetDItem(spellwindow, castnum + 1, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					if (oldred) RGBForeColor(&greycolor);
					else ForeColor(yellowColor);
					oldred = 0;
					if (castnum + 1 != itemHit) DialogStr(castnum + 1, tempstr);
					castnum = itemHit - 1;
					DrawPicture(picLightYellow, &light);
					GetDItem(spellwindow, 17, &itemType, &itemHandle, &light);
					light.top += 17 * castnum + 1;
					light.left += 2;
					light.right -= 2;
					light.bottom = light.top + 9;
					downbutton(0);
					ForeColor(yellowColor);
					DrawPicture(picLightGreen, &light);
					RGBForeColor(&cyancolor);
					GetIndString(tempstr, 1000 * tempcaste + castlevel, itemHit);
					DialogStr(itemHit, tempstr);
					ForeColor(yellowColor);
					DialogNum(41, abs(spellinfo[10] * scribing_s));
					DialogNum(42, abs(powerlevel * spellinfo[10] * scribing_s));
					upbutton(0);
					if (abs(spellinfo[10] * powerlevel * scribing_s) > c[charselectnew].spellpoints)
						goto maxout;
					break;
				}
			}
			itemHit += dir;
			if (itemHit < 1 || itemHit > 12) {
				if (dir == -1) goto back;
				dir = -dir;
			}
		}

updateinfo:
		type = abs(spellinfo[26]) - 1;
		DrawPicture(picLightYellow, &typerect);
		if ((type > -1) && (type < 6)) {
			if ((type > -1) && (type < 2)) {
				typerect.top = type * 19 + 293 + (48 * screensize);
				typerect.left = 134 + (25 * screensize);
			}
			if ((type > 1) && (type < 4)) {
				typerect.top = type * 19 + 255 + (48 * screensize);
				typerect.left = 209 + (25 * screensize);
			}
			if ((type > 3) && (type < 6)) {
				typerect.top = type * 19 + 217 + (48 * screensize);
				typerect.left = 273 + (25 * screensize);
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
	goto eventloop;

handle_key:
	key = (short)gTheEvent.message;
	oldcol[quickmode] = curcol[quickmode];
	fromquick = 0;
	quickslot_b = 0;
	switch (key) {
		case 0x0061: itemHit = 38; goto do_cancel;
		case 0x0863: itemHit = 37; goto do_cast;
		case 0x240d: itemHit = 37; goto do_cast;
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
		case 0x5b38:
		case 0x7e1e:
			curcol[quickmode]--;
			dir = -1;
			break;
		case 0x5432:
		case 0x7d1f:
			curcol[quickmode]++;
			dir = 1;
			break;
		case 0x5634:
		case 0x7b1c:
			drawquickslot(0);
			quickmode--;
			break;
		case 0x5836:
		case 0x7c1d:
			drawquickslot(0);
			quickmode++;
			break;
	}
	if (quickslot_b) {
		if (BitAnd(gTheEvent.modifiers, cmdKey)) {
			sound(144);
			castcaste = tempcaste - 1;
			quickspells[charselectnew][quickslot_b - 1].caste = castcaste;
			quickspells[charselectnew][quickslot_b - 1].level = castlevel;
			quickspells[charselectnew][quickslot_b - 1].num = castnum;
			quickspells[charselectnew][quickslot_b - 1].power = powerlevel;
		} else {
			fromquick = 1;
			sound(145);
			castcaste = (char)quickspells[charselectnew][quickslot_b - 1].caste;
			castlevel = (char)quickspells[charselectnew][quickslot_b - 1].level;
			castnum = (char)quickspells[charselectnew][quickslot_b - 1].num;
			powerlevel = (char)quickspells[charselectnew][quickslot_b - 1].power;
			DrawDialog(spellwindow);
			goto redraw_all;
		}
	}
	if (quickmode < 0) quickmode = 0;
	if (quickmode > 2) quickmode = 2;
	sound(130);
	drawquickslot(1);
	if (quickmode == 0) {
		if (curcol[0] < 0) curcol[0] = 0;
		if (curcol[0] > 6) curcol[0] = 6;
	}
	if (quickmode == 2) {
		if (curcol[2] < 1) curcol[2] = 1;
		if (curcol[2] > 7) curcol[2] = 7;
	}
	if (quickmode == 1) {
		if (curcol[1] < 0) curcol[1] = 0;
		if (curcol[1] > 11) curcol[1] = 11;
	}
	if (oldcol[quickmode] != curcol[quickmode]) {
		if (quickmode == 0) {
			itemHit = curcol[0] + 23;
			goto do_level;
		} else if (quickmode == 2) {
			itemHit = curcol[2] + 29;
			goto do_power;
		} else if (quickmode == 1) {
			itemHit = curcol[1] + 1;
			goto do_spell;
		}
	}
	goto eventloop;

out:
	DisposDialog(spellwindow);
	out_func();
	if (encountflag) {
		for (t_u = 0; t_u < 8; t_u++) track[t_u] = 0;
		track[charselectnew] = 1;
	}
	if (castnum > -1) {
		c[charselectnew].spellpoints -= abs(spellinfo[10] * powerlevel * scribing_s);
		lastspell[charselectnew][0] = castlevel;
		lastspell[charselectnew][1] = castnum;
		lastpower[charselectnew] = powerlevel;
		select[charselectnew] = 1;
	}
	if (spellhelp) DisposDialog(spellhelp);
	spellwindow = 0L;
	if (castcaste * 1000 + castlevel * 100 + 1101 + castnum < 1101) {
		last_cast_flag_515 = 0;
	} else {
		last_cast_flag_515 = 1;
		if (incombat_s) {
			c[charup].stat_spellscast++;
			c[charup].spells_cast_round++;
		}
	}
	return (castcaste * 1000 + castlevel * 100 + 1101 + castnum);
}
