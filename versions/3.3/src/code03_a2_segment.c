/*
 * Realmz 3.3 -- CODE 3 Unit A2 (0x1D00..0x29AF, 2 functions: spellanim, centerfield).
 */

#include "realmz_globals.h"

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1[200];
} MonsterRecord33;

extern MonsterRecord33 monster33[];
#define monster monster33

extern unsigned char f70e_a, f70f_b;
extern Rect backrect;
extern BitMap **gbuff1;
extern BitMap **gstorePixels;
extern char blankround, showcast, monsterup;
extern char fastcombat_flag, combat_drawn_flag;
extern short inspell_s, loop_g, curControlValue;
extern char target_g[20][2];
extern char track[110];

extern short check_43a(short tile, short a, short b);
extern void bodyground(short who, ...);
extern void showque(void);
extern void drawbody(short who, short a, short b);
extern void showtargets(short mode);
extern void ploticon3(short id, Rect r);
extern void center_who(short who);
extern void sound(short id);
extern void fastplot(short tile, Rect r, short a, short b, short c);
extern void resolvespell(void);
extern void spelltargets(short lp, short m, short a, short b);
extern short inwindow(short who);

void spellanim();
void centerfield();

/**************************** spellanim (CODE 3 + 0x1D00, 2498B) ****************************/
/* Animates spell projectile travel across the combat field and resolves hits */
void spellanim(tnum, who)
char tnum;
unsigned char who;
{
	char newhit;
	short t, targetx, targety;
	short times = 128;
	Rect orig, dest, oldorig, store, test, copyrect;
	float deltx, delty, stepx, stepy, partx, party;
	Boolean first, bad;

	/* Changed in 3.3: scratch store rect at (0, 32, 32, 64) in gstorePixels */
	store.left = 0;
	store.top = 32;
	store.right = 32;
	store.bottom = 64;

	SetCCursor(sword);
	SetRect(&copyrect, 33, 33, 287, 287);
	blankround = 0;

	center_who(who);

	SetPort(mainwin);
	ForeColor(blackColor);

	if (spellinfo[27] != 9) ploticon3(11992 + spellinfo[19] * 8, spellrect);
	times = 128 + delayspeed;

	if ((showcast) && (spellinfo[23] != 6) && (spellinfo[27] != 9) && (tnum > 1))
		times = 30 + delayspeed;

	curControlValue = spellinfo[10] * powerlevel;
	if (spellinfo[23] == 9) curControlValue = 0;
	if (powerlevel < 1) powerlevel = 1;
	if (spellinfo[23] == 0) curControlValue /= powerlevel;

	for (loop_g = 0; loop_g < tnum; loop_g++) {
		first = bad = 0;
		SetPort(look);
		ForeColor(blackColor);
		BackColor(whiteColor);

recalc:
		if (who < 9) {
			orig.top = pos[charup][1] * 32;
			orig.left = pos[charup][0] * 32;
		} else {
			orig.top = monpos[monsterup][1] * 32;
			orig.left = monpos[monsterup][0] * 32;
			if ((monster[monsterup].size == 1) || (monster[monsterup].size == 3))
				orig.top -= 16;
			if (monster[monsterup].size > 1)
				orig.left -= 16;
		}
		orig.bottom = orig.top + 32;
		orig.right = orig.left + 32;

		if (first) {
			orig.top += stepy * t;
			orig.left += stepx * t;
			partx = orig.left;
			party = orig.top;
			orig.bottom = orig.top + 32;
			orig.right = orig.left + 32;
			goto returncalc;
		}

		if ((spellinfo[23] > 1) || ((spellinfo[24]) && (spellinfo[23] < 2))) {
			dest.top = target_g[loop_g][1] * 32 - 32 * fieldy;
			dest.left = target_g[loop_g][0] * 32 - 32 * fieldx;
			goto bypass;
		} else {
			if (target_g[loop_g][1] == 2) {
				temp = target_g[loop_g][0] - 10;
				dest.top = monpos[temp][1] * 32;
				dest.left = monpos[temp][0] * 32;
				temp = monster[temp].size;
				if ((temp == 1) || (temp == 3)) dest.top -= 16;
				if (temp > 1) dest.left -= 16;
			} else {
				dest.top = pos[target_g[loop_g][0]][1] * 32;
				dest.left = pos[target_g[loop_g][0]][0] * 32;
			}
		}

bypass:
		targetx = dest.left / 32;
		targety = dest.top / 32;

		dest.bottom = dest.top + 32;
		dest.right = dest.left + 32;

		sound(600 + spellinfo[21]);

		deltx = dest.left - orig.left;
		delty = dest.top - orig.top;

		stepx = deltx / times;
		stepy = delty / times;

		partx = orig.left;
		party = orig.top;

		if (SectRect(&orig, &copyrect, &test))
			CopyBits(&thePort->portBits, *gstorePixels, &orig, &store, 0, 0L);

		oldorig = orig;

		for (t = 0; t < times; t++) {
			newhit = abs(field[fieldx + (orig.left + 16) / 32][fieldy + (orig.top + 16) / 32]);

			if ((spellinfo[23] == 6) && (spellinfo[0] + spellinfo[1] > 0)) {
				if (check_43a(newhit, f70e_a, f70f_b)) {
					sound(-10082);
					if (target_g[loop_g][1] < 3) {
						bodyground(target_g[loop_g][0]);
						drawbody(target_g[loop_g][0], 0, 0);
					}
					target_g[loop_g][0] = target_g[loop_g][1] = -1;
					t = 1000;
					bad = 1;
				}
			}

			if (spellinfo[23] == 6) {
				if ((newhit <= 109) && (newhit != q[lightthresh])) {
					if (!track[newhit]) {
						track[newhit] = 1;
						if (SectRect(&oldorig, &copyrect, &test))
							CopyBits(*gstorePixels, &look->portBits, &store, &oldorig, 0, 0L);
						resolvespell();
						if (SectRect(&orig, &copyrect, &test))
							CopyBits(&look->portBits, *gstorePixels, &orig, &store, 0, 0L);
						track[newhit] = -1;
					}
				}
			}

			party += stepy;
			partx += stepx;

			orig.top = party;
			orig.left = partx;
			orig.right = orig.left + 32;
			orig.bottom = orig.top + 32;

			if (SectRect(&oldorig, &copyrect, &test))
				CopyBits(*gstorePixels, &look->portBits, &store, &oldorig, 0, 0L);

			if (!SectRect(&orig, &copyrect, &test)) {
				if (!first) {
					centerfield(targetx, targety);
					SetPort(look);
					showtargets(0);
					first = 1;
					oldorig = orig;
					goto recalc;
				}
				goto pushon;
			}

returncalc:
			if (SectRect(&orig, &copyrect, &test)) {
				CopyBits(&look->portBits, *gstorePixels, &orig, &store, 0, 0L);
				fastplot(spellinfo[19], orig, 36, 0, 0);
			}
pushon:
			oldorig = orig;
		}

		if (SectRect(&oldorig, &copyrect, &test))
			CopyBits(*gstorePixels, &look->portBits, &store, &oldorig, 0, 0L);

		if ((spellinfo[23] != 6) && (!bad)) spelltargets(loop_g, -1, 0, 0);

		target_g[loop_g][0] = target_g[loop_g][1] = -1;
		/* Changed in 3.3: 110 combatant track slots (was 60) */
		for (t = 0; t < 110; t++) track[t] = 0;
	}
	SetPort(look);
}

