/* Realmz 3.3 -- lookupicon.c */

/************************* lookupicon (CODE 15 + 0x3B46, 74B) ****************************/
short lookupicon(short iconid, short ident)
{
	short lookloop;

	if (!ident) {
		for (lookloop = 0; lookloop < 25; lookloop++) {
			if (twixt(item.icon, lookupicontable[lookloop][0], lookupicontable[lookloop][1]))
				iconid = lookupicontable[lookloop][2];
		}
	}
	return iconid;
}
