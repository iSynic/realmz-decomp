/*
 * Realmz 6.1.2 -- CODE 7 Part B switch cases 65..75, 81..107, 119..127, -23 (included inside newland).
 */

			case 65:
				/* Added in 6.1.2: random item booty */
				loadextracode(i);
				cnt = (extracode[0] < 0) ? (char)Rand(abs(extracode[0])) : (char)extracode[0];
				if (cnt > 20) cnt = 20;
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

			case 67:
				loadextracode(i);
				temp_v = (checkforcharge(extracode[0]) >= extracode[2]) ? extracode[3] : extracode[4];
				if (extracode[1] == 0) {
					if (ap_stack_flag) pushonstack(infodoor, idx);
					loaddoor2(temp_v);
					idx = -1;
					goto run_ops;
				} else if (extracode[1] == 1) {
					i = temp_v;
					if (i != -1) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc1;
					}
				} else if (extracode[1] == 2) {
					i = temp_v;
					if (i != -1) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc2;
					}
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
					fat = (short)(((long)fat * (long)extracode[2]) / 100L);
					if (FrontWindow() == look) updatefat(1, 0, 1);
				}
				break;

			case 69:
			case 70:
				ecap_op_misc(opcode, i);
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
						if (ap_stack_flag) pushonstack(infodoor, idx);
						loaddoor2(extracode[4]);
						goto run_ops;
					} else if (extracode[3] == 1) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc1;
					} else if (extracode[3] == 2) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc2;
					}
				}
				break;

			case 73:
				/* Added in 6.1.2: open shop with price acceptance ranges */
				loadextracode(i);
				i = extracode[0];
				currentlog = (char)abs(i);
				templeavail = 1;
				loadlog(0);
				acceptlowrange1 = extracode[1];
				accepthighrange1 = extracode[2];
				acceptlowrange2 = extracode[3];
				accepthighrange2 = extracode[4];
				if (i < 0) {
					characterl = c[charselectnew];
					cl = charselectnew;
					cr = -1;
					numitems_g = 200;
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
						if (extracode[3]) sound(extracode[3]);
						slot_idx = 0;
						for (cnt = 0; cnt < abs(extracode[0]); cnt++) {
							slot_idx += randrange(extracode[1], extracode[2]);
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
						if (ap_stack_flag) pushonstack(infodoor, idx);
						loaddoor2(extracode[4]);
						goto run_ops;
					} else if (extracode[3] == 1) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc1;
					} else if (extracode[3] == 2) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc2;
					}
				}
				break;

			case 81:
				/* Added in 3.3: check if all party/tracked/specific chars have condition */
				loadextracode(i);
				reply = 0;
				if (extracode[0] >= 0 && extracode[0] < 40) {
					if (extracode[1] == 0) {
						reply = 1;
						for (r = 0; r <= charnum; r++) {
							if (!c[r].condition[extracode[0]]) reply = 0;
						}
					} else if (extracode[1] == -1) {
						temp2_v = 0;
						reply = 1;
						for (r = 0; r <= charnum; r++) {
							if (track[r]) {
								temp2_v++;
								if (!c[r].condition[extracode[0]]) reply = 0;
							}
						}
						if (!temp2_v) reply = 0;
					} else if (extracode[1] >= 1 && extracode[1] <= 6) {
						r = extracode[1] - 1;
						if (r <= charnum && c[r].condition[extracode[0]])
							reply = 1;
					}
				}
				if (ap_stack_flag) pushonstack(infodoor, idx);
				if (reply == 1) loaddoor2(extracode[3]);
				else loaddoor2(extracode[4]);
				idx = -1;
				break;

			case 82:
				turnundead_avail = save_flag_c1 = 0;
				flashmessage((char *)"\pYou may not use your ability to turn undead or nether spawn.", 34, 50, 0, 10105);
				break;

			case 83:
				turnundead_avail = save_flag_c1 = 1;
				flashmessage((char *)"\pYou regain your ability to turn undead and nether spawn.", 34, 50, 0, 20004);
				break;

			case 84:
				/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
				 * Registration gating disabled (matches modern Realmz Castle build).
				 */
				reg_ok = 66;
				/* *** END CHANGES *** */
				break;

			case 85:
				/* Added in 3.3: random range branch to door / CE1 / CE2 */
				loadextracode(i);
				if (extracode[3]) sound(extracode[3]);
				if (extracode[4]) textmsg(-1, extracode[4], 0, 0);
				if (extracode[0] == 0) {
					if (ap_stack_flag) pushonstack(infodoor, idx);
					loaddoor2(randrange(extracode[1], extracode[2]));
					goto run_ops;
				} else if (extracode[0] == 1) {
					i = randrange(extracode[1], extracode[2]);
					if (ap_stack_flag) pushonstack(infodoor, idx);
					goto do_enc1;
				} else if (extracode[0] == 2) {
					i = randrange(extracode[1], extracode[2]);
					if (ap_stack_flag) pushonstack(infodoor, idx);
					goto do_enc2_save;
				}
				break;

			case 86:
				reply = 0;
				loadextracode(i);
				switch (extracode[0]) {
					case 0:
						for (r = 0; r <= charnum; r++) {
							if (c[r].caste == abs(extracode[1]) && (extracode[1] >= 0 || track[r]))
								reply = 1;
						}
						break;
					case 1:
						for (r = 0; r <= charnum; r++) {
							if (c[r].race == abs(extracode[1]) && (extracode[1] >= 0 || track[r]))
								reply = 1;
						}
						break;
					case 2:
						for (r = 0; r <= charnum; r++) {
							if (c[r].gender == abs(extracode[1]) && (extracode[1] >= 0 || track[r]))
								reply = 1;
						}
						break;
					case 3:
						if (inboat) reply = 1;
						break;
					case 4:
						if (incamp) reply = 1;
						break;
					case 5:
						for (r = 0; r <= charnum; r++) {
							load_race_caste_515(0, c[r].caste);
							if (*(short *)(caste_rec_515 + 0xF8) == abs(extracode[1]) && (extracode[1] >= 0 || track[r]))
								reply = 1;
						}
						break;
					case 6:
						for (r = 0; r <= charnum; r++) {
							load_race_caste_515(c[r].race, 0);
							if (BitTst(race_rec_515 + 0x158, abs(extracode[1]) - 1) && (extracode[1] >= 0 || track[r]))
								reply = 1;
						}
						break;
					case 7:
						temp_v = 0;
						for (r = 0; r <= charnum; r++) temp_v += c[r].level;
						if (temp_v > extracode[1]) reply = 1;
						break;
					case 8:
						temp_v = 0;
						for (r = 0; r <= charnum; r++)
							if (track[r]) temp_v += c[r].level;
						if (temp_v > extracode[1]) reply = 1;
						break;
				}
				i = 0;
				if (reply == 1) i = extracode[3];
				else if (extracode[4]) i = extracode[4];
				if (i) {
					if (extracode[2] == 0) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						loaddoor2(i);
						goto run_ops;
					} else if (extracode[2] == 1) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc1;
					} else if (extracode[2] == 2) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc2;
					}
				}
				break;

			case 87:
				loadextracode(i);
				reply = 0;
				for (r = 0; r < heldover; r++) {
					if (holdover[r].pict == extracode[0]) reply = 1;
				}
				if (reply) {
					if (extracode[1] == 0) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						loaddoor2(extracode[3]);
						goto run_ops;
					} else if (extracode[1] == 1) {
						i = extracode[3];
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc1;
					} else if (extracode[1] == 2) {
						i = extracode[3];
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc2;
					}
				} else if (!extracode[2]) {
					if (extracode[1] == 0) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						loaddoor2(extracode[4]);
						goto run_ops;
					} else if (extracode[1] == 1) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc1;
					} else if (extracode[1] == 2) {
						i = extracode[4];
						if (ap_stack_flag) pushonstack(infodoor, idx);
						goto do_enc2;
					}
				} else if (extracode[2] == 2) {
					textmsg(-1, extracode[4], 0, 0);
					goto finish_done;
				}
				break;

			case 88:
			case 89:
				ecap_op_misc(opcode, i);
				break;

			case 90:
				loadextracode(i);
				if (extracode[1] == 1) {
					for (r = 0; r <= charnum; r++) {
						if (track[r]) c[r].exp -= extracode[0];
					}
				} else if (extracode[1] == 2) {
					for (r = 0; r <= charnum; r++) {
						c[r].exp -= extracode[0] / (charnum + 1);
					}
				} else {
					for (r = 0; r <= charnum; r++) {
						c[r].exp -= extracode[0];
					}
				}
				break;

			case 91:
				for (slot_idx = 0; slot_idx <= charnum; slot_idx++) {
					while (c[slot_idx].numitems > 0) {
						if (c[slot_idx].items[0].equip)
							removeitem(slot_idx, 0, FALSE, TRUE);
						dropitem(slot_idx, c[slot_idx].items[0].id, 0, 141, TRUE);
					}
				}
				drawparty(0);
				break;

			case 92:
				ecap_op_misc(92, i);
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
				if (dung_light != 1) {
					dung_light = 1;
					UpdateWindow(0);
				} else {
					dung_light = 1;
					UpdateWindow(1);
				}
				break;

			case 97:
				if (!dung_torch) warn(96);
				dung_torch = 1;
				if (dung_light == 1) UpdateWindow(1);
				break;

			case 98:
				/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
				 * Registration gating disabled (matches modern Realmz Castle build).
				 */
				break;

			case 99:
				reg_ok = 66;
				/* *** END CHANGES *** */
				break;

			case 100:
				holddoorposforbattle = 8;
				killmon = numenemy;
				extracode[4] = 5;
				goto battledone;

			case 101:
				/* Added in 6.1.2: bounce party back overland */
				if (!indung) {
					centerpict();
					moveparty(-1);
					return 1;
				}
				break;

			case 102:
				ecap_op_misc(102, i);
				break;

			case 103:
				/* Updated in 6.1.2: check/set boat & camp status */
				loadextracode(i);
				if ((extracode[0] == 1 && !inboat) || (extracode[0] == 2 && inboat))
					idx = 8;
				if ((extracode[1] == 1 && !incamp) || (extracode[1] == 2 && incamp))
					idx = 8;
				if (extracode[2] == 1) {
					inboat = 1;
					centerpict();
				}
				if (extracode[2] == 2) {
					inboat = 0;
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
				if (extracode[1] && (randlevel.tail_odd == extracode[0] - 1)) return 0;
				randlevel.tail_odd = (char)(extracode[0] - 1);
				centerpict();
				break;

			case 107:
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
				coward = fled_flag = party_lost = 0;
				combat(0, 1);
				if (revertgame) return 0;
				lastpix = -1;
				if (!indung) loadland(landlevel, 1);
				else loadland(dunglevel, 1);
				idx = save_idx;
				needupdate = 0;
				for (r = 0; r < 8; r++) {
					curdoor.op[r] = save_op[r];
					curdoor.val[r] = save_val[r];
				}
				temp_v = (coward || fled_flag || party_lost) ? 1 : 0;
				if (!temp_v) {
					booty(0);
				} else {
					loaddoor2(flee_door);
					idx = -1;
				}
				for (r = 0; r <= charnum; r++) c[r].inbattle = 1;
				updatemain(0, 0);
				if (temp_v) goto run_ops;
				break;

			case 108:
				ecap_op_misc(108, i);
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
				monster33[deathq_mon].stamina = 1;
				monster33[deathq_mon].traiter = 0;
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
				centerfield(screensize ? 7 : 5, screensize ? 6 : 5);
				break;

			case 121:
				/* Added in 3.3: combat trigger killing flagged monsters */
				if (incombat_w) {
					loadextracode(i);
					for (r = 0; r < 100; r++) {
						if (monster33[r].type1 && !monster33[r].flag0f && monster33[r].stamina > 0)
							kill_monster_33(r);
					}
				}
				break;

			case 122:
			case 123:
			case 124:
				if (ecap_op_combat(opcode, i, flag2)) return 0;
				break;

			case 125:
				/* Added in 3.3: combat kill up to extracode[1] monsters of pict extracode[0] */
				if (incombat_w) {
					loadextracode(i);
					if (!extracode[1]) extracode[1] = 100;
					cnt = 0;
					for (r = 0; r < 100; r++) {
						if ((monster33[r].traiter || extracode[4]) && (monster33[r].pict == extracode[0]) && (cnt < extracode[1]) && (monster33[r].stamina > 0)) {
							cnt++;
							kill_monster_33(r);
						}
					}
				}
				break;

			case 126:
				/* Added in 3.3: combat round/random trigger */
				if (special_enc > 0) return 0;
				loadextracode(i);
				if (extracode[0] == 1) {
					if (Rand(100) > extracode[1]) return 0;
				}
				if ((extracode[0] == 0) && (combat_round - 1 != extracode[1])) return 0;
				if (extracode[2] != 1) special_enc = 0;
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
				if (saved_x >= 0 && saved_x < 20) {
					((RandLevelFull *)&randlevel)->percent[saved_x] = extracode[2];
					if (extracode[3] > -1)
						((RandLevelFull *)&randlevel)->battlerange[saved_x][0] = extracode[3];
					if (extracode[4] > -1)
						((RandLevelFull *)&randlevel)->battlerange[saved_x][1] = extracode[4];
				}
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
						if (ap_stack_flag) pushonstack(infodoor, idx);
						loaddoor2(extracode[4]);
						goto run_ops;
					} else if (extracode[2] == 2) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						i = extracode[4];
						goto do_enc1;
					} else if (extracode[2] == 3) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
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
						if (ap_stack_flag) pushonstack(infodoor, idx);
						loaddoor2(extracode[reply + 3]);
						goto run_ops;
					} else if (extracode[2] == 1) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						i = extracode[reply + 3];
						goto do_enc1;
					} else if (extracode[2] == 2) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						i = extracode[reply + 3];
						goto do_enc2;
					}
				}
				break;

			case 78:
				/* Added in 6.2+: branch on tiledef_515 property or tile ID */
				loadextracode(i);
				slot_idx = field[lookx + partyx][looky + partyy];
				BitClr(&slot_idx, 2L);
				BitClr(&slot_idx, 1L);
				if (slot_idx > 999) slot_idx -= 1000;
				if (slot_idx > 999) slot_idx -= 1000;
				if (slot_idx > 999) slot_idx -= 1000;
				if (slot_idx < -999) slot_idx += 1000;
				if (slot_idx < -999) slot_idx += 1000;
				if (slot_idx < -999) slot_idx += 1000;
				reply = 0;
				if (extracode[0] == 7) {
					if (slot_idx == extracode[1]) reply = 1;
				} else if (slot_idx >= 0 && slot_idx < 201) {
					switch (extracode[0]) {
					case 1: if (tiledef_515[slot_idx].boatblock) reply = 1; break;
					case 2: if (tiledef_515[slot_idx].boatflag) reply = 1; break;
					case 3: if (tiledef_515[slot_idx].secret) reply = 1; break;
					case 4: if (tiledef_515[slot_idx].opaque) reply = 1; break;
					case 5: if (tiledef_515[slot_idx].extra[0]) reply = 1; break;
					case 6: if (tiledef_515[slot_idx].extra[1]) reply = 1; break;
					}
				}
				if ((!reply && extracode[3]) || (reply && extracode[4])) {
					if (extracode[2] == 0) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						loaddoor2(extracode[reply + 3]);
						goto run_ops;
					} else if (extracode[2] == 1) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						i = extracode[reply + 3];
						goto do_enc1;
					} else if (extracode[2] == 2) {
						if (ap_stack_flag) pushonstack(infodoor, idx);
						i = extracode[reply + 3];
						goto do_enc2;
					}
				}
				break;
