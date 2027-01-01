/* Realmz 5.1.5 -- showitems-showspecial_seg12.c */

/****************************** showitemstats (CODE 9 + 0x62F2, 400B) ************************/
/* Updated in 5.1.5: resolves random/variant item via loaditem_515, shows "Armor +" */
void showitemstats(short ident)
{
	if ((!iteminfo33) || (!ident)) return;

	if (item.pad1a[3]) {
		loaditem_515(item.pad1a[3] + getselection(item.itemid));
	}

	MoveTo(iconrect33.left + 34, iconrect33.top + 30);
	ForeColor(blackColor);
	TextSize(10);
	TextMode(1);
	TextFont(3);

	if (item33.vssmall > 0)
	{
		ForeColor(redColor);
		DrawString("\pDamage ");
		string(item33.damage + 1);
		DrawString("\p to ");
		string(item33.vssmall + item33.damage);
		if (item33.heat + item33.cold + item33.electric +
			item33.vsundead + item33.vsdd + item33.vsevil)
			DrawString("\p + Special  ");
		else
			DrawString("\p  ");
	}

	if (item33.damage > 0)
	{
		if (!item33.vssmall)
		{
			ForeColor(redColor);
			DrawString("\pDamage +");
			string(item33.damage);
			DrawString("\p  ");
		}
		ForeColor(blackColor);
		DrawString("\pHit +");
		string(item33.damage * 5);
		DrawString("\p%");
		DrawString("\p   ");
	}
	else if (item33.vssmall)
	{
		DrawString("\p  ");
	}

	if (item33.ac > 0)
	{
		ForeColor(blueColor);
		DrawString("\pArmor +");
		string(item33.ac);
	}

	ForeColor(blackColor);
	TextFont(font);
	TextFace(0);
	TextSize(15);
	TextMode(0);
}
