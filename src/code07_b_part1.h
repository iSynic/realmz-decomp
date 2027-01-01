/*
 * Realmz 3.3 -- CODE 7 Part B switch cases 1..56, 60, -14 (included inside newland).
 */

			case 1:
				if (mode == -1) {
					itemRect.left = 0;
					itemRect.right = 308 + gHOffset;
					itemRect.bottom = 460 + gVOffset;
					itemRect.top = 321 + gVOffset;
					SetPort(mainwin);
					pict(203, itemRect);
				}
				textmsg(-1, i, 0, 0);
				break;

			case 2:
				for (r = 0; r < 8; r++) {
					save_op[r] = curdoor.op[r];
					save_val[r] = curdoor.val[r];
				}
				save_idx = idx;
				loadextracode(i);
				if (extracode[2]) sound(extracode[2]);
				if (extracode[3]) textmsg(-1, extracode[3], 0, 0);
				if (!extracode[1]) mon_group = extracode[0];
				else mon_group = randrange(extracode[0], extracode[1]);
#ifdef REALMZ_UNIFIED_BUILD
				combat(0, 0);
#else
				combatsetup(0, 0);
#endif
				if (party_fled) return 0;
				booty(extracode[4]);
				for (r = 0; r <= charnum; r++) c[idx].inbattle = 1;
				lastpix = -1;
				if (!indung) loadland(landlevel, 1);
				else loadland(dunglevel, 1);
				idx = save_idx;
				needupdate = 0;
				for (r = 0; r < 8; r++) {
					curdoor.op[r] = save_op[r];
					curdoor.val[r] = save_val[r];
				}
				updatemain(0, 0);
				break;

			case 3:
				loadextracode(i);
				reply = question2(extracode[3], extracode[4]);
				SetPort(mainwin);
				EraseRect(&textrect);
				if ((reply && !extracode[0]) || (!reply && extracode[0])) {
					if (!extracode[1]) {
						if (!indung) moveparty(-1);
						return 1;
					}
					if (extracode[1] == 1) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[2]);
						goto run_ops;
					} else if (extracode[1] == 2) {
						for (idx = 0; idx < 8; idx++) {
							curdoor.op[idx] = enc1.op[extracode[2]][idx];
							curdoor.val[idx] = enc1.val[extracode[2]][idx];
						}
						goto run_ops;
					} else if (extracode[1] == 3) {
						for (idx = 0; idx < 8; idx++) {
							curdoor.op[idx] = enc2.op[extracode[2]][idx];
							curdoor.val[idx] = enc2.val[extracode[2]][idx];
						}
						goto run_ops;
					} else if (extracode[1] == 4) {
						idx = 9;
					}
				}
				break;

			case 4:
				saved_door = saved_door_orig = curdoor;
do_enc1:
				cur_enc_id = i;
				if ((fp = fopen(":Data Files:CE", "rb")) == NULL) scratch(124);
				fseek(fp, (long)i * 0x1AA, 0);
				fread(&enc1, 0x6A, 1, fp);
#ifdef REALMZ_SDL_BUILD
				BE_SwapEnc1Rec(&enc1);
#endif
				for (idx = 0; idx < 4; idx++) {
					GetIndString((StringPtr)str_buf[idx], 3, 1);
					fread(str_buf[idx], 0x50, 1, fp);
				}
				fclose(fp);
				enc_left = enc1.maxchoice;
				enc1_id = i;
do_enc1_loop:
				sound(20005);
				enc_mode = 1;
do_enc1_dialog:
				if (enc1.opt[0] == -4) reply = 4;
				else reply = enc1_dialog(enc1_id, 0);
				SetPort(mainwin);
				EraseRect(&textrect);
				if (!reply) {
					enc_mode = 0;
					centerpict();
					save_0b38(cur_enc_id, 1);
					if (!mode) {
						curdoor = saved_door_orig;
						doorlist[curdoor_idx] = curdoor;
					}
					return 1;
				}
				saved_door = curdoor;
				saved_idx = idx;
				for (idx = 0; idx < 8; idx++) {
					curdoor.op[idx] = enc1.op[reply - 1][idx];
					curdoor.val[idx] = enc1.val[reply - 1][idx];
				}
				enc_mode = 1;
				goto run_ops;

			case 5:
do_enc2_save:
				in_enc2 = 1;
				saved_door = saved_door_orig = curdoor;
