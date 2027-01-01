/* Realmz 3.3 -- showresults_seg09.c */

/****************************** showmoninfo (CODE 9 + 0x2BEE, 466B) **************************/
/* Popup menu (MENU 131) inspecting a monster's active conditions (0) or carried items (1) */
void showmoninfo(mon, mode)
char mon;
char mode;
{
	short count = 0;
	MenuHandle menu;

	mon -= 10;
	for (t = 0; t <= numhandles_a49b; t++) dispose_handle_idx(t);
	templong = MaxMem(&templong);
	sound(609);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	strcpy(demodata, monster204[mon].name);
	CtoPstr(demodata);
	AppendMenu(menu, (StringPtr)demodata);
	count++;
	SetItemIcon(menu, count, monster204[mon].f62);
	switch (mode) {
		case 0:
			for (t = 0; t < 40; t++) {
				if (monster204[mon].condition[t]) {
					GetIndString(tempstr, 133, t + 1);
					AppendMenu(menu, tempstr);
				}
			}
			break;
		case 1:
			for (t = 0; t < 6; t++) {
				if (monster204[mon].items[t]) {
					count++;
					loaditem(monster204[mon].items[t]);
					getselection(item.itemid);
					GetIndString(tempstr, tempselection, item.itemid - tempselection + 1);
					AppendMenu(menu, tempstr);
					if (monster204[mon].items[t] < 0) CheckItem(menu, count, 1);
				}
			}
			break;
	}
	itemHit = PopUpMenuSelect(menu, 40, 400, 0);
	DeleteMenu(131);
	sound(607);
	ReleaseResource((Handle)menu);
}

/****************************** showresult (CODE 9 + 0x2DC0, 434B) ***************************/
/* Overlays a combat hit/damage/heal icon and value on the target's tile in the look window */
void showresult(register short target, short iconid, short val)
{
	char sz = 0;

	if (target > 9) {
		sz = monster204[target - 10].size;
		resultrect.top = monpos[target - 10][1] * 32;
		resultrect.left = monpos[target - 10][0] * 32;
	} else {
		resultrect.top = pos[target][1] * 32;
		resultrect.left = pos[target][0] * 32;
	}
	if ((sz == 1) || (sz == 3)) resultrect.top -= 16;
	if (sz > 1) resultrect.left -= 16;
	resultrect.bottom = resultrect.top + 32;
	resultrect.right = resultrect.left + 32;
	SetPort(look);
	ploticon3(iconid, resultrect);
	ForeColor(whiteColor);
	switch (iconid) {
		case 159:
			ForeColor(redColor);
			break;
		case 162:
			ForeColor(blackColor);
			sound(645);
			break;
		case 163:
			ForeColor(blackColor);
			sound(686);
			break;
		case 164:
			ForeColor(blackColor);
			sound(681);
			break;
		case 165:
			ForeColor(whiteColor);
			sound(640);
			break;
		case 166:
			ForeColor(whiteColor);
			sound(630);
			break;
		case 167:
			ForeColor(blackColor);
			sound(644);
			break;
	}
	MoveTo(resultrect.left + (resultrect.right - resultrect.left) / 2 - 8,
	       resultrect.top + (resultrect.bottom - resultrect.top) / 2 + 3);
	TextSize(12);
	TextFace(bold);
	if (val > 9) TextSize(10);
	string(val);
}

/****************************** load_dark_mask (loaddark) ****************************************/
/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
 * Realmz 6.1.2+ replaced Data BM with PICT 350..356 darkness lantern masks drawn
 * into an offscreen 320x320 GWorld. Restores working dark-map spotlight masking on
 * both Classic Mac 68k and native SDL3 builds.
 */
static GWorldPtr g_dark_mask_gw = 0L;

void load_dark_mask(short id)
{
	Rect r;
	PicHandle ph;
	CGrafPtr savedPort;
	GDHandle savedDev;

	if (id < 0) id = 0;
	if (id > 6) id = 6;
	SetRect(&r, 0, 0, 320, 320);
	if (!g_dark_mask_gw) {
		if (NewGWorld(&g_dark_mask_gw, 8, &r, 0L, 0L, 0L) != noErr) {
			g_dark_mask_gw = 0L;
			return;
		}
		LockPixels(g_dark_mask_gw->portPixMap);
	}
	ph = GetPicture((short)(350 + id));
	if (!ph) return;
	GetGWorld(&savedPort, &savedDev);
	SetGWorld(g_dark_mask_gw, 0L);
	DrawPicture(ph, &r);
	SetGWorld(savedPort, savedDev);
	ReleaseResource((Handle)ph);
}

BitMap *get_dark_mask_bm(void)
{
	if (!g_dark_mask_gw) load_dark_mask(0);
	if (!g_dark_mask_gw || !g_dark_mask_gw->portPixMap) return 0L;
	return (BitMap *)(*(g_dark_mask_gw->portPixMap));
}
/* *** END CHANGES *** */
