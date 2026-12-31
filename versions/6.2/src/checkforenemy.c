/* Realmz 4.1.2 -- checkforenemy.c */

/****************************** checkforenemy (CODE 3 + 0x3722, 1672B) ***********************/
/* Scan adjacent tiles for hostile combatants; trigger opportunity/guarding attacks and melee. */
short checkforenemy(code)
char code;
{
	char num, t, tt, loopx, loopy, monx, mony, sz;
	Boolean bad, tag, kill;
	short temp;

	tag = 0;
	sz = 0;
	kill = 0;
	behind = 0;

	/* Added in 6.1.2: guard against invalid active queue slot */
	if (q[lightthresh] < 0) return 0;

newenemy:
	/* Updated in 6.1.2: exit immediately if all enemies are already dead */
	if (killmon >= numenemy) return 0;
	if (q[lightthresh] > 9) {
		monx = monpos[monsterup][0];
		mony = monpos[monsterup][1];
		sz = monster[monsterup].size;
	} else {
		monx = pos[charup][0];
		mony = pos[charup][1];
	}

	if (code == 2) {
		monx += deltax;
		mony += deltay;
	}

	num = 0;
	/* Changed in 3.3: clear enemy[0..11] and trace[code][0..109] */
	for (t = 0; t < 12; t++) enemy[t] = 0;
	for (t = 0; t < 110; t++) trace[code][t] = 0;
	loopx = loopy = -1;
	if (sz == 1 || sz == 3) loopy = -2;
	if (sz == 2 || sz == 3) loopx = -2;

	/********** scan surrounding tiles for hostile combatants **********/
	for (tt = loopy; tt < 2; tt++) {
		for (t = loopx; t < 2; t++) {
			temp = abs(field[fieldx + monx + t][fieldy + mony + tt]);
			if (temp < 110) {
				bad = 0;
				if (q[lightthresh] < 9) {
					if ((temp < 9 && c[charup].traiter != c[temp].traiter && c[temp].inbattle) ||
					    (temp > 9 && c[charup].traiter != monster[temp - 10].traiter && monster[temp - 10].stamina > 0)) {
						bad = 1;
					}
				} else {
					if ((monster[temp - 10].stamina > 0 && monster[temp - 10].traiter != monster[monsterup].traiter && temp > 9 && q[lightthresh] != temp) ||
					    (c[temp].traiter != monster[monsterup].traiter && temp < 9 && c[temp].inbattle)) {
						bad = 1;
					}
				}
				if (bad && !trace[code][temp]) {
					enemy[num++] = temp;
					trace[code][temp] = 1;
				}
			}
		}
	}

	if (code == 1) return num;
	if (code == 2) {
		num = 0;
		if ((q[lightthresh] < 9 && !c[charup].condition[24]) ||
		    (q[lightthresh] > 9 && !monster[monsterup].condition[24])) {
			for (t = 0; t < 110; t++) {
				if (trace[1][t] && !trace[2][t]) enemy[num++] = t;
			}
			if (num) behind = 1;
		}
	}

	/********** resolve guarding / disengagement opportunity attacks **********/
	for (ttt = 0; ttt < num; ttt++) {
		if (enemy[ttt] < 9) {
			if ((c[enemy[ttt]].pad1b || code == 2) && !c[enemy[ttt]].condition[1]) {
				tag = 1;
				combatupdate2(enemy[ttt]);
				c[enemy[ttt]].pad1b = 0;
				if (attack(enemy[ttt], q[lightthresh])) {
					num = tag = 0;
					kill = 1;
				}
			}
		} else {
			if ((monster[enemy[ttt] - 10].pad4_a || code == 2) && !monster[enemy[ttt] - 10].condition[1]) {
				tag = 1;
				combatupdate2(enemy[ttt]);
				monster[enemy[ttt] - 10].pad4_a = 0;
				attackloop = 0;
				if (attack2(enemy[ttt], q[lightthresh], 0)) {
					num = tag = 0;
					kill = 1;
				}
			}
		}
	}
	if (tag) combatupdate2(q[lightthresh]);

	/********** active monster executes its melee attacks **********/
	if (num && q[lightthresh] > 9 && code != 2) {
		monster[monsterup].target = enemy[Rand(num) - 1];
		for (attackloop = monster[monsterup].attacknum;
		     attackloop < monster33[monsterup].noofattacks + monster33[monsterup].bonusattack;
		     attackloop++) {
			monster[monsterup].attacknum++;
			monster[monsterup].pad4_a = 0;
			monster[monsterup].movement -= 3;
			if (monster[monsterup].target < 0) break;
			if (attack2(monsterup + 10, monster[monsterup].target, attackloop)) {
				num = 0;
				goto newenemy;
			}
		}
	}
	return kill;
}