do_enc2:
				cur_enc_id = i;
				if ((fp = fopen(":Data Files:CE2", "rb")) == NULL) scratch(125);
				fseek(fp, (long)i * 0x208, 0);
				fread(&enc2, 0xA0, 1, fp);
#ifdef REALMZ_SDL_BUILD
				BE_SwapEnc2Rec(&enc2);
#endif
				for (idx = 0; idx < 9; idx++) {
					GetIndString((StringPtr)str_buf[idx], 3, 1);
					fread(str_buf[idx], 0x28, 1, fp);
				}
				fclose(fp);
				enc_left = enc2.maxchoice;
				enc2_id = i;
do_enc2_loop:
				enc_mode = 2;
				reply = enc2_dialog();
				updatepictbox(0, 5, 0);
				SetPort(mainwin);
				EraseRect(&textrect);
				if (reply == -1) return -1;
				if (!reply) {
					enc_mode = 0;
					if (!mode) {
						curdoor = saved_door_orig;
						doorlist[curdoor_idx] = curdoor;
					}
					save_0b38(cur_enc_id, 2);
					if (!indung && !no_moveback) moveparty(-1);
					return 1;
				}
				saved_idx = idx;
				enc_mode = 2;
				if ((reply == 4) && (enc_left == 1) && (enc2.maxchoice > 1)) reply = 3;
				for (idx = 0; idx < 8; idx++) {
					curdoor.op[idx] = enc2.op[reply - 1][idx];
					curdoor.val[idx] = enc2.val[reply - 1][idx];
				}
				goto run_ops;

			case 6:
				currentlog = (char)i;
				loadlog(0);
				break;

			case 7:
				loadextracode(i);
				saved_door = curdoor;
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
				curdoor = saved_door;
				break;

			case 8:
				for (idx = 0; idx < 8; idx++) {
					curdoor.op[idx] = doorlist[i].op[idx];
					curdoor.val[idx] = doorlist[i].val[idx];
				}
				goto check_pct;

			case 9:
				sound(i);
				break;

			case 10:
				getfilename("Data TD");
				if ((fp = fopen(filename, "rb")) == NULL) scratch(126);
				fseek(fp, (long)i * 0x30, 0);
				fread(treasure_data, 0x30, 1, fp);
				fclose(fp);
#ifdef REALMZ_SDL_BUILD
				BE_SwapTreasureRec(treasure_data);
#endif
				incombat_w = 0;
				nummon_w = 0;
				booty(1);
				updatemain(0, needupdate - 1);
				break;

			case 11:
				for (r = 0; r <= charnum; r++) c[idx].inbattle = 1;
				gold_bonus = i;
				incombat_w = 0;
				nummon_w = 0;
				booty(0);
				updatemain(0, needupdate - 1);
				break;

			case 12:
				loadextracode(i);
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				save_dung = indung;
				templong = extracode[0];
				indung = (char)extracode[4];
				loadland(templong, 0);
				if (!indung) field[extracode[1]][extracode[2]] = extracode[3];
				else field[extracode[2]][extracode[1]] = extracode[3];
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				centerpict();
				break;

			case 13:
				loadextracode(i);
				saved_door = curdoor;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				save_dung = indung;
				templong = extracode[0];
				if (extracode[3] < 0) indung = 1;
				else if (extracode[3] > 0) indung = 0;
				loadland(templong, 0);
				/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
				 * Realmz Castle #323: Allow Code 13 to target AP 0 when no range is set,
				 * iterate dungeon ranges over abs(start)..abs(end) within [0, 99] without
				 * writing negative indices before doorlist[], and preserve non-negative
				 * APs reached by the original signed loop (e.g. AP 0 from -12..0).
				 */
				if (extracode[1] || (!extracode[3] && !extracode[4])) {
					if (extracode[1] >= 0 && extracode[1] < 100)
						doorlist[extracode[1]].pct = (char)extracode[2];
				}
				if (extracode[3]) {
					short rstart = (short)abs(extracode[3]);
					short rend = (short)abs(extracode[4]);
					for (i = rstart; i <= rend && i < 100; i++)
						doorlist[i].pct = (char)extracode[2];
					if (extracode[3] < 0) {
						for (i = 0; i <= extracode[4] && i < 100; i++)
							doorlist[i].pct = (char)extracode[2];
					}
				}
				/* *** END CHANGES *** */
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				curdoor = saved_door;
				break;

			case 14:
				sub_flag = (i < 0);
				pickchar(abs(i) - 1, 0, sub_flag);
				break;

			case -14:
				sub_flag = (i < 0);
				pickchar(abs(i) - 1, 0, sub_flag);
				for (r = 0; r <= charnum; r++) {
					if (!track[r]) track[r] = 1;
					else track[r] = 0;
				}
				break;

			case 15:
				loadextracode(i);
				dam_type = 15;
				for (r = 0; r <= charnum; r++) {
					if (track[r]) {
						if (extracode[3]) sound(extracode[3]);
						takedamage(r, randrange(extracode[1], extracode[2]) * extracode[0], 1);
					}
				}
				if (extracode[4]) textmsg(-1, abs(extracode[4]), 0, 0);
				break;

			case 16:
				loadextracode(i);
				dam_type = 15;
				for (r = 0; r <= charnum; r++) {
					if (extracode[3]) sound(extracode[3]);
					takedamage(r, randrange(extracode[1], extracode[2]) * extracode[0], 1);
				}
				if (extracode[4]) textmsg(-1, abs(extracode[4]), 0, 0);
				break;

			case 17:
				loadextracode(i);