/*************************** centerfield (CODE 3 + 0x26C2, 750B) ****************************/
/* Centers the 11x11 combat viewport on (x, y) and redraws terrain, bodies, and targets */
void centerfield(x, y)
char x, y;
{
	short t, tt;
	char newx, newy;
	short tempicon, ten, single;
	char bq[110];

	SelectWindow(look);
	SetPort(look);
	/* Added in 3.3: skip recentering for off-screen monsters in fast combat mode */
	if (q[lightthresh] > 9 && fastcombat_flag) {
		if (!inwindow(q[lightthresh]) && combat_drawn_flag) {
			SetPort(mainwin);
			return;
		}
		x = y = 5;
		combat_drawn_flag = 1;
	}

	backrect.left = 0;
	for (t = 0; t < 110; t++) bq[t] = 0;

	newx = fieldx + x - 5;
	newy = fieldy + y - 5;

	if (newx < 0) x -= newx;
	if (newy < 0) y -= newy;

	if (newx > 79) x -= (newx - 79);
	if (newy > 79) y -= (newy - 79);

	fieldx += (x - 5);
	fieldy += (y - 5);

	for (t = 0; t <= charnum; t++) {
		pos[t][0] -= (x - 5);
		pos[t][1] -= (y - 5);
	}

	/* Changed in 3.3: shift all 100 monster positions */
	for (t = 0; t < 100; t++) {
		monpos[t][0] -= (x - 5);
		monpos[t][1] -= (y - 5);
	}

	SetPort(look);
	icon.top = -32;
	icon.bottom = 0;
	ForeColor(blackColor);
	BackColor(whiteColor);

	for (tt = fieldy; tt < fieldy + 11; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = fieldx; t < fieldx + 11; t++) {
			icon.left += 32;
			icon.right += 32;
			tempicon = field[t][tt];
			point.v = tt;
			point.h = t;
			/* Changed in 3.3: terrain tiles stored >= 1000 */
			if (tempicon >= 1000) {
				tempicon -= 1000;
				ten = (tempicon - 1) / 20;
				single = tempicon - (ten * 20) - 1;
				itemRect.top = 32 * ten;
				itemRect.left = 32 * single;
				itemRect.right = itemRect.left + 32;
				itemRect.bottom = itemRect.top + 32;
				CopyBits((BitMap *)*gthePixels, *gbuff1, &itemRect, &icon, 0, 0L);
			} else if (tempicon > -1) {
				bodyground(tempicon, 1);
				bq[tempicon] = 1;
			}
		}
	}

	showque();
	itemRect.top = itemRect.left = -32;
	itemRect.bottom = itemRect.right = 0;
	for (t = 0; t < 110; t++)
		if (bq[t]) drawbody(t, 0, 1);

	/* Added in 3.3: redraw spell targets and blit gbuff1 to look window */
	if (inspell_s) showtargets(1);
	CopyBits(*gbuff1, &look->portBits, &backrect, &backrect, 0, 0L);
	SetPort(mainwin);
}
