/* Realmz 3.3 -- checkmoneypool.c */

/****************************** checkmoney (CODE 3 + 0x483A, 150B) ***************************/
/* Prompt to distribute any unallocated gold/gems/jewelry remaining in moneypool[0..2]. */
short checkmoney(void)
{
	if (moneypool[0] || moneypool[1] || moneypool[2]) {
		/* Added in 3.3: deposit into bank if inbank */
		if (inbank) {
			bankmoney[0] += moneypool[0];
			bankmoney[1] += moneypool[1];
			bankmoney[2] += moneypool[2];
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			inbank = 0;
		} else {
			helper_15a();
			if (confirm(6)) swapmoney();
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			helper_152(0xFFFFL);
		}
	}
	return 0;
}
