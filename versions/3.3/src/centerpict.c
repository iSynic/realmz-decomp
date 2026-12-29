/* Realmz 3.3 -- centerpict.c */
/****************************** centerpict (CODE 3 + 0x29B0, 2044B) **************************/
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

	/* Added in 3.3: init 32x32 rect and pre-draw hook */
	SetRect(&tile32, 0, 0, 32, 32);
	helper_217_seg12();
	tile_flag_s = 0;
	lookrect.left = 0;

	if (indung) {
		if (editon == 1) {
			templong = themap.startx;
			tempy = themap.starty;
			updatewalls(templong, tempy);
			editon = 0;
		} else if (dung_flag_95d4 == 1 && dung_flag_98c8) {
			helper_220_seg17(0);
		} else {
			updatewalls(floorx - 10, floory - 10);
		}
		SetPort(mainwin);
		return;
	}

	if (FrontWindow() != look && FrontWindow() != otherwin_a43c) {
		SelectWindow(look);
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
	helper_273_seg15(lookx, looky);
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
			/* Added in 3.3: fog-of-war unexplored tile in mode 4 */
			if (!explored[t][tt] && cur_mode == 4) {
				fastplot(52, icon, 0, 1, 1);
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
						fastplot(51, icon, 36, 1, 1);
						issecret = 0;
					}
					if (isnote) {
						fastplot(168, icon, 36, 1, 0);
						isnote = 0;
					}
					if (isflag3) {
						if (cur_mode != 4) fastplot(53, icon, 36, 1, 1);
						isflag3 = 0;
					}
					continue;
				}
			} else {
				if (tempicon < -1999) tempicon += 2000;
				else if (tempicon < -999) tempicon += 1000;
			}
			fastplot(155, icon, 0, 1, 0);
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
		copyrect.top = looky * 32 - 128;
		copyrect.bottom = copyrect.top + 288;
		copyrect.left = lookx * 32 - 128;
		copyrect.right = copyrect.left + 288;
		SectRect(&lookrect, &copyrect, &copyrect);
		SetRect(&bitrect, 0, 0, 288, 288);
		temp = copyrect.bottom - copyrect.top;
		if (temp < 288) {
			if (looky > 5) bitrect.bottom = temp;
			else bitrect.top = 288 - temp;
		}
		temp = copyrect.right - copyrect.left;
		if (temp < 288) {
			if (lookx > 5) bitrect.right = temp;
			else bitrect.left = 288 - temp;
		}
	}

	/********** draw party/camp/boat icon on top of tile buffer **********/
	if (charnum > 5) charnum = 5;
	if (charnum < 0) charnum = 0;
	if (party_icon_9927) iconhand = GetCIcon(145);
	else if (in_horse) iconhand = GetCIcon(13006 - killparty);
	else if (inboat) iconhand = GetCIcon(178);
	else if (cur_mode == 4) iconhand = GetCIcon(9000 + party_pict);
	else iconhand = GetCIcon(175);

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
		CopyBits(*gdarkPixels, *gbuff2, &dark_src_rect, &lookrect, 0, 0L);
		CopyMask(*gbuff1, &maskbits, *gbuff2, &copyrect, &bitrect, &copyrect);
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
	helper_2c2(target, 1, 0);
	flashflag = 1;
	helper_2aa(target);
	flashflag = 0;
	return 0;
}
