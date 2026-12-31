/* Realmz 8.0.7 Beta -- quickinfo.c
 * 800x600 bottom item quick-info panel and shop/booty side-wings (4 new functions):
 *   stringnozeronoplus (0xA0045F2A, 42B)
 *   stringnozero       (0xA0045F6A, 50B)
 *   quickinfo          (0xA0045C18, 774B)
 *   updateshopwings    (0xA004CAB4, 356B)
 */

/****************************** stringnozeronoplus (0xA0045F2A, 42B) ***********************/
short stringnozeronoplus(short val)
{
	NumToString((long)val, tempstr);
	if (val > 0) {
		DrawString(tempstr);
	}
	return 0;
}

/****************************** stringnozero (0xA0045F6A, 50B) *****************************/
short stringnozero(short val)
{
	NumToString((long)val, tempstr);
	if (val > 0) {
		DrawString("\p+");
		DrawString(tempstr);
	}
	return 0;
}

/****************************** quickinfo (0xA0045C18, 774B) *******************************/
void quickinfo(short who, short slot, short itemid, short winflag)
{
	GrafPtr oldPort;
	RGBColor oldBack;
	RGBColor oldFore;
	Rect r;
	Rect trect;
	Boolean identified;
	short val;

	identified = FALSE;
	GetPort(&oldPort);
	GetForeColor(&oldFore);
	GetBackColor(&oldBack);

	if (slot >= 0 || who <= -1) {
		if (winflag == 1) {
			SetPort(gshop);
		} else if (winflag == 2) {
			SetPort(bootywindow);
		} else {
			SetPort(itemswindow);
		}
		BackPixPat(base);
		TextSize(16);
		ForeColor(yellowColor);
		TextMode(srcOr);
		TextFont(font);

		trect.top = 468;
		trect.left = 7;
		trect.right = trect.left + 275;
		trect.bottom = trect.top + 80;

		r.top = 460;
		r.left = 0;
		r.right = 800;
		r.bottom = r.top + extray;

		if (who == -1) {
			loaditem(itemid);
			identified = TRUE;
		} else {
			loaditem(c[who].items[slot].id);
			identified = (c[who].items[slot].ident != 0) ? TRUE : FALSE;
		}

		if (item.pad1a[3] != 0) {
			if (!identified) {
				temp = getselection(item.pad1a[3]);
			} else {
				getselection(item.itemid);
			}
			inbooty = TRUE;
			pict(218, r);
			textbox(temp + 2, item.pad1a[3] - temp + 1, 0, 1, trect);
			inbooty = FALSE;
		} else {
			getselection(item.itemid);
			inbooty = TRUE;
			pict(218, r);
			textbox(tempselection + 2, item.itemid - tempselection + 1, 0, 1, trect);
			inbooty = FALSE;
		}

		MoveTo(300, 484);
		stringnozeronoplus(item.caste[9]);
		MoveTo(332, 484);
		stringnozeronoplus(item.caste[10]);

		MoveTo(310, 513);
		val = item.damage + item.caste[11] + item.caste[14] + item.caste[12] +
			item.caste[13] + item.caste[15] + item.caste[16];
		temp = val;
		stringnozero(temp);

		MoveTo(310, 539);
		temp = item.ac;
		stringnozero(temp);

		MoveTo(510, 484);
		temp = item.movement;
		stringnozero(temp);

		MoveTo(510, 513);
		temp = item.magres;
		stringnozero(temp);

		MoveTo(510, 539);
		temp = item.spellpoints;
		stringnozero(temp);

		SetPort(oldPort);
		BackPixPat(whitepat);
		RGBBackColor(&oldBack);
		RGBForeColor(&oldFore);
	}
}

/****************************** updateshopwings (0xA004CAB4, 356B) *************************/
short updateshopwings(short leftchar, short rightchar)
{
	CharRecord cleft;
	CharRecord cright;
	Rect r;

	if (leftchar == -2) {
		cleft = characterl;
	} else {
		cleft = c[leftchar];
	}

	if (rightchar == -2) {
		cright = characterr;
	} else if (rightchar != -1) {
		cright = c[rightchar];
	}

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
	string(cleft.numitems);
	MoveTo(10, 426);
	string((short)cleft.load);
	MoveTo(42, 426);
	string((short)cleft.loadmax);

	r.left = 720;
	r.right = 800;
	pict(217, r);
	if (rightchar != -1) {
		MoveTo(768, 446);
		string(cright.numitems);
		MoveTo(730, 426);
		string((short)cright.load);
		MoveTo(762, 426);
		string((short)cright.loadmax);
	}
	return 0;
}
