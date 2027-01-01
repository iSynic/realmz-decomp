/* Realmz 5.1.5 -- new_515_seg02.c */
/* Brand-new CODE 02 functions introduced in Realmz 5.1.5 */

static OSErr set_ind_string_515(StringPtr theString, short strListID, short index)
{
	Handle h;
	short count, i;
	long offset, oldSize, newSize;
	unsigned char *p;

	h = GetResource('STR#', strListID);
	if (ResError() != noErr) return ResError();
	if (!h || !*h) return resNotFound;

	HLock(h);
	HNoPurge(h);
	BlockMove(*h, &count, 2L);
	if (index > count) return resNotFound;

	offset = 2L;
	p = (unsigned char *)(*h) + 2;
	for (i = 1; i < index; i++) {
		offset += (long)(*p) + 1L;
		p += (*p) + 1;
	}

	oldSize = GetHandleSize(h);
	newSize = oldSize - (long)(*p) + (long)theString[0];
	HUnlock(h);
	SetHandleSize(h, newSize);
	if (MemError() != noErr) {
		ReleaseResource(h);
		return -1;
	}

	HLock(h);
	p = (unsigned char *)(*h) + offset;
	BlockMove(p + (*p) + 1,
	          p + theString[0] + 1,
	          oldSize - offset - (long)(*p) - 1L);
	BlockMove(theString, p, (long)theString[0] + 1L);
	ChangedResource(h);
	WriteResource(h);
	HPurge(h);
	ReleaseResource(h);
	return ResError();
}

