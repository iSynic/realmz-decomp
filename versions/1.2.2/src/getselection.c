/* Realmz 1.2.2 -- getselection.c */

/****************************** getselection (CODE 05 + 0x2E96, 28B) *********/
/* Round item ID down to its 200-entry STR# page base (100% canary match). */
short getselection(short tid)
{
	tempselection = (tid / 200) * 200;
	return (tempselection);
}
