/* Realmz 6.1.2 -- checkkeypad.c */

/****************************** checklayout (0xA003145C, 328B) ******************************/
/* Checks scenario Layout grid (8x16 shorts) for adjacent land level when crossing map edge. */
short checklayout(long currentlevel)
{
	FILE *fp;
	short checkforlevel = -1;
	short levelx, levely;

	if (currentlevel) checkforlevel = (short)currentlevel;
	getfilename("Layout");
	if ((fp = fopen(filename, "rb")) == NULL) return -2;
	fread(mapgrid_515, 256, 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapShorts(mapgrid_515, 128);
#endif

	for (levely = 0; levely < 8; levely++) {
		for (levelx = 0; levelx < 16; levelx++) {
			if (mapgrid_515[levely][levelx] == checkforlevel) goto gotcurrent;
		}
	}
	return -2;
gotcurrent:
	if (deltax) {
		if (partyx + lookx + deltax < 0) levelx--;
		if (partyx + lookx + deltax > 89) levelx++;
	}
	if (deltay) {
		if (partyy + looky + deltay < 0) levely--;
		if (partyy + looky + deltay > 89) levely++;
	}
	if ((levelx < 0) || (levely < 0) || (levelx > 15) || (levely > 7)) return -2;
	if ((!mapgrid_515[levely][levelx]) || (mapgrid_515[levely][levelx] == checkforlevel)) return -2;
	if (mapgrid_515[levely][levelx] == -1) return 0;
	return mapgrid_515[levely][levelx];
}

/****************************** checkkeypad (0xA00315B2, 2376B) *************************/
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
					if (!incamp) theControl = btn_a3c0;
					break;
				case 0x0173:
					theControl = btn_a3e4;
					break;
				case 0x0468:
					theControl = btn_a3f0;
					break;
				case 0x0567:
					if (!incamp && (logloaded || templeavail)) theControl = btn_a3ac;
					break;
				case 0x0863:
					theControl = btn_a3cc;
					break;
				case 0x0e65:
					if (!incamp && !logloaded && !templeavail) theControl = btn_a3ac;
					break;
				case 0x0f72:
					if (incamp == 1) theControl = btn_a3ec;
					break;
				case 0x1174:
					if (charnum) theControl = btn_a3bc;
					break;
				case 0x2269:
					theControl = btn_a3d0;
					break;
				case 0x256c:
					if (!inspell_s && checkfortype(charselectnew, 13, 1)) theControl = btn_a3e8;
					break;
				case 0x286b:
					if (!inspell_s && checkfortype(charselectnew, 13, 1) && incamp && c[charselectnew].stamina > 0)
						theControl = btn_a3c0;
					break;
				case 0x2e6d:
					theControl = btn_a3c4;
					break;
			}
		}
		if (!incombat_s) {
			if (partyx + lookx + deltax < 0 || partyx + lookx + deltax > 89) {
				nextland = checklayout(landlevel);
				if (nextland == -2) deltax = deltay = 0;
				else wrapped = TRUE;
			}
			if (partyy + looky + deltay < 0 || partyy + looky + deltay > 89) {
				nextland = checklayout(landlevel);
				if (nextland == -2) deltax = deltay = 0;
				else wrapped = TRUE;
			}
			if (wrapped) {
				saveland(landlevel);
				landlevel = nextland;
				if (deltax) {
					if (partyx + lookx + deltax < 0) {
						partyx = screensize ? 75 : 80;
						lookx = screensize ? 14 : 9;
					} else if (partyx + lookx + deltax > 89) {
						partyx = 0;
						lookx = 0;
					}
				}
				if (deltay) {
					if (partyy + looky + deltay < 0) {
						partyy = screensize ? 77 : 80;
						looky = screensize ? 12 : 9;
					} else if (partyy + looky + deltay > 89) {
						partyy = 0;
						looky = 0;
					}
				}
				loadland(nextland, 1);
				centerpict();
				deltax = deltay = 0;
			}
		}
		if (deltax || deltay) theControl = movelook;
	} else if (!incombat_s && quickslot_b) {
		/* Added in 3.3: quick-cast spell hotkey handler */
		castcaste = quickspells[charselectnew][quickslot_b - 1].caste;
		castlevel = quickspells[charselectnew][quickslot_b - 1].level;
		castnum = quickspells[charselectnew][quickslot_b - 1].num;
		powerlevel = quickspells[charselectnew][quickslot_b - 1].power;
		loadspell(castcaste, castlevel, castnum);
		memoryspell = TRUE;
		last_cast_flag_515 = 1;
		if (incombat_s) c[charup].stat_spellscast++;
		if (BitAnd(gTheEvent.modifiers, cmdKey)) {
			if (c[charselectnew].spellpoints <= abs(spell_cost * powerlevel)) {
				SetPort(mainwin);
				BackPixPat(gBackPixPat);
				inbooty = 1;
				textbox(3, 1, 0, 0, textrect);
				inbooty = 0;
				TextMode(srcOr);
				TextSize(20);
				ForeColor(yellowColor);
				MoveTo(30, 350 + gVOffset);
				DrawString("\pNot Enough Spell Points.");
				sound(-143);
			} else if (!spell_allow_camp || !powerlevel) {
				sound(143);
			} else {
				c[charselectnew].spellpoints -= abs(spell_cost * powerlevel);
				lastspell[charselectnew][0] = castlevel;
				lastspell[charselectnew][1] = castnum;
				lastpower[charselectnew] = powerlevel;
				quickcast_flag = 1;
				select[charselectnew] = 1;
				theControl = btn_a3e4;
			}
		} else {
			SetPort(mainwin);
			inbooty = 1;
			textbox(3, 1, 0, 0, textrect);
			inbooty = 0;
			TextSize(20);
			TextMode(srcOr);
			BackPixPat(gBackPixPat);
			ForeColor(yellowColor);
			MoveTo(30, 350 + gVOffset);
			GetIndString(tempstr, 1000 * (castcaste + 1) + castlevel, castnum + 1);
			if (powerlevel) {
				DrawString(tempstr);
				DrawString("\p  X ");
				NumToString(powerlevel, tempstr);
				DrawString(tempstr);
			} else {
				DrawString("\pUndefined Spell");
				sound(-143);
				inbooty = 1;
				textbox(3, 1, 0, 0, textrect);
				inbooty = 0;
			}
		}
	}
	return quickcast_flag;
}