/****************************** install_scenario (CODE 02 + 0x0C4E, 914B) ******************/
/* Install (mode != 0) or uninstall (mode == 0) a scenario in STR# -6003 (0xE88D) & gGame. */
short install_scenario(short mode)
{
	DialogPtr dlg;
	Str255 nameBuf;
	Boolean gotEvt;
	short res;

	if (mode == 0) {
		ParamText("\pEnter the name of the scenario you wish to uninstall and click OK.",
		          "\p", "\p", "\p");
	} else {
		ParamText("\pEnter the name of the scenario you wish to install and click OK.",
		          "\p", "\p", "\p");
	}

	dlg = GetNewDialog(405, 0L, (WindowPtr)-1L);
	gCurrent = dlg;
	SetPort(dlg);
	BackPixPat(greyPat);
	TextFont(font);
	ForeColor(yellowColor);
	MoveWindow(dlg, GlobalLeft + 132, GlobalTop + 125, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	sound(30005);
	DrawDialog(dlg);
	FlushEvents(everyEvent, 0);

	itemHit = 0;
	do {
		do {
			SystemTask();
			gotEvt = GetNextEvent(everyEvent, &gTheEvent);
		} while (!IsDialogEvent(&gTheEvent));

		if (gTheEvent.what == keyDown && (gTheEvent.message & 0xFFL) == 13) {
			itemHit = 1;
			FlushEvents(everyEvent, 0);
			gTheEvent.what = 0;
			gTheEvent.message = 0;
			gTheEvent.when = 0;
		} else {
			/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
			 * Realmz Castle PR #299: Ignore dialog events that did not select an item
			 * so retrying a scenario install does not submit stale itemHit == 1.
			 */
			gotEvt = DialogSelect(&gTheEvent, &dummy_dlg, &itemHit);
			if (!gotEvt) continue;
			/* *** END CHANGES *** */
		}
		t = (short)gotEvt;
	} while (itemHit != 1);

	GetIndString(nameBuf, 3, 1);
	GetDItem(dlg, 4, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, nameBuf);
	temp = StringWidth(nameBuf);

	if (temp != 0) {
		if (mode == 0) {
			for (t = 1; t < 101; t++) {
				GetIndString(tempstr, 3, 1);
				GetIndString(tempstr, -6003, t);
				GetDItem(dlg, 4, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, nameBuf);
				PtoCstr(tempstr);
				PtoCstr(nameBuf);
				if (strcmp((char *)tempstr, (char *)nameBuf) == 0) {
					set_ind_string_515((StringPtr)"\p ", -6003, t);
					flashmessage("\pScenario has been removed, Note: It will still appear in the menu until the next time you play.",
					             135, 132, 0, 6000);
					goto done;
				}
			}
			flashmessage("\pThere is no scenario by that name so nothing has changed.",
			             135, 80, 0, 6000);
		} else {
			for (t = 1; t < 101; t++) {
				GetIndString(tempstr, 3, 1);
				GetIndString(tempstr, -6003, t);
				temp = StringWidth(tempstr);
				if (temp == 0) {
					GetDItem(dlg, 4, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					strcpy(filename, (char *)tempstr);
					PtoCstr((unsigned char *)filename);
					res = openscenario(filename, 0);
					if (res != 0) {
						set_ind_string_515(tempstr, -6003, t);
						flashmessage("\pScenario has been added.", 135, 80, 180, 5000);
						AppendMenu(gGame, "\p ");
						SetItem(gGame, CountMItems(gGame), tempstr);
					}
					goto done;
				}
			}
			flashmessage("\pMaximum of 100 scenarios can be installed. You will have to remove one before you can add another.",
			             135, 132, 0, 6000);
		}
	}

done:
	DisposDialog(dlg);
	return 0;
}

/****************************** set_caste_exp (CODE 02 + 0x1348, 88B) *******************/
/* Set or adjust character XP requirement from caste_rec_515 XP table (replaces getexp). */
short set_caste_exp(short lvl, short casteId, short who)
{
	long xp;

	load_race_caste(0, casteId);
	if (lvl > 30) lvl = 30;
	xp = -(*(rmz_s32 *)(&caste_rec_515[0x104] + lvl * 4));
	if (who == -1) {
		characterl.exp = xp;
	} else {
		c[who].exp += xp;
	}
	return 0;
}

/****************************** checkreg_game (CODE 02 + 0x3256, 70B) *******************/
/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
 * Registration gating disabled (matches modern Realmz Castle build).
 */
short checkreg_game(void)
{
	return 1;
}
/* *** END CHANGES *** */

/****************************** DialogSignedNum (CODE 02 + 0x329C, 132B) ******************/
/* Set dialog item text to signed integer ("+N", "-N", or "" for 0). */
void DialogSignedNum(short itemNum, short val)
{
	GetDItem(gCurrent, itemNum, &itemType, &itemHandle, &itemRect);
	if (val == 0) {
		SetIText(itemHandle, "\p");
	} else {
		if (val > 0) {
			NumToString((long)(-val), tempstr);
			tempstr[1] = '+';
		} else {
			NumToString((long)val, tempstr);
		}
		SetIText(itemHandle, tempstr);
	}
}

/****************************** remove_resource_id (CODE 02 + 0x3502, 90B) *******************/
/* Remove resource (rtype, resId) from resFile if present, else SysBeep(20). */
short remove_resource_id(short resFile, ResType rtype, short resId)
{
	Handle h = 0L;
	short savedRes, id;
	ResType type;
	Str255 name;

	savedRes = CurResFile();
	UseResFile(resFile);
	h = Get1Resource(rtype, resId);
	if (h != 0L) {
		GetResInfo(h, &id, &type, name);
		RmveResource(h);
		DisposHandle(h);
		UpdateResFile(resFile);
	} else {
		SysBeep(20);
	}
	UseResFile(savedRes);
	return 0;
}

/****************************** copy_resource_id (CODE 02 + 0x3472, 144B) ******************/
/* Copy resource (rtype, srcId) from srcRes to dstRes as (rtype, dstId). */
short copy_resource_id(short srcRes, short dstRes, ResType rtype, short dstId, short srcId)
{
	Handle srcH, existingH;
	short savedRes, attrs, id;
	ResType type;
	Str255 name;

	savedRes = CurResFile();
	UseResFile(srcRes);
	srcH = Get1Resource(rtype, srcId);
	GetResInfo(srcH, &id, &type, name);
	attrs = GetResAttrs(srcH);
	DetachResource(srcH);

	UseResFile(dstRes);
	existingH = Get1Resource(rtype, dstId);
	if (existingH != 0L) {
		remove_resource_id(dstRes, rtype, dstId);
	}
	AddResource(srcH, rtype, dstId, name);
	SetResAttrs(srcH, attrs);
	ChangedResource(srcH);
	WriteResource(srcH);
	ReleaseResource(srcH);
	UseResFile(savedRes);
	return 0;
}

/****************************** drag_custom_icon (CODE 02 + 0x3320, 338B) ******************/
/* Drag-and-drop custom portrait/tactical icon in dialog gCurrent and copy 'cicn' resource. */
short drag_custom_icon(short id, short mode)
{
	Rect limitR;
	RgnHandle rgn;
	short s, slot = 0;

	SetRect(&limitR, -32000, -32000, 32000, 32000);
	rgn = NewRgn();
	GetDItem(gCurrent, itemHit, &itemType, &itemHandle, &itemRect);
	RectRgn(rgn, &itemRect);
	point.v = itemRect.top + 25;
	point.h = itemRect.left + 25;
	while (StillDown()) {
		DragGrayRgn(rgn, point, &limitR, &limitR, 0, 0L);
	}
	GetMouse(&point);
	for (s = 3; s <= 63; s++) {
		GetDItem(gCurrent, s, &itemType, &itemHandle, &itemRect);
		if (PtInRect(point, &itemRect)) {
			slot = s - 2;
			if (mode == 0) {
				copy_resource_id(res_file_403a, res_file_4052, 'cicn', s + 254, id);
			} else {
				copy_resource_id(res_file_403c, res_file_4054, 'cicn', s + 8997, id);
			}
			break;
		}
	}
	DisposeRgn(rgn);
	if (slot < 1) return 0;
	if (mode == 0) return slot + 257;
	return slot + 8999;
}

/****************************** open_data_races (CODE 02 + 0x4D1A, 62B) *******************/
/* Open scenario or default Data Race file into race_caste_fp. */
short open_data_races(void)
{
	makepath("Data Race");
	race_caste_fp = fopen(filename, "rb");
	if (race_caste_fp == NULL) {
		race_caste_fp = fopen(":Data Files:Data Race", "rb");
	}
	return 0;
}

/****************************** open_data_castes (CODE 02 + 0x4D58, 62B) *******************/
/* Open scenario or default Data Caste file into race_caste_fp. */
short open_data_castes(void)
{
	makepath("Data Caste");
	race_caste_fp = fopen(filename, "rb");
	if (race_caste_fp == NULL) {
		race_caste_fp = fopen(":Data Files:Data Caste", "rb");
	}
	return 0;
}

/****************************** load_race_caste (CODE 02 + 0x355C, 152B) ******************/
/* Load 0x198-byte race record and/or 0x240-byte caste record into race_rec_515/caste_rec_515. */
short load_race_caste(short raceId, short casteId)
{
	if (raceId != 0) {
		open_data_races();
		if (race_caste_fp != NULL) {
			fseek(race_caste_fp, (long)(raceId - 1) * 0x198L, SEEK_SET);
			fread(race_rec_515, 0x198, 1, race_caste_fp);
			fclose(race_caste_fp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapRaceRec(race_rec_515);
#endif
		}
	}
	if (casteId != 0) {
		open_data_castes();
		if (race_caste_fp != NULL) {
			fseek(race_caste_fp, (long)(casteId - 1) * 0x240L, SEEK_SET);
			fread(caste_rec_515, 0x240, 1, race_caste_fp);
			fclose(race_caste_fp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapCasteRec(caste_rec_515);
#endif
		}
	}
	return 0;
}

/****************************** check_char_verify (CODE 02 + 0x388C, 130B) ******************/
/* Verify character integrity checksums on c[who]; returns 0 if valid, 1 if mismatch. */
short check_char_verify(short who)
{
	short bad = 0;

	if ((short)(c[who].level + c[who].staminamax + c[who].attackbonus) != c[who].verify1)
		bad = 1;
	if ((short)(c[who].tohit + c[who].spellpointsmax + c[who].st + c[who].in) != c[who].verify2)
		bad = 1;
	if ((short)(c[who].ac + c[who].staminamax + c[who].de + c[who].staminamax + c[who].magres) != c[who].verify3)
		bad = 1;
	return bad;
}

/****************************** set_char_verify (CODE 02 + 0x373A, 338B) ******************/
/* Compute character checksums and copy quickspells into c[who].quickspell[0..9]. */
short set_char_verify(short who)
{
	short i;

	if (who == -1) {
		characterl.verify1 = characterl.level + characterl.staminamax + characterl.attackbonus;
		characterl.verify2 = characterl.tohit + characterl.spellpointsmax + characterl.st + characterl.in;
		characterl.verify3 = characterl.ac + characterl.staminamax + characterl.de + characterl.staminamax + characterl.magres;
	} else {
		c[who].verify1 = c[who].level + c[who].staminamax + c[who].attackbonus;
		c[who].verify2 = c[who].tohit + c[who].spellpointsmax + c[who].st + c[who].in;
		c[who].verify3 = c[who].ac + c[who].staminamax + c[who].de + c[who].staminamax + c[who].magres;
		for (i = 0; i < 10; i++) {
			short *qs = (short *)((char *)(char_extra_1e0) + who * 80 + i * 8);
			c[who].quickspell_515[i][0] = qs[0];
			c[who].quickspell_515[i][1] = qs[1];
			c[who].quickspell_515[i][2] = qs[2];
			c[who].quickspell_515[i][3] = qs[3];
		}
	}
	return 0;
}

/****************************** validate_party_chars (CODE 02 + 0x35F4, 326B) ******************/
/* Validate loaded party characters (items, turn_pct, spellcaste, format check). */
short validate_party_chars(void)
{
	Boolean badItems;
	Boolean oldFormat;
	short s, i;

	badItems = FALSE;
	oldFormat = FALSE;

	if (charnum >= 0) {
		setspellsmenu();
		for (s = 0; s <= charnum; s++) {
			check_char_verify(s);
			load_race_caste(c[s].race, c[s].caste);
			temp = *(short *)(&caste_rec_515[0x1A]) +
			       *(short *)(&race_rec_515[0x2A]) +
			       (c[s].level - 1) * (*(short *)(&caste_rec_515[0x36]));
			if (c[s].spec[13] < temp) {
				c[s].spec[13] = temp;
			}
			for (i = c[s].numitems - 1; i >= 0; i--) {
				if (c[s].items[i].id != 0) {
					loaditem_fast(c[s].items[i].id);
					if (item.icon == 0) {
						badItems = TRUE;
						dropitem(s, c[s].items[i].id, i, 0, TRUE);
					}
				}
			}
			if ((short)(*(short *)(&caste_rec_515[0x62]) +
			            *(short *)(&caste_rec_515[0x5C]) +
			            *(short *)(&caste_rec_515[0x56])) == 0) {
				c[s].spellcaste = 0;
				c[s].spellpoints = 0;
				c[s].spellpointsmax = 0;
			}
			if (*(short *)&c[s] > -3) {
				oldFormat = TRUE;
			}
		}
		if (badItems) {
			flashmessage("\pSome of these characters have invalid items.  Those items have been deleted. (Click)",
			             40, 0, 0, 5000);
		}
		if (oldFormat) {
			flashmessage("\pSome of these characters are of the old format and are not compatible with this version. (Click)",
			             40, 0, 0, 6000);
			flashmessage("\pYou will have to create new characters.  This program must now quit. (Click)",
			             40, 50, 0, 6000);
			exit(0);
		}
	}
	return 0;
}

/****************************** selectmusic_515 (CODE 02 + 0x3F00, 192B) ******************/
/* Select overland/dungeon/boat music track (5.1.5 replacement for selectmusic in CODE 02). */
void selectmusic_515(void)
{
	updatemusic();
}
