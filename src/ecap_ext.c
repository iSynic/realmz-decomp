/*
 * Realmz 8.0.7 -- ecap_ext.c (CODE 15 / Slot 6)
 * Extracted self-contained ECAP opcode handlers to keep CODE 7 (newland) well under 32 KB.
 */

void ecap_op7_replace(short i)
{
	DoorRec saved_door;
	FILE *fp;
	short r;
	char save_dung;

	loadextracode(i);
	saved_door = curdoor;
	if (extracode[0] == -1) {
		loaddoor2(extracode[2]);
		if ((fp = fopen(":Data Files:CE", "r+b")) == NULL) scratch(853);
		fseek(fp, (long)extracode[1] * 0x1AAL, 0);
		fread(&enc1, 0x6A, 1, fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapEnc1Rec(&enc1);
#endif
		for (r = 0; r < 8; r++) {
			enc1.op[extracode[4]][r] = (char)curdoor.op[r];
			enc1.val[extracode[4]][r] = curdoor.val[r];
		}
		fseek(fp, (long)extracode[1] * 0x1AAL, 0);
#ifdef REALMZ_SDL_BUILD
		BE_SwapEnc1Rec(&enc1);
		fwrite(&enc1, 0x6A, 1, fp);
		BE_SwapEnc1Rec(&enc1);
#else
		fwrite(&enc1, 0x6A, 1, fp);
#endif
		fclose(fp);
	} else if (extracode[0] == -2) {
		loaddoor2(extracode[2]);
		if ((fp = fopen(":Data Files:CE2", "r+b")) == NULL) scratch(125);
		fseek(fp, (long)extracode[1] * 0x208L, 0);
		fread(&enc2, 0xA0, 1, fp);
#ifdef REALMZ_SDL_BUILD
		BE_SwapEnc2Rec(&enc2);
#endif
		for (r = 0; r < 8; r++) {
			enc2.op[extracode[4]][r] = (char)curdoor.op[r];
			enc2.val[extracode[4]][r] = curdoor.val[r];
		}
		fseek(fp, (long)extracode[1] * 0x208L, 0);
#ifdef REALMZ_SDL_BUILD
		BE_SwapEnc2Rec(&enc2);
		fwrite(&enc2, 0xA0, 1, fp);
		BE_SwapEnc2Rec(&enc2);
#else
		fwrite(&enc2, 0xA0, 1, fp);
#endif
		fclose(fp);
	} else {
		if (!indung) saveland(landlevel);
		else saveland(dunglevel);
		save_dung = indung;
		if (extracode[3]) indung = (char)(extracode[3] - 1);
		templong = extracode[0];
		loadland(templong, 0);
		loaddoor2(extracode[2]);
		for (r = 0; r < 8; r++) {
			doorlist[extracode[1]].op[r] = curdoor.op[r];
			doorlist[extracode[1]].val[r] = curdoor.val[r];
		}
		saveland(templong);
		indung = save_dung;
		if (!save_dung) loadland(landlevel, 0);
		else loadland(dunglevel, 0);
	}
	curdoor = saved_door;
}

void ecap_op36_store_equip(short i)
{
	short r, slot_idx;

	if (i && !save_block_88ec[1]) {
		ItemSlot *stor = (ItemSlot *)save_block_4442;
		save_block_88ec[1] = 1;
		pool();
		save_block_487a[0] = moneypool[0];
		save_block_487a[1] = moneypool[1];
		save_block_487a[2] = moneypool[2];
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
		memset(save_block_4442, 0, sizeof(save_block_4442));
		for (r = 0; r <= charnum; r++) {
			for (slot_idx = 0; slot_idx < c[r].numitems && slot_idx < 30; slot_idx++) {
				stor[r * 30 + slot_idx] = c[r].items[slot_idx];
			}
			while (c[r].numitems > 0) {
				if (c[r].items[0].equip)
					removeitem(r, 0, FALSE, TRUE);
				dropitem(r, c[r].items[0].id, 0, 0, TRUE);
			}
			for (slot_idx = 0; slot_idx < 30; slot_idx++) {
				c[r].items[slot_idx].id = 0;
				c[r].items[slot_idx].equip = 0;
				c[r].items[slot_idx].ident = 0;
				c[r].items[slot_idx].charge = 0;
			}
			c[r].numitems = 0;
		}
	} else if (!i && save_block_88ec[1]) {
		ItemSlot *stor = (ItemSlot *)save_block_4442;
		short displaced[180];
		short disp_cnt = 0;
		moneypool[0] += save_block_487a[0];
		moneypool[1] += save_block_487a[1];
		moneypool[2] += save_block_487a[2];
		share();
		save_block_487a[0] = save_block_487a[1] = save_block_487a[2] = 0;
		for (r = 0; r <= charnum; r++) {
			c[r].numitems = 0;
			for (slot_idx = 0; slot_idx < 30; slot_idx++) {
				if (stor[r * 30 + slot_idx].id) {
					if (c[r].items[slot_idx].id) {
						if (c[r].items[slot_idx].equip)
							removeitem(r, slot_idx, FALSE, TRUE);
						if (disp_cnt < 180)
							displaced[disp_cnt++] = c[r].items[slot_idx].id;
					}
					c[r].numitems++;
					c[r].items[slot_idx] = stor[r * 30 + slot_idx];
					if (c[r].items[slot_idx].equip)
						wear(r, slot_idx, 0);
					stor[r * 30 + slot_idx].id = 0;
					stor[r * 30 + slot_idx].equip = 0;
					stor[r * 30 + slot_idx].ident = 0;
					stor[r * 30 + slot_idx].charge = 0;
				}
			}
		}
		save_block_88ec[1] = 0;
		if (disp_cnt) {
			memset(save_block_4442, 0, sizeof(save_block_4442));
			for (r = 0; r < disp_cnt; r++)
				((short *)save_block_4442)[r] = displaced[r];
			flashmessage((char *)"\pHere is your recovered wealth and extra items.", 50, 50, 0, 6000);
			booty(10);
			memset(save_block_4442, 0, sizeof(save_block_4442));
			updatemain(FALSE, -1);
		}
	}
}

void ecap_op_misc(short op_val, short i)
{
	short r, slot_idx, temp_v, temp2_v, oldview;
	char save_dung, saved_x;
	FILE *fp;

	switch (op_val) {
		case 57:
			loadextracode(i);
			if (!indung) {
				temp_v = (short)landlevel;
				saveland(landlevel);
				loadland((long)extracode[2], 1);
				randlevel.landlook = (char)extracode[0];
				randlevel.tail_odd = (char)extracode[1];
				saveland((long)extracode[2]);
				landlevel = temp_v;
				loadland(landlevel, 1);
				centerpict();
			} else {
				temp_v = (short)dunglevel;
				saveland(dunglevel);
				indung = 0;
				loadland((long)extracode[2], 1);
				randlevel.tail_odd = (char)extracode[1];
				randlevel.landlook = (char)extracode[0];
				saveland((long)extracode[2]);
				indung = 1;
				dunglevel = temp_v;
				loadland(dunglevel, 0);
			}
			break;

		case 61:
			loadextracode(i);
			if (indung) {
				if (extracode[3]) {
					temp_v = randrange(1, extracode[1]);
					if (Rand(100) >= 50) temp_v = -temp_v;
					dungx += temp_v;
					temp_v = randrange(1, extracode[2]);
					if (Rand(100) >= 50) temp_v = -temp_v;
					dungy += temp_v;
				} else {
					dungx += extracode[1];
					dungy += extracode[2];
				}
			} else {
				if (extracode[3]) {
					temp_v = randrange(1, extracode[1]);
					if (Rand(100) >= 50) temp_v = -temp_v;
					partyx += temp_v;
					temp_v = randrange(1, extracode[2]);
					if (Rand(100) >= 50) temp_v = -temp_v;
					partyy += temp_v;
				} else {
					partyx += extracode[1];
					partyy += extracode[2];
				}
			}
			centerpict();
			if (indung) {
				curdoor.x = (char)dungx;
				curdoor.y = (char)dungy;
			} else {
				curdoor.x = (char)(lookx + partyx);
				curdoor.y = (char)(looky + partyy);
			}
			break;

		case 62:
			oldview = viewtype;
			movie(i, 129, 0);
			SetPort(look);
			ForeColor(blackColor);
			BackColor(whiteColor);
			viewtype = (char)oldview;
			if (indung && viewtype == 1) UpdateWindow(FALSE);
			updatemain(FALSE, -1);
			break;

		case 63:
			loadextracode(i);
			if (extracode[0] == 1) {
				if (extracode[1] != -1) ((short *)tyme)[7] = extracode[1];
				if (extracode[2] != -1) ((short *)tyme)[2] = extracode[2];
				if (extracode[3] != -1) ((short *)tyme)[1] = extracode[3];
			} else if (extracode[0] == 2) {
				((short *)tyme)[7] += extracode[1];
				((short *)tyme)[2] += extracode[2];
				while (((short *)tyme)[2] > 23) {
					((short *)tyme)[7]++;
					((short *)tyme)[2] -= 24;
				}
				((short *)tyme)[1] += extracode[3];
				while (((short *)tyme)[1] > 59) {
					((short *)tyme)[2]++;
					((short *)tyme)[1] -= 60;
				}
			}
			timeclick(0, 0);
			break;

		case 69:
			if (i) {
				loadextracode(i);
				nomagic_party_515 = (char)extracode[0];
				nomagic_mon_515 = (char)extracode[1];
				no_regen_515 = (char)extracode[2];
			}
			break;

		case 70:
			loadextracode(i);
			if (extracode[0] == 1) {
				if (!indung) {
					save_block_88ec[7] = (short)landlevel;
					save_block_88ec[4] = (short)(partyx + lookx);
					save_block_88ec[5] = (short)(partyy + looky);
				} else {
					save_block_88ec[7] = (short)dunglevel;
					save_block_88ec[4] = (short)dungx;
					save_block_88ec[5] = (short)dungy;
				}
				save_block_88ec[6] = (short)indung;
			} else if (extracode[0] == 2) {
				if (indung) saveland(dunglevel);
				else saveland(landlevel);
				if (save_block_88ec[6]) {
					indung = 1;
					dunglevel = save_block_88ec[7];
					dungx = save_block_88ec[4];
					dungy = save_block_88ec[5];
					loadland(dunglevel, 0);
				} else {
					indung = 0;
					landlevel = save_block_88ec[7];
					lookx = save_block_88ec[4] - 5;
					partyx = 5;
					looky = save_block_88ec[5] - 5;
					partyy = 5;
					loadland(landlevel, 1);
				}
				curdoor.level = (char)save_block_88ec[7];
				curdoor.x = (char)save_block_88ec[4];
				curdoor.y = (char)save_block_88ec[5];
				centerpict();
			}
			break;

		case 88:
			for (r = 0; r < heldover; ) {
				if (holdover[r].pict == i) {
					for (slot_idx = r; slot_idx < 19; slot_idx++) {
						holdover[slot_idx] = holdover[slot_idx + 1];
					}
					memset(&holdover[19], 0, sizeof(holdover[19]));
					heldover--;
				} else {
					r++;
				}
			}
			updatenpcmenu();
			break;

		case 89:
			if (heldover < 20) {
				getfilename("Data MD");
				if (monsterset) {
					NumToString((long)monsterset, tempstr);
					PtoCstr(tempstr);
					strcat(filename, (char *)tempstr);
				}
				if ((fp = fopen(filename, "rb")) == NULL) {
					if (monsterset) {
						monsterset = 0;
						warn(102);
						scratch(-4);
					} else {
						scratch(-5);
					}
				}
				fseek(fp, (long)i * 0xD2, 0);
				if (fread(&holdover[heldover], 0xD2, 1, fp) == 1) {
#ifdef REALMZ_SDL_BUILD
					BE_SwapMonsterRec(&holdover[heldover]);
#endif
				}
				fclose(fp);
				holdover[heldover].stamina = holdover[heldover].bonus;
				for (r = 0; r < (short)holdover[heldover].hd; r++) {
					holdover[heldover].stamina += Rand(8);
				}
				holdover[heldover].staminamax = holdover[heldover].stamina;
				holdover[heldover].traiter = 0;
				holdover[heldover].up = 0;
				holdover[heldover].lr = 0;
				holdover[heldover].maxspellpoints = holdover[heldover].spellpoints;
				holdover[heldover].magres += (char)(difficulty * 3);
				for (r = 0; r < 6; r++) {
					holdover[heldover].save[r] += (char)(difficulty * 7);
				}
				holdover[heldover].ac -= (char)(difficulty * 2);
				holdover[heldover].dx += (unsigned char)difficulty;
				holdover[heldover].staminamax = holdover[heldover].stamina;
				if (holdover[heldover].weapon < 0) {
					holdover[heldover].items[0] = holdover[heldover].weapon = combatsetup(holdover[heldover].weapon, 0, 0);
				}
				heldover++;
			} else {
				warn(108);
			}
			updatenpcmenu();
			break;

		case 92:
			loadextracode(i);
			save_dung = indung;
			if (!indung) saveland(landlevel);
			else saveland(dunglevel);
			templong = extracode[0];
			indung = (char)extracode[2];
			loadland(templong, 0);
			saved_x = (extracode[1] >= 0 && extracode[1] < 20) ? (char)extracode[1] : (char)-1;
			temp_v = extracode[3];
			temp2_v = extracode[4];
			loadextracode(i + 1);
			if (saved_x >= 0 && saved_x < 20) {
				((RandLevelFull *)&randlevel)->percent[saved_x] += temp_v;
				if (temp2_v == 0) {
					((RandLevelFull *)&randlevel)->randrect[saved_x].left = extracode[0];
					((RandLevelFull *)&randlevel)->randrect[saved_x].right = extracode[1];
					((RandLevelFull *)&randlevel)->randrect[saved_x].top = extracode[2];
					((RandLevelFull *)&randlevel)->randrect[saved_x].bottom = extracode[3];
				} else if (temp2_v == 1) {
					((RandLevelFull *)&randlevel)->randrect[saved_x].left += extracode[0];
					((RandLevelFull *)&randlevel)->randrect[saved_x].right += extracode[0];
					((RandLevelFull *)&randlevel)->randrect[saved_x].top += extracode[1];
					((RandLevelFull *)&randlevel)->randrect[saved_x].bottom += extracode[1];
				} else if (temp2_v == 2) {
					((RandLevelFull *)&randlevel)->randrect[saved_x].left += extracode[0];
					((RandLevelFull *)&randlevel)->randrect[saved_x].right += extracode[1];
					((RandLevelFull *)&randlevel)->randrect[saved_x].top += extracode[2];
					((RandLevelFull *)&randlevel)->randrect[saved_x].bottom += extracode[3];
				}
			}
			saveland(templong);
			indung = save_dung;
			if (!save_dung) loadland(landlevel, 0);
			else loadland(dunglevel, 0);
			break;

		case 102:
			for (r = 0; r <= charnum; r++) {
				if (track[r]) c[r].exp = 1;
				c[r].inbattle = 1;
			}
			totalexp = 1;
			nummon_w = 0;
			incombat_w = 0;
			booty(0);
			updatemain(0, needupdate - 1);
			break;

		case 108:
			loadextracode(i);
			for (r = 0; r <= charnum; r++) {
				if (track[r]) {
					switch (extracode[0]) {
						case 1:
							c[r].attackbonus += extracode[1];
							if (c[r].attackbonus < 0) c[r].attackbonus = 0;
							break;
						case 2:
							if (c[r].max_spells_round) {
								c[r].max_spells_round += extracode[1];
								if (c[r].max_spells_round < 1) c[r].max_spells_round = 1;
							}
							break;
						case 3:
							c[r].movementmax += extracode[1];
							if (c[r].movementmax < 3) c[r].movementmax = 3;
							break;
						case 4:
							c[r].damage += extracode[1];
							if (c[r].damage < 0) c[r].damage = 0;
							break;
						case 5:
							if (c[r].spellpointsmax) {
								c[r].spellpointsmax += extracode[1];
								if (c[r].spellpointsmax < 0) c[r].spellpointsmax = 0;
							}
							break;
						case 6:
							if (c[r].handtohand) {
								c[r].handtohand += extracode[1];
								if (c[r].handtohand < 1) c[r].handtohand = 1;
							}
							break;
						case 7:
							c[r].staminamax += extracode[1];
							if (c[r].staminamax < 2) c[r].staminamax = 2;
							break;
						case 8:
							c[r].ac += extracode[1];
							if (c[r].ac < 0) c[r].ac = 0;
							break;
						case 9:
							c[r].tohit += extracode[1];
							if (c[r].tohit < 2) c[r].tohit = 2;
							break;
						case 10:
							c[r].missile += extracode[1];
							if (c[r].missile < 2) c[r].missile = 2;
							break;
						case 11:
							c[r].magres += extracode[1];
							if (c[r].magres < 0) c[r].magres = 0;
							break;
						case 12:
							c[r].stat_s12 -= (long)extracode[1];
							break;
					}
				}
				updatechar(r, 3);
			}
			break;
	}
}

short ecap_op_combat(short op_val, short i, short flag2)
{
	short r, slot_idx, fumbleditem;
	short sx, sy, sr_lo, sr_hi, dx, dy;
	char cnt;
	Rect summon_bounds;
	FILE *fp;

	switch (op_val) {
		case 122:
			loadextracode(i);
			if (!incombat_w || spell_active_flag || !allowfumble || !disarm_ok || (q33[mon_turn_idx] >= 10)) return 0;
			if (extracode[1]) sound(extracode[1]);
			if (extracode[0]) {
				itemRect.left = 0;
				itemRect.right = 308 + gHOffset;
				itemRect.bottom = 460 + gVOffset;
				itemRect.top = 321 + gVOffset;
				SetPort(mainwin);
				pict(203, itemRect);
				textmsg(-1, extracode[0], 0, 0);
			}
			if ((q33[mon_turn_idx] > 8) || (q33[mon_turn_idx] < 0)) {
				if (!monster33[mon_target_idx].weapon) return 1;
				monster33[mon_target_idx].weapon = 0;
				sound(-10121);
				sound(-655);
				combatupdate2(mon_target_idx + 10);
				update_cond2(mon_target_idx, -46, mon_target_idx);
				return 0;
			}
			if (!c[active_target].armor[2]) return 1;
			for (slot_idx = 0; (slot_idx < c[active_target].numitems) && (slot_idx < 30); slot_idx++) {
				if (c[active_target].armor[2] == c[active_target].items[slot_idx].id) {
					if (numdropped_33 >= 20) break;
					fumbleditem = c[active_target].items[slot_idx].id;
					if (removeitem(active_target, slot_idx, 0, 0)) {
						sound(-10121);
						sound(-10123);
						dropped_items_33[numdropped_33++] = fumbleditem;
						dropitem(active_target, fumbleditem, slot_idx, 1, FALSE);
						c[active_target].weaponnum = 0;
						c[active_target].armor[2] = 0;
						combatupdate2(active_target);
						break;
					}
				}
			}
			if ((slot_idx >= c[active_target].numitems) || (slot_idx >= 30)) return 1;
			return 0;

		case 123:
			if (incombat_w) {
				loadextracode(i);
				for (r = 0; r < 5; r++) {
					if (extracode[r]) {
						for (slot_idx = 0; slot_idx < 100; slot_idx++) {
							if (monbattleid_8r1[slot_idx] == extracode[r]) {
								if (!summon_mode) {
									if (monster33[deathq_mon].traiter == monster33[slot_idx].traiter) {
										monster33[slot_idx].condition[0] = -1;
										monster33[slot_idx].surrenderpercent = 50;
									}
								} else {
									if (monster33[slot_idx].traiter == deathq[abs(flag2) - 1].traiter) {
										monster33[slot_idx].condition[0] = -1;
										monster33[slot_idx].surrenderpercent = 50;
									}
								}
							}
						}
					}
				}
			}
			return 0;

		case 124:
			if (!incombat_w) return 0;
			loadextracode(i);
			spellinfo[20] = 5;
			if (nummon_w > 99) return 0;
			summon_bounds.top = 7;
			summon_bounds.left = 7;
			summon_bounds.bottom = 83;
			summon_bounds.right = 83;
			getfilename("Data MD");
			if (monsterset) {
				NumToString((long)monsterset, tempstr);
				PtoCstr(tempstr);
				strcat(filename, (char *)tempstr);
			}
			if (extracode[2] < 0) extracode[2] = Rand(abs(extracode[2]));
			fp = fopen(filename, "rb");
			if (fp == NULL) return 0;
			for (r = 0; r < extracode[2]; r++) {
				if (nummon_w >= 100) break;
				fseek(fp, (long)extracode[1] * 0xD2, 0);
				if (fread(&monpick, 0xD2, 1, fp) == 1) {
#ifdef REALMZ_SDL_BUILD
					BE_SwapMonsterRec(&monpick);
#endif
				}
				sr_lo = -1;
				monpick.target = -1;
				sr_hi = 1;
				size = monpick.size;
				monpick.attacknum = 0;
				if (extracode[4] != 0) {
					buildmonster(extracode[4]);
				} else if (!summon_mode) {
					if (!summon_src) buildmonster(monster33[deathq_mon].traiter);
					else buildmonster(-1);
				} else {
					buildmonster(deathq[abs(flag2) - 1].traiter);
				}
				monster33[nummon_w] = monpick;
				monbattleid_8r1[nummon_w] = extracode[1];
				for (;;) {
					if (!summon_mode) {
						sx = monpos[deathq_mon][0];
						sy = monpos[deathq_mon][1];
					} else {
						sx = (short)(deathq[abs(flag2) - 1].x - fieldx);
						sy = (short)(deathq[abs(flag2) - 1].y - fieldy);
					}
					for (dy = sr_lo; dy < sr_hi; dy++) {
						for (dx = sr_lo; dx < sr_hi; dx++) {
							point.h = sx + (short)fieldx + dx;
							point.v = sy + (short)fieldy + dy;
							if (PtInRect(point, &summon_bounds)) {
								monpos[nummon_w][0] = (char)(sx + dx);
								monpos[nummon_w][1] = (char)(sy + dy);
								placemonster(monpos[nummon_w][0], monpos[nummon_w][1], nummon_w);
								if ((monster33[nummon_w].underneath[1][1] > 999 &&
								     (tiledef_515[monster33[nummon_w].underneath[1][1] - 1000].solid == 0 || monster33[nummon_w].size != 0) &&
								     tiledef_515[monster33[nummon_w].underneath[1][1] - 1000].solid != 2) &&
								    (((size != 1) && (size != 3)) || (monster33[nummon_w].underneath[1][0] > 999 && tiledef_515[monster33[nummon_w].underneath[1][0] - 1000].solid < 2)) &&
								    ((size != 3) || (monster33[nummon_w].underneath[0][0] > 999 && tiledef_515[monster33[nummon_w].underneath[0][0] - 1000].solid < 2)) &&
								    ((size < 2) || (monster33[nummon_w].underneath[0][1] > 999 && tiledef_515[monster33[nummon_w].underneath[0][1] - 1000].solid < 2))) {
									if (extracode[3]) sound(extracode[3]);
									update_cond2(nummon_w + 10, -12, nummon_w + 10);
									spelleffect(nummon_w + 10, 0);
									if (monster33[nummon_w].traiter) mon_alive_cnt++;
									for (cnt = 109; cnt > 0; cnt--) {
										if (q33[cnt] == -1) {
											q33[cnt] = (char)(nummon_w + 10);
											break;
										}
									}
									goto summoned_one;
								}
								bodyfield(nummon_w + 10);
							}
						}
					}
					sr_lo--;
					sr_hi++;
				}
summoned_one:
				nummon_w++;
			}
			fclose(fp);
			return 0;
	}
	return 0;
}