#ifdef REALMZ_UNIFIED_BUILD
				loadspell2(extracode[0]);
#else
				loadspell(extracode[0]);
#endif
				powerlevel = (char)extracode[1];
				spell_bonus += (char)extracode[2];
				if (extracode[3]) spell_flag = 3;
				if (mode == -1) {
					if (flag2 < 2) {
						spellx = (char)combat_slot[abs(flag2) - 1].x;
						spelly = (char)combat_slot[abs(flag2) - 1].y;
					} else {
						spellx = (char)fieldx + pos[flag2][0];
						spelly = (char)fieldy + pos[flag2][1];
					}
					resolvespell_combat(-1, 0, 0);
				} else {
					spell_active_flag = 1;
					resolvespell();
					spell_active_flag = 0;
				}
				break;

			case 18:
				loadextracode(i);
				for (r = 0; r < 110; r++) track[r] = 0;
				for (r = 0; r <= charnum; r++) track[r] = 1;
#ifdef REALMZ_UNIFIED_BUILD
				loadspell2(extracode[0]);
#else
				loadspell(extracode[0]);
#endif
				powerlevel = (char)extracode[1];
				spell_bonus += (char)extracode[2];
				if (extracode[3]) spell_flag = 3;
				resolvespell();
				break;

			case 19:
				loadextracode(i);
				textmsg(-1, randrange(extracode[0], extracode[1]), 0, 0);
				break;

			case 20:
				loadextracode(i);
