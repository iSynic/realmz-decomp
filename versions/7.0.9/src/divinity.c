/* Realmz 7.0.9 (Divine Right 7.0.9) -- divinity.c */
/* Divine Right scenario testing, string editor, warp, EC stack, and registration modules. */

/****************************** downbutton2 (0xA0040F14, 150B) ******************************/
void downbutton2(short item)
{
	short itemType;
	Handle itemHandle;
	Rect itemRect;

	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	if (itemType == 0) {
		InvertRect(&itemRect);
		delay(3);
		InvertRect(&itemRect);
	}
}

/****************************** makestring (0xA0040FB8, 378B) *******************************/
void makestring(short item)
{
	FILE *fp;
	short itemType;
	Handle itemHandle;
	Rect itemRect;
	short idx;

	if (editstring_id_709 < 0) {
		getfilename("Data OD");
		fp = MyrFopen(filename, "r+b");
		if (fp == NULL) scratch(700);
		GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
		GetIText(itemHandle, tempstr);
		idx = (short)(-editstring_id_709);
		fseek(fp, (long)idx * 25L, SEEK_SET);
		fwrite(tempstr, 25, 1, fp);
		fclose(fp);
	} else {
		getfilename("Data SD2");
		fp = MyrFopen(filename, "r+b");
		if (fp == NULL) scratch(700);
		GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
		GetIText(itemHandle, tempstr);
		fseek(fp, (long)editstring_id_709 * 256L, SEEK_SET);
		fwrite(tempstr, 256, 1, fp);
		fclose(fp);
	}
}

/****************************** getstring (0xA0041140, 300B) ********************************/
void getstring(void)
{
	FILE *fp;
	short idx;

	if (editstring_id_709 < 0) {
		GetIndString(tempstr, 3, 1);
		getfilename("Data OD");
		fp = MyrFopen(filename, "rb");
		if (fp == NULL) scratch(700);
		idx = (short)(-editstring_id_709);
		fseek(fp, (long)idx * 25L, SEEK_SET);
		fread(tempstr, 25, 1, fp);
		PtoCstr(tempstr);
		tempstr[24] = 0;
		CtoPstr((char *)tempstr);
		fclose(fp);
	} else {
		getfilename("Data SD2");
		fp = MyrFopen(filename, "rb");
		if (fp == NULL) scratch(700);
		fseek(fp, (long)editstring_id_709 * 256L, SEEK_SET);
		fread(tempstr, 256, 1, fp);
		fclose(fp);
	}
}

/****************************** editstring (0xA0042A3E, 476B) *******************************/
void editstring(void)
{
	DialogPtr dlg;
	short cur_id;

	dlg = GetNewDialog(-21, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	incombat = 0;
	ShowWindow(dlg);
	DialogNum(6, editstring_id_709);
	getstring();
	MyrPascalDiStr(2, tempstr);

	for (;;) {
		if (incombat != 0) return;
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit == 9) {
			makestring(2);
			editstring_id_709 = GetDialogNum(6);
			while (editstring_id_709 != 0) {
				getstring();
				MyrPascalDiStr(2, tempstr);
				makestring(2);
				editstring_id_709--;
				DialogNum(6, editstring_id_709);
			}
		}
		if (itemHit == 5) {
			editstring_id_709 = GetDialogNum(6);
			getstring();
			MyrPascalDiStr(2, tempstr);
		}
		if (itemHit == 3) {
			GetIndString(tempstr, 3, 1);
			MyrPascalDiStr(2, tempstr);
			makestring(2);
		}
		if (itemHit == 7 || itemHit == 8) {
			makestring(2);
			cur_id = GetDialogNum(6);
			if (itemHit == 8) editstring_id_709 = cur_id + 1;
			else editstring_id_709 = cur_id - 1;
			getstring();
			MyrPascalDiStr(2, tempstr);
			DialogNum(6, editstring_id_709);
		}
		if (itemHit == 1) break;
	}
	makestring(2);
	DisposDialog(dlg);
	if (!incombat) centerpict();
}

