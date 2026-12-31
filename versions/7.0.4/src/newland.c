/* Realmz 7.0.4 -- newland.c */
#ifndef REALMZ_UNIFIED_BUILD
#define loaddoor2 loaddoor
#endif
/****************************** newland (0xA0060294, 31922B) ***************************/
/* Executes overland/dungeon/combat encounter scripts, special tiles, and opcodes.
 * Updated in 7.0.4: ECODE execution stack (pushonstack/pulloffstack) + regscen_pc_custom. */
short newland(long px, long py, short mode, short flag, short flag2)
{
	char step_cnt = 0;
	short cur_enc_id, saved_idx, enc1_id, enc2_id;
	short opcode, saved_y, moved_flag = 0;
	char sub_flag, apply_cond, keep_pos = 0, saved_mode;
	DoorRec saved_door, saved_door_orig;
	char ce_buf[0x6A];
	short idx, i, r;
	FILE *fp = NULL;
	char save_dung, cnt, saved_x;
	short save_op[8], save_val[8];
	short save_idx, flee_door;
	short slot_idx;
	short sx, sy, sr_lo, sr_hi, dx, dy;
	Rect summon_bounds;
	static char ap_stack_flag = 0;

	(void)step_cnt;
	(void)saved_idx;
	(void)enc2_id;
	(void)fp;

	fastspell_515 = 0;
	last_cast_flag_515 = 0;
	stackindex = 0;

	if (mode != -1) {
		keep_pos = 0;
		enc_mode = 0;
		enc_left = 0;

		if (mode == 1) {
			curdoor.x = (char)lookx + (char)partyx;
			curdoor.y = (char)looky + (char)partyy;
			curdoor.level = (char)landlevel;
			loaddoor2(flag);
			goto run_ops;
		} else if (mode == 2) {
			curdoor.x = (char)lookx + (char)partyx;
			curdoor.y = (char)looky + (char)partyy;
			curdoor.level = (char)landlevel;
			for (idx = 0; idx < 8; idx++) {
				curdoor.val[idx] = 0;
				curdoor.op[idx] = 0;
			}
			curdoor.op[0] = 4;
			curdoor.val[0] = flag;
			goto run_ops;
		} else if (mode == 3) {
			curdoor.x = (char)lookx + (char)partyx;
			curdoor.y = (char)looky + (char)partyy;
			curdoor.level = (char)landlevel;
			for (idx = 0; idx < 8; idx++) {
				curdoor.val[idx] = 0;
				curdoor.op[idx] = 0;
			}
			curdoor.op[0] = 5;
			curdoor.val[0] = flag;
			goto run_ops;
		}

find_door:
		if (!indung) door_loc = py * 100 + px + landlevel * 10000;
		else door_loc = py * 100 + px + dunglevel * 10000;

		for (idx = 0; idx < 100; idx++) {
			if (doorlist[idx].loc == door_loc) break;
		}
		if (idx >= 100) return 0;
		curdoor = doorlist[idx];
		curdoor_idx = idx;

check_pct:
		if (curdoor.pct < 1) return 0;
		if (Rand(100) > curdoor.pct) return 0;
	}

run_ops:
	for (idx = 0; idx < 8; idx++) {
run_one_op:
		opcode = curdoor.op[idx];
		i = curdoor.val[idx];
		/* Negative 16-bit opcode (except -14 and -23) enables AP call stack */
		if (opcode < 0 && opcode != -14 && opcode != -23) {
			ap_stack_flag = 1;
			opcode = -opcode;
		} else if (!stackindex) {
			ap_stack_flag = 0;
		}

		switch (opcode) {
#include "code07_b_part2.h"
#include "code07_b_part1.h"
		}
	}

	if (mode == -1) return 0;

	if (!mode && !enc_mode) {
		curdoor.pct = -1;
		doorlist[curdoor_idx].pct = -1;
	}

finish_enc:
	if (enc_mode == 2) {
		if (--enc_left > 0) goto do_enc2_loop;
	}
	if (enc_mode == 1) {
		if (--enc_left > 0) goto do_enc1_loop;
	}

	enc_mode = 0;
	if (incombat_w) goto finish_done;

	if ((curdoor.level != landlevel) && !moved_flag) {
		if (!indung) {
			saveland(landlevel);
			landlevel = curdoor.level;
			loadland(landlevel, 1);
		} else {
			saveland(dunglevel);
			dunglevel = curdoor.level;
			loadland(dunglevel, 0);
		}
	}

	if (((partyx + lookx != curdoor.x) || (partyy + looky != curdoor.y)) && !moved_flag) {
		px = partyx = curdoor.x;
		py = partyy = curdoor.y;
		if (keep_pos) {
			curdoor.x = saved_x;
			curdoor.y = saved_y;
			doorlist[curdoor_idx] = curdoor;
		}
		deltax = deltay = 0;
		lookx = looky = 0;
		centerpict();
		if (abs(field[partyx + lookx][partyy + looky]) > 999) {
			moved_flag = 1;
			goto find_door;
		}
	}

finish_done:
	delay(10);
	FlushEvents(everyEvent, 0);
	deltax = deltay = 0;
	return 0;
}
