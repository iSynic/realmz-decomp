/* Realmz 8r1 (8.0.7) -- new_8r1.c
 * New 800x600 UI functions added in Realmz 8.0.7 / 8r1:
 *   - stringnozeronoplus (0xA0045F2A, 42B)
 *   - stringnozero       (0xA0045F6A, 50B)
 *   - updateshopwings    (0xA004CAB4, 356B)
 *   - quickinfo          (0xA0045C18, 774B)
 */

/*************************** stringnozeronoplus (8r1: 42B) *********************************/
short stringnozeronoplus(short val)
{
	NumToString((long)val, tempstr);
	if (val > 0)
		DrawString(tempstr);
	return 0;
}

/*************************** stringnozero (8r1: 50B) ***************************************/
short stringnozero(short val)
{
	NumToString((long)val, tempstr);
	if (val > 0) {
		DrawString("\p+");
		DrawString(tempstr);
	}
	return 0;
}

/*************************** updateshopwings (8r1: 356B) ***********************************/
short updateshopwings(short left_idx, short right_idx)
{
	CharRecord tempc[2];
	Rect r;

	if (!screensize) return 0;

	if (left_idx == -2)
		tempc[0] = characterl;
	else
		tempc[0] = c[left_idx];

	if (right_idx == -2)
		tempc[1] = characterr;
	else if (right_idx != -1)
		tempc[1] = c[right_idx];

	r.top = 387;
	r.bottom = r.top + 73;

	TextFont(font);
	TextFace(0);
	TextMode(srcOr);
	TextSize(12);
	ForeColor(yellowColor);

	r.left = 0;
	r.right = 80;
	pict(217, r);
	MoveTo(50, 446);
	string(tempc[0].numitems);
	MoveTo(10, 426);
	string((short)tempc[0].load);
	MoveTo(42, 426);
	string((short)tempc[0].loadmax);

	r.left = 720;
	r.right = 800;
	pict(217, r);
	if (right_idx != -1) {
		MoveTo(768, 446);
		string(tempc[1].numitems);
		MoveTo(730, 426);
		string((short)tempc[1].load);
		MoveTo(762, 426);
		string((short)tempc[1].loadmax);
	}

	return 0;
}

/*************************** quickinfo (8r1: 774B) *****************************************/
short quickinfo(short char_idx, short item_slot, short item_id, short win_kind)
{
	GrafPtr savedPort;
	RGBColor savedFore, savedBack;
	Rect text_r, bar_r;
	short saved_id;
	char ident_flag;
	char savedinbooty;
	short val;

	if (!screensize) return 0;
	ident_flag = 0;
	GetPort(&savedPort);
	GetForeColor(&savedFore);
	GetBackColor(&savedBack);
	saved_id = item_id;
	(void)saved_id;

	if (item_slot < 0 && char_idx > -1)
		return 0;

	if (win_kind == 1)
		SetPort(gshop);
	else if (win_kind == 2)
		SetPort(bootywindow);
	else
		SetPort(itemswindow);

	BackPixPat(base);
	TextSize(16);
	ForeColor(yellowColor);
	TextMode(srcOr);
	TextFont(font);

	text_r.top = 468;
	text_r.left = 7;
	text_r.right = text_r.left + 275;
	text_r.bottom = text_r.top + 80;

	bar_r.top = 460;
	bar_r.left = 0;
	bar_r.right = 800;
	bar_r.bottom = bar_r.top + gVOffset;

	if (char_idx == -1) {
		loaditem(item_id);
		ident_flag = 1;
	} else {
		loaditem(c[char_idx].items[item_slot].id);
		if (c[char_idx].items[item_slot].ident)
			ident_flag = 1;
		else
			ident_flag = 0;
	}

	savedinbooty = inbooty;
	if (*(short *)((char *)&item + 0x22) != 0) {
		if (!ident_flag)
			temp = getselection(*(short *)((char *)&item + 0x22));
		else
			getselection(*(short *)((char *)&item + 0x04));
		inbooty = TRUE;
		pict(218, bar_r);
		textbox(temp + 2, *(short *)((char *)&item + 0x22) - temp + 1, 0, 1, text_r);
		inbooty = savedinbooty;
	} else {
		getselection(*(short *)((char *)&item + 0x04));
		inbooty = TRUE;
		pict(218, bar_r);
		textbox(tempselection + 2, *(short *)((char *)&item + 0x04) - tempselection + 1, 0, 1, text_r);
		inbooty = savedinbooty;
	}

	MoveTo(300, 484);
	stringnozeronoplus(*(short *)((char *)&item + 0x48));
	MoveTo(332, 484);
	stringnozeronoplus(*(short *)((char *)&item + 0x4A));

	MoveTo(310, 513);
	val = *(short *)((char *)&item + 0x16)
		+ *(short *)((char *)&item + 0x4C)
		+ *(short *)((char *)&item + 0x52)
		+ *(short *)((char *)&item + 0x4E)
		+ *(short *)((char *)&item + 0x50)
		+ *(short *)((char *)&item + 0x54)
		+ *(short *)((char *)&item + 0x56);
	temp = val;
	stringnozero(temp);

	MoveTo(310, 539);
	temp = *(short *)((char *)&item + 0x12);
	stringnozero(temp);

	MoveTo(510, 484);
	temp = *(short *)((char *)&item + 0x10);
	stringnozero(temp);

	MoveTo(510, 513);
	temp = *(short *)((char *)&item + 0x14);
	stringnozero(temp);

	MoveTo(510, 539);
	temp = *(short *)((char *)&item + 0x18);
	stringnozero(temp);

	SetPort(savedPort);
	BackPixPat(whitepat);
	RGBBackColor(&savedBack);
	RGBForeColor(&savedFore);
	return 0;
}
