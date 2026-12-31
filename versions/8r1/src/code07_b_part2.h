/*
 * Realmz 6.1.2 -- CODE 7 Part B switch cases 65..75, 81..107, 119..127, -23 (included inside newland).
 */

			case 65:
				/* Added in 6.1.2: random item booty */
				loadextracode(i);
				cnt = (extracode[0] < 0) ? (char)Rand(abs(extracode[0])) : (char)extracode[0];
				for (r = 0; r < 24; r++) treasure_data[r] = 0;
				for (r = 0; r < cnt; r++) {
					treasure_data[r] = randrange(extracode[1], extracode[2]);
				}
				incombat_w = 0;
				nummon_w = 0;
				booty(1);
				updatemain(0, needupdate - 1);
				break;

			case 66:
				/* Added in 6.1.2: toggle camp availability */
				r = save_flag_88ec;
				save_flag_88ec = (i != 0);
				if (r != i) {
					if (i == 0)
						flashmessage((char *)"\pYou may now camp again.", 50, 50, 0, 6001);
					else
						flashmessage((char *)"\pYou may not camp at the present time.", 50, 50, 0, 6001);
				}
				break;

			case 68:
				/* Added in 6.1.2: set party fatigue */
				loadextracode(i);
				if (extracode[0] == 1) {
					fat = 135;
					if (FrontWindow() == look) updatefat(1, 0, 1);
				} else if (extracode[0] == 2) {
					fat = 4;
					if (FrontWindow() == look) updatefat(1, 0, 1);
				} else if (extracode[0] == 3) {
					fat = (extracode[2] / 100) * fat;
					if (FrontWindow() == look) updatefat(1, 0, 1);
				}
				break;

			case 71:
				/* Added in 6.1.2: toggle XY coordinate display */
				hidexy_515 = (char)i;
				updatefat(1, 0, 1);
				xy(0);
				break;

			case 72:
				/* Added in 6.1.2: check quest range extracode[0]..extracode[1] all set */
				loadextracode(i);
				reply = 1;
				for (r = extracode[0]; r <= extracode[1]; r++) {
					if (!quest_flag[r]) reply = 0;
				}
				if (reply) {
					if (extracode[3] == 0) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[4]);
						goto run_ops;
					} else if (extracode[3] == 1) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc1;
					} else if (extracode[3] == 2) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc2;
					}
				}
				break;

			case 73:
				/* Added in 6.1.2: open shop with price acceptance ranges */
				loadextracode(i);
				currentlog = (char)abs(extracode[0]);
				templeavail = 1;
				loadlog(0);
				acceptlowrange1 = extracode[1];
				acceptlowrange2 = extracode[2];
				accepthighrange1 = extracode[3];
				accepthighrange2 = extracode[4];
				if (extracode[0] < 0) {
					characterl = c[charselectnew];
					cl = charselectnew;
					cr = -1;
					for (;;) {
						music(-2, 8);
						reply = seeshop(0);
						if (reply != -1) break;
						items_func();
					}
					updatemain(0, 0);
				}
				break;

			case 74:
				/* Added in 6.1.2: modify spell points for tracked PCs */
				loadextracode(i);
				for (r = 0; r <= charnum; r++) {
					if (track[r] && c[r].spellpointsmax) {
						needupdate = 1;
						if (extracode[3]) sound(extracode[1]);
						slot_idx = 0;
						for (cnt = 0; cnt < abs(extracode[0]); cnt++) {
							slot_idx = randrange(extracode[1], extracode[2]);
						}
						if (extracode[0] < 0) slot_idx = -slot_idx;
						c[r].spellpoints += slot_idx;
						if (c[r].spellpoints < 0) c[r].spellpoints = 0;
						if (c[r].spellpoints > c[r].spellpointsmax)
							c[r].spellpoints = c[r].spellpointsmax;
					}
				}
				if (needupdate) updatemain(0, 0);
				if (extracode[4]) textmsg(-1, extracode[4], 0, 0);
				break;

			case 75:
				/* Added in 6.1.2: check PC spell points >= extracode[1] */
				loadextracode(i);
				reply = 0;
				if (extracode[0] == 1) {
					for (r = 0; r <= charnum; r++) {
						if (track[r] && c[r].spellpoints >= extracode[1]) reply = 1;
					}
				} else if (extracode[0] == 2) {
					for (r = 0; r <= charnum; r++) {
						if (c[r].stamina > 0 && !c[r].condition[25] &&
							c[r].spellpoints >= extracode[1]) reply = 1;
					}
				}
				if (!reply) {
					if (extracode[2] == 1) goto finish_enc;
				} else {
					if (extracode[3] == 0) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[4]);
						goto run_ops;
					} else if (extracode[3] == 1) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc1;
					} else if (extracode[3] == 2) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc2;
					}
				}
				break;

			case 81:
				/* Added in 3.3: check if all party/tracked/specific chars have condition */
				loadextracode(i);
				reply = 1;
				if (extracode[1] == 0) {
					for (idx = 0; idx <= charnum; idx++) {
						if (!c[idx].condition[extracode[0]]) reply = 0;
					}
				} else if (extracode[1] == -1) {
					for (idx = 0; idx < 6; idx++) {
						if (track[idx] && !c[idx].condition[extracode[0]]) reply = 0;
					}
				} else {
					if (!c[extracode[1]].condition[extracode[0]]) reply = 0;
				}
				if (reply == 1) { if (ap_stack_flag) pushonstack(curdoor, idx); loaddoor2(extracode[3]); }
				else { if (ap_stack_flag) pushonstack(curdoor, idx); loaddoor2(extracode[4]); }
				idx = -1;
				break;

			case 82:
				/* Changed in 4.1.2: updated turn-undead loss message */
				clerical_ok = 0;
				flashmessage((char *)"\pYou loose your ability to turn undead and nether spawn.", 50, 34, 0, 10105);
				break;

			case 83:
				/* Changed in 4.1.2: updated turn-undead regain message */
				clerical_ok = 1;
				flashmessage((char *)"\pYou regain your ability to turn undead and nether spawn.", 50, 34, 0, 20004);
				break;

			case 84:
				/* Added in 3.3: enforce scenario registration */
				if (reg_ok != 66) {
					GetIndString(tempstr, 3, 109);
					flashmessage((char *)tempstr, 50, 40, 0, 10105);
					exit(0);
				}
				break;

			case 85:
				/* Added in 3.3: random range branch to door / CE1 / CE2 */
				loadextracode(i);
				if (extracode[3]) sound(extracode[3]);
				if (extracode[4]) textmsg(-1, extracode[4], 0, 0);
				if (extracode[0] == 0) {
					if (ap_stack_flag) pushonstack(curdoor, idx);
					loaddoor2(randrange(extracode[1], extracode[2]));
					goto run_ops;
				} else if (extracode[0] == 1) {
					i = randrange(extracode[1], extracode[2]);
					if (ap_stack_flag) pushonstack(curdoor, idx);
					goto do_enc1;
				} else if (extracode[0] == 2) {
					i = randrange(extracode[1], extracode[2]);
					if (ap_stack_flag) pushonstack(curdoor, idx);
					goto do_enc2_save;
				}
				break;

			case 86:
				/* Added in 3.3: check party caste/race/gender and branch */
				reply = 0;
				loadextracode(i);
				if (extracode[0] == 0) {
					for (r = 0; r <= charnum; r++) {
						if (c[r].caste == extracode[1]) reply = 1;
					}
				} else if (extracode[0] == 1) {
					for (r = 0; r <= charnum; r++) {
						if (c[r].race == extracode[1]) reply = 1;
					}
				} else if (extracode[0] == 2) {
					for (r = 0; r <= charnum; r++) {
						if (c[r].gender == extracode[1]) reply = 1;
					}
				}
				i = 0;
				if (reply == 1) i = extracode[3];
				else if (extracode[4]) i = extracode[4];
				if (i) {
					if (extracode[2] == 0) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(i);
						goto run_ops;
					} else if (extracode[2] == 1) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc1;
					} else if (extracode[2] == 2) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						goto do_enc2;
					}
				}
				break;

			case 87:
				/* Added in 3.3: check if NPC is in party and branch */
				loadextracode(i);
				reply = 0;
				for (cnt = 0; cnt < numnpcs; cnt++) {
					if (npc[cnt].pict == extracode[0]) reply = 1;
				}
				if (reply) {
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

			case 88:
				/* Added in 3.3: remove NPC by pict ID */
				for (cnt = 0; cnt < numnpcs; cnt++) {
					if (npc[cnt].pict == i) {
						numnpcs--;
						for (saved_y = cnt; saved_y < 5; saved_y++) {
							npc[cnt] = npc[cnt + 1];
						}
					}
				}
				update_npcs();
				break;

			case 89:
				/* Added in 3.3: recruit NPC from Data MD */
				if (numnpcs < 6) {
					getfilename("Data MD");
					if (md_suffix) {
						NumToString((long)md_suffix, tempstr);
						PtoCstr(tempstr);
						strcat(filename, (char *)tempstr);
					}
					if ((fp = fopen(filename, "rb")) == NULL) {
						if (md_suffix) {
							md_suffix = 0;
							warn(102);
							scratch(-4);
						} else {
							scratch(-5);
						}
					}
					fseek(fp, (long)i * 0xD2, 0);
					fread(&npc[numnpcs], 0xD2, 1, fp);
					fclose(fp);
					npc[numnpcs].stamina = npc[numnpcs].hp_base;
					for (cnt = 0; cnt < npc[numnpcs].hd; cnt++) {
						npc[numnpcs].stamina += Rand(8);
					}
					npc[numnpcs].staminamax = npc[numnpcs].stamina;
					npc[numnpcs].traiter = 0;
					npc[numnpcs].pad_a3 = 0;
					npc[numnpcs].lr = 0;
					npc[numnpcs].f_a8 = npc[numnpcs].f64;
					npc[numnpcs].dmg_bonus += (char)(difficulty * 3);
					for (cnt = 0; cnt < 6; cnt++) {
						npc[numnpcs].save[cnt] += (char)(difficulty * 7);
					}
					npc[numnpcs].ac -= (char)(difficulty * 2);
					npc[numnpcs].pad02 += (char)difficulty;
					npc[numnpcs].staminamax = npc[numnpcs].stamina;
					if (npc[numnpcs].weapon < 0) {
						npc[numnpcs].items[0] = npc[numnpcs].weapon = lookup_mon_weapon(npc[numnpcs].weapon, 0);
					}
					numnpcs++;
				} else {
					warn(108);
				}
				update_npcs();
				break;

			case 90:
				/* Added in 3.3: deduct XP from party */
				loadextracode(i);
				if (extracode[1] == 1) {
					for (r = 0; r <= charnum; r++) {
						if (track[idx]) c[r].age -= extracode[0];
					}
				} else if (extracode[1] == 2) {
					for (r = 0; r <= charnum; r++) {
						c[r].age -= extracode[0] / (charnum + 1);
					}
				} else {
					for (r = 0; r <= charnum; r++) {
						c[r].age -= extracode[0];
					}
				}
				break;

			case 91:
				/* Added in 3.3: strip all items from all party members */
				for (slot_idx = 0; slot_idx <= charnum; slot_idx++) {
					cnt = -1;
					while (c[slot_idx].numitems) {
						cnt++;
						removeitem(slot_idx, cnt, 1, 0);
						dropitem(slot_idx, c[slot_idx].items[1].id, 0, 141);
					}
				}
				strip_done(0);
				break;

			case 92:
				loadextracode(i);
				save_dung = indung;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				templong = extracode[0];
				indung = (char)extracode[2];
				loadland(templong, 0);
				saved_x = (char)extracode[1];
				rand_tiles[saved_x] += extracode[3];
				loadextracode(i + 1);
				rand_rect[saved_x][0] = extracode[0];
				rand_rect[saved_x][1] = extracode[1];
				rand_rect[saved_x][2] = extracode[2];
				rand_rect[saved_x][3] = extracode[3];
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				break;

			case 93:
				if (!dung_dark) warn(98);
				dung_dark = 1;
				draw_dungeon(dungx - 10, dungy - 10);
				break;

			case 94:
				if (dung_dark) warn(99);
				dung_dark = 0;
				draw_dungeon(dungx - 10, dungy - 10);
				break;

			case 95:
				dung_dir = (char)i;
				if ((char)i < 1 || (char)i > 4) dung_dir = Rand(4);
				draw_dungeon(dungx - 10, dungy - 10);
				break;

			case 96:
				if (dung_torch) warn(97);
				dung_torch = 0;
				if (dung_light == -1) {
					dung_light = 1;
					update_light(0);
				} else {
					dung_light = 1;
					update_light(1);
				}
				break;

			case 97:
				if (!dung_torch) warn(96);
				dung_torch = 1;
				if (dung_light == 1) update_light(1);
				break;

			case 98:
				if (!check_registered()) {
					flashmessage((char *)"\pSorry, you cannot enter this area until you have registered.", 50, 40, 10105, 0);
					moveparty(-1);
					if (i) exit(0);
					return 0;
				}
				break;

			case 99:
				/* Updated in 7.1.2: custom scenarios (> topfantasoftsceanrio) use regscen_pc_custom() */
				if (scen_num_33 > topfantasoftsceanrio) {
					if (!regscen_pc_custom()) moveparty(-1);
					return 0;
				}
				if (!register_scenario(0)) {
					moveparty(-1);
					return 0;
				}
				break;

			case 100:
				/* Added in 3.3: end combat booty */
				booty_extra = mon_alive_cnt;
				booty(2);
				return 0;

			case 101:
				/* Added in 6.1.2: bounce party back overland */
				if (!indung) {
					centerpict();
					moveparty(-1);
					return 1;
				}
				break;

			case 103:
				/* Updated in 6.1.2: check/set boat & camp status */
				loadextracode(i);
				if ((extracode[0] == 1 && !cheat_666_515) || (extracode[0] == 2 && cheat_666_515))
					idx = 8;
				if ((extracode[1] == 1 && !incamp) || (extracode[1] == 2 && incamp))
					idx = 8;
				if (extracode[2] == 1) {
					cheat_666_515 = 1;
					centerpict();
				}
				if (extracode[2] == 2) {
					cheat_666_515 = 0;
					centerpict();
				}
				break;

			case 104:
				flag_07cc = (char)i;
				break;

			case 105:
				no_npc_combat_8r1 = (char)i;
				break;

			case 106:
				/* Changed in 4.1.2: guard early return on extracode[1] */
				loadextracode(i);
				if (extracode[1] && (land_look_idx == extracode[0] - 1)) return land_look_idx;
				land_look_idx = (char)(extracode[0] - 1);
				centerpict();
				break;

			case 107:
				/* Added in 3.3: forced combat encounter with flee/loss branch */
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
				flee_door = extracode[4];
#ifdef REALMZ_UNIFIED_BUILD
				combat(1, 0);
#else
				combatsetup(1, 0);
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
					loaddoor2(flee_door);
					idx = -1;
				}
				for (r = 0; r <= charnum; r++) c[idx].inbattle = 1;
				updatemain(0, 0);
				if (party_lost) goto run_ops;
				break;

			case 119:
				/* Added in 6.1.2: revive party or spare active monster */
				if (killparty > charnum) {
					for (r = 0; r <= charnum; r++) {
						c[r].stamina = 1;
						c[r].condition[25] = 0;
						killparty = 0;
					}
					return -1;
				}
				monster33[active_mon].stamina = 1;
				monster33[active_mon].traiter = 0;
				break;

			case 120:
				/* Added in 6.1.2: change monster icon or alignment in combat */
				loadextracode(i);
				cnt = (char)extracode[2];
				for (r = 0; r < nummon_w; r++) {
					if (cnt && (monster33[r].pict == extracode[1]) &&
						((monster33[r].cansum == -1 && extracode[0] == 1) ||
						 (monster33[r].cansum != -1 && extracode[0] == 2))) {
						if (extracode[3] == -1) {
							if (extracode[4] != -1 || monster33[r].traiter != -1) {
								monster33[r].traiter = (char)extracode[4];
								mon_alive_cnt--;
								cnt--;
							}
						} else {
							monster33[r].iconid = extracode[3];
							cnt--;
						}
					}
				}
				centerfield(7, 6);
				break;

			case 121:
				/* Added in 3.3: combat trigger killing flagged monsters */
				if (incombat_w) {
					loadextracode(i);
					for (r = 0; r < 100; r++) {
						if (monster33[r].type1 && !monster33[r].flag0f)
							kill_monster_33(r);
					}
				}
				break;

			case 122:
				/* Added in 3.3: combat disarm/shatter weapon */
				loadextracode(i);
				if (!incombat_w || spell_active_flag || caster_flag || !disarm_ok) break;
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
					if (!monster33[mon_target_idx].weapon) return 0;
					monster33[mon_target_idx].weapon = 0;
					sound(-10121);
					sound(-655);
					disarm_update(mon_target_idx);
					update_cond2(mon_target_idx, -46, mon_target_idx);
					break;
				}
				if (!c[active_target].armor[13]) return 0;
				for (slot_idx = 0; slot_idx <= c[active_target].numitems; slot_idx++) {
					if (c[active_target].armor[13] == c[active_target].items[slot_idx].id) {
						if (removeitem(active_target, slot_idx, 0, 0)) {
							sound(-10121);
							sound(-10121);
							dropped_items[dropped_cnt++] = c[active_target].items[slot_idx].id;
							dropitem(active_target, c[active_target].items[slot_idx].id, slot_idx, 1);
							c[active_target].weaponnum = 0;
							c[active_target].armor[13] = 0;
							disarm_update(active_target);
							break;
						}
					}
				}
				if (slot_idx > c[active_target].numitems) return 0;
				break;

			case 123:
				/* Added in 3.3: combat rally/calm monsters matching extracode[0..4] */
				if (incombat_w) {
					loadextracode(i);
					for (r = 0; r < 5; r++) {
						if (extracode[r]) {
							for (slot_idx = 0; slot_idx < 100; slot_idx++) {
								if (monbattleid_8r1[slot_idx] == extracode[r]) {
									if (!summon_mode) {
										if (monster33[active_mon].traiter == monster33[slot_idx].traiter) {
											monster33[slot_idx].condition[0] = -1;
											monster33[slot_idx].cond2b = 50;
										}
									} else {
										if (monster33[slot_idx].traiter == combat_slot[abs(flag2) - 1].align) {
											monster33[slot_idx].condition[0] = -1;
											monster33[slot_idx].cond2b = 50;
										}
									}
								}
							}
						}
					}
				}
				break;

			case 124:
				/* Added in 3.3: combat summon monsters from Data MD */
				if (!incombat_w) break;
				loadextracode(i);
				dam_type = 5;
				if (nummon_w > 99) break;
				summon_bounds.top = 7;
				summon_bounds.left = 7;
				summon_bounds.bottom = 83;
				summon_bounds.right = 83;
				getfilename("Data MD");
				if (md_suffix) {
					NumToString((long)md_suffix, tempstr);
					PtoCstr(tempstr);
					strcat(filename, (char *)tempstr);
				}
				if (extracode[2] < 0) extracode[2] = Rand(abs(extracode[2]));
				fp = fopen(filename, "rb");
				for (r = 0; r < extracode[2]; r++) {
					fseek(fp, (long)extracode[1] * 0xD2, 0);
					fread(&tempmon, 0xD2, 1, fp);
					sr_lo = -1;
					tempmon.target = -1;
					sr_hi = 1;
					size = tempmon.size;
					tempmon.attacknum = 0;
					if (!summon_mode) {
						if (!summon_src) init_summon_mon(monster33[active_mon].traiter);
						else init_summon_mon(-1);
					} else {
						init_summon_mon(combat_slot[abs(flag2) - 1].align);
					}
					monster33[nummon_w] = tempmon;
					monbattleid_8r1[nummon_w] = extracode[1];
					for (;;) {
						if (!summon_mode) {
							sx = monpos[active_mon][0];
							sy = monpos[active_mon][1];
						} else {
							sx = combat_slot[abs(flag2) - 1].x - (short)fieldx;
							sy = combat_slot[abs(flag2) - 1].y - (short)fieldy;
						}
						for (dy = sr_lo; dy < sr_hi; dy++) {
							for (dx = sr_lo; dx < sr_hi; dx++) {
								point.h = sx + (short)fieldx + dx;
								point.v = sy + (short)fieldy + dy;
								if (PtInRect(point, &summon_bounds)) {
									monpos[nummon_w][0] = (char)(sx + dx);
									monpos[nummon_w][1] = (char)(sy + dy);
									placemonster(monpos[nummon_w][0], monpos[nummon_w][1], nummon_w);
									if ((monster33[nummon_w].f72 > 999 &&
									     (tiledef_515[monster33[nummon_w].f72 - 1000].solid == 0 || monster33[nummon_w].size != 0) &&
									     tiledef_515[monster33[nummon_w].f72 - 1000].solid != 2) &&
									    (((size != 1) && (size != 3)) || (monster33[nummon_w].f70 > 999 && tiledef_515[monster33[nummon_w].f70 - 1000].solid < 2)) &&
									    ((size != 3) || (monster33[nummon_w].f6c > 999 && tiledef_515[monster33[nummon_w].f6c - 1000].solid < 2)) &&
									    ((size < 2) || (monster33[nummon_w].f6e > 999 && tiledef_515[monster33[nummon_w].f6e - 1000].solid < 2))) {
										if (extracode[3]) sound(extracode[3]);
										update_cond2(nummon_w + 10, -12, nummon_w + 10);
										update_cond1(nummon_w + 10);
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
				break;

			case 125:
				/* Added in 3.3: combat kill up to extracode[1] allied monsters of pict extracode[0] */
				if (incombat_w) {
					loadextracode(i);
					if (!extracode[1]) extracode[1] = 100;
					cnt = 0;
					for (r = 0; r < 100; r++) {
						if (monster33[r].traiter && (monster33[r].pict == extracode[0]) && (cnt < extracode[1]) && (monster33[r].stamina > 0)) {
							cnt++;
							kill_monster_33(r);
						}
					}
				}
				break;

			case 126:
				/* Added in 3.3: combat round/random trigger */
				if (round_trigger > 0) return 0;
				loadextracode(i);
				if (extracode[0] == 1) {
					if (Rand(100) > extracode[1]) return 0;
				}
				if ((extracode[0] == 0) && (combat_round - 1 != extracode[1])) return 0;
				if (extracode[2] != 1) round_trigger = 0;
				if (extracode[2] == 2) loaddoor2(randrange(extracode[3], extracode[4]));
				else loaddoor2(extracode[3]);
				goto run_ops;

			case 127:
				/* Added in 3.3: abort script if no living monster has pict == i */
				reply = 0;
				for (r = 0; r < nummon_w; r++) {
					if ((monster33[r].pict == i) && (monster33[r].stamina > 0)) reply = 1;
				}
				if (!reply) return 0;
				break;

			case -23:
				loadextracode(i);
				save_dung = indung;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				templong = extracode[0];
				indung = 1;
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

			case 111:
				/* Added in 6.2+: return from AP subroutine on call stack */
				if (stackindex > 0) {
					idx = pulloffstack() + 1;
					if (idx < 8) goto run_one_op;
				}
				break;

			case 112:
				/* Added in 6.2+: drop top entry from AP call stack */
				if (stackindex > 0) stackindex--;
				break;

			case 76:
				/* Added in 6.2+: modify scenario counter & branch on threshold */
				loadextracode(i);
				if (extracode[0] < 100) {
					slot_idx = (short)((char)quest_flag[extracode[0]]) + extracode[1];
					if (slot_idx < -127) slot_idx = -127;
					if (slot_idx > 127) slot_idx = 127;
					quest_flag[extracode[0]] = (char)slot_idx;
				}
				if (extracode[3] && ((short)((char)quest_flag[extracode[0]]) >= extracode[3])) {
					if (extracode[2] == 1) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[4]);
						goto run_ops;
					} else if (extracode[2] == 2) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						i = extracode[4];
						goto do_enc1;
					} else if (extracode[2] == 3) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						i = extracode[4];
						goto do_enc2;
					}
				}
				break;

			case 77:
				/* Added in 6.2+: branch on scenario counter >= threshold */
				loadextracode(i);
				reply = ((short)((char)quest_flag[extracode[0]]) >= extracode[1]) ? 1 : 0;
				if ((!reply && extracode[3]) || (reply && extracode[4])) {
					if (extracode[2] == 0) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[reply + 3]);
						goto run_ops;
					} else if (extracode[2] == 1) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						i = extracode[reply + 3];
						goto do_enc1;
					} else if (extracode[2] == 2) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						i = extracode[reply + 3];
						goto do_enc2;
					}
				}
				break;

			case 78:
				/* Added in 6.2+: branch on tiledef_515 property or tile ID */
				loadextracode(i);
				slot_idx = field[lookx + partyx][looky + partyy];
				BitClr(&slot_idx, 2);
				BitClr(&slot_idx, 1);
				if (slot_idx > 999) slot_idx -= 1000;
				if (slot_idx > 999) slot_idx -= 1000;
				if (slot_idx > 999) slot_idx -= 1000;
				if (slot_idx < -999) slot_idx += 1000;
				if (slot_idx < -999) slot_idx += 1000;
				if (slot_idx < -999) slot_idx += 1000;
				reply = 0;
				switch (extracode[0]) {
				case 1: if (tiledef_515[slot_idx].boatblock) reply = 1; break;
				case 2: if (tiledef_515[slot_idx].boatflag) reply = 1; break;
				case 3: if (tiledef_515[slot_idx].secret) reply = 1; break;
				case 4: if (tiledef_515[slot_idx].opaque) reply = 1; break;
				case 5: if (tiledef_515[slot_idx].extra[0]) reply = 1; break;
				case 6: if (tiledef_515[slot_idx].extra[1]) reply = 1; break;
				case 7: if (slot_idx == extracode[1]) reply = 1; break;
				}
				if ((!reply && extracode[3]) || (reply && extracode[4])) {
					if (extracode[2] == 0) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						loaddoor2(extracode[reply + 3]);
						goto run_ops;
					} else if (extracode[2] == 1) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						i = extracode[reply + 3];
						goto do_enc1;
					} else if (extracode[2] == 2) {
						if (ap_stack_flag) pushonstack(curdoor, idx);
						i = extracode[reply + 3];
						goto do_enc2;
					}
				}
				break;
