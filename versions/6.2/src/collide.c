/* Realmz 6.1.2 -- collide.c */

/****************************** collide (0xA0033D18, 678B) ******************************/
/* Test combatant `who` against all 60 active spell fields and trigger spell effects on hit. */
short collide(who, checkcontrol)
char who, checkcontrol;
{
	Point tall, wide, hugePoint;
	Rect boxrect;
	char sz;
	register short ttt;

	if (who < 0) return 0;

	if (who <= charnum) {
		/* Added in 3.3: skip characters not in battle */
		if (!c[who].inbattle) return 0;
		point.v = pos[who][1] + fieldy;
		point.h = pos[who][0] + fieldx;
		tall = wide = hugePoint = point;
	} else if (who > 9) {
		sz = monster[who - 10].size;
		point.v = monpos[who - 10][1] + fieldy;
		point.h = monpos[who - 10][0] + fieldx;
		tall = wide = hugePoint = point;
		if (sz == 1) tall.v--;
		if (sz == 2) wide.h--;
		if (sz == 3) {
			hugePoint.v--;
			hugePoint.h--;
			tall.v--;
			wide.h--;
		}
	} else {
		return 0;
	}

	/* Changed in 4.1.2: track current que index in collide_idx and respect collide_skip[] */
	for (ttt = 0; ttt < 60; ttt++) {
		collide_idx = (char)(ttt + 1);
		if (que[ttt].active && !collide_skip[ttt]) {
			boxrect = que[ttt].bounds;
			if (PtInRect(point, &boxrect) || PtInRect(tall, &boxrect) ||
			    PtInRect(wide, &boxrect) || PtInRect(hugePoint, &boxrect)) {
				loadspell2(que[ttt].spellnum);
				powerlevel = que[ttt].powerlevel;
				caster_flag = que[ttt].caster;
				cleartarget();
				if (spell_f45 == 9) {
					spell_f45 = 1;
					spell_f44 = 1;
				}
				spellinfo_queicon = 0;
				target[0][0] = que[ttt].x + 3;
				target[0][1] = que[ttt].y + 3;
				rotate = que[ttt].rotate;
				spelltargets(0, who, 0, 1);
				checkcontrol = 1;
			}
		}
	}
	collide_idx = 0;
	if (checkcontrol && q[lightthresh] == charup) updatecontrols();
	return 0;
}
