/* Realmz 4.1.2 -- combatupdate-2.c */
/* Verified against 4.1.2 CODE 05 @ 0x0ED2 (2276B, delta 0B, sim 0.9984): functionally identical to 3.3. */

/************************* combatupdate (CODE 05 + 0x0DBE, 290B) *************/
/* Changed in 3.3: added RGBBackColor(&greycolor) and stamina redraw. */
void combatupdate(short body)
{
	short temp, tempmax;
	short stam, stammax;

	SetPort(mainwin);
	TextFont(font);
	TextSize(15);
	TextMode(1);
	RGBBackColor(&greycolor);

	if (body < 10)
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

	backrect.top = 354;
	backrect.left = 167;
	backrect.right = backrect.left + 35;
	backrect.bottom = backrect.top + 15;
	EraseRect(&backrect);

	if (temp < tempmax) ForeColor(whiteColor);
	else ForeColor(yellowColor);
	MoveTo(169, 366);
	if (temp < 0) temp = 0;
	string(temp);

	backrect.top = 329;
	backrect.bottom = backrect.top + 15;
	EraseRect(&backrect);
	if (stam < stammax) ForeColor(whiteColor);
	else ForeColor(yellowColor);
	MoveTo(169, 341);
	string(stam);
}

/************************ combatupdate2 (CODE 05 + 0x0EE0, 2276B) ************/
/* Changed in 3.3: whiteColor highlights for damaged stamina/SP, item STR# calc. */
void combatupdate2(body)
char body;
{
	Rect iconrect;

	SetPort(mainwin);
	TextFont(font);
	RGBBackColor(&greycolor);
	lastshown = body;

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
	TextSize(15);

	iconrect.top = 344;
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
	MoveTo(265, 341);

	if (body < 10)
	{
		string(c[body].ac);
		MoveTo(169, 341);
		if (c[body].stamina < c[body].staminamax) ForeColor(whiteColor);
		string(c[body].stamina);
		MoveTo(173, 390);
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
		MoveTo(169, 341);
		if (monster[body - 10].stamina < monster[body - 10].staminamax) ForeColor(whiteColor);
		string(monster[body - 10].stamina);
		MoveTo(173, 390);
#ifdef REALMZ_UNIFIED_BUILD
		if (monster[body - 10].spellpoints < monster[body - 10].maxspellpoints) ForeColor(whiteColor);
#else
		if (monster[body - 10].spellpoints < monster[body - 10].spellpointsmax) ForeColor(whiteColor);
#endif
		else ForeColor(yellowColor);
		string(monster[body - 10].spellpoints);
	}

	ForeColor(yellowColor);
	iconrect.top = 397;
	iconrect.left = 7;
	iconrect.right = iconrect.left + 32;
	iconrect.bottom = iconrect.top + 32;

	MoveTo(115, 408);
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
		MoveTo(120, 428);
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
		MoveTo(120, 428);
		DrawString((StringPtr)gotword);
	}

	MoveTo(73, 449);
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
			MoveTo(120, 449);
			DrawString(tempstr);
			return;
		}
	}
}