do_teleport:
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				if (!indung) {
					landlevel = extracode[0];
					partyx = extracode[1];
					partyy = extracode[2];
					lookx = looky = 0;
					curdoor.level = (char)extracode[0];
					loadland(landlevel, 1);
				} else {
					dunglevel = extracode[0];
					dungx = extracode[1];
					dungy = extracode[2];
					curdoor.level = (char)extracode[0];
					loadland(dunglevel, 0);
				}
				px = extracode[1];
				py = extracode[2];
				curdoor.x = (char)px;
				curdoor.y = (char)py;
				centerpict();
				if (extracode[3]) sound(extracode[3]);
				if (extracode[4]) textmsg(-1, extracode[4], 0, 0);
				if (opcode != 45) {
					curdoor.level = (char)landlevel;
					moved_flag = 1;
					if (abs(field[px][py]) > 999) goto find_door;
				}
				break;

			case 21:
				loadextracode(i);
				if (checkforitem(extracode[0], -1, 0)) {
					if (extracode[1] == 0) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[3]);
						goto run_ops;
					} else if (extracode[1] == 1) {
						i = extracode[3];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc1;
					} else if (extracode[1] == 2) {
						i = extracode[3];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc2;
					}
				} else if (!extracode[2]) {
					if (extracode[1] == 0) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[4]);
						goto run_ops;
					} else if (extracode[1] == 1) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc1;
					} else if (extracode[1] == 2) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc2;
					}
				}
				break;

			case 22:
				loadextracode(i);
				cnt = 0;
				for (r = 0; r <= charnum; r++) {
					for (slot_idx = 0; slot_idx < c[r].numitems; slot_idx++) {
						if ((c[r].items[slot_idx].id == extracode[0]) && (cnt < extracode[1])) {
							cnt++;
							if (extracode[2] == 1) {
								dropitem(r, c[r].items[slot_idx].id, slot_idx, 1);
							} else if (extracode[2] == 2) {
								c[r].items[slot_idx].charge += extracode[3];
							} else if (extracode[2] == 3) {
								loaditem(extracode[4]);
								sub_flag = 0;
								if (c[r].items[slot_idx].equip) {
									sub_flag = 1;
									removeitem(r, slot_idx, 1, 0);
								}
								c[r].items[slot_idx].id = extracode[4];
								c[r].items[slot_idx].charge = item.pad1a[2];
								c[r].items[slot_idx].ident = 0;
								if (sub_flag) wear(r, slot_idx, 0);
							}
						}
					}
				}
				reply = 0;
				break;

			case 23:
				loadextracode(i);
				save_dung = indung;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				templong = extracode[0];
				indung = 0;
				loadland(templong, 0);
				saved_x = (char)extracode[1];
				rand_tiles[saved_x] = extracode[2];
				rand_xy[saved_x][0] = extracode[3];
				rand_xy[saved_x][1] = extracode[4];
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				break;

			case 24:
				enc_mode = 0;
				goto finish_enc;

			case 25:
				stackindex = 0;
				ap_stack_flag = 0;
				keep_pos = 1;
				enc_mode = 0;
				saved_y = (char)py;
				saved_x = (char)px;
				break;

			case 26:
				flashmessage((char *)"\pClick Mouse", 100, 350, 0, 30005);
				break;

			case 27:
				pic_handle = GetPicture(i);
				SetPort(look);
				RGBBackColor(&greycolor);
				EraseRect(&backrect);
				BackColor(blackColor);
				itemRect.right = (**pic_handle).picFrame.right;
				itemRect.bottom = (**pic_handle).picFrame.bottom;
				if (itemRect.bottom < 320 + gVOffset || itemRect.right < 320 + gHOffset) {
					itemRect.left = (320 + gHOffset - itemRect.right) / 2;
					itemRect.top = (320 + gVOffset - itemRect.bottom) / 2;
					itemRect.right += itemRect.left;
					itemRect.bottom += itemRect.top;
				}
				EraseRect(&box);
				DrawPicture(pic_handle, &itemRect);
				break;

			case 28:
				centerpict();
				break;

			case 29:
				map_known[abs(i)] = 1;
				CheckItem(maps_menu, abs(i) + 4, TRUE);
				setspellsmenu();
				if (i > -1)
					flashmessage((char *)"\pYou gain a map, to view the map use Maps/Notes in the Menu.", 355, 30, 0, 30005);
				else
					showmap(abs(i));
				break;

			case 30:
				loadextracode(i);
				if (extracode[2] == 1) {
					for (cnt = 0; cnt <= charnum; cnt++) track[cnt] = 1;
				}
				if (extracode[2] == 2) {
					for (cnt = 0; cnt <= charnum; cnt++) {
						if (c[cnt].stamina > 0) track[cnt] = 1;
					}
				}
				for (cnt = 0; cnt <= charnum; cnt++) {
					if (track[cnt]) {
						if (Rand(100) > extracode[1] + c[idx].spec[abs(extracode[0])])
							track[cnt] = 0;
					}
				}
				if (extracode[0] < 0) {
					for (cnt = 0; cnt <= charnum; cnt++) {
						if (!track[cnt]) track[cnt] = 1;
						else track[cnt] = 0;
					}
				}
				break;

			case 31:
				pickchar(0, 0, sub_flag);
				loadextracode(i);
				if (Rand(100) > extracode[1] + c[track[0]].spec[extracode[0]]) {
					if (ap_stack_flag) pushonstack(curdoor, idx);
					loaddoor2(extracode[4]);
				} else {
					if (ap_stack_flag) pushonstack(curdoor, idx);
					loaddoor2(extracode[3]);
				}
				idx = -1;
				break;

			case 32:
				templeavail = 1;
				temple_id = i;
				sound(10105);
				updatecontrols();
				break;

			case 33:
				loadextracode(i);
				if (extracode[0] > 0) reply = checkforsecret(extracode[0], 0);
				else reply = checkforsecret(abs(extracode[0]), 1);
				if (!reply && extracode[1] == -1) idx = 6;
				goto check_branch;

			case 34:
				curdoor = saved_door_orig;
				enc_mode = 0;
				goto finish_done;

			case 35:
				enc1.opt[i] = 0;
				save_0b38(cur_enc_id, 1);
				saved_door = curdoor = saved_door_orig;
				goto do_enc1_dialog;

			case 37:
				loadextracode(i);
				gCurCtrl = 0L;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				if (!extracode[0]) {
					dunglevel = extracode[1];
					loadland(dunglevel, 1);
					dung_dir = abs(extracode[4]);
					if (extracode[4] < 0) dung_light = 1;
					dung_torch = (extracode[4] >= 0);
					threed(dunglevel, extracode[2], extracode[3], dung_dir);
					return 1;
				}
				lookx = looky = 0;
				indung = 0;
				landlevel = extracode[1];
				loadland(landlevel, 1);
				partyx = extracode[2];
				partyy = extracode[3];
				SelectWindow(look);
				SetPort(look);
				centerpict();
				in();
				return 1;

			case 38:
				loadextracode(i);
				reply = (char)checkforitem(extracode[0], -1, 0);