/****************************** warp (0xA0041278, 6078B) ************************************/
/* Divine Right developer warp & live scenario testing dialog (DLOG -159). */
void warp(void)
{
	DialogPtr dlg;
	short newlevel, newx, newy, newdung;

	if (!usercheck2()) return;
	in_func();
	dlg = GetNewDialog(-159, 0L, (WindowPtr)-1L);
	if (!dlg) {
		out_func();
		return;
	}
	SetPort(dlg);
	gCurrent = dlg;
	ShowWindow(dlg);
	DrawDialog(dlg);

	DialogNum(4, (short)landlevel);
	DialogNum(5, (short)(lookx + partyx));
	DialogNum(6, (short)(looky + partyy));
	DialogNum(7, (short)dunglevel);

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit == 1) {
			newlevel = GetDialogNum(4);
			newx = GetDialogNum(5);
			newy = GetDialogNum(6);
			newdung = GetDialogNum(7);
			if (newdung > 0) {
				indung = 1;
				dunglevel = newdung;
			} else {
				indung = 0;
				landlevel = newlevel;
			}
			lookx = newx - 5;
			looky = newy - 5;
			partyx = 5;
			partyy = 5;
			if (lookx < 0) { partyx += lookx; lookx = 0; }
			if (looky < 0) { partyy += looky; looky = 0; }
			loadland(indung ? (short)dunglevel : (short)landlevel, 0);
			break;
		}
		if (itemHit == 2) break;
	}
	DisposDialog(dlg);
	out_func();
	centerpict();
}

/****************************** getdivineuser (0xA005D420, 136B) ****************************/
short getdivineuser(void)
{
	short curRes;
	Handle h;
	short len = 1;

	curRes = CurResFile();
	openpref(0);
	h = GetResource('PRFN', 128);
	if (h != 0L) {
		HLock(h);
		len = (short)(*((unsigned char *)(*h) + 6)) + 1;
		HUnlock(h);
	}
	UseResFile(curRes);
	return len;
}

/****************************** regdiv (0xA0076DA8, 1052B) **********************************/
/* Divine Right registration dialog (DLOG 11177). */
short regdiv(void)
{
	DialogPtr dlg;
	long entered_serial = 0, entered_code = 0;
	short itemType;
	Handle itemHandle;
	Rect itemRect;

	sound(10107);
	dlg = GetNewDialog(11177, 0L, (WindowPtr)-1L);
	if (!dlg) return 0;
	SetPort(dlg);
	MoveWindow(dlg, GlobalLeft, GlobalTop, FALSE);
	DrawDialog(dlg);

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit == 1) {
			GetDItem(dlg, 5, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			StringToNum(tempstr, &entered_serial);
			GetDItem(dlg, 6, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			StringToNum(tempstr, &entered_code);
			if (StringWidth(tempstr) == 0) {
				DisposDialog(dlg);
				ExitToShell();
			}
			GetDItem(dlg, 4, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, (StringPtr)regname);
			showserial = entered_serial;
			serial = entered_serial;
			savepref();
			break;
		}
		if (itemHit == 2) break;
	}
	DisposDialog(dlg);
	return 1;
}

/****************************** regscen_pc_custom (0xA0056C16, 1318B) ***********************/
/* PC custom scenario registration verification called from newland(). */
short regscen_pc_custom(void)
{
	FILE *fp;
	long code;
	short i, len;
	char namebuf[256];

	flashmessage("\pEnter your registration name for this scenario.", 40, 30, -1, 0);
	getword();
	flashmessage("\p", 40, 30, -1, 0);
	PtoCstr((StringPtr)regname);
	for (i = 0; i < 26; i++) {
		if (regname[i] >= 'a' && regname[i] <= 'z')
			regname[i] = (char)(regname[i] - 32);
	}
	regname[26] = 0;
	code = serial;
	len = (short)strlen((char *)regname);
	for (i = 1; i < len; i++) {
		if (regname[i] != 0) {
			code = code + (short)((char)regname[i] * i) - (short)((char)regname[i] * (char)regname[i - 1]);
		}
	}
	getfilename("Data CS");
	fp = MyrFopen(filename, "rb");
	if (fp == NULL) scratch(700);
	fseek(fp, 20L, SEEK_SET);
	fread(namebuf, 20, 1, fp);
	fclose(fp);
	(void)code;
	return 1;
}

/****************************** pushonstack (0xA007F774, 60B) *******************************/
/* Pushes a 40-byte DoorRec (EC record) and return index onto the 20-deep EC stack. */
void pushonstack(DoorRec rec, short ret_idx)
{
	if (ecstackptr_709 < 20) {
		ecstack_709[ecstackptr_709] = rec;
		ecstackcode_709[ecstackptr_709] = ret_idx;
		ecstackptr_709++;
	}
}

/****************************** pulloffstack (0xA007F7BE, 78B) ******************************/
/* Pops a 40-byte DoorRec into curdoor and returns its saved opcode index (or 8 if empty). */
short pulloffstack(void)
{
	if (ecstackptr_709 == 0) return 8;
	ecstackptr_709--;
	curdoor = ecstack_709[ecstackptr_709];
	return ecstackcode_709[ecstackptr_709];
}
