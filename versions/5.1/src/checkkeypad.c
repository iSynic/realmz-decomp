/* Realmz 5.1.5 -- checkkeypad.c */

/****************************** checkkeypad (CODE 3 + 0x288E, 2264B) *************************/
/* Decode arrow/keypad movement keys, action shortcuts, seamless land wrap, and quick-cast hotkeys. */
char checkkeypad(short opt_mode)
{
	Boolean wrapped = FALSE;
	short nextland = -2;

	quickcast_flag = 0;
	quickslot_b = 0;
	deltax = deltay = 0;
	switch (key) {
		case 0x1231: quickslot_b = 1; break;
		case 0x1332: quickslot_b = 2; break;
		case 0x1433: quickslot_b = 3; break;
		case 0x1534: quickslot_b = 4; break;
		case 0x1735: quickslot_b = 5; break;
		case 0x1636: quickslot_b = 6; break;
		case 0x1a37: quickslot_b = 7; break;
		case 0x1c38: quickslot_b = 8; break;
		case 0x1939: quickslot_b = 9; break;
		case 0x1d30: quickslot_b = 10; break;
		case 0x7e1e: deltay = -1; break;
		case 0x5b38: deltay = -1; break;
		case 0x7d1f: deltay = 1; break;
		case 0x5432: deltay = 1; break;
		case 0x7b1c: deltax = -1; break;
		case 0x5634: deltax = -1; break;
		case 0x7c1d: deltax = 1; break;
		case 0x5836: deltax = 1; break;
		case 0x5937: deltax = -1; deltay = -1; break;
		case 0x5c39: deltax = 1; deltay = -1; break;
		case 0x5331: deltax = -1; deltay = 1; break;
		case 0x5533: deltax = 1; deltay = 1; break;
		case 0x240d:
			point.v = charselectnew * 51;
			theControl = charmainbut;
			key = 0;
			break;
	}
	if (!opt_mode) {
		if (!incombat_s) {
			switch (key) {
				case 0x0061:
					if (!inboat) theControl = btn_a3c0;
					break;
				case 0x0173:
					theControl = btn_a3e4;
					break;
				case 0x0468:
					theControl = btn_a3f0;
					break;
				case 0x0567:
					if (!inboat && (incamp || keypad_flag_a947)) theControl = btn_a3ac;
					break;
				case 0x0863:
					theControl = btn_a3cc;
					break;
				case 0x0e65:
					if (!inboat && !incamp && !keypad_flag_a947) theControl = btn_a3ac;
					break;
				case 0x0f72:
					if (inboat == 1) theControl = btn_a3ec;
					break;
				case 0x1174:
					if (charnum) theControl = btn_a3bc;
					break;
				case 0x2269:
					theControl = btn_a3d0;
					break;
				case 0x256c:
					if (!inspell_s && checkfortype(-1, 13, 1)) theControl = btn_a3e8;
					break;
				case 0x286b:
					if (!inspell_s && checkfortype(-1, 13, 1) && inboat && c[charselectnew].stamina > 0)
						theControl = btn_a3c0;
					break;
				case 0x2e6d:
					theControl = btn_a3c4;
					break;
			}
		}
		if (!incombat_s) {
			if (partyx + lookx + deltax < 0 || partyx + lookx + deltax > 89) {
				nextland = NEW_515_seg03_2748(landlevel);
				if (nextland == -2) deltax = deltay = 0;
				else wrapped = TRUE;
			}
			if (partyy + looky + deltay < 0 || partyy + looky + deltay > 89) {
				nextland = NEW_515_seg03_2748(landlevel);
				if (nextland == -2) deltax = deltay = 0;
				else wrapped = TRUE;
			}
			if (wrapped) {
				saveland(landlevel);
				landlevel = nextland;
				if (deltax) {
					if (partyx == 0) { lookx = 89; partyx = 9; }
					else if (partyx == 9) { lookx = 0; partyx = 0; }
				}
				if (deltay) {
					if (partyy == 0) { looky = 89; partyy = 9; }
					else if (partyy == 9) { looky = 0; partyy = 0; }
				}
				loadland(nextland, 1);
				centerpict();
				deltax = deltay = 0;
			}
		}
		if (deltax || deltay) theControl = movelook;
	} else if (!incombat_s && quickslot_b) {
		/* Added in 3.3: quick-cast spell hotkey handler */
		castcaste = quickspells[charselectnew][quickslot_b].caste;
		castlevel = quickspells[charselectnew][quickslot_b].level;
		castnum = quickspells[charselectnew][quickslot_b].num;
		powerlevel = quickspells[charselectnew][quickslot_b].power;
#ifdef REALMZ_UNIFIED_BUILD
		loadspell(castcaste, castlevel, castnum);
#else
		loadspell(castlevel);
#endif
		last_cast_flag_515 = 1;
		if (incombat_s) c[charup].stat_spellscast++;
		if (c[charselectnew].spellpoints < abs(spell_cost)) {
			SetPort(mainwin);
			BackPixPat(gBackPixPat);
			flag_5105 = 1;
#ifdef REALMZ_UNIFIED_BUILD
			textbox(1, 0, 0, 0, textrect);
#else
			textbox(1, 0);
#endif
			flag_5105 = 0;
			TextMode(srcOr);
			TextSize(18);
			ForeColor(yellowColor);
			MoveTo(30, 350);
			DrawString("\pNot Enough Spell Points");
			sound(-143);
		} else if (!spell_allow_camp || !powerlevel) {
			sound(-143);
		} else {
			c[charselectnew].spellpoints -= abs(spell_cost);
			last_spell[charselectnew][0] = castlevel;
			last_spell[charselectnew][1] = castnum;
			last_power[charselectnew] = powerlevel;
			quickcast_flag = 1;
			select[charselectnew] = 1;
			theControl = btn_a3e4;
		}
	}
	return quickcast_flag;
}
