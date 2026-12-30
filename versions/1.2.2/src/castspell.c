/* Realmz 1.2.2 -- castspell.c */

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
#ifdef REALMZ_UNIFIED_BUILD
	DrawDialog(spellwindow);
#endif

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
#ifdef REALMZ_UNIFIED_BUILD
		DrawDialog(spellwindow);
#endif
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
