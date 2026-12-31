/* Realmz 4.1.2 -- checkpirate.c */
/****************************** checkpirate (CODE 10 + 0x0004, 656B) ************************/
/* Moved from CODE 2 to CODE 10 in 4.1.2; updated version list for 4.0/4.0.1/4.1 */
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
		13612749L, 13063202L, 1888300270L, 14067615L, 15101166L,
		11161613L, 1778147749L, 26738246L, 1859106100L, 350263228L,
		1658791322L, 0L, 0L, 0L, 0L,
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
		remove(":Realmz PC Editor 4.0");
		remove(":Realmz PC Editor 4.1.2");
		remove(":Realmz PC Editor 3.2");
		remove(":Realmz PC Editor 3.0");
		remove(":Realmz PC Editor copy");
		remove(":Realmz 4.1 copy");
		remove(":Realmz 4.0.1");
		remove(":Realmz 4.0");
		remove(":Realmz 3.3");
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
