/* Realmz 2.0.4 -- collide.c */

/****************************** collide (CODE 3 + 0x4F50, 476B) ******************************/
/* Test combatant `who` against all 20 active spell fields and trigger spell effects on hit. */
void collide(who, checkcontrol)
char who, checkcontrol;
{
	Point tall, wide, hugePoint;
	Rect boxrect;
	char sz;
	short ttt;

	if (who < 9) {
		point.v = pos[who][1] + fieldy;
		point.h = pos[who][0] + fieldx;
		tall = wide = hugePoint = point;
	} else {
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
	}

	for (ttt = 0; ttt < 20; ttt++) {
		if (que[ttt].active) {
			boxrect = que[ttt].bounds;
			if (PtInRect(point, &boxrect) || PtInRect(tall, &boxrect) ||
			    PtInRect(wide, &boxrect) || PtInRect(hugePoint, &boxrect)) {
				loadspell2(que[ttt].spellnum);
				powerlevel = que[ttt].powerlevel;
				cleartarget();
				spellinfo_queicon = 0;
				target[0][0] = que[ttt].x + 3;
				target[0][1] = que[ttt].y + 3;
				rotate = que[ttt].rotate;
				spelltargets(0, who, 0);
				checkcontrol = 1;
			}
		}
	}
	if (checkcontrol && q[lightthresh] == charup) updatecontrols();
}
