/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
 * 64-slot scenario-aware LRU cicn cache (FlushCicnCache / GetCachedCIcon) to
 * avoid repeated GetCIcon + PlotCIcon + DisposCIcon resource churn on every
 * overland step in 800x600 (15x13 tiles), plus restored updatemusic() for
 * PlayerPRO 5.
 */
#define CICN_CACHE_SLOTS 64
static short gCicnCacheId[CICN_CACHE_SLOTS];
static CIconHandle gCicnCacheH[CICN_CACHE_SLOTS];
static unsigned long gCicnCacheUse[CICN_CACHE_SLOTS];
static unsigned long gCicnCacheClock = 0UL;
static short gCicnCacheScenRef = -32767;

void FlushCicnCache(void)
{
	short i;

	for (i = 0; i < CICN_CACHE_SLOTS; i++) {
		if (gCicnCacheH[i] != 0L) {
			DisposCIcon(gCicnCacheH[i]);
			gCicnCacheH[i] = 0L;
		}
		gCicnCacheId[i] = 0;
		gCicnCacheUse[i] = 0UL;
	}
	gCicnCacheClock = 0UL;
	gCicnCacheScenRef = gScenRes;
}

static CIconHandle GetCachedCIcon(short id, Rect *initRect)
{
	short i, victim;
	unsigned long bestUse;
	CIconHandle h;

	if (gScenRes != gCicnCacheScenRef) {
		FlushCicnCache();
	}
	gCicnCacheClock++;
	for (i = 0; i < CICN_CACHE_SLOTS; i++) {
		if (gCicnCacheH[i] != 0L && gCicnCacheId[i] == id) {
			gCicnCacheUse[i] = gCicnCacheClock;
			return gCicnCacheH[i];
		}
	}

	h = GetCIcon(id);
	if (h == 0L) {
		/* Low-memory fallback: evict cache and retry once */
		FlushCicnCache();
		h = GetCIcon(id);
		if (h == 0L) return 0L;
	}

	/* First-use PlotCIcon initializes the CIcon's iconPMap for the current GDevice */
	SetPort(mainwin);
	PlotCIcon(initRect, h);
	SetPort(look);

	victim = 0;
	bestUse = 0xFFFFFFFFUL;
	for (i = 0; i < CICN_CACHE_SLOTS; i++) {
		if (gCicnCacheH[i] == 0L) {
			victim = i;
			break;
		}
		if (gCicnCacheUse[i] < bestUse) {
			bestUse = gCicnCacheUse[i];
			victim = i;
		}
	}
	if (gCicnCacheH[victim] != 0L) {
		DisposCIcon(gCicnCacheH[victim]);
	}
	gCicnCacheId[victim] = id;
	gCicnCacheH[victim] = h;
	gCicnCacheUse[victim] = gCicnCacheClock;
	return h;
}
/* *** END CHANGES *** */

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
	short cx, cy, maxpx, maxpy, maxlx, maxly, vrows, vcols;
	short view_w, view_h;
	Rect tile32, source, bitrect, copyrect, unclipped;

	SetRect(&tile32, 0, 0, 32, 32);
	if (incombat204) {
		centerfield(screensize ? 7 : 5, screensize ? 6 : 5);
		return;
	}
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

	/********** recenter party viewport (800x600: 15x13 @ (8,6); 640x480: 10x10 @ (5,5)) **********/
	cx = screensize ? 8 : 5;
	cy = screensize ? 6 : 5;
	vcols = screensize ? 15 : 10;
	vrows = screensize ? 13 : 10;
	maxpx = 90 - vcols;
	maxpy = 90 - vrows;
	maxlx = vcols - 1;
	maxly = vrows - 1;

	partyx += lookx - cx;
	partyy += looky - cy;
	lookx = cx;
	looky = cy;

	if (partyx < 0) {
		lookx += partyx;
		partyx = 0;
	} else if (partyx > maxpx) {
		lookx += partyx - maxpx;
		partyx = maxpx;
	}
	if (partyy < 0) {
		looky += partyy;
		partyy = 0;
	} else if (partyy > maxpy) {
		looky += partyy - maxpy;
		partyy = maxpy;
	}
	if (looky > maxly) looky = maxly;
	else if (looky < 0) looky = 0;
	if (lookx > maxlx) lookx = maxlx;
	else if (lookx < 0) lookx = 0;

	/* Added in 3.3: update fog-of-war visibility around party */
	cansee2(lookx, looky);
	xy(0);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	/********** render overland tile grid into offscreen gbuff1 **********/
	icon.top = -32;
	icon.bottom = 0;
	for (tt = partyy; tt < partyy + vrows; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = partyx; t < partyx + vcols; t++) {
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
			iconhand = GetCachedCIcon(tempicon, &icon);
			if (iconhand) {
				/* Added in 3.3: support oversized (>32px) CIcon tiles */
				if ((**iconhand).iconPMap.bounds.right > 32) icon.left -= 32;
				if ((**iconhand).iconPMap.bounds.bottom > 32) icon.top -= 32;
				CopyBits((BitMap *)*iconhand, *gbuff1, &(**iconhand).iconPMap.bounds, &icon, 36, 0L);
				if ((**iconhand).iconPMap.bounds.right > 32) icon.left += 32;
				if ((**iconhand).iconPMap.bounds.bottom > 32) icon.top += 32;
			}
		}
	}

	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Realmz Castle Tier 1: compute clipped darkness lantern mask rect for 800x600.
	 */
	if (randlevel.tail_odd) {
		view_w = look->portRect.right - look->portRect.left;
		view_h = look->portRect.bottom - look->portRect.top;
		unclipped.top = looky * 32 - 160;
		unclipped.bottom = unclipped.top + 320;
		unclipped.left = lookx * 32 - 160;
		unclipped.right = unclipped.left + 320;
		copyrect = unclipped;
		if (copyrect.top < 0) copyrect.top = 0;
		if (copyrect.left < 0) copyrect.left = 0;
		if (copyrect.bottom > view_h) copyrect.bottom = view_h;
		if (copyrect.right > view_w) copyrect.right = view_w;
		bitrect.top = copyrect.top - unclipped.top;
		bitrect.left = copyrect.left - unclipped.left;
		bitrect.bottom = bitrect.top + (copyrect.bottom - copyrect.top);
		bitrect.right = bitrect.left + (copyrect.right - copyrect.left);
	}

	/********** draw party/camp/boat icon on top of tile buffer **********/
	if (charnum > 5) charnum = 5;
	if (charnum < 0) charnum = 0;
	if (party_icon_9927) iconhand = GetCIcon(145);
	else if (in_horse) {
		if (lr_party) iconhand = GetCIcon(13400 + lastpix);
		else iconhand = GetCIcon(13300 + lastpix);
	}
	else if (incamp) iconhand = GetCIcon(178);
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
	ForeColor(blackColor);
	BackColor(whiteColor);
	if (!randlevel.tail_odd) {
		CopyBits(*gbuff1, &look->portBits, &lookrect, &lookrect, 0, 0L);
	} else {
		/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
		 * Fill gbuff2 with black tile tiny[15] and mask through PICT 350..356
		 * darkness GWorld (replaces removed Data BM / uninitialized maskbits).
		 */
		BitMap *dmask = get_dark_mask_bm();
		CopyBits((BitMap *)*gthePixels, *gbuff2, &tiny[15], &lookrect, 0, 0L);
		if (dmask) {
			CopyMask(*gbuff1, dmask, *gbuff2, &copyrect, &bitrect, &copyrect);
		} else {
			CopyBits(*gbuff1, *gbuff2, &lookrect, &lookrect, 0, 0L);
		}
		CopyBits(*gbuff2, &look->portBits, &lookrect, &lookrect, 0, 0L);
		/* *** END CHANGES *** */
	}
	SetPort(mainwin);
}

