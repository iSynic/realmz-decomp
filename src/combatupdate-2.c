/* Realmz 5.1.5 -- combatupdate-2.c */
/************************* combatupdate (CODE 05 + 0x08D6, 286B) *************/
/* Changed in 5.1.5: checks body < 6 (not < 10) and omits temp < 0 clamp. */
void combatupdate(short body)
{
	short temp, tempmax;
	short stam, stammax;

	SetPort(mainwin);
	TextFont(font);
	TextSize(15);
	TextMode(1);
	RGBBackColor(&greycolor);
	if (body < 0) return;

	if (body < 6)
	{
		temp = c[body].pad3d;
		tempmax = c[body].movementmax;
		stam = c[body].stamina;
		stammax = c[body].staminamax;
	}
	else
	{
		temp = monster[body - 10].movement;
		tempmax = monster[body - 10].movementmax;
		stam = monster[body - 10].stamina;
		stammax = monster[body - 10].staminamax;
	}

	box.top = 354 + gVOffset;
	box.left = 167;
	box.right = box.left + 35;
	box.bottom = box.top + 15;
	EraseRect(&box);

	if (temp < tempmax) ForeColor(whiteColor);
	else ForeColor(yellowColor);
	MoveTo(169, 366 + gVOffset);
	string(temp);

	box.top = 329 + gVOffset;
	box.bottom = box.top + 15;
	EraseRect(&box);
	if (stam < stammax) ForeColor(whiteColor);
	else ForeColor(yellowColor);
	MoveTo(169, 341 + gVOffset);
	string(stam);
}

