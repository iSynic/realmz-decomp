/* Realmz 4.1.2 -- combat.c */
/****************************** combat (CODE 12 + 0x2BCC, 10,062B) ******************************/
/* Moved from CODE 04 to CODE 12 in 4.1.2 (logic identical to 3.3) */
void combat(short suprise, short mode)
{
	FILE *fp = NULL;
	WindowPtr whichWindow;
	Rect holdrect;
	short temp;
	short bestscore = 0;
	char bestx, besty;
	char pass = 0;
	char spellloop, targetindex, targetsleft, pick, spellpick;
	Boolean didcast;
	rmz_s32 grow;

	/********** disable menus and load battle encounter record **********/
	DisableItem(gSpellMenu, 0);
	DisableItem(gPartyMenu, 0);
	DrawMenuBar();
	freemem = MaxMem(&grow);
	/* Added in 3.3: play combat music track 11 */
	playmusic(-2, 11);
	blankround = 0;
	encountflag = 0;
	if (battlenum < 0) suprise = -1;

	getfilename("Data BD");
	fp = fopen(filename, "rb");
	if (fp == NULL) scratch(7);
	fseek(fp, abs(battlenum) * 0x15aL, 0);
	fread(&battle, 0x15a, 1, fp);
	fclose(fp);
#ifdef REALMZ_SDL_BUILD
	BE_SwapBattleRec(&battle);
#endif

	if (battle.messagebefore) textbox(-1, battle.messagebefore, 0, 0, textrect);
	textbox(3, 53, 0, 0, textrect);
	incombat_s = combatround = 1;

	for (t = 0; t <= charnum; t++) {
		if (c[t].stamina < 1) updatepictbox(t, 1, 0);
	}

	switch (suprise) {
		case 1:
			flashmessage5("\pYou have suprise on your side!            You move first.  (Click Mouse)", 30, 100, -1, 6001);
			break;
		case -1:
			flashmessage5("\pThey have suprised you!                   They move first. (Click Mouse)", 30, 100, -1, 6001);
			break;
	}

	if (!indung) saveland(landlevel);
	else saveland(dunglevel);

	sound(10049);
	updatefat(0, 0, 1);
	combatmap();
	combatsetup(0, suprise, mode);
	if (indung && (viewtype == 1))
		SelectWindow(look);

	/********** main combat turn loop **********/
	while (incombat_s) {
		if (killmon >= numenemy) {
			incombat_s = 0;
			if (!indung) loadland(landlevel, 1);
			else loadland(dunglevel, 1);
			return;
		}

		GetMouse(&point);
		key = 0;
		if (!suspended) {
			if (!PtInRect(point, &lookrect)) {
				SetCCursor(sword);
				lastdir = 20;
			} else {
				updatearrow(0);
			}
		}

		/********** monster AI turn **********/
		if (monsterturn_s) {
			SystemTask();
			if (Button()) {
				GetMouse(&gTheEvent.where);
				LocalToGlobal(&gTheEvent.where);
				thePart = FindWindow(gTheEvent.where, &whichWindow);
				if (thePart == inMenuBar) {
					freemem = MaxMem(&grow);
					menuChoice = MenuSelect(gTheEvent.where);
					HandleMenuChoice();
					if (combat_abort) return;
				}
			}
			didcast = false;
			monster[monsterup].pad4_a = 1;
			if (monster[monsterup].condition[0]) goto startmove;

			if (Rand(100) <= monster[monsterup].attacks[5][2]) {
				if (!checkforenemy(1)) {
					monster[monsterup].weapon = monster[monsterup].items[1];
					loaditem_515(monster[monsterup].weapon);
					loadspell2(item.sp2);
					goto missle;
				} else {
					monster[monsterup].weapon = monster[monsterup].items[0];
				}
			}

			if (Rand(100) > monster[monsterup].attacks[4][3]) goto domove;

tryspell:
			if (!monster[monsterup].condition[5] &&
			    !monster[monsterup].condition[29] &&
			    !monster[monsterup].condition[39] &&
			    !monster[monsterup].condition[1] &&
			    !nomagic_mon_515 &&
			    !monster[monsterup].pad4_c) {
				for (spellloop = 0; spellloop < monster[monsterup].pad2a_0[7]; spellloop++) {
					for (t = 0; t < 30; t++) {
						spellpick = randrange(0, 9);
						if (*(short *)(monster[monsterup].pad2b + 6 + spellpick * 2) > 1100) goto good;
					}
					goto nospell;

good:
					loadspell2(*(short *)(monster[monsterup].pad2b + 6 + spellpick * 2));
					/* Changed in 3.3: 110 combatant slots */
					for (t = 0; t < 110; t++) track[t] = 0;

					/* Added in 3.3: spell target type 12 (all combatants) */
					if (spellinfo[23] == 12) {
						for (t = 0; t <= charnum; t++) {
							if (c[t].inbattle) track[t] = 1;
						}
						for (t = 0; t < nummon; t++) {
							if (monster[t].stamina > 0) track[t + 10] = 1;
						}
						inspell_s = true;
						combatupdate2(monsterup + 10);
						showspellinfo();
						resolvespell();
					} else if (spellinfo[23] == 9) {
						for (t = 0; t <= charnum; t++) {
							if (monster[monsterup].traiter == c[t].traiter && c[t].inbattle) track[t] = 1;
						}
						for (t = 0; t < nummon; t++) {
							if (monster[monsterup].traiter == monster[t].traiter && monster[t].stamina > 0) track[t + 10] = 1;
						}
						inspell_s = true;
						combatupdate2(monsterup + 10);
						showspellinfo();
						monster[monsterup].pad4_a = 0;
						resolvespell();
					} else if (spellinfo[23] == 10) {
						for (t = 0; t <= charnum; t++) {
							if (monster[monsterup].traiter != c[t].traiter && c[t].inbattle) track[t] = 1;
						}
						for (t = 0; t < nummon; t++) {
							if (monster[monsterup].traiter != monster[t].traiter && monster[t].stamina > 0) track[t + 10] = 1;
						}
						inspell_s = true;
						combatupdate2(monsterup + 10);
						showspellinfo();
						monster[monsterup].pad4_a = 0;
						resolvespell();
					} else {
missle:
						targetindex = 0;
						cleartarget();
						powerlevel = Rand(7);
						spellrange = abs(spellinfo[0] + spellinfo[1] * powerlevel);
						targetsleft = getrange(monsterup + 10, monster[monsterup].traiter, spellinfo[8]);
						if (!targetsleft) goto alloutofrange;
						if (!spellinfo[23]) powerlevel = Rand(targetsleft);
						if (powerlevel > 7) powerlevel = 7;

retrypower:
						while (spellinfo[10] * powerlevel > monster[monsterup].pad64[0]) {
							powerlevel--;
							if (!powerlevel) goto alloutofrange;
						}
						targetnum = powerlevel;
						if (spellinfo[23] > 0) targetnum = 1;
						targetsleft = targetnum;

						if (monster[monsterup].size) spellrange++;
						if (monster[monsterup].size == 3) spellrange++;

						/* Changed in 3.3: smart AoE target scoring vs random for shape 3/10 */
						if (spellinfo[23] == 3 && spellinfo[24] == 10 && range[111] < spellrange) {
							for (t = 0; t < 100; t++) {
								temp = Rand(10 + nummon) - 1;
								if (range[temp] <= spellrange) goto gotaoe;
							}
							goto alloutofrange;
gotaoe:
							if (temp < 9) {
								target[0][0] = pos[temp][0] + fieldx;
								target[0][1] = pos[temp][1] + fieldy;
							} else {
								target[0][0] = monpos[temp - 10][0] + fieldx;
								target[0][1] = monpos[temp - 10][1] + fieldy;
							}
						} else if (spellinfo[23] > 1 && range[111] < spellrange) {
							for (temp = 0; temp < 110; temp++) {
								if (range[temp] <= spellrange) {
									if (temp < 9) {
										target[0][0] = pos[temp][0] + fieldx;
										target[0][1] = pos[temp][1] + fieldy;
									} else {
										target[0][0] = monpos[temp - 10][0] + fieldx;
										target[0][1] = monpos[temp - 10][1] + fieldy;
									}
									t = spelltargets(0, -1, TRUE, 0);
									if (t > bestscore) {
										bestscore = t;
										bestx = target[0][0];
										besty = target[0][1];
									}
								}
							}
							if (!bestscore) {
								if (powerlevel >= 2 && spellinfo[23] == 4) {
									powerlevel--;
									goto retrypower;
								}
								goto alloutofrange;
							}
							bestscore = 0;
							target[0][0] = bestx;
							target[0][1] = besty;
						} else {
							if (spellinfo[23] > 1 || range[111] > spellrange) goto alloutofrange;
							targetnum = 0;
							pass = 0;
							while (targetsleft) {
								while (++pass < 101) {
									pick = Rand(10 + nummon) - 1;
									if (range[pick] <= spellrange) {
										/* Added in 8r1: line-of-sight check for monster ranged spells */
										if (spellinfo[0] + spellinfo[1] > 0) {
											short mx, my, tx, ty;
											mx = monpos[monsterup][0];
											my = monpos[monsterup][1];
											if (pick < 10) {
												tx = pos[(short)pick][0];
												ty = pos[(short)pick][1];
											} else {
												tx = monpos[(short)pick - 10][0];
												ty = monpos[(short)pick - 10][1];
											}
											if (!cansee(mx, my, tx, ty)) goto duppick;
										}
										for (t = 0; t < 7; t++) {
											if (pick == target[t][0]) goto duppick;
										}
										target[targetindex][0] = pick;
										if (pick < 9) target[targetindex][1] = 1;
										else target[targetindex][1] = 2;
										targetindex++;
										targetsleft--;
										targetnum++;
										goto nexttar;
									}
duppick:
									;
								}
								pass = 0;
								if (!targetnum) goto alloutofrange;
								break;
nexttar:
								;
							}
						}

						monster[monsterup].pad4_a = 0;
						monster[monsterup].movement = 0;
						monster[monsterup].pad64[0] -= spellinfo[10] * powerlevel;
						inspell_s = true;
						combatupdate2(monsterup + 10);
						if (spellinfo[27] == 9) {
							finddxdy(monsterup + 10, target[0][0]);
							powerlevel = 1;
						}
						showtargets(0);
						showspellinfo();
						/* Added in 3.3: random rotation for directional spells */
						if (spellinfo[6]) rotate = Rand(4) - 1;
						castspell_anim(targetnum, monsterup + 10);
					}
					didcast = true;
				}

alloutofrange:
nospell:
				monstercasting++;
				cleartarget();
				if (didcast) goto endmonturn;
domove:
				if (!monster[monsterup].condition[1]) checkforenemy(0);
			}

startmove:
			{
				short scanidx = 0;
				short retries;
				Boolean scanning;
				short tx, ty;

				if (numenemy - killmon < 1) goto endmonturn;
				while (monster[monsterup].movement > 0 &&
				       monster[monsterup].attacknum < monster[monsterup].pad2a_0[6] + monster[monsterup].pad6_a5[0] &&
				       !monster[monsterup].condition[1]) {
					scanning = false;
					scanidx = 0;
					retries = 0;
					if (numenemy - killmon < 1) goto endmonturn;
					if (monster[monsterup].target < -1) monster[monsterup].target = -1;
					if (monster[monsterup].target == -1 ||
					    monster[monsterup].target == 9 ||
					    (monster[monsterup].target < 9 && (!c[monster[monsterup].target].inbattle || monster[monsterup].traiter == c[monster[monsterup].target].traiter)) ||
					    (monster[monsterup].target > 9 && (monster[monsterup].target - 10 >= nummon || monster[monsterup].target - 10 >= 100 || monster[monsterup].traiter == monster[monster[monsterup].target - 10].traiter || monster[monster[monsterup].target - 10].stamina < 1))) {
picktarget:
						if (!scanning) {
							if (++retries > 500) {
								monster[monsterup].target = -1;
								break;
							}
							temp = Rand(10 + nummon) - 1;
						}
checktarget:
						if (temp >= 10 + nummon || temp >= 110) {
							monster[monsterup].target = -1;
							break;
						}
						if (temp > charnum && temp < 10) {
							if (scanning) { monster[monsterup].target = (char)scanidx; temp = scanidx++; }
							goto picktarget;
						}
						if (temp > 9) {
							if (monster[monsterup].traiter != monster[temp - 10].traiter && monster[temp - 10].stamina > 0) goto gottarget;
							if (scanning) { monster[monsterup].target = (char)scanidx; temp = scanidx++; }
							goto picktarget;
						}
						if (monster[monsterup].traiter == c[temp].traiter || !c[temp].inbattle) {
							if (scanning) { monster[monsterup].target = (char)scanidx; temp = scanidx++; }
							goto picktarget;
						}
gottarget:
						monster[monsterup].target = temp;
					}
					if (monster[monsterup].target < 0 || monster[monsterup].target == 9 ||
					    (monster[monsterup].target > 9 && (monster[monsterup].target - 10 >= nummon || monster[monsterup].target - 10 >= 100))) {
						monster[monsterup].target = -1;
						break;
					}
					if (monster[monsterup].target < 10) {
						tx = pos[(short)monster[monsterup].target][0];
						ty = pos[(short)monster[monsterup].target][1];
					} else {
						tx = monpos[(short)monster[monsterup].target - 10][0];
						ty = monpos[(short)monster[monsterup].target - 10][1];
					}
					if (!cansee(monpos[monsterup][0], monpos[monsterup][1], tx, ty)) {
						if (scanidx < 10 + nummon && scanidx < 110) {
							monster[monsterup].target = (char)scanidx;
							temp = scanidx++;
							scanning = true;
							goto checktarget;
						}
						monster[monsterup].target = -1;
						break;
					}
					if (!movemonster()) {
						checkforenemy(0);
						if (monstercasting > 1 || !monster[monsterup].attacks[4][3] || monstercastblock) goto endmonturn;
						monstercasting += 2;
						monster[monsterup].movement = 0;
						if (monster[monsterup].pad4_c || monster[monsterup].condition[5] ||
						    monster[monsterup].condition[29] || monster[monsterup].condition[39] ||
						    monster[monsterup].condition[1]) goto endmonturn;
						goto tryspell;
					}
					if (monster[monsterup].condition[1]) goto endmonturn;
					checkforenemy(0);
					combatupdate(q[lightthresh]);
				}
			}
			if (monster[monsterup].condition[0]) checkforenemy(0);
			if (monstercasting > 1 || !monster[monsterup].attacks[4][3] || monstercastblock) goto endmonturn;
			monstercasting = 2;
			monster[monsterup].movement = 0;
			if (!monster[monsterup].pad4_c) goto tryspell;
endmonturn:
			getup(0);
		}

		/********** player auto-combat & event loop **********/
		if ((combat_flag_auto || c[charup].condition[25]) && q[lightthresh] < 9 && q[lightthresh] > -1) goto doaction;

		/* Added in 3.3: per-character auto-combat toggle */
		if (q[lightthresh] < 9 && q[lightthresh] > -1 && autocombat[q[lightthresh]] &&
		    !c[q[lightthresh]].condition[0] && !c[q[lightthresh]].condition[26] &&
		    c[q[lightthresh]].stamina > 0 && c[q[lightthresh]].inbattle) {
			if (!Button()) {
				combat_flag_auto = 1;
				c[q[lightthresh]].condition[25] = 1;
			} else {
				autocombat[q[lightthresh]] = 0;
				buttonrect = (*autoctrl[q[lightthresh]])->contrlRect;
				sound(141);
				upbutton(1);
			}
		}

		for (;;) {
			if (BitAnd(gTheEvent.modifiers, 0x0400)) warn(21);
			SystemTask();
			GetNextEvent(everyEvent, &gTheEvent);
			if (IsDialogEvent(&gTheEvent)) {
				DialogSelect(&gTheEvent, &dlg_4bca, &itemHit);
				if (gTheEvent.what != keyDown) goto loopend;
				goto dokey;
			}

			switch (gTheEvent.what) {
				case updateEvt:
					BeginUpdate(look);
					EndUpdate(look);
					BeginUpdate(win_3f58);
					EndUpdate(win_3f58);
					BeginUpdate(mainwin);
					EndUpdate(mainwin);
					if (win_4052) {
						BeginUpdate(win_4052);
						EndUpdate(win_4052);
					}
					goto loopend;

				case osEvt:
					if ((gTheEvent.message >> 24) == 1) {
						if (!suspended) {
							suspended = 1;
						} else {
							freemem = MaxMem(&grow);
							suspended = 0;
							updatemain(1, 0);
							combatupdate2(charup);
							centerfield(pos[charup][0], pos[charup][1]);
							updatecontrols();
							FlushEvents(everyEvent, 0);
						}
					}
					goto loopend;

				case mouseDown:
					if (BitAnd(gTheEvent.modifiers, cmdKey)) {
						if (PtInRect(point, &lookrect)) {
							combatinfo(charup);
							break;
						}
					}
					thePart = FindWindow(gTheEvent.where, &whichWindow);
					switch (thePart) {
						case inMenuBar:
							freemem = MaxMem(&grow);
							menuChoice = MenuSelect(gTheEvent.where);
							HandleMenuChoice();
							if (combat_abort) return;
							break;
						case inContent:
							if (q[lightthresh] < 9 && q[lightthresh] > -1) {
								SetPort(mainwin);
								GlobalToLocal(&gTheEvent.where);
								point = gTheEvent.where;
								SetRect(&holdrect, 308 + gHOffset, 321 + gVOffset, 640 + gHOffset, 460 + gVOffset);
								thePart = FindControl(gTheEvent.where, mainwin, &theControl);
								if (PtInRect(gTheEvent.where, &holdrect)) {
									key = 0;
									buttonrect.top = 367 + gVOffset;
									buttonrect.bottom = buttonrect.top + 34;
									buttonrect.left = 522 + gHOffset;
									buttonrect.right = buttonrect.left + 34;
									if (PtInRect(gTheEvent.where, &buttonrect)) theControl = turn;

									buttonrect.top = 326 + gVOffset;
									buttonrect.bottom = buttonrect.top + 18;
									buttonrect.left = 364 + gHOffset;
									buttonrect.right = buttonrect.left + 49;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x0567;

									buttonrect.left = 470 + gHOffset;
									buttonrect.right = buttonrect.left + 50;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x0366;

									buttonrect.left = 417 + gHOffset;
									buttonrect.right = buttonrect.left + 49;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x0264;

									buttonrect.top = 346 + gVOffset;
									buttonrect.bottom = buttonrect.top + 18;
									buttonrect.left = 364 + gHOffset;
									buttonrect.right = buttonrect.left + 102;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x0f72;

									buttonrect.top = 386 + gVOffset;
									buttonrect.bottom = buttonrect.top + 18;
									buttonrect.left = 428 + gHOffset;
									buttonrect.right = buttonrect.left + 38;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x2d6e;

									buttonrect.top = 386 + gVOffset;
									buttonrect.bottom = buttonrect.top + 18;
									buttonrect.left = 364 + gHOffset;
									buttonrect.right = buttonrect.left + 60;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x0b62;

									buttonrect.left = 470 + gHOffset;
									buttonrect.right = buttonrect.left + 50;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x2370;

									buttonrect.top = 366 + gVOffset;
									buttonrect.bottom = buttonrect.top + 18;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x0863;

									buttonrect.left = 364 + gHOffset;
									buttonrect.right = buttonrect.left + 54;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x0e65;

									SetRect(&buttonrect, 422 + gHOffset, 366 + gVOffset, 466 + gHOffset, 384 + gVOffset);
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x2075;

									/* Added in 3.3: Turn and Weapon buttons */
									buttonrect.top = 346 + gVOffset;
									buttonrect.bottom = buttonrect.top + 18;
									buttonrect.left = 522 + gHOffset;
									buttonrect.right = buttonrect.left + 44;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x1174;

									buttonrect.top = 326 + gVOffset;
									buttonrect.bottom = buttonrect.top + 18;
									buttonrect.left = 522 + gHOffset;
									buttonrect.right = buttonrect.left + 44;
									if (PtInRect(gTheEvent.where, &buttonrect)) key = 0x0d77;

									if (key) goto gotkey;
								}
								goto doaction;
							}
							break;
					}
					goto loopend;

				case keyDown:
				case autoKey:
dokey:
					if (BitAnd(gTheEvent.modifiers, cmdKey)) {
						menuChoice = MenuKey((char)BitAnd(gTheEvent.message, charCodeMask));
						freemem = MaxMem(&grow);
						HandleMenuChoice();
						if (combat_abort) return;
					}
					/* Added in 3.3: Option+keypad pans combat viewport */
					if (BitAnd(gTheEvent.modifiers, optionKey)) {
						key = gTheEvent.message;
						checkkeypad(0);
						centerfield(deltax * 2 + 5, deltay * 2 + 5);
						deltay = deltax = 0;
						key = 0;
						theControl = 0L;
						goto loopend;
					}
					theControl = 0L;
					key = gTheEvent.message;
					checkkeypad(0);
					SetPort(look);
gotkey:
					quickspell = 0;
					switch (key) {
						case 0x1231: quickspell = 1; break;
						case 0x1332: quickspell = 2; break;
						case 0x1433: quickspell = 3; break;
						case 0x1534: quickspell = 4; break;
						case 0x1735: quickspell = 5; break;
						case 0x1636: quickspell = 6; break;
						case 0x1a37: quickspell = 7; break;
						case 0x1c38: quickspell = 8; break;
						case 0x1939: quickspell = 9; break;
						case 0x1d30: quickspell = 10; break;
						case 0x0061:
							theControl = btn_a3cc;
							break;
						case 0x0173:
							theControl = btn_a3e4;
							goto doaction;
						case 0x256c:
							theControl = btn_a3e8;
							goto doaction;
						case 0x2269:
							theControl = btn_items;
							break;
						case 0x1174:
							buttonrect.top = 346 + gVOffset;
							buttonrect.left = 522 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 44;
							downbutton(1);
							theControl = combatitem;
							break;
						case 0x0d77:
							buttonrect.top = 326 + gVOffset;
							buttonrect.left = 522 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 44;
							downbutton(1);
							theControl = btn_weapon;
							break;
						case 0x0567:
							buttonrect.top = 326 + gVOffset;
							buttonrect.left = 364 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 49;
							sound(10121);
							downbutton(1);
							c[charup].guarding = 1;
							getup(0);
							break;
						case 0x0b62:
							buttonrect.top = 386 + gVOffset;
							buttonrect.left = 364 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 60;
							downbutton(1);
							if (!has_action) {
								warn(84);
								upbutton(1);
							} else {
								flashmessage5("\pSelect character to bandage.", 30, 100, -1, 10105);
								SetPort(mainwin);
								getchoice(0, 0, 1);
								SetPort(look);
								flashmessage5("", 30, 100, -1, 0);
								SetPort(mainwin);
								for (t = 0; t <= charnum; t++) {
									if (track[t]) {
										c[t].bleeding = 0;
										updatepictbox(t, 1, 0);
									}
								}
								getup(0);
							}
							break;
						case 0x0f72:
							buttonrect.top = 346 + gVOffset;
							buttonrect.left = 364 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 102;
							downbutton(1);
							showrange(0);
							centerfield(screensize ? 7 : 5, screensize ? 6 : 5);
							FlushEvents(everyEvent, 0);
							upbutton(1);
							goto backfromrange;
						case 0x0264:
							if (c[charup].movement == c[charup].movementmax) {
								c[charup].attacks -= c[charup].attackbonus + c[charup].normattacks;
								buttonrect.top = 326 + gVOffset;
								buttonrect.left = 417 + gHOffset;
								buttonrect.bottom = buttonrect.top + 18;
								buttonrect.right = buttonrect.left + 49;
								downbutton(1);
								temp = 0;
								for (ttt = lightthresh + 1; ttt < 110; ttt++) {
									if (q[ttt] > -1) {
										if (q[ttt] < 9) {
											if (c[q[ttt]].inbattle && !c[q[ttt]].condition[1]) {
												temp = 1;
												break;
											}
										} else if (q[ttt] > 9 && q[ttt] - 10 < nummon) {
											if (monster[q[ttt] - 10].stamina > 0 && !monster[q[ttt] - 10].condition[1]) {
												temp = 1;
												break;
											}
										}
									}
								}
								if (temp) {
									delaywho = q[lightthresh];
									for (ttt = lightthresh; ttt < 109; ttt++) {
										q[ttt] = q[ttt + 1];
										if ((q[ttt] < 9) && (q[ttt] > -1)) c[q[ttt]].position--;
									}
									q[109] = delaywho;
									c[delaywho].position = 109;
									lightthresh--;
								}
								getup(1);
							} else {
								warn(59);
								SetPort(mainwin);
								RGBBackColor(&greycolor);
							}
							break;
						case 0x2e6d:
							buttonrect.top = 346 + gVOffset;
							buttonrect.left = 470 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 50;
							downbutton(1);
							centerfield(point.h / 32, point.v / 32);
							upbutton(1);
							break;
						case 0x2d6e:
							buttonrect.top = 386 + gVOffset;
							buttonrect.left = 428 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 38;
							downbutton(1);
							holdrect = buttonrect;
							nexttarget(1);
							buttonrect = holdrect;
							upbutton(1);
							break;
						case 0x2370:
							buttonrect.top = 386 + gVOffset;
							buttonrect.left = 470 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 50;
							downbutton(1);
							nexttarget(-1);
							buttonrect.top = 386 + gVOffset;
							buttonrect.left = 470 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 50;
							upbutton(1);
							break;
						case 0x0863:
							buttonrect.top = 366 + gVOffset;
							buttonrect.left = 470 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 50;
							sound(147);
							downbutton(1);
							tarindex = lightthresh;
							nexttarget(0);
							buttonrect.top = 366 + gVOffset;
							buttonrect.left = 470 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 50;
							upbutton(1);
							break;
						case 0x0e65:
							/* Changed in 3.3: 'e' = Escape / Flee combat */
							buttonrect.top = 366 + gVOffset;
							buttonrect.left = 364 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 54;
							downbutton(1);
							getrange(charup, 0, 0);
							if (range[111] < 10) {
								warn(81);
								upbutton(1);
							} else if (!c[charup].condition[1] && !c[charup].traiter &&
							           !c[charup].condition[29] && !c[charup].condition[2] &&
							           !c[charup].condition[6]) {
								if (question3("\pEmbrace Cowardice", "\pStay and Fight") == 2) {
									bodyground(charup, 0);
									bodyfield(charup);
									pos[charup][0] = pos[charup][1] = c[charup].position = q[lightthresh] = -1;
									c[charup].inbattle = 0;
									c[charup].stat_s12 += 200;
									updatelight(charup, 0);
									party_fled = 0;
									for (t = 0; t <= charnum; t++) {
										if (c[t].inbattle && !c[t].traiter) party_fled = 1;
									}
									if (!party_fled) {
										killmon = numenemy;
										fled_flag = 1;
									}
									getup(0);
								}
							} else {
								warn(83);
								upbutton(1);
							}
							break;
						case 0x2075:
							/* Changed in 3.3: 'u' = Undo last move */
							buttonrect.top = 366 + gVOffset;
							buttonrect.left = 422 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 44;
							downbutton(1);
							if (!has_action ||
							    prevx < 0 || prevx >= 90 || prevy < 0 || prevy >= 90 ||
							    (field[(short)prevx][(short)prevy] < 1000 && field[(short)prevx][(short)prevy] != charup)) {
								warn(82);
								upbutton(1);
							} else if (!c[charup].condition[1] && !c[charup].traiter && !c[charup].condition[29]) {
								sound(664);
								c[charup].attacks -= c[charup].attackbonus + c[charup].normattacks;
								drawbody(charup, 1, 0);
								bodyfield(charup);
								pos[charup][0] = prevx - fieldx;
								pos[charup][1] = prevy - fieldy;
								prevtile[charup] = field[prevx][prevy];
								field[prevx][prevy] = charup;
								SetPort(look);
								lightthresh--;
								SetPort(mainwin);
								getup(0);
							}
							break;
						case 0x0366:
							buttonrect.top = 326 + gVOffset;
							buttonrect.left = 470 + gHOffset;
							buttonrect.bottom = buttonrect.top + 18;
							buttonrect.right = buttonrect.left + 50;
							downbutton(1);
							c[charup].guarding = 0;
							c[charup].movement = 0;
							getup(0);
							break;
					}

					/* Added in 3.3: quick-spell hotkey dispatch (1-0) */
					if (quickspell) {
						if (charup < 6) {
							castcaste = quickspells[charup][quickspell - 1].caste;
							castlevel = quickspells[charup][quickspell - 1].level;
							castnum = quickspells[charup][quickspell - 1].num;
							powerlevel = quickspells[charup][quickspell - 1].power;
							loadspell(castcaste, castlevel, castnum);
							c[charup].stat_spellscast++;
							last_cast_flag_515 = 1;
						}
						if (!BitAnd(gTheEvent.modifiers, 0x0100)) {
							SetPort(mainwin);
							MoveTo(330 + gHOffset, 315 + gVOffset);
							TextMode(1);
							ForeColor(yellowColor);
							box.left = 324 + gHOffset;
							box.right = 640 + gHOffset;
							box.top = 300 + gVOffset;
							box.bottom = 320 + gVOffset;
							EraseRect(&box);
							MoveTo(330 + gHOffset, 315 + gVOffset);
							GetIndString(tempstr, (castcaste + 1) * 1000 + castlevel, castnum + 1);
							if (!powerlevel) {
								DrawString("\pUndefined Spell");
								MoveTo(330 + gHOffset, 315 + gVOffset);
								sound(-143);
							} else {
								DrawString(tempstr);
								DrawString("\p X ");
								NumToString(powerlevel, tempstr);
								DrawString(tempstr);
							}
						} else {
							if (c[charup].spellpoints < abs(spellinfo[10] * powerlevel)) {
								theControl = btn_a3e4;
							} else if (incombat_s && !spellinfo[28]) {
								sound(143);
							} else if (!incombat_s && !spellinfo[29]) {
								sound(143);
							} else if (!powerlevel) {
								sound(143);
							} else {
								c[charup].spellpoints -= abs(spellinfo[10] * powerlevel);
								lastspell[charup][0] = castlevel;
								lastspell[charup][1] = castnum;
								lastpower[charup] = powerlevel;
								quickcast_flag = 1;
								char_casted[charup] = 1;
								theControl = btn_a3e4;
							}
						}
					}

					if (theControl && q[lightthresh] < 9 && q[lightthresh] > -1) {
						if (killparty > charnum) partyloss(0);
						combatchoice();
						if (c[charup].attacks < 2) getup(0);
					}
					goto loopend;

				default:
					goto loopend;
			}
backfromrange:
			;
		}

doaction:
		combatchoice();
		if (!incombat_s) return;
		post_combatchoice();
		if (c[charup].attacks < 2) {
			getup(0);
		} else {
			if (!inwindow(charup)) nexttarget(0);
		}
loopend:
		;
	}
}
