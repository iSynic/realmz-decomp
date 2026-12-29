/*
 * Realmz 2.0.4 — CODE 5 Unit B, Part 1 (0xA0052294..0xA00535F8, 3 functions).
 *
 * Combat turn scheduler (getup), keyword prompt (getword), and gender picker (Gender).
 */

#include "realmz_globals.h"

/* 210-byte (0xD2) 2.0.4 monster record */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;           /* +0x02 agility */
	unsigned char pict;    /* +0x03 */
	char movementmax;      /* +0x04 */
	char pad0_5[3];        /* +0x05 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char type0;            /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[6];       /* +0x0C .. +0x11 */
	char numattacks;       /* +0x12 */
	char pad2a_13;         /* +0x13 */
	char attacks[6][4];    /* +0x14 .. +0x2B */
	char pad2a_2c[2];      /* +0x2C .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short spellpoints;     /* +0x64 .. +0x65 */
	short pad66;           /* +0x66 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char guarding;         /* +0x75 */
	char pad4_b;           /* +0x76 */
	char beenattacked;     /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char pad6[45];         /* +0xA5 .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

typedef struct {
	char pad[9];           /* +0x00 .. +0x08 */
	char duration;         /* +0x09 */
	char pad2[2];          /* +0x0A .. +0x0B */
	char phase;            /* +0x0C */
	char pad3[7];          /* +0x0D .. +0x13 (total 0x14 = 20) */
} QueRecord;

extern MonsterRecord204 monster204[];
#define monster monster204

extern QueRecord que[60];
extern char q33[110];
#define q q33
extern char flag_3b3e, flag_3b3f, flag_3b42, flag_3c72, flag_3f8a;
extern short special_enc;
extern char up, aimindex, monsterup;
extern short monsterturn204;
extern char blankround, combatround, numenemy;
extern unsigned char usescroll;
extern short canundo204, memoryspell204, itemused204;
extern short inspell204, key_g, poss204, didattack204, nospell204;
extern short reply204;
extern short gStop204;
extern short damage;
extern short poisoned204, regenerate204;
extern char undox204, undoy204;
extern char numchannel;
extern char showbleedmessage, shownextroundmessage;
extern short defaultfont;
extern short GlobalLeft, GlobalTop;
extern char gotword[256];
extern PicHandle on, non, gen;

extern void sound(short id);
extern void quiet(short chan);
extern void ploticon3(short id, Rect r);
extern void updatecharshort(short who, short mode);
extern void updatepictbox(short who, short flag);
extern void updatecontrols(void);
extern void updatelight(short who, short mode);
extern void centerfield(short fx, short fy);
extern void combatupdate2(short who);
extern void cleartarget(void);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void flashmessage(Str255 strc, short x, short y, short duration, short toplay);
extern void partyloss(short mode);
extern void killbody(short who, short mode);
extern void booty(short mode);
extern void reduce(void);
extern void collide(short who, short mode, short mode2);
extern void showresults(short who, short code);
extern void movecalc(short who);
extern void bodyground(short who, short mode);
extern void bodyfield(short who);
extern void loaddoor2(short id);
extern void do_enc_macro(long a, long b, short c_arg, long d);
extern void check_combat_hook(void);
extern short Rand(short max);

extern short inwindow();

