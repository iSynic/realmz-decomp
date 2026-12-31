/* Realmz 4.1.2 -- main.c */
/**************************** shopchoice (CODE 3 + 0x4B48, 4266B) ****************************/
/* Handles all shop/inventory window button clicks, scrollbar tracking, and item actions     */
short shopchoice(short key)
{
	Rect pickrect;
	register short update = FALSE;
	register short idx;

	didattack_s = FALSE;
	SetPort(gshop);

	if (!key)
	{
		point = gTheEvent.where;
		GlobalToLocal(&point);
		thePart = FindControl(point, gshop, &gCurCtrl);
	}

	c[cl] = characterl;
	if (cr != -1)
		c[cr] = characterr;

	if ((gCurCtrl != shopitemsvert) && (gCurCtrl != charitemsvert))
	{
		temp = shopselection;
		if ((gCurCtrl == goitems) || (key == 0x2269))
		{
			ploticon3(132, (**goitems).contrlRect);
			if (canshop)
				saveshop(1, "");
			if ((moneypool[0]) || (moneypool[1]) || (moneypool[2]))
			{
				c[cl] = characterl;
				if (cr != -1) c[cr] = characterr;
				shop_flag_a9f0 = 1;
				if (question(-6))
					swap_money();
			}
			/* Added in 3.3: deposit pooled money into bank if inbank */
			if (inbank)
			{
				bankmoney[0] += moneypool[0];
				bankmoney[1] += moneypool[1];
				bankmoney[2] += moneypool[2];
			}
			DisposeWindow(gshop);
			gshop = 0L;
			charselectnew = cl;
			inshop = FALSE;
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			return -1;
		}

		if ((gCurCtrl == moneybut) || (key == 0x2e6d))
		{
			sound(141);
			ploticon3(132, (**moneybut).contrlRect);
			c[cl] = characterl;
			if (cr != -1) c[cr] = characterr;
			swap_money();
			characterl = c[cl];
			if (cr != -1) characterr = c[cr];
			Showitems(1);
		}

		if (canshop)
		{
			if ((gCurCtrl == shopctl_f17e) && (cr != -1))
				gCurCtrl = weapons;
			if (gCurCtrl == weapons)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**weapons).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 0;
				update = TRUE;
			}
			if (gCurCtrl == helms)
			{
				sound(141);
				didattack_s = 4;
				buttonrect = (**helms).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 400;
				update = TRUE;
			}
			if (gCurCtrl == armor)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**armor).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 200;
				update = TRUE;
			}
			if (gCurCtrl == magic)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**magic).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 600;
				update = TRUE;
			}
			if (gCurCtrl == supplies)
			{
				sound(141);
				didattack_s = 1;
				buttonrect = (**supplies).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 800;
				update = TRUE;
			}
		}

		if (shop_s)
			SetCtlMax(shopitemsvert, 191);

		if ((gCurCtrl == poolshop) || (key == 0x2370))
		{
			ploticon3(133, (**poolshop).contrlRect);
			pool();
			showgold();
			ploticon3(134, (**poolshop).contrlRect);
		}

		if ((gCurCtrl == shareshop) || (key == 0x0173))
		{
			ploticon3(133, (**shareshop).contrlRect);
			share();
			showgold();
			ploticon3(134, (**shareshop).contrlRect);
		}

		if (gCurCtrl == rightarrow)
		{
			GetMouse(&point);
			SetRect(&pickrect, 314, 388, 336, 410);
			for (idx = 0; idx <= charnum; idx++)
			{
				if (idx == 3) OffsetRect(&pickrect, 24, -71);
				if (PtInRect(point, &pickrect))
				{
					if ((cl == idx) || (cr == idx) || (idx > charnum))
					{
						sound(143);
					}
					else
					{
						if (cr != -1) {
							c[cr] = characterr;
							movecalc(cr);
							compactitems(cr);
						}
						cr = idx;
						change(1, 0);
						SetPort(gshop);
					}
				}
				OffsetRect(&pickrect, 0, 24);
			}
		}

		if (gCurCtrl == leftarrow)
		{
			GetMouse(&point);
			SetRect(&pickrect, 262, 388, 284, 410);
			for (idx = 0; idx <= charnum; idx++)
			{
				if (idx == 3) OffsetRect(&pickrect, 24, -71);
				if (PtInRect(point, &pickrect))
				{
					if ((cl == idx) || (cr == idx) || (idx > charnum))
					{
						sound(143);
					}
					else
					{
						c[cl] = characterl;
						movecalc(cl);
						compactitems(cl);
						cl = idx;
						change(1, 0);
						SetPort(gshop);
					}
				}
				OffsetRect(&pickrect, 0, 24);
			}
		}

		if (gCurCtrl == leftcharacter)
		{
			ploticon3(129, (**leftcharacter).contrlRect);
			sound(141);
			charselectnew = cl;
			movecalc(cl);
			viewcharacter(cl, 0);
			Showitems(1);
		}

		if ((gCurCtrl == rightcharacter) && (shop_s == FALSE))
		{
			ploticon3(129, (**rightcharacter).contrlRect);
			sound(141);
			charselectnew = cr;
			movecalc(cr);
			viewcharacter(cr, 0);
			charselectnew = cl;
			Showitems(1);
		}

		if ((update) && (cr > -1) && (canshop))
		{
			/* Changed in 3.3: redraw bottom bar, left portrait & name here */
			SetRect(&itemRect, 0, 387, 640, 460);
			pict(148, itemRect);
			itemRect.top = 402;
			itemRect.left = 17;
			itemRect.bottom = 434;
			TextSize(16);
			ForeColor(yellowColor);
			show_shop_name_pos(0);
			TextMode(1);
			CtoPstr_s(c[cl].name);
			DrawString((ConstStr255Param)c[cl].name);
			PtoCstr_s(c[cl].name);
			plotportrait(characterl.portrait, itemRect, characterl.caste, cl);
			gCurCtrl = rightarrow;
			SetCtlValue(rightarrow, 0);
			cr = -1;
			change(1, 0);
		}

		if (((temp != shopselection) && (cr == -1)) || (update))
		{
			gCurCtrl = shopitemsvert;
			SetCtlValue(shopitemsvert, 0);
			Display(0);
		}
	}

	if ((gCurCtrl == departshop) || (key == 0x240D) || (key == 0x0264))
	{
		sound(141);
		ploticon3(132, (**departshop).contrlRect);
		if (canshop)
			saveshop(1, "");
		if ((moneypool[0]) || (moneypool[1]) || (moneypool[2]))
		{
			c[cl] = characterl;
			if (cr != -1) c[cr] = characterr;
			shop_flag_a9f0 = 1;
			if (question(-6))
				swap_money();
		}
		if (inbank)
		{
			bankmoney[0] += moneypool[0];
			bankmoney[1] += moneypool[1];
			bankmoney[2] += moneypool[2];
		}
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
		DisposeWindow(gshop);
		gshop = 0L;
		inshop = FALSE;
		if (indung)
		{
			updatemain(TRUE, -1);
#ifdef REALMZ_UNIFIED_BUILD
			threed(-1L, 0, 0, 0);
#else
			threed(-1L, 0L, 0L);
#endif
		}
		return -3;
	}

	if (gCurCtrl == shopitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(shopitemsvert, point, 0L);
			skip_s = TRUE;
			Display(0);
			skip_s = FALSE;
		}
		else
			thePart = TrackControl(shopitemsvert, point, (ProcPtr)scrollitems);
	}
	else if (gCurCtrl == charitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(charitemsvert, point, 0L);
			skip_s = TRUE;
			Display(0);
			skip_s = FALSE;
		}
		else
			thePart = TrackControl(charitemsvert, point, (ProcPtr)scrollitems);
	}
	else if (((point.h > 389) && (point.h < 423)) || ((point.h > 9) && (point.h < 43)))
	{
		gshopitem = 0;
		gCurCtrl = shopitemsvert;
		curControlValue = GetCtlValue(shopitemsvert);
		ischar_s = FALSE;
		if (point.h < 320)
		{
			gCurCtrl = charitemsvert;
			curControlValue = GetCtlValue(charitemsvert);
			ischar_s = TRUE;
		}

		if ((point.v > 15) && (point.v < 48)) gshopitem = 1;
		if ((point.v > 55) && (point.v < 88)) gshopitem = 2;
		if ((point.v > 95) && (point.v < 128)) gshopitem = 3;
		if ((point.v > 135) && (point.v < 168)) gshopitem = 4;
		if ((point.v > 175) && (point.v < 208)) gshopitem = 5;
		if ((point.v > 215) && (point.v < 248)) gshopitem = 6;
		if ((point.v > 255) && (point.v < 288)) gshopitem = 7;
		if ((point.v > 295) && (point.v < 328)) gshopitem = 8;
		if ((point.v > 335) && (point.v < 368)) gshopitem = 9;

		itemidx = gshopitem + curControlValue;
		if ((gshopitem > characterl.numitems) && (ischar_s))
			gshopitem = 0;
		if ((gshopitem > characterr.numitems) && (!ischar_s) && (shop_s == FALSE))
			gshopitem = 0;
		if ((!theshop_num[shopselection + gshopitem + curControlValue - 1]) && (!ischar_s) && (cr == -1))
			gshopitem = 0;

		if ((gshopitem) && (!ischar_s))
		{
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				if (cr != -1)
				{
					if (c[cr].items[itemidx - 1].equip)
						removeitem(cr, itemidx - 1, TRUE, FALSE);
					else
						wear(cr, itemidx - 1, TRUE);
					characterr = c[cr];
					gCurCtrl = rightarrow;
					change(FALSE, TRUE);
					select[cr] = TRUE;
				}
			}
			else if ((cr != -1) && (!c[cr].items[itemidx - 1].equip))
			{
				moveicon();
				ischar_s = FALSE;
			}
			else if ((cr != -1) && (c[cr].items[itemidx - 1].equip))
			{
				if (BitAnd(gTheEvent.modifiers, optionKey))
					moveicon();
				else
					warn(60);
			}
			else
				moveicon();
		}

		if ((gshopitem) && (ischar_s))
		{
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				if (c[cl].items[itemidx - 1].equip)
				{
					removeitem(cl, itemidx - 1, TRUE, FALSE);
					characterl = c[cl];
					gCurCtrl = leftarrow;
					change(FALSE, TRUE);
				}
				else
				{
					wear(cl, itemidx - 1, TRUE);
					characterl = c[cl];
					gCurCtrl = leftarrow;
					change(FALSE, TRUE);
				}
			}
			else if (c[cl].items[itemidx - 1].equip)
			{
				if (BitAnd(gTheEvent.modifiers, optionKey))
					moveicon();
				else
					warn(60);
			}
			else
				moveicon();
		}
	}
	return 0;
}
