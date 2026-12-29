/*
 * Realmz 3.3 -- CODE 2b part 2 (0xA0026AC0..0xA002770D).
 *
 * Added in 3.3: checkpirate, checkpiratename, registergame.
 */

#include "realmz_globals.h"
#include <ctype.h>

extern pascal void stub_NumToString(long theNum, Str255 theString);
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define NumToString stub_NumToString
#define StringToNum stub_StringToNum
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern long reg_serial_33, reg_check_33, reg_num_33;
extern long scen_key1_33, scen_key2_33;
extern short scen_num_33;
extern char reg_flag_33, reg_status_33;
extern char gotword_33[40], regname_33[40];
extern char filename_33[256];
extern FILE *fp_global_33;
extern MenuHandle gScenMenu_33;
extern Rect splash_rect_33;
extern WindowPtr splash_win_33;

extern short Rand(short max);
extern void save_prefs_a(void);
extern short save_prefs_b(short mode);
extern void scratch2(short code);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void getword(void);
extern void makepath(char *name);
extern void warn(short id);
extern void save_game_prompt(void);
extern void redraw_splash(short mode);

void checkpirate(long serial);
void checkpiratename(void);
short registergame(short mode);

/****************************** checkpirate (CODE 2 + 0x6AC0, 616B) *************************/
/* Added in 3.3: checks serial number against 100-entry piracy blacklist */
void checkpirate(long serial)
{
	Boolean found = 0;
	short t;
	long bad[100] = {
		11268864L, 9242266L, 9286002L, 29705176L, 13303883L,
		31418092L, 1369115096L, 616398176L, 597431732L, 13579246L,
		13987296L, 11388232L, 274146500L, 13707748L, 14663721L,
		10207790L, 12314976L, 16305547L, 2098622237L, 9093615L,
		31143576L, 78901234L, -1285303689L, 1859939640L, 8633048L,
		14663721L, 11405349L, 9969539L, 8467396L, 26059396L,
		8850411L, 11194050L, 1717142171L, -988475062L, -431334868L,
		7716135L, 27920139L, 1749344L, 4009640L, 1805236L,
		12345678L, 13987297L, 30951344L, 13392474L, 28743159L,
		25552665L, 18640472L, 13039308L, 45678901L, 11603111L,
		7252048L, 7252020L, 40928L, 17564L, 139028L,
		319316L, 14427945L, 9922849L, 26542635L, 1563960L,
		10010630L, 11113461L, 740408L, 14982945L, 164372L,
		1697495L, 11403250L, 7376L, 17663L, 25524992L,
		307806044L, 11112988L, 8740286L, 14058072L, 10589232L,
		26542635L, 1238331947L, 11201520L, 28596362L, 27040295L,
		13612749L, 13063202L, 1888300270L, 334536530L, 245392317L,
		518323596L, 1253079968L, 1238331947L, 0L, 0L,
		0L, 0L, 0L, 0L, 0L,
		0L, 0L, 0L, 0L, 0L
	};

	for (t = 0; t < 100; t++) {
		if ((bad[t] == serial) && (serial != 0) && (bad[t] != 0))
			found = 1;
	}

	if (found == 1) {
		BitSet(&reg_serial_33, 8L);
		reg_serial_33 += Rand(32000) + 32000;
		reg_check_33 = reg_serial_33;
		rename(":Data Files:Data I1", ":Data Files: Data I1");
		rename(":Data Files:Data I2", ":Data Files: Data  I2");
		rename(":Data Files:CL", ":Data Files:CU");
		reg_flag_33 = 0;
		save_prefs_a();
		remove(":Realmz PC Editor");
		remove(":Realmz PC Editor 3.2");
		remove(":Realmz PC Editor 3.0");
		remove(":Realmz PC Editor copy");
		remove(":Realmz 3.3 copy");
		remove(":Realmz 3.2.2");
		remove(":Realmz 3.2.1");
		remove(":Realmz 3.2");
		remove(":Realmz 3.1");
		remove(":Realmz 3.0.2");
		remove(":Realmz 3.0.1");
		remove(":Realmz 3.0");
		remove(":Realmz 2.5");
		remove(":Realmz 2.4");
		remove(":Realmz 2.3.3");
		remove(":Realmz 2.3.2");
		remove(":Realmz 2.3.1");
		remove(":Realmz 2.3");
		remove(":Realmz 2.2.2");
		remove(":Realmz 2.2.1");
		remove(":Realmz 2.2");
		remove(":Realmz 2.1.1");
		remove(":Realmz 2.0.4");
		remove(":Realmz 2.0.3");
		remove(":Realmz 2.0.2");
		remove(":Realmz 2.0.1");
		remove(":Realmz 2.0.2");
		remove(":Realmz 1.6.3");
		remove(":Realmz 1.6.2");
		remove(":Realmz 1.6.1");
		remove(":Realmz 1.6");
		remove(":Realmz 1.5.5");
		remove(":Realmz 1.5.4");
		remove(":Realmz 1.5.3");
		remove(":Realmz 1.5.2");
		remove(":Realmz 1.5.1");
		remove(":Realmz 1.5");
		remove(":Realmz 1.3");
		remove(":Realmz 1.3.1");
		remove(":Realmz 1.3.2");
		remove(":Realmz 1.2");
		remove(":Realmz 1.2.1");
		remove(":Realmz 1.2.2");
	}
}

