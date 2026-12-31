/* Realmz 5.1.5 -- reduce.c */

/****************************** reduce (CODE 8 + 0x6276, 1018B) *******************************/
/* Decrement party/character timed conditions and apply regeneration, disease, poison, drain. */
/* Changed in 5.1.5: stamina>0 & !no_regen_515 guards on SP drain/regen; updatechar(i,3) on expiry. */
void reduce(void)
{
	short i, j;
	Boolean tag = 0;
	Boolean had_lev = 0;
	Boolean expired;
	Rect flamerect;

	if (partycondition[0] == 1) tag = 1;
	if (partycondition[4]) had_lev = 1;
	SetRect(&flamerect, 367 + gHOffset, 330 + gVOffset, 399 + gHOffset, 362 + gVOffset);
	for (i = 1; i < 10; i++) {
		if (partycondition[i] == 1 && i != 5) {
			SetPort(mainwin);
			EraseRect(&flamerect);
		}
		if (i == 5) OffsetRect(&flamerect, -156, 40);
		OffsetRect(&flamerect, 39, 0);
	}
	for (i = 0; i < 10; i++) {
		if (partycondition[i] > 0) partycondition[i]--;
	}
	if (partycondition[0]) partycondition[0]--;
	if (!incombat) {
		if (!partycondition[4] && had_lev && !levitate_flag && indung) {
			warn(95);
			levitate_redraw = 1;
			drawmap(0);
		}
		if (partycondition[0] / 30 != (partycondition[0] + 1) / 30) {
			loaddark(partycondition[0] / 30 + 1);
			centerpict(0);
		} else if (tag) {
			loaddark(0);
			centerpict(0);
			updatetorch();
		}
	}
	for (i = 0; i <= charnum; i++) {
		if (c[i].condition[10] && c[i].stamina > -10 && c[i].stamina < c[i].staminamax && !c[i].condition[25]
			&& ((incombat && c[i].stamina > 0) || !incombat)) {
			damage = abs(c[i].condition[10]);
			heal(i, damage, 0);
			regenerate = 1;
			if (damage && incombat && c[i].inbattle) showresults2(i, 0);
			else updatecharshort(i, 0);
			regenerate = 0;
		}
		if (c[i].condition[28] && c[i].stamina > 0 && c[i].condition[25] > -1) {
			damage = abs(c[i].condition[28]);
			c[i].stamina -= damage;
			spellinfo[20] = 7;
			if (c[i].stamina < 1) {
				killbody(i, 0);
				flashmessage((StringPtr)"\pDisease takes its toll!", 30, 100, 100, 10122);
			} else if (incombat && c[i].inbattle) {
				showresults2(i, 29);
			} else {
				updatecharshort(i, 0);
			}
		}
		if (c[i].condition[9] && c[i].stamina > 0 && c[i].condition[25] > -1) {
			spellinfo[20] = 7;
			damage = abs(c[i].condition[9]);
			c[i].stamina -= damage;
			poisoned = 1;
			if (c[i].stamina < 1) {
				killbody(i, 0);
				flashmessage((StringPtr)"\pPoison takes its toll!", 30, 100, 100, 684);
			} else if (incombat && c[i].inbattle) {
				showresults2(i, 0);
			} else {
				updatecharshort(i, 0);
			}
			poisoned = 0;
		}
		if (c[i].condition[34] && c[i].stamina > 0) {
			c[i].spellpoints -= abs(c[i].condition[34]);
			if (c[i].spellpoints < 0) c[i].spellpoints = 0;
			updatecharshort(i, 0);
		}
		if (c[i].condition[33] && c[i].spellpointsmax && c[i].stamina > 0 && !no_regen_515) {
			c[i].spellpoints += abs(c[i].condition[33]);
			if (c[i].spellpoints > c[i].spellpointsmax) c[i].spellpoints = c[i].spellpointsmax;
			updatecharshort(i, 0);
		}
		if (c[i].condition[29] && c[i].traiter) {
			c[i].traiter = 0;
			killparty--;
			traitorcount--;
		}
		expired = 0;
		for (j = 0; j < 40; j++) {
			if (c[i].condition[j] == 1) expired = 1;
			if (c[i].condition[j] > 0) c[i].condition[j]--;
		}
		if (expired) updatechar(i, 3);
		/* Added in 3.3: decrement 6 timed conditions on char_extra[i] */
		for (j = 0; j < 6; j++) {
			if (char_extra[i].condition[j] > 0) char_extra[i].condition[j]--;
		}
	}
}
