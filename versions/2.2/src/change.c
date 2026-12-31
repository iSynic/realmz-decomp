/* Realmz 2.0.4 -- change.c */

/****************************** change (CODE 3 + 0x28EE, 1082B) ******************************/
/* Switch left/right character portraits and item scroll lists in the shop/trade window. */
#ifdef REALMZ_UNIFIED_BUILD
void change(play, mode)
short play;
short mode;
#else
void change(short play, short mode)
#endif
{
	Rect shade;

	chr.left = 17;
	chr.top = 402;
	chr.bottom = chr.top + 32;
	SetPort(gshop);
	updateport(cl, cr);
	characterl = c[cl];
	characterr = c[cr];
	RGBBackColor(&greycolor);
	if (mode) displaytag = 1;
	if (play) sound(141);

	if (theControl == rightarrow) {
		chr.left = 375;
		shop = 1;
		chr.right = chr.left + 32;
		theControl = shopitemsvert;
		if (!mode) {
			SetCtlMax(shopitemsvert, 0);
			SetCtlValue(shopitemsvert, 0);
			MoveTo(421, 447);
			DrawString("\p                                   ");
			MoveTo(423, 447);
			ForeColor(yellowColor);
			if (cr == -1) {
				SetCtlMax(shopitemsvert, 191);
				shade = (**rightcharacter).contrlRect;
				pict(0, shade);
				ploticon3(2005, chr);
				DrawString("\pShop Keeper");
			} else {
				CtoPstr(c[cr].name);
				DrawString((StringPtr)c[cr].name);
				PtoCstr((StringPtr)c[cr].name);
				pict(0, (**shopctl_f17e).contrlRect);
			}
		}
		if (cr > -1) {
			shop = 0;
			shade = (**rightcharacter).contrlRect;
			pict(0, shade);
			plotportrait(characterr.portrait, chr, characterr.caste);
			if (characterr.stamina < 1) ploticon3(2019, shade);
			if (characterr.stamina < -9) ploticon3(2015, chr);
			if (characterr.numitems > 9) SetCtlMax(shopitemsvert, characterr.numitems - 9);
		}
		Display(mode);
	} else {
		chr.right = chr.left + 32;
		shade = (**leftcharacter).contrlRect;
		pict(0, shade);
		plotportrait(characterl.portrait, chr, characterl.caste);
		if (characterl.stamina < 1) ploticon3(2019, shade);
		if (characterl.stamina < -9) ploticon3(2015, chr);
		if (!mode) {
			SetCtlValue(charitemsvert, 0);
			SetCtlMax(charitemsvert, 0);
		}
	}

	if (!first_s || theControl == leftarrow) {
		if (characterl.numitems > 9) SetCtlMax(charitemsvert, characterl.numitems - 9);
		theControl = charitemsvert;
		first_s = 1;
		skip = 1;
		TextSize(16);
		ForeColor(yellowColor);
		MoveTo(71, 447);
		DrawString("\p                                   ");
		MoveTo(73, 447);
		CtoPstr(characterl.name);
		DrawString((StringPtr)characterl.name);
		PtoCstr((StringPtr)characterl.name);
		Display(0);
		skip = 0;
		theControl = 0L;
	}
}
