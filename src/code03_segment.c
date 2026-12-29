/*
 * Realmz 1.2.2 — CODE 3 (0xA0030000, 13,856 bytes) decompilation target.
 */

#include "realmz_globals.h"

extern char tarindex;
extern char flashflag;
extern Rect errrect;

extern void centermap(short x, short y);
extern void sound(short id);
extern void helper_2c2(short who, short a, short b);
extern void helper_2aa(short who);
extern void helper_15a(void);
extern short confirm(short id);
extern void swapmoney(void);
extern void helper_152(long mask);
extern void loaditem(short id);
extern void removeitem(short who, short id, short slot, short mode);
extern void pict(short id, Rect r);
extern void updatespell(short force);
extern void helper_4a2(void);
extern void upbutton(void);

void nexttarget();
Boolean checkfortype();
void checkmoney(void);
Boolean checkforitem();
void combaterror();

/****************************** nexttarget (CODE 3 + 0x0666, 302B) ***************************/
/* Cycle through the combat turn queue (q[1..56]) in direction `dir` and center on target. */
void nexttarget(dir)
char dir;
{
	char who, target;

	/********** find next active combatant in queue ***************/
	do {
		tarindex += dir;
		if (tarindex > 56) tarindex = 1;
		if (tarindex < 1) tarindex = 56;
		who = q[tarindex];
	} while (who == -1);
	target = who;
	/********** center combat viewport on party member or monster **********/
	if (target < 9) {
		centermap(pos[target][0] - (spellx - 5) * inspell, pos[target][1] - (spelly - 5) * inspell);
	} else {
		centermap(monpos[target - 10][0] - (spellx - 5) * inspell, monpos[target - 10][1] - (spelly - 5) * inspell);
	}
	if (dir) sound(147);
	helper_2c2(target, 1, 0);
	flashflag = 1; /* flash selection reticle on target */
	helper_2aa(target);
	flashflag = 0;
}

/****************************** checkfortype (CODE 3 + 0x13FA, 128B) *************************/
/* Check whether character `who` (or any party member if who == -1) has armor/equip slot `type`. */
Boolean checkfortype(who, type, alive)
char who, type, alive;
{
	Boolean found = false;
	char start, end;

	start = end = who;
	if (who == -1) {
		start = 0;
		end = charnum;
	}
	for (t = start; t <= end; t++) {
		if (c[t].armor[type]) {
			if (!alive) found = true;
			else if (c[t].stamina > 0) found = true;
		}
	}
	return found;
}

/****************************** checkmoney (CODE 3 + 0x161C, 78B) ****************************/
/* Prompt to distribute any unallocated gold/gems/jewelry remaining in moneypool[0..2]. */
void checkmoney(void)
{
	if (moneypool[0] || moneypool[1] || moneypool[2]) {
		helper_15a();
		if (confirm(6)) swapmoney(); /* STR# 135 #6: divide pooled treasure? */
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
		helper_152(0xFFFFL);
	}
}

/****************************** checkforitem (CODE 3 + 0x17CE, 278B) *************************/
/* Search party (or single character `who`) for item `id`, optionally consuming 1 charge. */
Boolean checkforitem(id, use, who)
short id;
char use, who;
{
	char start = 0;
	char end = charnum;
	Boolean found = false;
	short i, j;

	if (who != -1) start = end = who;
	for (i = start; i <= end; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == id) {
				found = true;
				if (!use) return found;
				/********** consume one charge and drop if depleted **********/
				if (c[i].items[j].charge > 0) {
					loaditem(id);
					c[i].items[j].charge--;
					if (item.pad60[0]) c[i].load -= item.pad60[0];
					if (c[i].items[j].charge == 0 && item.pad60[1]) {
						removeitem(i, id, j, 1);
					}
				}
				return found;
			}
		}
	}
	return found;
}

/****************************** combaterror (CODE 3 + 0x3548, 216B) **************************/
/* Flash a combat error message in the bottom-right panel and restore the control panel. */
void combaterror(err)
char err;
{
	SetPort(mainwin);
	TextSize(18);
	TextMode(1);
	MoveTo(420, 440);
	ForeColor(yellowColor);
	pict(156, errrect); /* error banner backdrop */
	switch (err) {
		case 1: DrawString("\pError 1"); break;
		case 2: DrawString("\pError 2"); break;
		case 3: DrawString("\pError 3"); break;
		case 4: DrawString("\pError 4"); break;
		case 5: DrawString("\pError 5"); break;
	}
	sound(-143);
	pict(156 + inspell * 18, errrect); /* restore combat or spell panel */
	if (inspell) updatespell(1);
	else helper_4a2();
	upbutton();
}
