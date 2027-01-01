/* Realmz 5.1.5 -- orderform.c */
/******************** Copy_Part_Of_String (CODE 14 + 0x28D8, 60B) ************************/
void Copy_Part_Of_String(Str255 dst, Str255 src, short start_char, short end_char)
{
	short i, j;

	j = 1;
	for (i = start_char; i <= end_char; i++) {
		dst[j] = src[i];
		j++;
	}
	dst[0] = (end_char - start_char) + 1;
}

/************************* printstat (CODE 14 + 0x2914, 176B) ****************************/
void printstat(short dlog_item, short text_y)
{
	Handle hand;
	short type;
	Rect box;
	Str255 dlog_string;
	short str_length;
	short start_char;
	short end_char;
	short i;
	short count;
	char the_chr;
	Str255 line_string;

	GetDItem(gCurrent, dlog_item, &type, &hand, &box);
	GetIText(hand, dlog_string);

	str_length = dlog_string[0];
	count = 0;
	start_char = 1;

	for (i = 1; i <= str_length; i++) {
		++count;
		the_chr = dlog_string[i];
		if (the_chr == 13) {
			end_char = i;
			Copy_Part_Of_String(line_string, dlog_string, start_char, end_char);
			start_char = end_char + 1;
			MoveTo(itemRect.left, text_y);
			DrawString(line_string);
			text_y += LINE_SPACING_TEXT;
			count = 0;
		}
	}
	Copy_Part_Of_String(line_string, dlog_string, start_char, i - 1);
	MoveTo(itemRect.left, text_y);
	DrawString(line_string);
}