check_branch:
				if ((extracode[1] == 2) || ((extracode[1] == 1) && reply) || ((!extracode[1]) && !reply)) {
do_branch:
					if (extracode[2] == -1) {
						idx = 7;
						goto run_one_op;
					} else if (extracode[2] == 1) {
						for (idx = 0; idx < 8; idx++) {
							curdoor.op[idx] = enc1.op[extracode[3]][idx];
							curdoor.val[idx] = enc1.val[extracode[3]][idx];
						}
						idx = extracode[4] - 1;
					} else if (extracode[2] == 2) {
						for (idx = 0; idx < 8; idx++) {
							curdoor.op[idx] = enc2.op[extracode[3]][idx];
							curdoor.val[idx] = enc2.val[extracode[3]][idx];
						}
						idx = extracode[4] - 1;
					} else if (extracode[2] == 0) {
						i = extracode[3];
						goto do_load_door;
					}
				}
				break;

			case 39:
do_load_door:
				loaddoor2(i);
				goto run_ops;

			case 40:
				loadextracode(i);
				reply = (char)extracode[0];
				cnt = (char)partycondition[extracode[3]];
				if (((reply == 1) && !cnt) || ((!reply) && cnt)) {
					if (extracode[1] == 1) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[2]);
						goto run_ops;
					} else if (extracode[1] == 2) {
						i = extracode[2];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc1;
					} else if (extracode[1] == 3) {
						i = extracode[2];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc2_save;
					}
					idx = 8;
				}
				break;

			case 41:
				loadextracode(i);
				if ((fp = fopen(":Data Files:CE", "r+b")) == NULL) scratch(127);
				fseek(fp, (long)extracode[0] * 0x1AA, 0);
				fread(ce_buf, 0x6A, 1, fp);
				ce_buf[0x5F + extracode[1]] = 0;
				fseek(fp, (long)extracode[0] * 0x1AA, 0);
				fwrite(ce_buf, 0x6A, 1, fp);
				fclose(fp);
				break;

			case 42:
				loadextracode(i);
				if (Rand(100) <= extracode[0]) {
					if (extracode[1] == -2) idx = 99;
					if (extracode[1] == 2) goto finish_enc;
					if (extracode[1] == 1) goto do_branch;
				}
				break;

			case 43:
				loadextracode(i);
				for (r = 0; r <= charnum; r++) {
					if (c[r].condition[extracode[1]] > 0) c[r].condition[extracode[1]] = 0;
					apply_cond = 0;
					if (extracode[0] == 0) apply_cond = 1;
					else if (extracode[0] == 1) {
						if (track[r]) apply_cond = 1;
					} else if (extracode[0] == 2) {
						if (c[r].stamina > -10) apply_cond = 1;
					}
					if (apply_cond) {
						if (c[r].condition[extracode[1]] > 0) c[r].condition[extracode[1]] = 0;
						c[r].condition[extracode[1]] += (char)extracode[2];
						sound(extracode[3]);
						update_cond1(r);
						update_cond2(r, extracode[1] + 1, 0);
					}
				}
				break;

			case 44:
				for (r = 0; r < 8; r++) {
					enc2.val[i - 1][r] = 0;
					enc2.op[i - 1][r] = 0;
				}
				break;

			case 45:
				loadextracode(i);
				goto do_teleport;

			case 46:
				loadextracode(i);
				quest_val = quest_flag[extracode[0]];
				if ((extracode[1] == 2) || ((extracode[1] == 1) && quest_val) || ((!extracode[1]) && !quest_val))
					goto do_branch;
				break;

			case 47:
				if (i > 0) quest_flag[i] = 1;
				else quest_flag[abs(i)] = 0;
				break;

			case 48:
				loadextracode(i);
				if (extracode[2]) sound(extracode[2]);
				if (extracode[3]) textmsg(-1, extracode[3], 0, 0);
				mon_group = randrange(extracode[0], extracode[1]);
				saved_mode = enc_mode;
