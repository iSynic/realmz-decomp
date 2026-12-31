/* Realmz 2.0.4 -- setfree.c */

/****************************** setfree (CODE 11 + 0x3156, 410B) *****************************/
/* Checks registration serial against known pirated numbers and removes game files if matched */
void setfree(long serialnum)
{
	Boolean bad = false;

	if (serialnum == -988475062L) bad = true;
	if (serialnum == -431334868L) bad = true;
	if (serialnum == 7716135L) bad = true;
	if (serialnum == 12345678L) bad = true;
	if (serialnum == 13987297L) bad = true;
	if (serialnum == 30951344L) bad = true;
	if (serialnum == 13392474L) bad = true;
	if (serialnum == 28743159L) bad = true;
	if (serialnum == 25552665L) bad = true;
	if (serialnum == 18640472L) bad = true;
	if (serialnum == 740408L) bad = true;
	if (serialnum == 1697495L) bad = true;
	if (serialnum == 7376L) bad = true;
	if (serialnum == 17663L) bad = true;
	if (serialnum == 307806044L) bad = true;
	if (bad == true) {
		remove(":Data Files:Data D");
		remove(":Realmz Manual");
		remove(":Data Files:Data 1");
		remove(":Save:Game A:Data I1");
		remove(":Save:Game B:Data I1");
		remove(":Save:Game C:Data I1");
		remove(":Save:Game D:Data I1");
		remove(":Save:Game E:Data I1");
		remove(":Save:Game F:Data I1");
		remove(":Save:Game G:Data I1");
		remove(":Save:Game H:Data I1");
		remove(":Save:Game I:Data I1");
		remove(":Save:Game J:Data I1");
		remove(":Realmz PC Editor");
		remove(":Realmz 2.1");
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
		scratch(-500);
	}
}
