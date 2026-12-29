/*
 * Realmz 1.2.2 -- CODE 7 Part B2 (newland @ 0xA0073908, movecalc @ 0xA0070882).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString

typedef struct {
	long loc;            /* +0x00 */
	char level;          /* +0x04 */
	char x;              /* +0x05 */
	char y;              /* +0x06 */
	char pct;            /* +0x07 */
	short op[8];         /* +0x08 */
	short val[8];        /* +0x18 */
} DoorRec;

typedef struct {
	char op[4][8];       /* +0x00 */
	short val[4][8];     /* +0x20 */
	char opt[5];         /* +0x60 */
	char maxchoice;      /* +0x65 */
	char pad[4];         /* +0x66 */
} Enc1Rec;

typedef struct {
	char op[4][8];       /* +0x00 */
	short val[4][8];     /* +0x20 */
	char pad[57];        /* +0x60 */
	char maxchoice;      /* +0x99 */
	char pad2[6];        /* +0x9A */
} Enc2Rec;

extern DoorRec curdoor;
extern DoorRec doorlist[100];
extern short curdoor_idx;
extern Enc1Rec enc1;
extern Enc2Rec enc2;
extern short extracode[5];
extern char enc_mode;
extern char enc_left;
extern short day_a, day_b, day_enc1, day_enc2;
extern short mon_group;
extern long door_loc;
extern char track[60];
extern char deltay;
extern short treasure_data[24];
extern short gold_bonus;
extern short dam_type;
extern short temple_id;
extern PicHandle pic_handle;
extern Rect backrect;
extern char map_known[20];
extern char quest_flag[128];
extern short rand_tiles[20];
extern short rand_xy[20][2];
extern short shop_inflation;
extern short shop_items[1000];
extern char shop_counts[1000];
extern ControlHandle gCurCtrl;

extern void loaddoor(short id);
extern void textmsg(short a, short b, short c, short d);
extern void loadextracode(short id);
extern void sound(short id);
extern short randrange(short low, short high);
extern void combatsetup(short a, short b);
extern void booty(short mode);
extern void loadland(long lvl, short mode);
extern void updatemain(short a, short b);
extern char question2(short a, short b);
extern void moveparty();
extern void scratch(void);
extern void loadlog(short id);
extern void saveland(long lvl);
extern void loaddoor2(long lvl, short id);
extern void getfilename(char *name);
extern void centerpict(short mode);
extern void pickchar(short a, short b, short c);
extern void takedamage(short who, short amt, short mode);
extern void loadspell(short id);
extern void resolvespell(void);
extern short checkforitem(short id, short a, short b);
extern void removeitem(short who, short slot, short a, short b);
extern void wear(short who, short slot, short mode);
extern void dropitem(short who, short id, short slot, short mode);
extern void loaditem(short id);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void loadpixmap(void);
extern short Rand(short max);
extern void updatecontrols(void);
extern char checkforsecret(short id);
extern char enc1_dialog(short id, short mode);
extern char enc2_dialog(short id, short step);
extern short threed(long lvl, short x, short y, short dir, short mode);
extern void in(void);
extern void savelog(short mode, char *s);
extern void updatepictbox(short who, short mode);
extern void save_0b38(short id, short mode);
extern void delay(short ticks);

short newland(long px, long py, short mode, short flag);
void movecalc();