#ifdef REALMZ_UNIFIED_BUILD
				combat(1, 0);
#else
				combatsetup(1, 0);
#endif
				if (party_fled) return 0;
				enc_mode = saved_mode;
				reply = 0;
				for (r = 0; r <= charnum; r++) {
					if (c[r].inbattle) reply = 1;
				}
				if (!reply) {
					flashmessage((char *)"\pThere is nobody left to collect any treasure.", 100, 100, 180, 6000);
					booty(2);
				} else {
					booty(0);
					if (extracode[4]) {
						getfilename("Data TD");
						if ((fp = fopen(filename, "rb")) == NULL) scratch(128);
						fseek(fp, (long)extracode[4] * 0x30, 0);
						fread(treasure_data, 0x30, 1, fp);
#ifdef REALMZ_SDL_BUILD
						BE_SwapTreasureRec(treasure_data);
#endif
						fclose(fp);
						incombat_w = 0;
						nummon_w = 0;
						booty(1);
					}
				}
				for (r = 0; r <= charnum; r++) c[idx].inbattle = 1;
				lastpix = -1;
				if (!indung) loadland(landlevel, 1);
				else loadland(dunglevel, 1);
				updatemain(0, 0);
				break;

			case 49:
				/* Added in 3.3: bank/vault flag + fallthrough to case 50 */
				savemoneyflag = 1;
				sound(128);
				updatecontrols();
				warn(106);
			case 50:
				loadextracode(i);
				for (r = 0; r < 6; r++) track[r] = 0;
				for (r = 0; r <= charnum; r++) {
					if ((extracode[4] && (c[r].stamina > 0)) || !extracode[4]) {
						if (extracode[0] == 0) {
							if (c[r].race == extracode[2]) track[r] = 1;
							if ((extracode[3] == 1) && ((c[r].race == 5) || (c[r].race == 6) || (c[r].race == 7)))
								track[r] = 1;
							if ((extracode[3] == 2) && ((c[r].race == 2) || (c[r].race == 3) || (c[r].race == 8)))
								track[r] = 1;
							if ((extracode[3] == 3) && ((c[r].race == 8) || (c[r].race == 9)))
								track[r] = 1;
						} else if (extracode[0] == 1) {
							if (c[r].gender == extracode[1]) track[r] = 1;
						}
					}
				}
				break;

			case 51:
				loadextracode(i);
				loadlog(extracode[0]);
				shop_inflation += extracode[1];
				for (r = 0; r < 1000; r++) {
					if (shop_items[r] == extracode[2]) {
						shop_counts[r] += (char)extracode[3];
						if (shop_counts[r] < 0) shop_counts[r] = 0;
					}
				}
				savelog(1, "");
				break;

			case 52:
				loadextracode(i);
				for (r = 0; r < 6; r++) track[r] = 0;
				for (r = 0; r <= charnum; r++) {
					if (((extracode[2] == 1) && (c[r].stamina > 0)) || (extracode[2] == 0) || ((extracode[2] == 2) && track[r])) {
						switch (extracode[0]) {
							case 0:
								if (c[r].level < extracode[1]) track[r] = 1;
								break;
							case 1:
								if (r + 1 < extracode[1]) track[r] = 1;
								break;
							case 2:
								if (checkforitem(extracode[1], 0, r)) track[r] = 1;
								break;
							case 3:
								if (Rand(100) <= extracode[1]) track[r] = 1;
								break;
							case 4:
								if (!check_52_4(extracode[1], r)) track[r] = 1;
								break;
							case 5:
								if (!check_52_5(extracode[1], r)) track[r] = 1;
								break;
							case 6:
								track[charselectnew] = 1;
								break;
						}
					}
				}
				break;

			case 53:
				loadextracode(i);
				for (r = 0; r < 6; r++) track[r] = 0;
				for (r = 0; r <= charnum; r++) {
					if (((extracode[2] == 1) && (c[r].stamina > 0)) || (extracode[2] == 0) || ((extracode[2] == 2) && track[r])) {
						if (c[r].caste == extracode[0]) track[r] = 1;
						if ((extracode[1] == 1) && ((c[r].caste == 1) || (c[r].caste == 3) || (c[r].caste == 4)))
							track[r] = 1;
						if ((extracode[1] == 2) && ((c[r].caste == 3) || (c[r].caste == 6) || (c[r].caste == 7) || (c[r].caste == 8)))
							track[r] = 1;
						if ((extracode[1] == 3) && ((c[r].caste == 2) || (c[r].caste == 5)))
							track[r] = 1;
					}
				}
				break;

			case 54:
				loadextracode(i);
				if ((fp = fopen(":Data Files:CTD3", "r+b")) == NULL) scratch(129);
				fseek(fp, (long)extracode[0] * 0x28, 0);
				fread(ctd3_rec, 0x28, 1, fp);
				ctd3_rec[2] = extracode[1];
				ctd3_rec[1] = extracode[2];
				if (extracode[3]) ctd3_rec[0] = gCurTime;
				ctd3_rec[0] += extracode[4];
				fseek(fp, (long)extracode[0] * 0x28, 0);
				fwrite(ctd3_rec, 0x28, 1, fp);
				fclose(fp);
				break;

			case 55:
				/* Added in 3.3: check if any party/tracked/specific char has condition */
				loadextracode(i);
				reply = 0;
				if (extracode[1] == 0) {
					for (idx = 0; idx <= charnum; idx++) {
						if (c[idx].condition[extracode[0]]) reply = 1;
					}
				} else if (extracode[1] == -1) {
					for (idx = 0; idx <= charnum; idx++) {
						if (track[idx] && c[idx].condition[extracode[0]]) reply = 1;
					}
				} else {
					if (c[extracode[1] - 1].condition[extracode[0]]) reply = 1;
				}
				if (reply) { if (ap_stack_flag) pushonstack(curdoor, idx); loaddoor2(extracode[3]); }
				else { if (ap_stack_flag) pushonstack(curdoor, idx); loaddoor2(extracode[4]); }
				idx = -1;
				break;

			case 56:
				/* Added in 3.3: combat encounter with flee/loss branch */
				for (r = 0; r < 8; r++) {
					save_op[r] = curdoor.op[r];
					save_val[r] = curdoor.val[r];
				}
				save_idx = idx;
				loadextracode(i);
				if (extracode[3]) sound(extracode[3]);
				if (extracode[4]) textmsg(-1, extracode[4], 0, 0);
				if (!extracode[1]) mon_group = extracode[0];
				else mon_group = randrange(extracode[0], extracode[1]);
				flee_door = extracode[2];