/****************************** nexttarget (CODE 3 + 0x31AC, 328B) ***************************/
/* Cycle through the combat turn queue (q[1..109]) in direction `dir` and center on target. */
short nexttarget(dir)
char dir;
{
	char who, target;
	short guard_cnt;

	/********** find next active combatant in queue ***************/
	/* Changed in 3.3: queue size expanded to 109 (was 56) */
	guard_cnt = 0;
	do {
		if (++guard_cnt > 109) return 0;
		tarindex += dir;
		if (tarindex > 109) tarindex = 1;
		if (tarindex < 1) tarindex = 109;
		who = q[tarindex];
	} while (who == -1);
	target = who;
	/********** center combat viewport on party member or monster **********/
	/* Changed in 3.3: check stamina > 0 before centering */
	if (target < 9) {
		if (c[target].stamina > 0)
			centerfield(pos[target][0] - (spellx - 5) * inspell_s, pos[target][1] - (spelly - 5) * inspell_s);
	} else if (monster[target - 10].stamina > 0) {
		centerfield(monpos[target - 10][0] - (spellx - 5) * inspell_s, monpos[target - 10][1] - (spelly - 5) * inspell_s);
	}
	if (dir) sound(147);
	drawbody(target, 1, 0);
	infocombat = TRUE;
	combatupdate2(target);
	infocombat = FALSE;
	return 0;
}
