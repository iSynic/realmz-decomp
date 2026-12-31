/* Realmz 2.0.4 -- saveshop.c */

/****************************** openshop (CODE 9 + 0x2FDC, 924B) *****************************/
/* Opens and lays out the shop/camp exchange window (WIND 129) and its scrollbar controls */
#ifdef REALMZ_UNIFIED_BUILD
void openshop(mode)
short mode;
#else
void openshop(short mode)
#endif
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
		SetPort(gshop);
		TextFace(0);
		ctrl_f17e = GetNewControl(144, gshop);
		ctrl_2182 = GetNewControl(153, gshop);
		ctrl_2186 = GetNewControl(137, gshop);
		ctrl_21be = GetNewControl(138, gshop);
		ctrl_21c2 = GetNewControl(139, gshop);
		ctrl_217a = GetNewControl(200, gshop);
		ctrl_217e = GetNewControl(201, gshop);
		ctrl_2146 = GetNewControl(128, gshop);
		ctrl_2142 = GetNewControl(129, gshop);
		ctrl_21ba = GetNewControl(141, gshop);
		ctrl_2192 = GetNewControl(136, gshop);
		ctrl_21b6 = GetNewControl(133, gshop);
		if (logloaded) {
			ctrl_214e = GetNewControl(131, gshop);
			ctrl_2152 = GetNewControl(130, gshop);
			ctrl_2156 = GetNewControl(132, gshop);
			ctrl_215e = GetNewControl(134, gshop);
			ctrl_215a = GetNewControl(135, gshop);
		}
	}
	flag_2240 = 1;
	SetPort(gshop);
	TextSize(14);
	TextFont(font2);
	TextMode(0);
	itemRect.top = 387;
	itemRect.bottom = itemRect.top + 73;
	itemRect.left = 0;
	itemRect.right = 640;
	MoveWindow(gshop, leftshift, topshift, 0);
	ShowWindow(gshop);
	if (mode != 2) pict(148, itemRect);
	if (!soundoff) sound(30005);
	itemRect.top = 0;
	itemRect.bottom = 387;
	itemRect.left = 263;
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
		EraseRect(&itemRect);
		BackColor(whiteColor);
	}
	if (characterl.numitems - 9 > 0) SetCtlMax(ctrl_2146, characterl.numitems - 9);
	else SetCtlMax(ctrl_2146, 0);
	if (!mode) var_20ee = 0;
	if (mode == 2) {
		gCurCtrl = ctrl_217e;
#ifdef REALMZ_UNIFIED_BUILD
		change(0, 2);
#else
		change(2L);
#endif
	} else {
		gCurCtrl = ctrl_217a;
#ifdef REALMZ_UNIFIED_BUILD
		change(0, 0);
#else
		change(0L);
#endif
		gCurCtrl = ctrl_217e;
#ifdef REALMZ_UNIFIED_BUILD
		change(0, 0);
#else
		change(0L);
#endif
	}
}