/************************ combatupdate2 (CODE 05 + 0x0EE0, 2276B) ************/
/* Changed in 3.3: whiteColor highlights for damaged stamina/SP, item STR# calc. */
void combatupdate2(short body)
{
	Rect iconrect;

	SetPort(mainwin);
	TextFont(font);
	RGBBackColor(&greycolor);
	lastshown = body;
	if (body < 0) return;

	if (!infocombat)
	{
		pict(153 - (8 * inspell), buttons);
		pict(156 + 18 * inspell, infosmall);
		number();
	}
	else if (!inspell)
	{
		flashrange(body, charup);
		if (body < 9)
		{
			if (!cansee(pos[charup][0], pos[charup][1], pos[body][0], pos[body][1]))
				DrawString("\p Blocked");
		}
		else
		{
			if (!cansee(pos[charup][0], pos[charup][1], monpos[body - 10][0], monpos[body - 10][1]))
				DrawString("\p Blocked");
		}
	}

	pict(166, info);
	/* Added in 8r1: right-wing immunity/save indicator panel for 800x600 */
	if (screensize)
	{
		iconrect = info;
		iconrect.left = iconrect.right;
		iconrect.right += gHOffset;
		pict(164, iconrect);
		iconrect.top = 300;
		iconrect.bottom = 320 + gVOffset;
		iconrect.left = 320 + gHOffset;
		iconrect.right = 640 + gHOffset;
		EraseRect(&iconrect);
		if (body > 9)
		{
			itemRect.left = 335;
			itemRect.right = itemRect.left + 9;
			itemRect.top = 450;
			itemRect.bottom = itemRect.top + 9;
			for (t = 0; t < 6; t++)
			{
				if (monster[body - 10].immune[t])
					pict(150, itemRect);
				else
					pict(146, itemRect);
				itemRect.top += 17;
				itemRect.bottom += 17;
			}
			itemRect.left = 422;
			itemRect.right = itemRect.left + 9;
			itemRect.top = 467;
			itemRect.bottom = itemRect.top + 9;
			for (t = 0; t < 5; t++)
			{
				if (monster[body - 10].save[t] < 0)
					pict(150, itemRect);
				else
					pict(146, itemRect);
				itemRect.top += 17;
				itemRect.bottom += 17;
			}
		}
	}
	TextSize(15);

	iconrect.top = 344 + gVOffset;
	iconrect.left = 23;
	iconrect.right = iconrect.left + 32;
	iconrect.bottom = iconrect.top + 32;

	iconhand = 0L;

	if (body < 10)
	{
		iconhand = GetCIcon(c[body].iconid);
		if (body == q[lightthresh])
		{
			if (c[body].armor[15])
			{
				buttonrect = (*melee)->contrlRect;
				upbutton(TRUE);
			}
			if (!CHAR_TOGGLE(body)) loaditem(c[body].armor[2]);
			else loaditem(c[body].armor[15]);

			if (item.sp2 > 1100)
			{
				for (t = 0; t < c[body].numitems; t++)
				{
					if (c[body].items[t].id == item.itemid) break;
				}
				if ((c[body].items[t].charge) && (!inspell))
				{
					buttonrect = (*combatitem)->contrlRect;
					upbutton(TRUE);
				}
			}
		}
	}
	else
	{
		size = monster[body - 10].size;
		temp = monster[body - 10].f62;
		if (monster[body - 10].lr == 1) temp += 308;
		iconhand = GetCIcon(temp);

		if ((size == 1) || (size == 3))
		{
			iconrect.top -= 16;
			iconrect.bottom += 16;
		}
		if (size > 1)
		{
			iconrect.left -= 16;
			iconrect.right += 16;
		}
	}

	if (iconhand)
	{
		PlotCIcon(&iconrect, iconhand);
		DisposeCIcon(iconhand);
	}

	combatupdate(body);

	ForeColor(yellowColor);
	MoveTo(265, 341 + gVOffset);

	if (body < 10)
	{
		string(c[body].ac);
		MoveTo(169, 341 + gVOffset);
		if (c[body].stamina < c[body].staminamax) ForeColor(whiteColor);
		string(c[body].stamina);
		MoveTo(173, 390 + gVOffset);
		if (c[body].spellpoints < c[body].spellpointsmax) ForeColor(whiteColor);
		else ForeColor(yellowColor);
		string(c[body].spellpoints);
	}
	else
	{
#ifdef REALMZ_UNIFIED_BUILD
		string(monster[body - 10].ac);
#else
		string(monster[body - 10].pad0_5[0]);
#endif
		MoveTo(169, 341 + gVOffset);
		if (monster[body - 10].stamina < monster[body - 10].staminamax) ForeColor(whiteColor);
		string(monster[body - 10].stamina);
		MoveTo(173, 390 + gVOffset);
#ifdef REALMZ_UNIFIED_BUILD
		if (monster[body - 10].spellpoints < monster[body - 10].maxspellpoints) ForeColor(whiteColor);
#else
		if (monster[body - 10].spellpoints < monster[body - 10].spellpointsmax) ForeColor(whiteColor);
#endif
		else ForeColor(yellowColor);
		string(monster[body - 10].spellpoints);
	}

	ForeColor(yellowColor);
	iconrect.top = 397 + gVOffset;
	iconrect.left = 7;
	iconrect.right = iconrect.left + 32;
	iconrect.bottom = iconrect.top + 32;

	MoveTo(115, 408 + gVOffset);
	TextSize(13);
	iconhand = 0L;

	if (body < 10)
	{
		if (CHAR_TOGGLE(body))
		{
			if (c[body].armor[15])
			{
				loaditem(c[body].armor[15]);
				reply = 0;
				if (c[body].missilenum) reply = 1;
				GetIndString(tempstr, getselection(item.itemid) + reply, (item.itemid - tempselection) + 1);
				iconhand = GetCIcon(item.icon);
			}
			else
			{
				iconhand = GetCIcon(7002);
				GetIndString(tempstr, 3, 4);
				CHAR_TOGGLE(body) = 0;
			}
		}
		else
		{
			if (c[body].armor[2])
			{
				loaditem(c[body].armor[2]);
				reply = 0;
				if (c[body].weaponnum) reply = 1;
				GetIndString(tempstr, getselection(item.itemid) + reply, (item.itemid - tempselection) + 1);
				iconhand = GetCIcon(item.icon);
			}
			else
			{
				iconhand = GetCIcon(7002);
				GetIndString(tempstr, 3, 4);
			}
		}
		DrawString(tempstr);
		if (iconhand)
		{
			PlotCIcon(&iconrect, iconhand);
			DisposeCIcon(iconhand);
		}
		MoveTo(120, 428 + gVOffset);
		CtoPstr(c[body].name);
		DrawString((StringPtr)c[body].name);
		PtoCstr((StringPtr)c[body].name);
	}
	else
	{
		if (monster[body - 10].weapon)
		{
			loaditem(monster[body - 10].weapon);
			GetIndString(tempstr, getselection(item.itemid), (item.itemid - tempselection) + 1);
			iconhand = GetCIcon(item.icon);
		}
		else
		{
			iconhand = GetCIcon(7002);
			GetIndString(tempstr, 3, 4);
		}
		DrawString(tempstr);
		if (iconhand)
		{
			PlotCIcon(&iconrect, iconhand);
			DisposeCIcon(iconhand);
		}
		strcpy(gotword, monster[body - 10].monname);
		CtoPstr(gotword);
		MoveTo(120, 428 + gVOffset);
		DrawString((StringPtr)gotword);
	}

	MoveTo(73, 449 + gVOffset);
	if (body < 10)
	{
		if (c[body].weaponsound != 38)
		{
			if (CHAR_TOGGLE(body)) temp = c[body].armor[15];
			else temp = c[body].armor[2];

			for (t = 0; t < c[body].numitems; t++)
			{
				if (c[body].items[t].id == temp) break;
			}
			if (c[body].items[t].charge < 0) DrawString("\p--");
			else string(c[body].items[t].charge);
		}
		else DrawString("\p--");
	}
	else
	{
		if (monster[body - 10].weapon) DrawString("\p??");
		else DrawString("\p--");
	}

	for (t = 0; t < 40; t++)
	{
		if (((body < 10) && (c[body].condition[t])) ||
			((body > 9) && (monster[body - 10].condition[t])))
		{
			GetIndString(tempstr, 133, t + 1);
			MoveTo(120, 449 + gVOffset);
			DrawString(tempstr);
			return;
		}
	}
}