/**************** getup (CODE 05 + 0x3B38, 4464B) ****************************/
/* Changed in 3.3: 110-slot q[], 60-slot que[], 100 monsters, special_enc, haste. */
short getup(short skip)
{
	float top, bottom, loc_percent = 0;
	short loc_t, loc_tt;
	Boolean showbleed;

	cleartarget();
	itemused204 = FALSE;
	memoryspell204 = usescroll = FALSE;
	canundo204 = TRUE;
	flag_3b3e = FALSE;
	flag_3b42 = FALSE;
	flag_3c72 = FALSE;

	if (killparty > charnum) partyloss(0);

	reply204 = FALSE;
	for (loc_t = 0; loc_t <= charnum; loc_t++)
		if (c[loc_t].inbattle && !c[loc_t].traiter) reply204 = TRUE;
	if (!reply204) {
		killmon = numenemy;
		flag_3f8a = TRUE;
		booty(2);
		return (0);
	}

startover:
	if (!skip) {
		if ((q[up] > 9 && monster[monsterup].guarding) ||
		    (q[up] < 9 && c[q[up]].pad1b)) {
			showresults(q[up], -5);
		}
	}

	nospell204 = didattack204 = poss204 = key_g = inspell204 = 0;

	if (q[up] < 9) {
		updatelight(q[up], 1);
		if (c[q[up]].condition[25] > 0) c[q[up]].condition[25] = 0;
	}

	if (numchannel < 2) {
		for (loc_t = 0; loc_t <= numchannel; loc_t++) quiet(loc_t);
	}

getnew:
	up++;
	for (loc_t = 0; loc_t < 60; loc_t++) {
		if (que[loc_t].duration && que[loc_t].phase == up)
			que[loc_t].duration--;
	}
	if (killmon >= numenemy) return (0);

	check_combat_hook();
	aimindex = up;

	if (up > 109) {
		combatround++;
		if (special_enc < 0) {
			flag_3b3f = TRUE;
			loaddoor2(abs(special_enc));
			do_enc_macro(0L, 0L, -1, 0L);
			flag_3b3f = FALSE;
		}
		if (blankround++ > 8) {
			killmon = numenemy;
			flag_3f8a = TRUE;
			goto getnew;
		}

		up = aimindex = 0;
		reduce();

		for (loc_t = 0; loc_t <= charnum; loc_t++) {
			updatelight(loc_t, 0);
			c[loc_t].pad1a = FALSE;
			if (c[loc_t].stamina > 0) collide(loc_t, FALSE, FALSE);
			if (c[loc_t].bleeding) {
				if (c[loc_t].stamina > -10) {
					c[loc_t].stamina--;
					if (c[loc_t].stamina < -9) {
						c[loc_t].bleeding = 0;
						updatepictbox(loc_t, 1);
						sound(132);
						flashmessage("\pYour friend has bled to death!", 30, 100, 180, 10122);
					}
				}
				updatecharshort(loc_t, 0);
			}
		}

		for (loc_t = 0; loc_t < 100; loc_t++) {
			for (loc_tt = 0; loc_tt < 40; loc_tt++)
				if (monster[loc_t].condition[loc_tt] > 0) monster[loc_t].condition[loc_tt]--;
			monster[loc_t].beenattacked = FALSE;
			monster[loc_t].attacknum = 0;

			if (monster[loc_t].condition[10] && monster[loc_t].stamina > 0 &&
			    monster[loc_t].stamina < monster[loc_t].staminamax) {
				damage = abs(monster[loc_t].condition[10]);
				monster[loc_t].stamina += damage;
				if (monster[loc_t].stamina > monster[loc_t].staminamax) {
					damage -= (monster[loc_t].stamina - monster[loc_t].stamina);
					monster[loc_t].stamina = monster[loc_t].staminamax;
				}
				regenerate204 = TRUE;
				if (damage) showresults(loc_t + 10, 0);
				regenerate204 = FALSE;
			}

			if (monster[loc_t].condition[28] && !monster[loc_t].condition[25] &&
			    monster[loc_t].stamina > 0) {
				damage = abs(monster[loc_t].condition[28]);
				monster[loc_t].stamina -= damage;
				showresults(loc_t + 10, 29);
				if (monster[loc_t].stamina < 1) killbody(loc_t + 10, 0);
			}

			if (monster[loc_t].condition[9] && !monster[loc_t].condition[25] &&
			    monster[loc_t].stamina > 0) {
				damage = abs(monster[loc_t].condition[9]);
				monster[loc_t].stamina -= damage;
				poisoned204 = TRUE;
				showresults(loc_t + 10, 0);
				poisoned204 = FALSE;
				if (monster[loc_t].stamina < 1) killbody(loc_t + 10, 0);
			}

			if (monster[loc_t].condition[34]) {
				monster[loc_t].spellpoints -= monster[loc_t].condition[34];
				if (monster[loc_t].spellpoints < 0) monster[loc_t].spellpoints = 0;
			}

			if (monster[loc_t].condition[33] && monster[loc_t].type0) {
				monster[loc_t].spellpoints += monster[loc_t].condition[34];
			}

			if (monster[loc_t].stamina > 0) collide(loc_t + 10, FALSE, FALSE);
		}

		if (!showbleedmessage) {
			showbleed = FALSE;
			for (loc_t = 0; loc_t <= charnum; loc_t++)
				if (c[loc_t].bleeding) showbleed = TRUE;
			if (showbleed)
				flashmessage("\pYour friend is bleeding and will die if you do not bandage the wounds!", 30, 100, 120, 10122);
		}

		if (!shownextroundmessage)
			flashmessage("\pNext round...", 30, 100, -1, 0);
		sound(-139);
		sound(-139);
		if (!shownextroundmessage)
			flashmessage("\p", 30, 100, -1, -139);
	}

	if (q[up] < 0) goto getnew;

	if (q[up] < 9) {
		if (!c[q[up]].inbattle) goto getnew;
	} else {
		if (monster[q[up] - 10].stamina < 1) goto getnew;
	}

	if ((q[up] < 9 && c[q[up]].condition[1]) ||
	    (q[up] > 9 && monster[q[up] - 10].condition[1]))
		goto getnew;

	if (q[up] < 9 && c[q[up]].traiter)
		c[q[up]].condition[25] = poss204 = TRUE;

	if (q[up] < 9) {
		monsterturn204 = 0;
		charup = q[up];
		undox204 = pos[charup][0] + fieldx;
		undoy204 = pos[charup][1] + fieldy;

		if (c[charup].condition[0]) {
			if (!c[charup].condition[25]) c[charup].condition[25] = TRUE;
		}

		if (c[charup].condition[25] > -1 && c[charup].condition[29]) {
			temp = Rand(100);
			if (temp < 40) {
				if (Rand(2) == 1 && !c[charup].traiter) {
					c[charup].traiter++;
					if (!c[charup].condition[25]) c[charup].condition[25] = TRUE;
					numenemy++;
					killparty++;
				} else if (Rand(2) == 2 && c[charup].traiter) {
					c[charup].traiter = 0;
					numenemy--;
					killparty--;
				}
			} else if (temp > 60) {
				c[charup].condition[0]++;
			} else {
				c[charup].condition[1]++;
				goto getnew;
			}
		}

		movecalc(charup);
		c[charup].pad3d = c[charup].movementmax;
		combatupdate2(charup);
		updatecontrols();

		if (c[charup].pad3b_odd > 0) c[charup].pad3b_odd = 1;
		if (c[charup].pad3b_odd < 0) c[charup].pad3b_odd = 0;
		c[charup].pad3b_odd += c[charup].normattacks + c[charup].attackbonus;
		if (c[charup].condition[23]) c[charup].pad3b_odd += 4;

		if (!inwindow(charup)) centerfield(pos[charup][0], pos[charup][1]);
		else centerfield(5, 5);
		if (!c[charup].condition[25]) sound(138);
	} else {
		monsterturn204 = 1;
		monsterup = q[up] - 10;
		monster[monsterup].attacknum = 0;

		if (monster[monsterup].condition[29]) {
			temp = Rand(100);
			if (temp < 40) {
				if (Rand(2) == 1 && !monster[monsterup].traiter) {
					monster[monsterup].traiter++;
					numenemy++;
				} else if (Rand(2) == 1 && monster[monsterup].traiter) {
					monster[monsterup].traiter = 0;
					numenemy--;
				}
			} else if (temp > 60) {
				monster[monsterup].condition[0]++;
			} else {
				monster[monsterup].condition[1]++;
				goto getnew;
			}
		}

		monster[monsterup].movement = monster[monsterup].movementmax;
		monster[monsterup].movement -= monster[monsterup].condition[2];
		if (monster[monsterup].condition[6]) monster[monsterup].movement /= 2;
		if (monster[monsterup].condition[23]) {
			monster[monsterup].movement *= 2;
			monster[monsterup].numattacks += 2;
			if (monster[monsterup].numattacks > 5) monster[monsterup].numattacks = 5;
			for (loc_t = 1; loc_t < monster[monsterup].numattacks; loc_t++) {
				if (!monster[monsterup].attacks[loc_t][0]) {
					monster[monsterup].attacks[loc_t][0] = monster[monsterup].attacks[0][0];
					monster[monsterup].attacks[loc_t][1] = monster[monsterup].attacks[0][1];
					monster[monsterup].attacks[loc_t][2] = monster[monsterup].attacks[0][2];
					monster[monsterup].attacks[loc_t][3] = monster[monsterup].attacks[0][3];
				}
			}
		}

		combatupdate2(q[up]);
		if (!inwindow(q[up])) centerfield(monpos[monsterup][0], monpos[monsterup][1]);
		else centerfield(5, 5);

		top = monster[monsterup].stamina;
		bottom = monster[monsterup].stamina;
		loc_percent = top / bottom * 100;

		if (loc_percent < monster[monsterup].attacks[5][3]) {
			if (monster[monsterup].attacks[5][3] == 101) showresults(monsterup + 10, -8);
			else showresults(monsterup + 10, -7);
			monster[monsterup].stamina = 0;
			bodyground(q[up], 0);
			bodyfield(q[up]);
			if (monster[monsterup].traiter) killmon++;
			goto startover;
		}

		if (loc_percent < monster[monsterup].attacks[5][2]) {
			monster[monsterup].condition[0] = -1;
			showresults(monsterup + 10, -6);
		}
	}

	FlushEvents(everyEvent, 0);
	canundo204 = TRUE;
}

