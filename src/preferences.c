/* Realmz 3.3 -- preferences.c */
/************************* preferences (CODE 14 + 0x3CF0, 2948B) *************************/
void preferences(void)
{
	DialogPtr preferwindow;
	short litemHit, litemType, oldfont;
	Rect lbuttonrect, litemRect;
	Handle litemHandle;

	if ((background != 0L) && ((FrontWindow() == look) || (FrontWindow() == gWindow)) && (look != 0L))
		in();

	preferwindow = GetNewDialog(167, 0L, (WindowPtr)-1L);

refresh:
	SetPort(preferwindow);
	ForeColor(yellowColor);
	BackPixPat(base);
	TextFont(defaultfont);
	TextFace(bold);

	needdungeonupdate = TRUE;

	MoveWindow(preferwindow, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(preferwindow);
	EraseRect(&thePort->portRect);
	DrawDialog(preferwindow);
	BeginUpdate(preferwindow);
	EndUpdate(preferwindow);
	gCurrent = preferwindow;

	GetDItem(preferwindow, 5, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, defaultspell);

	GetDItem(preferwindow, 6, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, showcast);

	GetDItem(preferwindow, 7, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, usehashmarks);

	GetDItem(preferwindow, 34, &litemType, &litemHandle, &litemRect);
	DialogStr(34, (StringPtr)"\p");
	ploticon3(9000 + horseicon, litemRect);

	GetDItem(preferwindow, 9, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, dropitemprotection);

	GetDItem(preferwindow, 10, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, forgettreasure);

	GetDItem(preferwindow, 11, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, fasttrade);

	GetDItem(preferwindow, 12, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, autocash);

	GetDItem(preferwindow, 13, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, autojoin);

	GetDItem(preferwindow, 14, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, autoid);

	GetDItem(preferwindow, 15, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, usedefaultfont);

	GetDItem(preferwindow, 16, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, colormenus);

	GetDItem(preferwindow, 17, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, showcaste);

	GetDItem(preferwindow, 18, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, reducesound33);

	GetDItem(preferwindow, 19, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, showdescript);

	GetDItem(preferwindow, 20, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, quickshow);

	GetDItem(preferwindow, 21, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, hidedesktop);

	GetDItem(preferwindow, 22, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, manualbandage);

	GetDItem(preferwindow, 23, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, showbleedmessage);

	GetDItem(preferwindow, 24, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, shownextroundmessage);

	GetDItem(preferwindow, 25, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, auto256);

	GetDItem(preferwindow, 26, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, iteminfo);

	GetDItem(preferwindow, 27, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, autoweapswitch);

	GetDItem(preferwindow, 28, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, nomusic);

	GetDItem(preferwindow, 29, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, usenpc);

	GetDItem(preferwindow, 30, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, castonfriends);

	GetDItem(preferwindow, 31, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, allowfumble);

	GetDItem(preferwindow, 32, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, allowunique);

	GetDItem(preferwindow, 33, &litemType, &litemHandle, &litemRect);
	SetCtlValue((ControlHandle)litemHandle, autonote);

backup:
	SetPort(preferwindow);
	RGBBackColor(&greycolor);
	ForeColor(yellowColor);
	TextFont(defaultfont);

	GetDItem(preferwindow, 5, &litemType, &litemHandle, &litemRect);
	defaultspell = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 6, &litemType, &litemHandle, &litemRect);
	showcast = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 7, &litemType, &litemHandle, &litemRect);
	usehashmarks = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 9, &litemType, &litemHandle, &litemRect);
	dropitemprotection = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 10, &litemType, &litemHandle, &litemRect);
	forgettreasure = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 11, &litemType, &litemHandle, &litemRect);
	fasttrade = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 12, &litemType, &litemHandle, &litemRect);
	autocash = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 13, &litemType, &litemHandle, &litemRect);
	autojoin = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 14, &litemType, &litemHandle, &litemRect);
	autoid = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 15, &litemType, &litemHandle, &litemRect);
	usedefaultfont = GetCtlValue((ControlHandle)litemHandle);
	oldfont = defaultfont;
	if (usedefaultfont)
		defaultfont = 1601;
	else
		defaultfont = 3;
	TextFont(defaultfont);
	if (oldfont != defaultfont) {
		BackPixPat(base);
		EraseRect(&preferwindow->portRect);
		DrawDialog(preferwindow);
		GetDItem(preferwindow, 34, &litemType, &litemHandle, &litemRect);
		DialogStr(34, (StringPtr)"\p");
		ploticon3(9000 + horseicon, litemRect);
	}

	GetDItem(preferwindow, 16, &litemType, &litemHandle, &litemRect);
	colormenus = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 17, &litemType, &litemHandle, &litemRect);
	showcaste = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 18, &litemType, &litemHandle, &litemRect);
	reducesound33 = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 19, &litemType, &litemHandle, &litemRect);
	showdescript = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 20, &litemType, &litemHandle, &litemRect);
	quickshow = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 21, &litemType, &litemHandle, &litemRect);
	hidedesktop = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 22, &litemType, &litemHandle, &litemRect);
	manualbandage = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 23, &litemType, &litemHandle, &litemRect);
	showbleedmessage = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 24, &litemType, &litemHandle, &litemRect);
	shownextroundmessage = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 25, &litemType, &litemHandle, &litemRect);
	auto256 = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 26, &litemType, &litemHandle, &litemRect);
	iteminfo = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 27, &litemType, &litemHandle, &litemRect);
	autoweapswitch = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 28, &litemType, &litemHandle, &litemRect);
	nomusic = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 29, &litemType, &litemHandle, &litemRect);
	usenpc = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 30, &litemType, &litemHandle, &litemRect);
	castonfriends = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 31, &litemType, &litemHandle, &litemRect);
	allowfumble = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 32, &litemType, &litemHandle, &litemRect);
	allowunique = GetCtlValue((ControlHandle)litemHandle);

	GetDItem(preferwindow, 33, &litemType, &litemHandle, &litemRect);
	autonote = GetCtlValue((ControlHandle)litemHandle);

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &litemHit);
		GetDItem(preferwindow, litemHit, &litemType, &litemHandle, &litemRect);

		if (litemHit < 3) {
			GetDItem(preferwindow, 2, &litemType, &litemHandle, &lbuttonrect);
			ploticon3(129, lbuttonrect);
			sound(141);
			DisposDialog(preferwindow);
			savepref();
			if (FrontWindow() == background) DrawDialog(background);
			else updatemain(FALSE, -1);
			goto out;
		}

		if (litemHit == 32) {
			if (!checkreg_515()) {
				GetIndString(tempstr, 6001, litemHit - 4);
				DialogStr(37, tempstr);
				allowunique = TRUE;
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(117);
				goto backup;
			}
			if (incombat33) {
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(119);
				goto backup;
			}
		}

		if (litemHit == 31) {
			if (!checkreg_515()) {
				GetIndString(tempstr, 6001, litemHit - 4);
				DialogStr(37, tempstr);
				allowfumble = TRUE;
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(117);
				goto backup;
			}
			if (incombat33) {
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(119);
				goto backup;
			}
		}

		if (litemHit != 8 && litemHit < 66) {
			if (GetCtlValue((ControlHandle)litemHandle))
				SetCtlValue((ControlHandle)litemHandle, FALSE);
			else
				SetCtlValue((ControlHandle)litemHandle, TRUE);

			GetIndString(tempstr, 6001, litemHit - 4);
			DialogStr(37, tempstr);
			goto backup;
		} else if (litemHit == 8) {
			sound(141);
			ParamText((StringPtr)"\pSelect New Indoor Party Icon", (StringPtr)"\p", (StringPtr)"\p", (StringPtr)"\p");
			iconpicture(2);
			goto refresh;
		}
	}

out:
	if (quickshow) CheckItem(prefer, 7, 1);
	else CheckItem(prefer, 7, 0);

	if (hidedesktop) {
		if (mat == 0L) {
			mat = GetNewWindow(132, 0L, screen);
			SizeWindow(mat, width, depth, FALSE);
		}
	} else {
		if (mat) DisposeWindow(mat);
		mat = 0L;
	}
}
