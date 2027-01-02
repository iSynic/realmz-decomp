/* Realmz 3.3 -- saveshop.c */

/****************************** openshop (CODE 9 + 0x2FDC, 924B) *****************************/
/* Opens and lays out the shop/camp exchange window (WIND 129) and its scrollbar controls */
short openshop(short mode)
{
	inshop = 1;
	SetMenuBar(gShopMenuBar);
	DrawMenuBar();
	SetCCursor(sword);
	for (t = 0; t <= numhandles_a49b; t++) dispose_handle_idx(t);
	templong = MaxMem(&templong);
	if (!mode) {
		compactitems(cl);
		if (cr != -1) compactitems(cr);
		gshop = GetNewCWindow(129, 0L, (WindowPtr)-1L);
		if (!screensize) SizeWindow(gshop, 640, 460, FALSE);
		SetPort(gshop);
		TextFace(0);
		ctrl_f17e = GetNewControl(144, gshop);
		MoveControl(ctrl_f17e, (**ctrl_f17e).contrlRect.left + gHOffset / 2, (**ctrl_f17e).contrlRect.top);
		ctrl_2182 = GetNewControl(153, gshop);
		MoveControl(ctrl_2182, (**ctrl_2182).contrlRect.left + gHOffset / 2, (**ctrl_2182).contrlRect.top);
		ctrl_2186 = GetNewControl(137, gshop);
		MoveControl(ctrl_2186, (**ctrl_2186).contrlRect.left + gHOffset / 2, (**ctrl_2186).contrlRect.top);
		ctrl_21be = GetNewControl(138, gshop);
		MoveControl(ctrl_21be, (**ctrl_21be).contrlRect.left + gHOffset / 2, (**ctrl_21be).contrlRect.top);
		ctrl_21c2 = GetNewControl(139, gshop);
		MoveControl(ctrl_21c2, (**ctrl_21c2).contrlRect.left + gHOffset / 2, (**ctrl_21c2).contrlRect.top);
		ctrl_217a = GetNewControl(200, gshop);
		MoveControl(ctrl_217a, (**ctrl_217a).contrlRect.left + gHOffset / 2, (**ctrl_217a).contrlRect.top);
		ctrl_217e = GetNewControl(201, gshop);
		MoveControl(ctrl_217e, (**ctrl_217e).contrlRect.left + gHOffset / 2, (**ctrl_217e).contrlRect.top);
		ctrl_2146 = GetNewControl(128, gshop);
		MoveControl(ctrl_2146, (**ctrl_2146).contrlRect.left + gHOffset / 2, (**ctrl_2146).contrlRect.top);
		ctrl_2142 = GetNewControl(129, gshop);
		MoveControl(ctrl_2142, (**ctrl_2142).contrlRect.left + gHOffset / 2, (**ctrl_2142).contrlRect.top);
		ctrl_21ba = GetNewControl(141, gshop);
		MoveControl(ctrl_21ba, (**ctrl_21ba).contrlRect.left + gHOffset / 2, (**ctrl_21ba).contrlRect.top);
		ctrl_2192 = GetNewControl(136, gshop);
		MoveControl(ctrl_2192, (**ctrl_2192).contrlRect.left + gHOffset / 2, (**ctrl_2192).contrlRect.top);
		ctrl_21b6 = GetNewControl(133, gshop);
		MoveControl(ctrl_21b6, (**ctrl_21b6).contrlRect.left + gHOffset / 2, (**ctrl_21b6).contrlRect.top);
		if (logloaded) {
			ctrl_214e = GetNewControl(131, gshop);
			MoveControl(ctrl_214e, (**ctrl_214e).contrlRect.left + gHOffset / 2, (**ctrl_214e).contrlRect.top);
			ctrl_2152 = GetNewControl(130, gshop);
			MoveControl(ctrl_2152, (**ctrl_2152).contrlRect.left + gHOffset / 2, (**ctrl_2152).contrlRect.top);
			ctrl_2156 = GetNewControl(132, gshop);
			MoveControl(ctrl_2156, (**ctrl_2156).contrlRect.left + gHOffset / 2, (**ctrl_2156).contrlRect.top);
			ctrl_215e = GetNewControl(134, gshop);
			MoveControl(ctrl_215e, (**ctrl_215e).contrlRect.left + gHOffset / 2, (**ctrl_215e).contrlRect.top);
			ctrl_215a = GetNewControl(135, gshop);
			MoveControl(ctrl_215a, (**ctrl_215a).contrlRect.left + gHOffset / 2, (**ctrl_215a).contrlRect.top);
		}
	}
	blank = TRUE;
	SetPort(gshop);
	TextSize(14);
	TextFont(font2);
	TextMode(0);
	itemRect.top = 387;
	itemRect.bottom = itemRect.top + 73;
	itemRect.left = gHOffset / 2;
	itemRect.right = 640 + gHOffset / 2;
	MoveWindow(gshop, leftshift, topshift, 0);
	ShowWindow(gshop);
	if (mode != 2) {
		pict(148, itemRect);
		if (screensize) {
			itemRect.left = 0;
			itemRect.right = 80;
			pict(217, itemRect);
			itemRect.left += 720;
			itemRect.right += 720;
			pict(217, itemRect);
			itemRect.top = 460;
			itemRect.bottom = itemRect.top + gVOffset;
			itemRect.left = 0;
			itemRect.right = 800;
			pict(218, itemRect);
		}
	}
	if (!soundoff) sound(30005);
	itemRect.top = 0;
	itemRect.bottom = 387;
	itemRect.left = 263 + gHOffset / 2;
	itemRect.right = itemRect.left + 114;
	HideControl(ctrl_2146);
	HideControl(ctrl_2142);
	pict(170, itemRect);
	ShowControl(ctrl_2146);
	ShowControl(ctrl_2142);
	if (!logloaded) {
		RGBBackColor(&greycolor);
		itemRect.bottom -= 50;
		itemRect.left += 32;
		itemRect.right -= 32;
		BackPixPat(backpat);
		EraseRect(&itemRect);
		BackPixPat(whitepat);
		BackColor(whiteColor);
	}
	if (characterl.numitems - 9 > 0) SetCtlMax(ctrl_2146, characterl.numitems - 9);
	else SetCtlMax(ctrl_2146, 0);
	if (!mode) shopselection = 0;
	if (mode == 2) {
		gCurCtrl = ctrl_217e;
		change(0, 2);
	} else {
		gCurCtrl = ctrl_217a;
		change(0, 0);
		gCurCtrl = ctrl_217e;
		change(0, 0);
		quickinfo(cl, 0, c[cl].items[0].id, 1);
	}
	return 0;
}