/****************************** newland (0xA0073908, 8324B) ****************************/
/* Executes overland/dungeon encounter scripts, special tiles, and opcode sequences. */
short newland(long px, long py, short mode, short flag)
{
	char step_cnt = 0;
	short cur_enc_id, enc1_id, enc2_id, saved_idx;
	char opcode, saved_y, moved_flag = 0, sub_flag = 0, keep_pos = 0, saved_mode;
	DoorRec saved_door;
	char ce_buf[0x6A];
	short idx, i, r;
	FILE *fp;
	char save_dung, cnt, saved_x;
	Rect picr;

	enc_mode = 0;
	enc_left = 0;

	if (mode == 1) {
		curdoor.x = (char)lookx + (char)partyx;
		curdoor.y = (char)looky + (char)partyy;
		curdoor.level = (char)landlevel;
		if (!flag && (day_a == day_b)) {
			if (day_enc1) {
				i = day_enc1;
				goto do_enc1;
			}
			if (day_enc2) {
				i = day_enc2;
				goto do_enc2;
			}
		}
		loaddoor(flag);
		goto run_ops;
	}

find_door:
	if (!indung)
		door_loc = py * 100 + px + landlevel * 10000;
	else
		door_loc = py * 100 + px + dunglevel * 10000;

	for (i = 0; i < 100; i++) {
		if (doorlist[i].loc == door_loc) break;
	}
	if (i >= 100) return 0;
	curdoor = doorlist[i];
	curdoor_idx = i;

check_pct:
	if (curdoor.pct < 1) return 0;
	if (Rand(100) > curdoor.pct) return 0;

run_ops:
	for (idx = 0; idx < 8; idx++) {
		opcode = (char)curdoor.op[idx];
		i = curdoor.val[idx];

		switch (opcode) {
			case 1:
				textmsg(-1, i, 0, 0);
				break;

			case 2:
				loadextracode(i);
				if (extracode[2]) sound(extracode[2]);
				if (extracode[3]) textmsg(-1, extracode[3], 0, 0);
				if (extracode[4]) textmsg(-1, extracode[4], 0, 0);
				if (!extracode[1]) mon_group = extracode[0];
				else mon_group = randrange(extracode[0], extracode[1]);
				combatsetup(0, 0);
				booty(0);
				lastpix = -1;
				if (!indung) loadland(landlevel, 1);
				else loadland(dunglevel, 1);
				updatemain(0, 0);
				break;

			case 3:
				loadextracode(i);
				reply = question2(extracode[3], extracode[4]);
				SetPort(mainwin);
				EraseRect(&textrect);
				if ((reply && !extracode[0]) || (!reply && extracode[0])) {
					if (!extracode[1]) {
						if (!indung) moveparty(-1);
						return 1;
					}
					if (extracode[1] == 1) {
						loaddoor(extracode[2]);
						goto run_ops;
					} else if (extracode[1] == 2) {
						for (i = 0; i < 8; i++) {
							curdoor.op[i] = enc1.op[extracode[2]][i];
							curdoor.val[i] = enc1.val[extracode[2]][i];
						}
						goto run_ops;
					} else if (extracode[1] == 3) {
						for (i = 0; i < 8; i++) {
							curdoor.op[i] = enc2.op[extracode[2]][i];
							curdoor.val[i] = enc2.val[extracode[2]][i];
						}
						goto run_ops;
					} else if (extracode[1] == 4) {
						idx = 9;
					}
				}
				break;

			case 4:
do_enc1:
				cur_enc_id = i;
				if ((fp = fopen(":Current:CE", "rb")) == NULL) scratch();
				fseek(fp, (long)i * 0x1AA, 0);
				fread(&enc1, 0x6A, 1, fp);
				for (idx = 0; idx < 4; idx++) {
					GetIndString((StringPtr)str_buf[idx], 3, 1);
					fread(str_buf[idx], 0x50, 1, fp);
				}
				fclose(fp);
				enc_left = enc1.maxchoice;
				enc1_id = i;
do_enc1_loop:
				sound(20005);
				enc_mode = 1;
				reply = enc1_dialog(enc1_id, 0);
do_enc1_reply:
				SetPort(mainwin);
				EraseRect(&textrect);
				if (!reply) {
					enc_mode = 0;
					save_0b38(cur_enc_id, 1);
					centerpict(0);
					return 1;
				}
				saved_door = curdoor;
				saved_idx = idx;
				for (i = 0; i < 8; i++) {
					curdoor.op[i] = enc1.op[reply - 1][i];
					curdoor.val[i] = enc1.val[reply - 1][i];
				}
				enc_mode = 1;
				goto run_ops;

			case 5:
do_enc2_save:
				saved_door = curdoor;
do_enc2:
				cur_enc_id = i;
				if ((fp = fopen(":Current:CE2", "rb")) == NULL) scratch();
				fseek(fp, (long)i * 0x208, 0);
				fread(&enc2, 0xA0, 1, fp);
				for (idx = 0; idx < 9; idx++) {
					GetIndString((StringPtr)str_buf[idx], 3, 1);
					fread(str_buf[idx], 0x28, 1, fp);
				}
				fclose(fp);
				enc_left = enc2.maxchoice;
				enc2_id = i;
do_enc2_loop:
				enc_mode = 2;
				reply = enc2_dialog(enc2_id, step_cnt++);
				updatepictbox(0, 5);
				SetPort(mainwin);
				EraseRect(&textrect);
				if (!reply) {
					enc_mode = 0;
					if (!mode) {
						curdoor = saved_door;
						doorlist[curdoor_idx] = curdoor;
					}
					save_0b38(cur_enc_id, 2);
					if (!indung) moveparty(-1);
					return 1;
				}
				saved_idx = idx;
				enc_mode = 2;
				if ((reply == 4) && (enc_left == 1) && (enc2.maxchoice > 1)) reply = 3;
				for (i = 0; i < 8; i++) {
					curdoor.op[i] = enc2.op[reply - 1][i];
					curdoor.val[i] = enc2.val[reply - 1][i];
				}
				goto run_ops;

			case 6:
				currentlog = (char)i;
				templeavail = 1;
				loadlog(0);
				break;

			case 7:
				loadextracode(i);
				saved_door = curdoor;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				templong = extracode[0];
				loadland(templong, 0);
				loaddoor(extracode[2]);
				for (i = 0; i < 8; i++) {
					doorlist[extracode[1]].op[i] = curdoor.op[i];
					doorlist[extracode[1]].val[i] = curdoor.val[i];
				}
				saveland(templong);
				if (!indung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				curdoor = saved_door;
				break;

			case 8:
				saved_door = curdoor;
				curdoor_idx = i;
				if (!indung) loaddoor2(landlevel, i);
				else loaddoor2(dunglevel, i);
				curdoor.x = saved_door.x;
				curdoor.y = saved_door.y;
				goto check_pct;

			case 9:
				sound(i);
				break;

			case 10:
				getfilename("Data TD");
				if ((fp = fopen(filename, "rb")) == NULL) scratch();
				fseek(fp, (long)i * 0x30, 0);
				fread(treasure_data, 0x30, 1, fp);
				fclose(fp);
				incombat = 0;
				nummon = 0;
				booty(1);
				updatemain(0, needupdate - 1);
				break;

			case 11:
				gold_bonus += i;
				incombat = 0;
				nummon = 0;
				booty(0);
				updatemain(0, needupdate - 1);
				break;

			case 12:
				loadextracode(i);
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				templong = extracode[0];
				loadland(templong, 0);
				field[extracode[1]][extracode[2]] = extracode[3];
				saveland(templong);
				if (!indung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				centerpict(0);
				break;

			case 13:
				loadextracode(i);
				saved_door = curdoor;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				save_dung = indung;
				templong = extracode[0];
				if (extracode[3] < 0) indung = 1;
				else if (extracode[3] > 0) indung = 0;
				loadland(templong, 0);
				if (extracode[1]) doorlist[extracode[1]].pct = (char)extracode[2];
				if (extracode[3]) {
					for (i = extracode[3]; i <= extracode[4]; i++) {
						doorlist[i].pct = (char)extracode[2];
					}
				}
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				curdoor = saved_door;
				break;

			case 14:
				sub_flag = (i < 0);
				pickchar(abs(i) - 1, 0, sub_flag);
				break;

			case -14:
				sub_flag = (i < 0);
				pickchar(abs(i) - 1, 0, sub_flag);
				for (i = 0; i <= charnum; i++) {
					if (!track[i]) track[i] = 1;
					else track[i] = 0;
				}
				break;

			case 15:
				loadextracode(i);
				dam_type = 15;
				for (i = 0; i <= charnum; i++) {
					if (track[i]) {
						if (extracode[3]) sound(extracode[3]);
						takedamage(i, randrange(extracode[1], extracode[2]) * extracode[0], 1);
					}
				}
				if (extracode[4]) textmsg(-1, abs(extracode[4]), 0, 0);
				break;

			case 16:
				loadextracode(i);
				dam_type = 15;
				for (i = 0; i <= charnum; i++) {
					if (extracode[3]) sound(extracode[3]);
					takedamage(i, randrange(extracode[1], extracode[2]) * extracode[0], 1);
				}
				if (extracode[4]) textmsg(-1, abs(extracode[4]), 0, 0);
				break;

			case 17:
				loadextracode(i);
				loadspell(extracode[0]);
				powerlevel = (char)extracode[1];
				resolvespell();
				break;

			case 18:
				loadextracode(i);
				for (i = 0; i <= charnum; i++) track[i] = 1;
				loadspell(extracode[0]);
				powerlevel = (char)extracode[1];
				resolvespell();
				break;

			case 19:
				loadextracode(i);
				textmsg(-1, randrange(extracode[0], extracode[1]), 0, 0);
				break;

			case 20:
				loadextracode(i);
do_teleport:
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				if (!indung) {
					landlevel = extracode[0];
					partyx = extracode[1];
					partyy = extracode[2];
					lookx = looky = 0;
					curdoor.level = (char)extracode[0];
					loadland(landlevel, 1);
				} else {
					dunglevel = extracode[0];
					curdoor.level = (char)extracode[0];
					loadland(dunglevel, 0);
				}
				px = extracode[1];
				py = extracode[2];
				curdoor.x = (char)px;
				curdoor.y = (char)py;
				centerpict(0);
				if (extracode[3]) sound(extracode[3]);
				if (extracode[4]) textmsg(-1, extracode[4], 0, 0);
				if (opcode != 45) {
					curdoor.level = (char)landlevel;
					moved_flag = 1;
					if (abs(field[px][py]) > 999) goto find_door;
				}
				break;

			case 21:
				loadextracode(i);
				if (checkforitem(extracode[0], -1, 0)) {
					if (extracode[1] == 0) {
						loaddoor(extracode[3]);
						goto run_ops;
					} else if (extracode[1] == 1) {
						i = extracode[3];
						goto do_enc1;
					} else if (extracode[1] == 2) {
						i = extracode[3];
						goto do_enc2;
					}
				} else {
					if (extracode[1] == 0) {
						loaddoor(extracode[4]);
						goto run_ops;
					} else if (extracode[1] == 1) {
						i = extracode[4];
						goto do_enc1;
					} else if (extracode[1] == 2) {
						i = extracode[4];
						goto do_enc2;
					}
				}
				break;

			case 22:
				loadextracode(i);
				cnt = 0;
				for (i = 0; i <= charnum; i++) {
					for (tt = 0; tt < c[i].numitems; tt++) {
						if ((c[i].items[tt].id == extracode[0]) && (cnt < extracode[1])) {
							cnt++;
							if (extracode[2] == 1) {
								dropitem(i, c[i].items[tt].id, tt, 1);
							} else if (extracode[2] == 2) {
								c[i].items[tt].charge += extracode[3];
							} else if (extracode[2] == 3) {
								loaditem(extracode[4]);
								sub_flag = 0;
								if (c[i].items[tt].equip) {
									sub_flag = 1;
									removeitem(i, tt, 1, 0);
								}
								c[i].items[tt].id = extracode[4];
								c[i].items[tt].charge = item.pad1a[2];
								c[i].items[tt].ident = 0;
								if (sub_flag) wear(i, tt, 0);
							}
						}
					}
				}
				reply = 0;
				break;

			case 23:
				loadextracode(i);
				save_dung = indung;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				templong = extracode[0];
				indung = 0;
				loadland(templong, 0);
				saved_x = (char)extracode[1];
				rand_tiles[saved_x] = extracode[2];
				rand_xy[saved_x][0] = extracode[3];
				rand_xy[saved_x][1] = extracode[4];
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				break;

			case -23:
				loadextracode(i);
				save_dung = indung;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				templong = extracode[0];
				indung = 1;
				loadland(templong, 0);
				saved_x = (char)extracode[1];
				rand_tiles[saved_x] = extracode[2];
				rand_xy[saved_x][0] = extracode[3];
				rand_xy[saved_x][1] = extracode[4];
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				break;

			case 24:
				enc_mode = 0;
				goto finish_enc;

			case 25:
				keep_pos = 1;
				enc_mode = 0;
				saved_y = (char)py;
				saved_x = (char)px;
				break;

			case 26:
				flashmessage((char *)"\pClick Mouse", 100, 350, 30005, 0);
				break;

			case 27:
				pic_handle = GetPicture(i);
				picr = (**pic_handle).picFrame;
				SetPort(look);
				RGBBackColor(&greycolor);
				EraseRect(&backrect);
				BackColor(blackColor);
				itemRect.left = (320 - picr.right) / 2;
				itemRect.top = (320 - picr.bottom) / 2;
				itemRect.right = itemRect.left + picr.right;
				itemRect.bottom = itemRect.top + picr.bottom;
				DrawPicture(pic_handle, &itemRect);
				break;

			case 28:
				centerpict(0);
				break;

			case 29:
				map_known[i] = 1;
				loadpixmap();
				flashmessage((char *)"\pYou gain a map to this area.", 375, 30, 30005, 0);
				break;

			case 30:
				loadextracode(i);
				if (extracode[2] == 1) {
					for (cnt = 0; cnt <= charnum; cnt++) track[cnt] = 1;
				}
				if (extracode[2] == 2) {
					for (cnt = 0; cnt <= charnum; cnt++) {
						if (c[cnt].stamina > 0) track[cnt] = 1;
					}
				}
				for (cnt = 0; cnt <= charnum; cnt++) {
					if (track[cnt]) {
						if (Rand(100) > extracode[1] + (&c[idx].f1f1)[extracode[0]])
							track[cnt] = 0;
					}
				}
				break;

			case 31:
				pickchar(0, 0, sub_flag);
				loadextracode(i);
				if (Rand(100) > extracode[1] + (&c[track[0]].f1f1)[extracode[0]])
					loaddoor(extracode[4]);
				else
					loaddoor(extracode[3]);
				idx = -1;
				break;

			case 32:
				templeavail = 1;
				temple_id = i;
				updatecontrols();
				break;

			case 33:
				loadextracode(i);
				reply = checkforsecret(extracode[0]);
				goto check_branch;

			case 34:
				curdoor = saved_door;
				enc_mode = 0;
				idx = saved_idx;
				break;

			case 35:
				enc1.opt[i] = 0;
				reply = enc1_dialog(enc1_id, 0);
				goto do_enc1_reply;

			case 37:
				loadextracode(i);
				gCurCtrl = 0L;
				if (!extracode[0]) {
					saveland(landlevel);
					dunglevel = extracode[1];
					return threed(dunglevel, extracode[2], extracode[3], extracode[4], 0);
				}
				saveland(dunglevel);
				lookx = looky = 0;
				indung = 0;
				landlevel = extracode[1];
				loadland(landlevel, 1);
				partyx = extracode[2];
				partyy = extracode[3];
				centerpict(0);
				in();
				return 0;

			case 38:
				loadextracode(i);
				reply = (char)checkforitem(extracode[0], -1, 0);
check_branch:
				if ((extracode[1] == 2) || ((extracode[1] == 1) && reply) || ((!extracode[1]) && !reply)) {
do_branch:
					if (extracode[2] == 0) {
						i = extracode[3];
do_load_door:
						loaddoor(i);
						goto run_ops;
					} else if (extracode[2] == 1) {
						for (i = 0; i < 8; i++) {
							curdoor.op[i] = enc1.op[extracode[3]][i];
							curdoor.val[i] = enc1.val[extracode[3]][i];
						}
						idx = extracode[4] - 1;
					} else if (extracode[2] == 2) {
						for (i = 0; i < 8; i++) {
							curdoor.op[i] = enc2.op[extracode[3]][i];
							curdoor.val[i] = enc2.val[extracode[3]][i];
						}
						idx = extracode[4] - 1;
					}
				}
				break;

			case 39:
				goto do_load_door;

			case 40:
				loadextracode(i);
				reply = (char)extracode[0];
				cnt = (char)partycondition[extracode[3]];
				if (((reply == 1) && !cnt) || ((!reply) && cnt)) {
					if (extracode[1] == 1) {
						loaddoor(extracode[2]);
						goto run_ops;
					} else if (extracode[1] == 2) {
						i = extracode[2];
						goto do_enc1;
					} else if (extracode[1] == 3) {
						i = extracode[2];
						goto do_enc2_save;
					}
					idx = 8;
				}
				break;

			case 41:
				loadextracode(i);
				if ((fp = fopen(":Current:CE", "r+b")) == NULL) scratch();
				fseek(fp, (long)extracode[0] * 0x1AA, 0);
				fread(ce_buf, 0x6A, 1, fp);
				ce_buf[0x5F + extracode[1]] = 0;
				fseek(fp, (long)extracode[0] * 0x1AA, 0);
				fwrite(ce_buf, 0x6A, 1, fp);
				fclose(fp);
				break;

			case 42:
				loadextracode(i);
				if ((Rand(100) <= extracode[0]) && extracode[1]) goto do_branch;
				break;

			case 43:
				loadextracode(i);
				extracode[1]--;
				for (i = 0; i <= charnum; i++) {
					if (c[i].condition[extracode[1]] >= 0) {
						if (extracode[0] == 0)
							c[i].condition[extracode[1]] += (char)extracode[2];
						else if (extracode[0] == 1) {
							if (track[i]) c[i].condition[extracode[1]] += (char)extracode[2];
						} else if (extracode[0] == 2) {
							if (c[idx].stamina > -10) c[i].condition[extracode[1]] += (char)extracode[2];
						}
					}
				}
				break;

			case 44:
				for (r = 0; r < 8; r++) {
					enc2.val[i - 1][r] = 0;
					enc2.op[i - 1][r] = 0;
				}
				break;

			case 45:
				loadextracode(i);
				goto do_teleport;

			case 46:
				loadextracode(i);
				reply = quest_flag[extracode[0]];
				goto check_branch;

			case 47:
				quest_flag[i] = 1;
				break;

			case 48:
				loadextracode(i);
				if (extracode[2]) sound(extracode[2]);
				if (extracode[3]) textmsg(-1, extracode[3], 0, 0);
				mon_group = randrange(extracode[0], extracode[1]);
				saved_mode = enc_mode;
				combatsetup(1, 0);
				enc_mode = saved_mode;
				reply = 0;
				for (i = 0; i <= charnum; i++) {
					if (c[i].inbattle) reply = 1;
				}
				if (!reply) {
					flashmessage((char *)"\pThere is nobody left to collect the spoils.", 100, 100, 6000, 180);
					booty(2);
				} else {
					booty(0);
					if (extracode[4]) {
						getfilename("Data TD");
						if ((fp = fopen(filename, "rb")) == NULL) scratch();
						fseek(fp, (long)extracode[4] * 0x30, 0);
						fread(treasure_data, 0x30, 1, fp);
						fclose(fp);
						incombat = 0;
						nummon = 0;
						booty(1);
					}
				}
				lastpix = -1;
				if (!indung) loadland(landlevel, 1);
				else loadland(dunglevel, 1);
				updatemain(0, 0);
				break;

			case 49:
			case 50:
				loadextracode(i);
				for (i = 0; i < 6; i++) track[i] = 0;
				for (i = 0; i <= charnum; i++) {
					if ((extracode[4] && (c[i].stamina > 0)) || !extracode[4]) {
						if (extracode[0] == 0) {
							if (c[i].race == extracode[2]) track[i] = 1;
							if ((extracode[3] == 1) && ((c[i].race == 5) || (c[i].race == 6) || (c[i].race == 7)))
								track[i] = 1;
							if ((extracode[3] == 2) && ((c[i].race == 2) || (c[i].race == 3) || (c[i].race == 8)))
								track[i] = 1;
							if ((extracode[3] == 3) && ((c[i].race == 8) || (c[i].race == 9)))
								track[i] = 1;
						} else if (extracode[0] == 1) {
							if (c[i].gender == extracode[1]) track[i] = 1;
						}
					}
				}
				break;

			case 51:
				loadextracode(i);
				loadlog(extracode[0]);
				shop_inflation += extracode[1];
				for (i = 0; i < 1000; i++) {
					if (shop_items[i] == extracode[2]) shop_counts[i] += (char)extracode[3];
				}
				savelog(1, "");
				break;

			case 52:
				loadextracode(i);
				for (i = 0; i < 6; i++) track[i] = 0;
				for (i = 0; i <= charnum; i++) {
					if ((extracode[2] && (c[i].stamina > 0)) || !extracode[2]) {
						if (extracode[0] == 0) {
							if (c[i].level < extracode[1]) track[i] = 1;
						} else if (extracode[0] == 1) {
							if (i + 1 < extracode[1]) track[i] = 1;
						} else if (extracode[0] == 2) {
							if (checkforitem(extracode[1], 0, i)) track[i] = 1;
						} else if (extracode[0] == 3) {
							if (Rand(100) <= extracode[1]) track[i] = 1;
						}
					}
				}
				break;

			case 53:
				loadextracode(i);
				for (i = 0; i < 6; i++) track[i] = 0;
				for (i = 0; i <= charnum; i++) {
					if ((extracode[2] && (c[i].stamina > 0)) || !extracode[2]) {
						if (c[i].caste == extracode[0]) track[i] = 1;
						if ((extracode[1] == 1) && ((c[i].caste == 1) || (c[i].caste == 3) || (c[i].caste == 4)))
							track[i] = 1;
						if ((extracode[1] == 2) && ((c[i].caste == 3) || (c[i].caste == 6) || (c[i].caste == 7) || (c[i].caste == 8)))
							track[i] = 1;
						if ((extracode[1] == 3) && ((c[i].caste == 2) || (c[i].caste == 5)))
							track[i] = 1;
					}
				}
				break;
		}
	}

	if (!mode) {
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
		centerpict(0);
		if (abs(field[partyx + lookx][partyy + looky]) > 999) {
			moved_flag = 1;
			goto find_door;
		}
	}

	delay(10);
	FlushEvents(everyEvent, 0);
	deltax = deltay = 0;
	return 0;
}

/****************************** movecalc (0xA0070882, 742B) ****************************/
/* Recomputes loadmax and movementmax for characterl (-1), characterr (-2), or c[who]. */
void movecalc(charselect)
char charselect;
{
	float ftemp, top, bottom;
	CharRecord ch;
	short movement;

	switch (charselect) {
		case -1: ch = characterl; break;
		case -2: ch = characterr; break;
		default: ch = c[charselect]; break;
	}

	switch (ch.race) {
		case 2: movement = 13; break;
		case 3: movement = 13; break;
		case 4: movement = 13; break;
		case 5: movement = 14; break;
		case 7: movement = 11; break;
		case 8: movement = 10; break;
		default: movement = 12; break;
	}

	ch.loadmax = (ch.st + ch.magst) * (ch.st + ch.magst) * 20;
	top = ch.load;
	bottom = ch.loadmax;
	ftemp = ((bottom - top) / bottom) * movement;
	if (ch.condition[2]) ftemp -= ch.condition[2];
	if (ch.condition[6]) ftemp /= 2;
	if (ch.condition[23]) ftemp *= 2;
	if (ftemp < 1) ftemp = 1;
	ftemp += ch.movebonus;
	ch.movementmax = ftemp;

	switch (charselect) {
		case -1: characterl = ch; break;
		case -2: characterr = ch; break;
		default: c[charselect] = ch; break;
	}
}
