/* Realmz 3.3 -- registergame.c */

/**************************** registergame (CODE 2 + 0x71F4, 1306B) *************************/
/* Added in 3.3: scenario registration name/number verification dialog */
short registergame(short mode)
{
	long hash, bonus;
	char local_name[40];

	bonus = 0;
	if ((currentscenario == 8) || (currentscenario > 9)) {
		bonus = serial;
		BitSet(&bonus, 8L);
		bonus /= (long)(short)(currentscenario * 666);
	}

	flashmessage((char *)"\pEnter your registration name as it appears on your registration form for this scenario.", 40, 30, 0, -1);
	getword();
	strcpy(regname_33, gotword_33);

	if (currentscenario > 9) {
		strcpy(local_name, gotword_33);
		PtoCstr((unsigned char *)local_name);
		StringToNum((StringPtr)gotword_33, &hash);
		for (tt = 0; tt < 26; tt++) {
			local_name[tt] = tolower(local_name[tt]);
			if (!local_name[tt]) break;
			if (local_name[tt] == ' ') local_name[tt] = (char)-128;
			temp = local_name[tt] - 'a';
			if (!BitTst(&hash, (long)temp))
				BitSet(&hash, (long)temp);
			else
				BitClr(&hash, (long)temp);
		}
		templong = serial;
		BitSet(&templong, 8L);
		NumToString(templong, tempstr);
		for (tt = 1; tt <= tempstr[0]; tt++) {
			long bitpos = tt - 95 + (short)(tempstr[tt] + tempstr[tt]);
			if (!BitTst(&hash, bitpos))
				BitSet(&hash, bitpos);
			else
				BitClr(&hash, bitpos);
		}
		hash = (long)(short)(((short)(tempstr[0] * 256 + 1024) %
			(short)(tempstr[tempstr[0]] + 96)) *
			abs((long)(short)(local_name[0] * temp * abs(local_name[2] - local_name[1])) * (hash % bonus)) +
			(short)(tempstr[0] * 1024 + 256) % (short)(tempstr[tempstr[0]] + 69));
		bonus += hash;
	}

	flashmessage((char *)"\p", 40, 30, 0, -1);
	StringToNum((StringPtr)gotword_33, &reg_num_33);
	GetItem(gScenMenu_33, currentscenario, tempstr);
	PtoCstr(tempstr);
	makepath((char *)tempstr);
	if ((fp_global_33 = fopen(filename_33, "rb")) == NULL) scratch2(122);
	fread(&scen_key1_33, 4, 1, fp_global_33);
	fread(&scen_key2_33, 4, 1, fp_global_33);
	fflush(fp_global_33);

	templong = scen_key2_33 * (reg_num_33 / scen_key1_33 + 24) - 256;
	reg_num_33 = templong;

	flashmessage((char *)"\pNow enter your registration number as it appears on your registration form for this scenario.", 40, 30, 0, -1);
	getword();
	StringToNum((StringPtr)gotword_33, &reg_num_33);
	flashmessage((char *)"\p", 40, 30, 0, -1);

	if (FrontWindow() == look) {
		SetPort(splash_win_33);
		RGBBackColor(&greycolor);
		EraseRect(&splash_rect_33);
	}

	if (bonus + templong == reg_num_33) {
		FlushEvents(everyEvent, 0);
		GetNextEvent(everyEvent, &gTheEvent);
		if (!mode) {
			flashmessage((char *)"\pPlease keep your registration name and number in a safe place.  We cannot stress this enough.", 150, 50, 1101, 0);
			flashmessage((char *)"\pIf you begin a NEW ADVENTURE, you will need to re-enter these codes at this point in the future.", 150, 50, 1100, 0);
			flashmessage((char *)"\pDo not distribute any saved game files beyond this point for any reason.  Thanks and have fun.", 150, 50, 1102, 0);
			flashmessage((char *)"\pNow might be a good time to save the game.", 150, 50, 1102, 0);
			save_game_prompt();
		}
		checkpiratename();
		if (save_prefs_b(4)) scratch2(452);
		reg_status_33 = 0x42;
		return 1;
	} else {
		warn(78);
		if (FrontWindow() == look) {
			SetPort(splash_win_33);
			RGBBackColor(&greycolor);
			redraw_splash(-1);
		}
		return 0;
	}
}
