/* Realmz 5.1.5 -- registergame.c */

/**************************** registergame (CODE 17 + 0x15EA, 1402B) ************************/
short registergame(short mode)
{
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Registration gating disabled (matches modern Realmz Castle build).
	 */
	(void)mode;
	reg_status_33 = 0x42;
	return 1;
	/* *** END CHANGES *** */
#if 0
	long hash, bonus;
	char local_name[40];

	bonus = 0;
	if ((currentscenario == 13) || (currentscenario > 14)) {
		bonus = serial / (long)(short)((currentscenario - 5) * 666);
	}

	flashmessage((char *)"\pEnter your registration name for this scenario.", 40, 30, 0, -1);
	getword();
	flashmessage((char *)"\p", 40, 30, 0, -1);
	strcpy(regname_33, gotword_33);

	if (currentscenario > 14) {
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
	TickCount();
	StringToNum((StringPtr)gotword_33, &reg_num_33);
	GetItem(gScenMenu_33, currentscenario, tempstr);
	PtoCstr(tempstr);
	makepath((char *)tempstr);
	TickCount();
	if ((fp_global_33 = fopen(filename_33, "rb")) == NULL) scratch(122);
#ifdef REALMZ_UNIFIED_BUILD
	fread(&scen_key1_33, 4, 1, fp_global_33);
	fread(&scen_key2_33, 4, 1, fp_global_33);
#else
	fread(&scen_key1_33, 4, 2, fp_global_33);
#endif
	fclose(fp_global_33);

	reg_num_33 = scen_key2_33 * (reg_num_33 / scen_key1_33 + 24) - 256;
	templong = reg_num_33;
	if (reg_num_33 < 0) templong = -reg_num_33;
	templong += 100;

	flashmessage((char *)"\pNow enter your registration number as it appears on your registration form for this scenario.", 40, 30, 0, -1);
	getword();
	StringToNum((StringPtr)gotword_33, &reg_num_33);
	flashmessage((char *)"\p", 40, 30, 0, -1);

	if (FrontWindow() == look) {
		SetPort(splash_win_33);
		RGBBackColor(&greycolor);
		EraseRect(&splash_rect_33);
	}

	if (reg_num_33 < 0) reg_num_33 = -reg_num_33;

	if (bonus + templong - 100 == reg_num_33) {
		flashmessage((char *)"\pIf you have registered your copy with Fantasoft, contact us to get your new codes for this version.", 150, 50, 0, 1101);
		flashmessage((char *)"\pRead the document 'Re-Registration Request' that is in your Realmz folder for details.", 150, 50, 0, 1100);
	} else if (bonus + templong == reg_num_33) {
		FlushEvents(everyEvent, 0);
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (!mode) {
			flashmessage((char *)"\pPlease keep your registration name and numbers in a safe place.  We cannot stress this enough.", 150, 50, 0, 1101);
			flashmessage((char *)"\pIf you begin a NEW ADVENTURE, you will need to re-enter these codes at this point in the future.", 150, 50, 0, 1100);
			flashmessage((char *)"\pNow might be a good time to save the game.", 150, 50, 0, 1102);
			centerpict();
		}
		checkpiratename(0);
		reg_status_33 = 0x42;
		return 1;
	}

	warn(78);
	if (FrontWindow() == look) {
		SetPort(splash_win_33);
		RGBBackColor(&greycolor);
	}
	return 0;
#endif
}
