/* Realmz 6.1.2 -- centerpict.c */
/****************************** updatemusic (0xA00598A4, 244B) *******************************/
/* Selects ambient music track based on boat, dungeon, and overland terrain type. */
void updatemusic(void)
{
	if (inboat) {
		music(-2, 9);
		return;
	}
	if (indung && !incombat) {
		music(-2, 2);
		return;
	}
	if (!incombat) {
		switch (land_type_515) {
		case 0:  music(-2, 1);  break;
		case 3:  music(-2, 4);  break;
		case 4:  music(-2, 3);  break;
		case 5:  music(-2, 12); break;
		case 6:  music(-2, 15); break;
		case 7:  music(-2, 16); break;
		case 8:  music(-2, 17); break;
		case 9:  music(-2, 13); break;
		case 10: music(-2, 14); break;
		}
	}
}

/****************************** centerpict (0xA002FA80, 2218B) *******************************/
/* Center and redraw the overland 10x10 tile viewport (or dungeon walls if indung). */
void centerpict(void)
{
	Boolean isnote = 0;
	Boolean isflag3 = 0;
	Boolean issecret = 0;
	long tempy;
	register short tt, t;
	short tempicon;
	Rect tile32, source, bitrect, copyrect;

	SetRect(&tile32, 0, 0, 32, 32);
	updatemusic();
	tile_flag_s = 0;
	lookrect.left = 0;

	if (indung) {
		if (editon == 1) {
			templong = themap.startx;
			tempy = themap.starty;
			updatewalls(templong, tempy);
			editon = 0;
		} else if (dung_flag_95d4 == 1 && dung_flag_98c8) {
			UpdateWindow(0);
		} else {
			updatewalls(floorx - 10, floory - 10);
		}
		SetPort(mainwin);
		return;
	}

	if (FrontWindow() != look && FrontWindow() != otherwin_a43c) {
		SelectWindow(look);
		SetPort(look);
	}

	/********** recenter party viewport on (5,5) and clamp to [0..80] **********/
	partyx += lookx - 5;
	partyy += looky - 5;
	lookx = 5;
	looky = 5;

	if (partyx < 0) {
		lookx += partyx;
		partyx = 0;
	} else if (partyx > 80) {
		lookx += partyx - 80;
		partyx = 80;
	}
	if (partyy < 0) {
		looky += partyy;
		partyy = 0;
	} else if (partyy > 80) {
		looky += partyy - 80;
		partyy = 80;
	}
	if (looky > 9) looky = 9;
	else if (looky < 0) looky = 0;
	if (lookx > 9) lookx = 9;
	else if (lookx < 0) lookx = 0;

	/* Added in 3.3: update fog-of-war visibility around party */
	cansee2(lookx, looky);
	xy(0);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	/********** render 10x10 overland tile grid into offscreen gbuff1 **********/
	icon.top = -32;
	icon.bottom = 0;
	for (tt = partyy; tt < partyy + 10; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = partyx; t < partyx + 10; t++) {
			icon.left += 32;
			icon.right += 32;
			/* Changed in 5.1.5: fog-of-war unexplored tile gated by fog_flag_515, icon 252 */
			if (!explored[t][tt] && fog_flag_515) {
				fastplot(252, icon, 0, 1);
				continue;
			}
			tempicon = field[t][tt];
			if (tempicon >= 0) {
				if (BitTst(&tempicon, 1L)) {
					BitClr(&tempicon, 1L);
					isnote = 1;
				}
				if (BitTst(&tempicon, 2L)) {
					BitClr(&tempicon, 2L);
					isflag3 = 1;
				}
				if (tempicon > 999) {
					tempicon -= 1000;
					if (tempicon > 999) {
						tempicon -= 1000;
						issecret = 1;
						if (tempicon > 999) {
							tempicon -= 1000;
							issecret = 0;
						}
					}
				}
				if (tempicon < 201) {
					tempicon--;
					source.top = (tempicon / 20) * 32;
					source.left = (tempicon % 20) * 32;
					source.right = source.left + 32;
					source.bottom = source.top + 32;
					CopyBits((BitMap *)*gthePixels, *gbuff1, &source, &icon, 0, 0L);
					if (issecret) {
						fastplot(251, icon, 36, 1);
						issecret = 0;
					}
					if (isnote) {
						fastplot(231, icon, 36, 1);
						isnote = 0;
					}
					if (isflag3) {
						fastplot(253, icon, 36, 1);
						isflag3 = 0;
					}
					continue;
				}
			} else {
				if (tempicon < -1999) tempicon += 2000;
				else if (tempicon < -999) tempicon += 1000;
			}
			fastplot(base_tile_515[land_type_515], icon, 0, 1);
			iconhand = GetCIcon(tempicon);
			if (iconhand) {
				SetPort(mainwin);
				PlotCIcon(&icon, iconhand);
				SetPort(look);
				/* Added in 3.3: support oversized (>32px) CIcon tiles */
				if ((**iconhand).iconPMap.bounds.right > 32) icon.left -= 32;
				if ((**iconhand).iconPMap.bounds.bottom > 32) icon.top -= 32;
				CopyBits((BitMap *)*iconhand, *gbuff1, &(**iconhand).iconPMap.bounds, &icon, 36, 0L);
				if ((**iconhand).iconPMap.bounds.right > 32) icon.left += 32;
				if ((**iconhand).iconPMap.bounds.bottom > 32) icon.top += 32;
				DisposCIcon(iconhand);
			}
		}
	}

	/********** compute darkness lantern mask rect if area is dark **********/
	if (randlevel.tail_odd) {
		copyrect.top = looky * 32 - 160;
		copyrect.bottom = copyrect.top + 320;
		copyrect.left = lookx * 32 - 160;
		copyrect.right = copyrect.left + 320;
		SectRect(&lookrect, &copyrect, &copyrect);
		SetRect(&bitrect, 0, 0, 320, 320);
		temp = copyrect.bottom - copyrect.top;
		if (temp < 320) {
			if (looky > 5) bitrect.bottom = temp;
			else bitrect.top = 320 - temp;
		}
		temp = copyrect.right - copyrect.left;
		if (temp < 320) {
			if (lookx > 5) bitrect.right = temp;
			else bitrect.left = 320 - temp;
		}
	}

	/********** draw party/camp/boat icon on top of tile buffer **********/
	if (charnum > 5) charnum = 5;
	if (charnum < 0) charnum = 0;
	if (party_icon_9927) iconhand = GetCIcon(145);
	else if (in_horse) {
		if (land_type_515 == 10) iconhand = GetCIcon(13008 - killparty);
		else iconhand = GetCIcon(13006 - killparty);
	}
	else if (inboat) iconhand = GetCIcon(178);
	else if (custom_party_icon_515[land_type_515] == 0)
		iconhand = GetCIcon((unsigned short)party_icon_alt_515 * 11 + 175);
	else
		iconhand = GetCIcon(party_pict + 9500 - (unsigned short)party_icon_alt_515 * 500);

	icon.top = looky * 32;
	icon.left = lookx * 32;
	icon.bottom = icon.top + 32;
	icon.right = icon.left + 32;
	SetPort(mainwin);
	if (iconhand) PlotCIcon(&icon, iconhand);
	SetPort(look);
	if (iconhand) {
		CopyBits((BitMap *)*iconhand, *gbuff1, &(**iconhand).iconPMap.bounds, &icon, 36, 0L);
		DisposCIcon(iconhand);
	}

	/********** blit offscreen buffer to look window (with dark mask if needed) **********/
	if (!randlevel.tail_odd) {
		CopyBits(*gbuff1, &look->portBits, &lookrect, &lookrect, 0, 0L);
	} else {
		CopyBits(*gdarkPixels, *gbuff2, &tiny[15], &lookrect, 0, 0L);
		CopyMask(*gbuff1, &((GrafPtr)gw1)->portBits, *gbuff2, &copyrect, &bitrect, &copyrect);
		CopyBits(*gbuff2, &look->portBits, &lookrect, &lookrect, 0, 0L);
	}
	SetPort(mainwin);
}

/****************************** nexttarget (CODE 3 + 0x31AC, 328B) ***************************/
/* Cycle through the combat turn queue (q[1..109]) in direction `dir` and center on target. */
short nexttarget(dir)
char dir;
{
	char who, target;

	/********** find next active combatant in queue ***************/
	/* Changed in 3.3: queue size expanded to 109 (was 56) */
	do {
		tarindex += dir;
		if (tarindex > 109) tarindex = 1;
		if (tarindex < 1) tarindex = 109;
		who = q[tarindex];
	} while (who == -1);
	target = who;
	/********** center combat viewport on party member or monster **********/
	/* Changed in 3.3: check stamina > 0 before centering */
	if (target < 9 && c[target].stamina > 0) {
		centerfield(pos[target][0] - (spellx - 5) * inspell_s, pos[target][1] - (spelly - 5) * inspell_s);
	} else if (monster[target - 10].stamina > 0) {
		centerfield(monpos[target - 10][0] - (spellx - 5) * inspell_s, monpos[target - 10][1] - (spelly - 5) * inspell_s);
	}
	if (dir) sound(147);
	drawbody(target, 1, 0);
	flashflag = 1;
	combatupdate2(target);
	flashflag = 0;
	return 0;
}
