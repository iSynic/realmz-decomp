/*
 * Realmz 2.0.4 -- CODE 7 Part C2 (newland @ 0xA0074E2C).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern char *stub_PtoCstr(unsigned char *s);
#define PtoCstr stub_PtoCstr
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
#define StringToNum stub_StringToNum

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
extern char enc_mode, enc_left;
extern short mon_group;
extern long door_loc;
extern char track[60];
extern char deltay;
extern short treasure_data[24];
extern long gold_bonus;
extern short dam_type, temple_id;
extern PicHandle pic_handle;
extern Rect backrect;
extern char map_known[20];
extern char quest_flag[128];
extern short rand_tiles[20];
extern short rand_xy[20][2];
extern short rand_rect[20][4];
extern short shop_inflation;
extern short shop_items[1000];
extern char shop_counts[1000];
extern ControlHandle gCurCtrl;
extern char party_fled, in_enc2, no_moveback, dung_dark, dung_torch, dung_light, dung_dir;
extern char spell_bonus, spell_flag, quest_val, reg_ok;
extern long dungx, dungy, reg_num, reg_a, reg_b;
extern Str255 reg_str, scen_name;
extern MenuHandle scen_menu;
extern short scen_item;
extern short ctd3_rec[20];
extern short gCurTime;

extern void loaddoor(short id);
extern void textmsg(short a, short b, short c, short d);
extern void loadextracode(short id);
extern void sound(short id);
extern short randrange(short low, short high);
extern short combatsetup(short a, short b);
extern void booty(short mode);
extern void loadland(long lvl, short mode);
extern void updatemain(short a, short b);
extern char question2(short a, short b);
extern short moveparty();
extern void scratch(short err);
extern void loadlog(short id);
extern void saveland(long lvl);
extern void loaddoor2(long lvl, short id);
extern void getfilename(char *name);
extern void centerpict(void);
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
extern char checkforsecret(short id, short mode);
extern char enc1_dialog(short id, short mode);
extern char enc2_dialog(short id, short step);
extern short threed(long lvl, short x, short y, short dir, short mode);
extern void in(void);
extern void savelog(short mode, char *s);
extern void updatepictbox(short who, short mode);
extern void save_0b38(short id, short mode);
extern void delay(short ticks);
extern void warn(short id);
extern void getreginput(void);
extern void check_reg_override(long val);
extern short check_registered(void);
extern void update_light(short mode);
extern void draw_dungeon(long x, long y);
extern void update_cond1(short who);
extern void update_cond2(short who, short cond, short mode);
extern short check_52_4(short val, short who);
extern short check_52_5(short val, short who);

short newland(long px, long py, short mode, short flag);

/****************************** newland (0xA0074E2C, 10708B) ***************************/
/* Executes overland/dungeon encounter scripts, special tiles, and opcode sequences. */
short newland(long px, long py, short mode, short flag)
{
	char step_cnt = 0;
	short cur_enc_id, saved_idx, enc1_id, enc2_id;
	char opcode, saved_y, moved_flag = 0;
	long unused_l = -1;
	char sub_flag, apply_cond, keep_pos = 0, saved_mode;
	DoorRec saved_door, saved_door_orig;
	char ce_buf[0x6A];
	short idx, i, r;
	FILE *fp;
	char save_dung, cnt, saved_x;

	(void)unused_l;
	enc_mode = 0;
	enc_left = 0;

	if (mode == 1) {
		curdoor.x = (char)lookx + (char)partyx;
		curdoor.y = (char)looky + (char)partyy;
		curdoor.level = (char)landlevel;
		loaddoor(flag);
		goto run_ops;
	}

find_door:
	if (!indung) door_loc = py * 100 + px + landlevel * 10000;
	else door_loc = py * 100 + px + dunglevel * 10000;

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
run_one_op:
		opcode = (char)curdoor.op[idx];
		i = curdoor.val[idx];

		switch (opcode) {
			case 99:
				flashmessage((char *)"\pEnter your registration name as it appears on your registration form for this scenario.", 40, 23, 0, -1);
				getreginput();
				flashmessage((char *)"\p", 40, 23, 0, -1);
				StringToNum(reg_str, &reg_num);
				GetItem(scen_menu, scen_item, scen_name);
				PtoCstr(scen_name);
				getfilename((char *)scen_name);
				if ((fp = fopen(filename, "rb")) == NULL) scratch(122);
				fread(&reg_a, 4, 1, fp);
				fread(&reg_b, 4, 1, fp);
				fclose(fp);
				templong = (reg_num / reg_a + 24) * reg_b - 256;
				reg_num = templong;
				flashmessage((char *)"\pNow enter your registration number as it appears on your registration form for this scenario.", 40, 23, 0, -1);
				getreginput();
				StringToNum(reg_str, &reg_num);
				check_reg_override(reg_num);
				flashmessage((char *)"\p", 40, 23, 0, -1);
				SetPort(mainwin);
				RGBBackColor(&greycolor);
				EraseRect(&textrect);
				if (templong != reg_num) {
					warn(78);
					SetPort(mainwin);
					RGBBackColor(&greycolor);
					return moveparty(-1);
				}
				reg_ok = 66;
				flashmessage((char *)"\pPlease keep your registration name and number in a safe place.  We cannot stress this enough.", 150, 50, 1101, 0);
				flashmessage((char *)"\pIf you begin a NEW ADVENTURE, you will need to re-enter these codes at this point in the future.", 150, 50, 1100, 0);
				flashmessage((char *)"\pDo not distribute any saved game files beyond this point for any reason.  Thanks and have fun.", 150, 50, 1102, 0);
				flashmessage((char *)"\pNow might be a good time to save the game.", 150, 50, 1102, 0);
				centerpict();
				break;

			case 98:
				if (!check_registered()) {
					flashmessage((char *)"\pSorry, you cannot enter this area until you have registered.", 50, 40, 10105, 0);
					return moveparty(-1);
				}
				break;

			case 97:
				if (!dung_torch) warn(96);
				dung_torch = 1;
				if (dung_light == 1) update_light(1);
				break;

			case 96:
				if (dung_torch) warn(97);
				dung_torch = 0;
				if (dung_light == -1) {
					dung_light = 1;
					update_light(0);
				} else {
					dung_light = 1;
					update_light(1);
				}
				break;

			case 95:
				dung_dir = (char)i;
				if (i < 0) dung_dir = Rand(4);
				draw_dungeon(dungx - 10, dungy - 10);
				break;

			case 94:
				if (dung_dark) warn(99);
				dung_dark = 0;
				draw_dungeon(dungx - 10, dungy - 10);
				break;

			case 93:
				if (!dung_dark) warn(98);
				dung_dark = 1;
				draw_dungeon(dungx - 10, dungy - 10);
				break;

			case 92:
				loadextracode(i);
				save_dung = indung;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				templong = extracode[0];
				indung = (char)extracode[2];
				loadland(templong, 0);
				saved_x = (char)extracode[1];
				rand_tiles[saved_x] += extracode[3];
				loadextracode(i + 1);
				rand_rect[saved_x][0] = extracode[0];
				rand_rect[saved_x][1] = extracode[1];
				rand_rect[saved_x][2] = extracode[2];
				rand_rect[saved_x][3] = extracode[3];
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				break;

			case 1:
				textmsg(-1, i, 0, 0);
				break;

			case 2:
				loadextracode(i);
				if (extracode[2]) sound(extracode[2]);
				if (extracode[3]) textmsg(-1, extracode[3], 0, 0);
				if (!extracode[1]) mon_group = extracode[0];
				else mon_group = randrange(extracode[0], extracode[1]);
				combatsetup(0, 0);
				if (party_fled) return;
				booty(extracode[4]);
				for (i = 0; i <= charnum; i++) c[idx].inbattle = 1;
				lastpix = -1;
				if (!indung) loadland(landlevel, 1);
				else loadland(dunglevel, 1);
				needupdate = 0;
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
				saved_door = saved_door_orig = curdoor;
do_enc1:
				cur_enc_id = i;
				if ((fp = fopen(":Current:CE", "rb")) == NULL) scratch(124);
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
do_enc1_dialog:
				reply = enc1_dialog(enc1_id, 0);
				SetPort(mainwin);
				EraseRect(&textrect);
				if (!reply) {
					enc_mode = 0;
					centerpict();
					save_0b38(cur_enc_id, 1);
					if (!mode) {
						curdoor = saved_door_orig;
						doorlist[curdoor_idx] = curdoor;
					}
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
				in_enc2 = 1;
				saved_door = saved_door_orig = curdoor;
do_enc2:
				cur_enc_id = i;
				if ((fp = fopen(":Current:CE2", "rb")) == NULL) scratch(125);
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
				if (reply == -1) return -1;
				if (!reply) {
					enc_mode = 0;
					if (!mode) {
						curdoor = saved_door_orig;
						doorlist[curdoor_idx] = curdoor;
					}
					save_0b38(cur_enc_id, 2);
					if (!indung && !no_moveback) moveparty(-1);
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
				if ((fp = fopen(filename, "rb")) == NULL) scratch(126);
				fseek(fp, (long)i * 0x30, 0);
				fread(treasure_data, 0x30, 1, fp);
				fclose(fp);
				incombat = 0;
				nummon = 0;
				booty(1);
				updatemain(0, needupdate - 1);
				break;

			case 11:
				for (r = 0; r <= charnum; r++) c[idx].inbattle = 1;
				gold_bonus = i;
				incombat = 0;
				nummon = 0;
				booty(0);
				updatemain(0, needupdate - 1);
				break;

			case 12:
				loadextracode(i);
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				save_dung = indung;
				templong = extracode[0];
				indung = (char)extracode[4];
				loadland(templong, 0);
				if (!indung) field[extracode[1]][extracode[2]] = extracode[3];
				else field[extracode[2]][extracode[1]] = extracode[3];
				saveland(templong);
				indung = save_dung;
				if (!save_dung) loadland(landlevel, 0);
				else loadland(dunglevel, 0);
				centerpict();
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
					for (i = extracode[3]; i <= extracode[4]; i++)
						doorlist[i].pct = (char)extracode[2];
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
				spell_bonus += (char)extracode[2];
				if (extracode[3]) spell_flag = 3;
				resolvespell();
				break;

			case 18:
				loadextracode(i);
				for (i = 0; i <= charnum; i++) track[i] = 1;
				loadspell(extracode[0]);
				powerlevel = (char)extracode[1];
				spell_bonus += (char)extracode[2];
				if (extracode[3]) spell_flag = 3;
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
					dungx = extracode[1];
					dungy = extracode[2];
					curdoor.level = (char)extracode[0];
					loadland(dunglevel, 0);
				}
				px = extracode[1];
				py = extracode[2];
				curdoor.x = (char)px;
				curdoor.y = (char)py;
				centerpict();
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
				} else if (!extracode[2]) {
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
				SetPort(look);
				RGBBackColor(&greycolor);
				EraseRect(&backrect);
				BackColor(blackColor);
				itemRect.right = (**pic_handle).picFrame.right;
				itemRect.left = (320 - itemRect.right) / 2;
				itemRect.bottom = (**pic_handle).picFrame.bottom;
				itemRect.top = (320 - itemRect.bottom) / 2;
				itemRect.right += itemRect.left;
				itemRect.bottom += itemRect.top;
				DrawPicture(pic_handle, &itemRect);
				break;

			case 28:
				centerpict();
				break;

			case 29:
				map_known[i] = 1;
				loadpixmap();
				flashmessage((char *)"\pYou gain a map, to view the map use Maps/Notes in the Menu.", 355, 30, 30005, 0);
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
				sound(10105);
				updatecontrols();
				break;

			case 33:
				loadextracode(i);
				if (extracode[0] > 0) reply = checkforsecret(extracode[0], 0);
				else reply = checkforsecret(abs(extracode[0]), 1);
				goto check_branch;

			case 34:
				curdoor = saved_door_orig;
				enc_mode = 0;
				goto finish_done;

			case 35:
				enc1.opt[i] = 0;
				save_0b38(cur_enc_id, 1);
				saved_door = curdoor = saved_door_orig;
				goto do_enc1_dialog;

			case 37:
				loadextracode(i);
				gCurCtrl = 0L;
				if (!indung) saveland(landlevel);
				else saveland(dunglevel);
				if (!extracode[0]) {
					dunglevel = extracode[1];
					loadland(dunglevel, 1);
					dung_dir = abs(extracode[4]);
					if (extracode[4] < 0) dung_light = 1;
					dung_torch = (extracode[4] >= 0);
					threed(dunglevel, extracode[2], extracode[3], dung_dir, 0);
					return 1;
				}
				lookx = looky = 0;
				indung = 0;
				landlevel = extracode[1];
				loadland(landlevel, 1);
				partyx = extracode[2];
				partyy = extracode[3];
				SelectWindow(look);
				SetPort(look);
				centerpict();
				in();
				return 1;

			case 38:
				loadextracode(i);
				reply = (char)checkforitem(extracode[0], -1, 0);
check_branch:
				if ((extracode[1] == 2) || ((extracode[1] == 1) && reply) || ((!extracode[1]) && !reply)) {
do_branch:
					if (extracode[2] == -1) {
						idx = 7;
						goto run_one_op;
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
					} else if (extracode[2] == 0) {
						i = extracode[3];
						goto do_load_door;
					}
				}
				break;

			case 39:
do_load_door:
				loaddoor(i);
				goto run_ops;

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
				if ((fp = fopen(":Current:CE", "r+b")) == NULL) scratch(127);
				fseek(fp, (long)extracode[0] * 0x1AA, 0);
				fread(ce_buf, 0x6A, 1, fp);
				ce_buf[0x5F + extracode[1]] = 0;
				fseek(fp, (long)extracode[0] * 0x1AA, 0);
				fwrite(ce_buf, 0x6A, 1, fp);
				fclose(fp);
				break;

			case 42:
				loadextracode(i);
				if (Rand(100) <= extracode[0]) {
					if (extracode[1] == -2) idx = 99;
					if (extracode[1] == 2) goto finish_enc;
					if (extracode[1] == 1) goto do_branch;
				}
				break;

			case 43:
				loadextracode(i);
				for (i = 0; i <= charnum; i++) {
					if (c[i].condition[extracode[1]] >= 0) {
						apply_cond = 0;
						if (extracode[0] == 0) apply_cond = 1;
						else if (extracode[0] == 1) {
							if (track[i]) apply_cond = 1;
						} else if (extracode[0] == 2) {
							if (c[i].stamina > -10) apply_cond = 1;
						}
						if (apply_cond) {
							c[i].condition[extracode[1]] = 0;
							c[i].condition[extracode[1]] += (char)extracode[2];
							sound(extracode[3]);
							update_cond1(i);
							update_cond2(i, extracode[1] + 1, 0);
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
				quest_val = quest_flag[extracode[0]];
				if ((extracode[1] == 2) || ((extracode[1] == 1) && quest_val) || ((!extracode[1]) && !quest_val))
					goto do_branch;
				break;

			case 47:
				if (i > 0) quest_flag[i] = 1;
				else quest_flag[abs(i)] = 0;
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
					flashmessage((char *)"\pThere is nobody left to collect any treasure.", 100, 100, 6000, 180);
					booty(2);
				} else {
					booty(0);
					if (extracode[4]) {
						getfilename("Data TD");
						if ((fp = fopen(filename, "rb")) == NULL) scratch(128);
						fseek(fp, (long)extracode[4] * 0x30, 0);
						fread(treasure_data, 0x30, 1, fp);
						fclose(fp);
						incombat = 0;
						nummon = 0;
						booty(1);
					}
				}
				for (i = 0; i <= charnum; i++) c[idx].inbattle = 1;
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
					if (((extracode[2] == 1) && (c[i].stamina > 0)) || (extracode[2] == 0) || ((extracode[2] == 2) && track[i])) {
						if (extracode[0] == 0) {
							if (c[i].level < extracode[1]) track[i] = 1;
						} else if (extracode[0] == 1) {
							if (i + 1 < extracode[1]) track[i] = 1;
						} else if (extracode[0] == 2) {
							if (checkforitem(extracode[1], 0, i)) track[i] = 1;
						} else if (extracode[0] == 3) {
							if (Rand(100) <= extracode[1]) track[i] = 1;
						} else if (extracode[0] == 4) {
							if (!check_52_4(extracode[1], i)) track[i] = 1;
						} else if (extracode[0] == 5) {
							if (!check_52_5(extracode[1], i)) track[i] = 1;
						}
					}
				}
				break;

			case 53:
				loadextracode(i);
				for (i = 0; i < 6; i++) track[i] = 0;
				for (i = 0; i <= charnum; i++) {
					if (((extracode[2] == 1) && (c[i].stamina > 0)) || (extracode[2] == 0) || ((extracode[2] == 2) && track[i])) {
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

			case 54:
				loadextracode(i);
				if ((fp = fopen(":Current:CTD3", "r+b")) == NULL) scratch(129);
				fseek(fp, (long)extracode[0] * 0x28, 0);
				fread(ctd3_rec, 0x28, 1, fp);
				ctd3_rec[2] = extracode[1];
				ctd3_rec[1] = extracode[2];
				if (extracode[3]) ctd3_rec[0] = gCurTime;
				ctd3_rec[0] += extracode[4];
				fseek(fp, (long)extracode[0] * 0x28, 0);
				fwrite(ctd3_rec, 0x28, 1, fp);
				fclose(fp);
				break;

			case 60:
				loadextracode(i);
				for (i = 0; i <= charnum; i++) {
					if (!extracode[1] || (extracode[1] && track[i])) {
						c[i].load -= c[i].money[extracode[0] - 1];
						if (extracode[0] == 3) c[i].load -= c[i].money[2] * 14;
						c[i].money[extracode[0] - 1] = 0;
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
		}
	}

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