/**************************** checkpiratename (CODE 2 + 0x6D28, 1228B) **********************/
/* Added in 3.3: checks registration name against 41-entry piracy blacklist */
void checkpiratename(void)
{
	short t;

	PtoCstr((unsigned char *)gotword_33);
	for (t = 0; t < 40; t++)
		gotword_33[t] = tolower(gotword_33[t]);

	if ((!strcmp(gotword_33, "tsrinc")) ||
		(!strcmp(gotword_33, "anonymouse")) ||
		(!strcmp(gotword_33, "anonymous")) ||
		(!strcmp(gotword_33, "reverse engineering")) ||
		(!strcmp(gotword_33, "doom")) ||
		(!strcmp(gotword_33, "fieldr")) ||
		(!strcmp(gotword_33, "waldmanb")) ||
		(!strcmp(gotword_33, "no one")) ||
		(!strcmp(gotword_33, "everyone")) ||
		(!strcmp(gotword_33, "beta testers")) ||
		(!strcmp(gotword_33, "beta tester")) ||
		(!strcmp(gotword_33, "mac users")) ||
		(!strcmp(gotword_33, "unregistered")) ||
		(!strcmp(gotword_33, "macuser")) ||
		(!strcmp(gotword_33, "macworld")) ||
		(!strcmp(gotword_33, "macweek")) ||
		(!strcmp(gotword_33, "hacker")) ||
		(!strcmp(gotword_33, "pirate")) ||
		(!strcmp(gotword_33, "mactech")) ||
		(!strcmp(gotword_33, "macattic")) ||
		(!strcmp(gotword_33, "copland")) ||
		(!strcmp(gotword_33, "gershwin")) ||
		(!strcmp(gotword_33, "microsoft")) ||
		(!strcmp(gotword_33, "bill gates")) ||
		(!strcmp(gotword_33, "the devil")) ||
		(!strcmp(gotword_33, "rupert murdoch")) ||
		(!strcmp(gotword_33, "the shadows")) ||
		(!strcmp(gotword_33, "fantasoft")) ||
		(!strcmp(gotword_33, "apple")) ||
		(!strcmp(gotword_33, "sean sayrs")) ||
		(!strcmp(gotword_33, "pete hagen")) ||
		(!strcmp(gotword_33, "tim phillips")) ||
		(!strcmp(gotword_33, "jim foley")) ||
		(!strcmp(gotword_33, "realmz")) ||
		(!strcmp(gotword_33, "bratburdr")) ||
		(!strcmp(gotword_33, "heidrichd")) ||
		(!strcmp(gotword_33, "fieldr")) ||
		(!strcmp(gotword_33, "waldmanb")) ||
		(!strcmp(gotword_33, "ragonam")) ||
		(!strcmp(gotword_33, "hillisj")) ||
		(!strcmp(gotword_33, "fodorj"))) {
		rename(":Data Files:Data I1", ":Data Files: Data I1");
		rename(":Data Files:Data I2", ":Data Files: Data  I2");
		rename(":Data Files:CL", ":Data Files:CU");
		BitSet(&reg_serial_33, 8L);
		reg_check_33 = reg_serial_33;
		reg_flag_33 = 0;
		reg_status_33 = 0;
		save_prefs_a();
		remove(":Realmz PC Editor");
		remove(":Realmz PC Editor 3.2");
		remove(":Realmz PC Editor 3.0");
		remove(":Realmz PC Editor copy");
		remove(":Realmz 3.2");
		remove(":Realmz 3.2 copy");
		save_prefs_b(4);
		scratch2(999);
	}
	CtoPstr(gotword_33);
}

/**************************** registergame (CODE 2 + 0x71F4, 1306B) *************************/
/* Added in 3.3: scenario registration name/number verification dialog */
short registergame(short mode)
{
	long hash, bonus;
	char local_name[40];

	bonus = 0;
	if ((scen_num_33 == 8) || (scen_num_33 > 9)) {
		BitSet(&bonus, 8L);
		bonus = reg_serial_33 / (long)(short)(scen_num_33 * 666);
	}

	flashmessage((char *)"\pEnter your registration name as it appears on your registration form for this scenario.", 40, 30, 0, -1);
	getword();
	strcpy(regname_33, gotword_33);

	if (scen_num_33 > 9) {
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
		templong = reg_serial_33;
		BitSet(&templong, 8L);
		NumToString(reg_serial_33, tempstr);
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
	GetItem(gScenMenu_33, scen_num_33, tempstr);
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
