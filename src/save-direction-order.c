/* Realmz 4.1.2 -- save-direction-order.c */
/****************************** savegame (CODE 9 + 0x0004, 2876B) ****************************/
/* Copies active :Data Files: working files and party state into :Save:Game A..J: */
/* Changed in 3.3: checks free disk space, drops Journal, saves extra state & land seen map. */
void savegame(short mode)
{
	FILE *op = NULL;
	FILE *fp = NULL;
	short choice = 0;
	char hold[80];

	choice = CountResources('RLMZ') - 1;
	/* Realmz 8r1: exact binary check (currentscenario < 20 && choice != currentscenario - 5 && choice != 0) */
	if (currentscenario < 20 && choice != currentscenario - 5 && choice != 0) {
		warn(92);
		scratch(-501);
	}
	flag_3c71 = 0;
	GetVInfo_glue(0, (char *)tempstr, &temp, &templong);
	if (templong < 512000L) flag_3c71 = 1;
	if (!indung) saveland(landlevel);
	else saveland(dunglevel);
	if (inshop) savelog(1, "");
	saveback();
	choice = fileprep(mode);
	centerpict();
	if (!choice) return;

	strcpy(hold, ":Save:Game ");
	flashmessage((char *)"\pSaving Game ~ Please Wait.", 30, 100, -1, 0);

	switch (choice) {
		case 4: strcat(hold, "A:"); break;
		case 5: strcat(hold, "B:"); break;
		case 6: strcat(hold, "C:"); break;
		case 7: strcat(hold, "D:"); break;
		case 8: strcat(hold, "E:"); break;
		case 9: strcat(hold, "F:"); break;
		case 10: strcat(hold, "G:"); break;
		case 11: strcat(hold, "H:"); break;
		case 12: strcat(hold, "I:"); break;
		case 13: strcat(hold, "J:"); break;
	}

	/* Notes (DN->D1, WN->C1), timed encounters (CTD3->TD3), treasure (CT->H1) */
	strcpy(filename, hold);
	strcat(filename, "Data D1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(135);
	if ((fp = fopen(":Data Files:DN", "rb")) == NULL) scratch(136);
	while (fread(&note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		fwrite(&note_buf204, sizeof(note_buf204), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data C1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(137);
	if ((fp = fopen(":Data Files:WN", "rb")) == NULL) scratch(138);
	while (fread(&note_buf204, sizeof(note_buf204), 1, fp) == 1) {
		fwrite(&note_buf204, sizeof(note_buf204), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data TD3");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(139);
	if ((fp = fopen(":Data Files:CTD3", "rb")) == NULL) scratch(140);
	while (fread(&dotime_buf, sizeof(dotime_buf), 1, fp) == 1) {
		fwrite(&dotime_buf, sizeof(dotime_buf), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data H1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(141);
	if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch(142);
	while (fread(&treasure_buf, sizeof(treasure_buf), 1, fp) == 1) {
		fwrite(&treasure_buf, sizeof(treasure_buf), 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	/* Encounters (CE->F1, CE2->G1) */
	strcpy(filename, hold);
	strcat(filename, "Data F1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(143);
	if ((fp = fopen(":Data Files:CE", "rb")) == NULL) scratch(144);
	while (fread(&enc_buf, sizeof(enc_buf), 1, fp) == 1) {
		for (t = 0; t < 4; t++) fread(str_buf[t], 80, 1, fp);
		fwrite(&enc_buf, sizeof(enc_buf), 1, op);
		for (t = 0; t < 4; t++) fwrite(str_buf[t], 80, 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data G1");
	if ((op = fopen(filename, "w+b")) == NULL) scratch(145);
	if ((fp = fopen(":Data Files:CE2", "rb")) == NULL) scratch(146);
	while (fread(&enc2_buf, sizeof(enc2_buf), 1, fp) == 1) {
		for (t = 0; t < 9; t++) fread(str_buf[t], 40, 1, fp);
		fwrite(&enc2_buf, sizeof(enc2_buf), 1, op);
		for (t = 0; t < 9; t++) fwrite(str_buf[t], 40, 1, op);
	}
	fclose(fp);
	fclose(op);
	setfiletype(filename, "save");

	/* Core game state & 6-character party array -> Data I1 (5.1.5 format) */
	{
		rmz_s32 checksum;
		short ci;
		checksum = landlevel + floory + floorx + partyy + partyx + looky + lookx;
		for (ci = 0; ci <= charnum; ci++) set_char_verify(ci);
		strcpy(filename, hold);
		strcat(filename, "Data I1");
		if ((op = fopen(filename, "w+b")) == NULL) scratch(147);
		for (ci = 0; ci < 6; ci++) {
			CharRecord c_tmp;
			c_tmp = c[ci];
			fixup_char_write_612(&c_tmp);
#ifdef REALMZ_SDL_BUILD
			BE_SwapCharRecord(&c_tmp);
#endif
			fwrite(&c_tmp, sizeof(CharRecord), 1, op);
		}
		{
#ifdef REALMZ_SDL_BUILD
#pragma pack(push, 2)
#endif
			/* Exact 556-byte Classic Mac Data I1 core block (26 + 8 + 446 + 76 bytes) */
			struct {
				short s_currentscenario, s_howhard, s_fat, s_partycondition[10];
				float s_percent, s_hardpercent;
				char s_deltax, s_deltay;
				char s_scenarioname[256];
				char s_killparty, s_charnum, s_head, s_currentshop;
				char s_quest[128];
				char s_commandkey, s_cl, s_cr, s_charselectnew;
				char s_map[20];
				char s_inscroll, s_indung, s_view, s_editon, s_incamp, s_initems, s_inswap, s_inbooty, s_shopavail, s_campavail;
				char s_intemple, s_inshop, s_swapavail, s_templeavail, s_tradeavail, s_canshop, s_shopequip, s_lastcaste;
				char s_lastspell[6][2];
				char s_combatround, s_lastpix;
				rmz_s32 s_x, s_y, s_wallx, s_wally, s_dunglevel, s_partyx, s_partyy;
				rmz_s32 s_reclevel, s_maxlevel, s_landlevel, s_lookx, s_looky;
				rmz_s32 s_fieldx, s_fieldy, s_floorx, s_floory, s_moneypool[3];
			} sb;
#ifdef REALMZ_SDL_BUILD
#pragma pack(pop)
#endif
			memset(&sb, 0, sizeof(sb));
			sb.s_currentscenario = currentscenario; sb.s_howhard = howhard; sb.s_fat = fat;
			BlockMove(partycondition, sb.s_partycondition, 20L);
			sb.s_percent = percent; sb.s_hardpercent = hardpercent;
			sb.s_deltax = deltax; sb.s_deltay = deltay;
			BlockMove(scenarioname, sb.s_scenarioname, 256L);
			sb.s_killparty = killparty; sb.s_charnum = charnum;
			sb.s_head = head; sb.s_currentshop = currentlog;
			BlockMove(quest, sb.s_quest, 128L);
			sb.s_commandkey = commandkey; sb.s_cl = cl; sb.s_cr = cr; sb.s_charselectnew = charselectnew;
			BlockMove(haveitem, sb.s_map, 20L);
			sb.s_inscroll = inscroll; sb.s_indung = indung; sb.s_view = viewtype; sb.s_editon = editon;
			sb.s_incamp = incamp; sb.s_initems = initems; sb.s_inswap = inswap; sb.s_inbooty = inbooty;
			sb.s_shopavail = logloaded; sb.s_campavail = campavail; sb.s_intemple = intemple; sb.s_inshop = inshop;
			sb.s_templeavail = templeavail; sb.s_canshop = logloaded; sb.s_shopequip = shopequip; sb.s_lastcaste = lastcaste;
			BlockMove(lastspell, sb.s_lastspell, 12L);
			sb.s_combatround = combatround; sb.s_lastpix = lastpix;
			sb.s_x = x; sb.s_dunglevel = dunglevel; sb.s_partyx = partyx; sb.s_partyy = partyy;
			sb.s_reclevel = reclevel[0]; sb.s_maxlevel = maxlevel;
			sb.s_landlevel = landlevel; sb.s_lookx = lookx; sb.s_looky = looky;
			sb.s_fieldx = fieldx; sb.s_fieldy = fieldy; sb.s_floorx = floorx; sb.s_floory = floory;
			BlockMove(moneypool, sb.s_moneypool, 12L);
#ifdef REALMZ_SDL_BUILD
			BE_SwapDataI1SB(&sb);
#endif
			fwrite(&sb, sizeof(sb), 1, op);
		}
#ifdef REALMZ_SDL_BUILD
		{
			char tyme_tmp[18];
			memcpy(tyme_tmp, &tyme, 18);
			BE_SwapTyme(tyme_tmp);
			fwrite(tyme_tmp, 18, 1, op);
		}
#else
		fwrite(&tyme, 18, 1, op);
#endif
		memset(extra_save33, 0, sizeof(extra_save33));
		extra_save33[0] = multiview;
		extra_save33[1] = updatedir;
		extra_save33[2] = monsterset;
		extra_save33[3] = inbank;
		BlockMove(bankmoney, &extra_save33[4], 12L);
		BlockMove(&temple_id, &extra_save33[16], 2L);
		extra_save33[18] = inboat;
		extra_save33[19] = lr_party;
		extra_save33[20] = flag_07cc;
		extra_save33[21] = hidexy_515;
		var_56a6[0] = heldover;
#ifdef REALMZ_SDL_BUILD
		{
			char extra_tmp[30];
			char mon_tmp[210];
			short extra3_tmp[2];
			rmz_s32 serial_tmp;
			short opts_tmp[20];
			char qs_tmp[0x1E0];
			short blk88ec_tmp[10];
			unsigned char blk4442_tmp[0x438];
			rmz_s32 blk487a_tmp[3];
			rmz_s32 chk_tmp;
			short mi;

			memcpy(extra_tmp, extra_save33, 30);
			BE_SwapExtraSave33(extra_tmp);
			fwrite(extra_tmp, 1, 0x1E, op);

			for (mi = 0; mi < 20; mi++) {
				memcpy(mon_tmp, &var_51ba[mi * 210], 210);
				BE_SwapMonsterRec(mon_tmp);
				fwrite(mon_tmp, 210, 1, op);
			}

			extra3_tmp[0] = var_56a6[0];
			extra3_tmp[1] = var_56a6[1];
			BE_SwapShorts(extra3_tmp, 2);
			fwrite(extra3_tmp, 2, 2, op);

			serial_tmp = regserial;
			BE_Swap32(&serial_tmp);
			fwrite(&serial_tmp, 4, 1, op);

			fwrite(&flag_07c1, 1, 1, op);

			memcpy(opts_tmp, var_07d8, 0x28);
			BE_SwapShorts(opts_tmp, 20);
			fwrite(opts_tmp, 0x28, 1, op);

			fwrite(var_3560, 6, 1, op);

			memcpy(qs_tmp, quickspells, 0x1E0);
			BE_SwapQuickSpells(qs_tmp);
			fwrite(qs_tmp, 0x1E0, 1, op);

			fwrite(var_081c, 3000, 1, op);

			memcpy(blk88ec_tmp, save_block_88ec, 20);
			BE_Swap16(&blk88ec_tmp[0]);
			fwrite(blk88ec_tmp, 2, 10, op);

			memcpy(blk4442_tmp, save_block_4442, 0x438);
			BE_SwapSaveBlock4442(blk4442_tmp);
			fwrite(blk4442_tmp, 0x438, 1, op);

			memcpy(blk487a_tmp, save_block_487a, 0x0C);
			BE_SwapLongs(blk487a_tmp, 3);
			fwrite(blk487a_tmp, 0x0C, 1, op);

			fwrite(var_41da, 0x28, 1, op);

			chk_tmp = checksum;
			BE_Swap32(&chk_tmp);
			fwrite(&chk_tmp, 4, 1, op);
		}
#else
		fwrite(extra_save33, 1, 0x1E, op);
		fwrite(var_51ba, 0x1068, 1, op);
		fwrite(var_56a6, 2, 2, op);
		fwrite(&regserial, 4, 1, op);
		fwrite(&flag_07c1, 1, 1, op);
		fwrite(var_07d8, 0x28, 1, op);
		fwrite(var_3560, 6, 1, op);
		fwrite(quickspells, 0x1E0, 1, op);
		fwrite(var_081c, 3000, 1, op);
		fwrite(save_block_88ec, 2, 10, op);
		fwrite(save_block_4442, 0x438, 1, op);
		fwrite(save_block_487a, 0x0C, 1, op);
		fwrite(var_41da, 0x28, 1, op);
		fwrite(&checksum, 4, 1, op);
#endif
		{
			char tail4[4];
			tail4[0] = nomagic_party_515;
			tail4[1] = no_regen_515;
			tail4[2] = nomagic_mon_515;
			tail4[3] = flag_51a8;
			fwrite(tail4, 1, 4, op);
		}
		fclose(op);
		setfiletype(filename, "save");
	}

	/* Dungeon (CD->B1, max 20 levels in 5.1.5) & land (CL->A1, with seen map) */
	strcpy(filename, hold);
	strcat(filename, "Data B1");
	if ((fp = fopen(filename, "w+b")) == NULL) scratch(148);
	if ((op = fopen(":Data Files:CD", "rb")) == NULL) scratch(149);
	choice = 0;
	while (fread(&door, 4000, 1, op) == 1) {
		fread(&field, 0x3F48, 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		fwrite(&door, 4000, 1, fp);
		fwrite(&field, 0x3F48, 1, fp);
		fwrite(&randlevel, sizeof(randlevel), 1, fp);
		choice++;
	}
	fclose(op);
	fclose(fp);
	setfiletype(filename, "save");

	strcpy(filename, hold);
	strcat(filename, "Data A1");
	if ((op = fopen(":Data Files:CL", "rb")) == NULL) scratch(150);
	if ((fp = fopen(filename, "w+b")) == NULL) scratch(151);
	while (fread(&door, 4000, 1, op) == 1) {
		fread(&field, 0x3F48, 1, op);
		fread(&randlevel, sizeof(randlevel), 1, op);
		fread(seen, 0x1FA4, 1, op);
		fwrite(&door, 4000, 1, fp);
		fwrite(&field, 0x3F48, 1, fp);
		fwrite(&randlevel, sizeof(randlevel), 1, fp);
		fwrite(seen, 0x1FA4, 1, fp);
	}
	fclose(op);
	fclose(fp);
	setfiletype(filename, "save");

	if (indung) loadland(dunglevel, 1);
	else loadland(landlevel, 0);

	strcpy(filename, hold);
	strcat(filename, "Data E1");
	savelog(2, filename);
	flashmessage("", 30, 100, -1, 0);
	flag_3c71 = 0;
}

/****************************** saveland (CODE 9 + 0x0B50, 278B) *****************************/
/* Writes land (0x7110B incl. seen[90][90]) or dungeon (0x516CB) map level to :Data Files: */
/* Changed in 3.3: bounds-checks num > 10 and saves 90x90 seen fog-of-war map for land. */
short saveland(long num)
{
	FILE *fp = NULL;

	if (num > 20) scratch2(8);
	if (indung) {
		if ((fp = fopen(":Data Files:CD", "r+b")) == NULL) scratch(152);
	} else {
		if ((fp = fopen(":Data Files:CL", "r+b")) == NULL) scratch(153);
	}
	if (!indung) fseek(fp, num * 0x7110L, 0);
	else fseek(fp, num * 0x516cL, 0);
#ifdef REALMZ_SDL_BUILD
	{
		char door_tmp[4000];
		short field_tmp[90][90];
		RandLevelRecord rl_tmp;

		memcpy(door_tmp, &door, 4000);
		BE_SwapDoorArray(door_tmp, 100);
		fwrite(door_tmp, 4000, 1, fp);

		memcpy(field_tmp, &field, 0x3F48);
		BE_SwapShorts(field_tmp, 90 * 90);
		fwrite(field_tmp, 0x3F48, 1, fp);

		rl_tmp = randlevel;
		BE_SwapRandLevelRec(&rl_tmp);
		fwrite(&rl_tmp, sizeof(rl_tmp), 1, fp);

		if (!indung) fwrite(seen, 0x1FA4, 1, fp);
	}
#else
	fwrite(&door, 4000, 1, fp);
	fwrite(&field, 0x3F48, 1, fp);
	fwrite(&randlevel, sizeof(randlevel), 1, fp);
	if (!indung) fwrite(seen, 0x1FA4, 1, fp);
#endif
	fclose(fp);
	return 0;
}

/****************************** direction (CODE 9 + 0x0B58, 488B) ****************************/
/* Maps (dx, dy) vector to 8-way compass index 0 (N) .. 7 (NW); uses SANE floats */
short direction(dx, dy)
float dx;
float dy;
{
	char dir = 0;

	if (dx > 0 && dy < 0) dir = 1;
	if (dx > 0 && dy == 0) dir = 2;
	if (dx > 0 && dy > 0) dir = 3;
	if (dx == 0 && dy > 0) dir = 4;
	if (dx < 0 && dy > 0) dir = 5;
	if (dx < 0 && dy == 0) dir = 6;
	if (dx < 0 && dy < 0) dir = 7;
	if (dx == 0 && dy < 0) dir = 0;
	return dir;
}

/****************************** order (CODE 9 + 0x0E4E, 270B) ********************************/
/* Prompts player to reorder party marching slots and redraws the party roster */
/* Changed in 3.3: zeroes each character's 10 cached UI rects while reordering. */
short order(void)
{
	CharRecord tempc[6];
	short i, j;
	Boolean valid = TRUE;

	textmsg(3, 33, 0, 0);
	if (getorder(charnum + 1, 1, 1) <= 0)
		valid = FALSE;
	for (i = 0; valid && i <= charnum; i++) {
		if (orderlist[i] < 1 || orderlist[i] > charnum + 1)
			valid = FALSE;
	}
	if (valid) {
		for (i = 0; i <= charnum; i++) {
			tempc[i] = c[i];
			for (j = 0; j < 10; j++) {
				charrects[i][j].top = charrects[i][j].left = charrects[i][j].bottom = charrects[i][j].right = 0;
				quickspells[i][j].caste = 0;
				quickspells[i][j].level = 0;
				quickspells[i][j].num = 0;
				quickspells[i][j].power = 0;
			}
		}
		for (i = 0; i <= charnum; i++) {
			c[orderlist[i] - 1] = tempc[i];
			for (j = 0; j < 10; j++) {
				quickspells[orderlist[i] - 1][j].caste = tempc[i].quickspell_515[j][0];
				quickspells[orderlist[i] - 1][j].level = tempc[i].quickspell_515[j][1];
				quickspells[orderlist[i] - 1][j].num = tempc[i].quickspell_515[j][2];
				quickspells[orderlist[i] - 1][j].power = tempc[i].quickspell_515[j][3];
			}
		}
	}
	SetPort(mainwin);
	EraseRect(&maprect);
	drawparty(0);
	updatecontrols();
	return 0;
}

/****************************** save_0b38 (CODE 9 + 0x0E08, 188B) ****************************/
/* Writes an encounter record back to :Data Files:CE (mode 1) or :Data Files:CE2 */
void save_0b38(short id, short mode)
{
	FILE *fp = NULL;
#ifdef REALMZ_SDL_BUILD
	char enc1_tmp[0x6A];
	char enc2_tmp[0xA0];
#endif

	if (mode == 1) {
		fp = fopen(":Data Files:CE", "r+b");
		if (!fp) scratch(154);
		fseek(fp, (long)id * 0x1aa, 0);
#ifdef REALMZ_SDL_BUILD
		memcpy(enc1_tmp, rec1_0b38, 0x6A);
		BE_SwapEnc1Rec(enc1_tmp);
		fwrite(enc1_tmp, 0x6A, 1, fp);
#else
		fwrite(rec1_0b38, 0x6a, 1, fp);
#endif
		fclose(fp);
	} else {
		fp = fopen(":Data Files:CE2", "r+b");
		if (!fp) scratch(155);
		fseek(fp, (long)id * 0x208, 0);
#ifdef REALMZ_SDL_BUILD
		memcpy(enc2_tmp, rec2_0b38, 0xA0);
		BE_SwapEnc2Rec(enc2_tmp);
		fwrite(enc2_tmp, 0xA0, 1, fp);
#else
		fwrite(rec2_0b38, 0xa0, 1, fp);
#endif
		fclose(fp);
	}
}