/************************* orderform (CODE 14 + 0x2992, 2740B) ***************************/
void orderform(void)
{
	THPrint Print_Record;
	TPPrPort printer_port;
	long total = 0;
	Handle item1, item2;
	float exchange = 1.0;
	Boolean disk = FALSE;
	Boolean set = FALSE;
	DialogPtr regscreen, countryscreen;

	regscreen = GetNewDialog(300, 0L, (WindowPtr)-1L);
	gCurrent = regscreen;
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Place Order Form below the 20px menu bar (original backrect.top + 1 = y=1 clipped the top).
	 */
	MoveWindow(regscreen, GlobalLeft + gHOffset / 2 + 42, GlobalTop + 1, FALSE);
	/* *** END CHANGES *** */
	ShowWindow(regscreen);
	SetPort(regscreen);

	gStop33 = reply33 = FALSE;

	/* Clear bit 6 of showserial and populate dialog items 34 & 36 */
	showserial = serial;
	BitClr(&showserial, 6);
	DialogStr(34, theString);
	NumToString(showserial, tempstr);
	DialogStr(36, tempstr);

	SelIText(regscreen, 3, 0, 250);
	SetPort(regscreen);
	SelIText(regscreen, 3, 0, 250);
	DrawDialog(regscreen);

	if (!doreg()) {
		GetDItem(regscreen, 12, &itemType, &itemHandle, &itemRect);
		SetCtlValue((ControlHandle)itemHandle, TRUE);
		DialogNum(33, 20);
	}

	BeginUpdate(regscreen);
	EndUpdate(regscreen);

	while (!gStop33) {
keepgoing:
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if (itemHit == 49) {
			GetDItem(regscreen, 53, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				warn(130);
				warn(131);
				goto update;
			}
			countryscreen = GetNewDialog(171, 0L, (WindowPtr)-1L);
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			DisposDialog(countryscreen);

			GetIndString(tempstr, 4, itemHit);
			DialogStr(45, tempstr);
			switch (itemHit) {
				case 1:  exchange = 1.0;    break;
				case 2:  exchange = 1.6;    break;
				case 3:  exchange = 38.0;   break;
				case 4:  exchange = 0.75;   break;
				case 5:  exchange = 1.5;    break;
				case 6:  exchange = 7.2;    break;
				case 7:  exchange = 6.3;    break;
				case 8:  exchange = 290.0;  break;
				case 9:  exchange = 1.9;    break;
				case 10: exchange = 1850.0; break;
				case 11: exchange = 0.0;    break;
				case 12: exchange = 2.1;    break;
				case 13: exchange = 1.8;    break;
				case 14: exchange = 7.7;    break;
				case 15: exchange = 1.9;    break;
				case 16: exchange = 8.1;    break;
				case 17: exchange = 1.55;   break;
				case 18: exchange = 35.0;   break;
				case 19: exchange = 55.0;   break;
				case 20: exchange = 1.0;    break;
			}
			itemHit = 0;
			goto update;
		}

		if (itemHit == 39) goto out;
		if (itemHit == 2) reply33 = gStop33 = TRUE;

		GetDItem(regscreen, itemHit, &itemType, &itemHandle, &itemRect);

		if (itemType == 6) {
			GetDItem(regscreen, 53, &itemType, &itemHandle, &itemRect);
			SetCtlValue((ControlHandle)itemHandle, 0);
			GetDItem(regscreen, 21, &itemType, &itemHandle, &itemRect);
			SetCtlValue((ControlHandle)itemHandle, 0);
			GetDItem(regscreen, itemHit, &itemType, &itemHandle, &itemRect);
			SetCtlValue((ControlHandle)itemHandle, 1);

			if (itemHit == 53) {
				warn(94);
				exchange = 1.0;
				goto update;
			}
		}

		if (itemType == 5) {
			GetDItem(regscreen, itemHit, &itemType, &itemHandle, &itemRect);
			set = GetCtlValue((ControlHandle)itemHandle);
			if (set) set = 0;
			else set = 1;
			SetCtlValue((ControlHandle)itemHandle, set);

update:
			total = disk = temp = 0;

			GetDItem(regscreen, 53, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) exchange = 1.0;

			GetDItem(regscreen, 16, &itemType, &itemHandle, &itemRect);
			if (!GetCtlValue((ControlHandle)itemHandle))
				DialogStr(54, (StringPtr)"\p");

			GetDItem(regscreen, 12, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				total += 20;
			} else if (!doreg()) {
				SetCtlValue((ControlHandle)itemHandle, TRUE);
				total += 20;
			}

			GetDItem(regscreen, 13, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 13;

			GetDItem(regscreen, 14, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 13;

			GetDItem(regscreen, 56, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 45;

			GetDItem(regscreen, 19, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 13;

			GetDItem(regscreen, 52, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 13;

			GetDItem(regscreen, 20, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 13;

			/* Added in 6.1.2: scenario checkbox 57 */
			GetDItem(regscreen, 57, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) total += 13;

			GetDItem(regscreen, 15, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				total += 10;
				disk = TRUE;
			}

			GetDItem(regscreen, 16, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				total += 6;
				disk = TRUE;
			}

			GetDItem(regscreen, 17, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				total += 13;
				disk = TRUE;
			}

			GetDItem(regscreen, 45, &itemType, &itemHandle, &itemRect);
			if ((GetDialogNum(45) > 1) && (disk)) {
				total += 3;
				DialogStr(26, (StringPtr)"\p   Overseas disk postage     $");
				DialogNum(25, 2);
			} else {
				DialogStr(26, (StringPtr)"\p");
				DialogStr(25, (StringPtr)"\p");
			}

			GetDItem(regscreen, 18, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				temp = total * 0.055;
				DialogNum(32, temp);
				total *= 1.055;
				DialogStr(27, (StringPtr)"\pSales Tax");
				DialogStr(29, (StringPtr)"\p$");
			} else {
				DialogStr(27, (StringPtr)"\p");
				DialogStr(29, (StringPtr)"\p");
				DialogStr(32, (StringPtr)"\p");
			}

			if (exchange != 1.0) {
				DialogStr(43, (StringPtr)"\pExchange Rate");
				DialogStr(44, (StringPtr)"\px");
				DialogStr(46, (StringPtr)"\pSub Total");
				DialogStr(47, (StringPtr)"\p$");
				DialogStr(30, (StringPtr)"\p");
				DialogNumLong(48, total);
			} else {
				DialogStr(43, (StringPtr)"\p");
				DialogStr(44, (StringPtr)"\p");
				DialogStr(45, (StringPtr)"\p");
				DialogStr(30, (StringPtr)"\p$");
				DialogStr(46, (StringPtr)"\p");
				DialogStr(47, (StringPtr)"\p");
				DialogStr(48, (StringPtr)"\p");
			}

			total *= exchange;
			DialogNumLong(33, total);
		}
	}

	GetDItem(regscreen, 53, &itemType, &item1, &itemRect);
	GetDItem(regscreen, 21, &itemType, &item2, &itemRect);

	if ((!GetCtlValue((ControlHandle)item1)) && (!GetCtlValue((ControlHandle)item2))) {
		warn(93);
		gStop33 = FALSE;
		goto keepgoing;
	}

	if (reply33) {
		Print_Record = (THPrint)NewHandleClear(sizeof(TPrint));
		PrOpen();
		PrintDefault(Print_Record);
		PrStlDialog(Print_Record);

		if (PrJobDialog(Print_Record)) {
			printer_port = PrOpenDoc(Print_Record, 0L, 0L);
			PrOpenPage(printer_port, 0L);

			for (t = 3; t < 12; t++) {
				GetDItem(regscreen, t, &itemType, &itemHandle, &itemRect);
				if ((itemType == statText) || (itemType == editText))
					printstat(t, itemRect.top + 40);
			}

			for (t = 12; t < 22; t++) {
				GetDItem(regscreen, t, &itemType, &itemHandle, &itemRect);
				if ((itemType == 5) || (itemType == 6)) {
					if (GetCtlValue((ControlHandle)itemHandle)) {
						GetCTitle((ControlHandle)itemHandle, tempstr);
						MoveTo(itemRect.left, itemRect.top + 40);
						DrawString(tempstr);
					}
				}
			}

			GetDItem(regscreen, 52, &itemType, &itemHandle, &itemRect);
			if (GetCtlValue((ControlHandle)itemHandle)) {
				GetCTitle((ControlHandle)itemHandle, tempstr);
				MoveTo(itemRect.left, itemRect.top + 40);
				DrawString(tempstr);
			}

			for (t = 22; t < 100; t++) {
				itemHandle = 0L;
				GetDItem(regscreen, t, &itemType, &itemHandle, &itemRect);
				if (itemHandle != 0L) {
					if ((itemType == statText) || (itemType == editText))
						printstat(t, itemRect.top + 40);
				}
			}

			itemRect.top = 20;
			itemRect.left = 0;
			itemRect.right = itemRect.left + 277;
			itemRect.bottom = itemRect.top + 110;
			pict(164, itemRect);

			PrClosePage(printer_port);
			PrCloseDoc(printer_port);
		}
		PrClose();
out:
		DisposDialog(regscreen);
	} else {
		DisposDialog(regscreen);
	}
}