#ifdef REALMZ_UNIFIED_BUILD
				combat(0, 0);
#else
				combatsetup(0, 0);
#endif
				if (party_fled) return 0;
				lastpix = -1;
				if (!indung) loadland(landlevel, 1);
				else loadland(dunglevel, 1);
				idx = save_idx;
				needupdate = 0;
				for (r = 0; r < 8; r++) {
					curdoor.op[r] = save_op[r];
					curdoor.val[r] = save_val[r];
				}
				if (!party_lost) {
					booty(0);
				} else {
					if (flee_door == -1) {
						updatemain(0, 0);
						warn(118);
						sound(26260);
						warn(124);
						for (cnt = 0; cnt <= charnum; cnt++) {
							c[cnt].age -= (long)(c[cnt].level * 2000);
						}
						deltax = lastdeltax;
						deltay = lastdeltay;
						moveparty(-1);
						return 1;
					}
					if (ap_stack_flag) pushonstack(curdoor, idx);
					loaddoor2(flee_door);
					idx = -1;
				}
				for (r = 0; r <= charnum; r++) c[idx].inbattle = 1;
				updatemain(0, 0);
				break;

			case 60:
				loadextracode(i);
				for (r = 0; r <= charnum; r++) {
					if (!extracode[1] || (extracode[1] && track[r])) {
						c[r].load -= c[r].money[extracode[0] - 1];
						if (extracode[0] == 3) c[r].load -= c[r].money[2] * 14;
						c[r].money[extracode[0] - 1] = 0;
					}
				}
				break;
