/* Realmz 1.2.2 -- checkmoneypool.c */

/****************************** checkmoney (CODE 3 + 0x161C, 78B) ****************************/
/* Prompt to distribute any unallocated gold/gems/jewelry remaining in moneypool[0..2]. */
void checkmoney(void)
{
	if (moneypool[0] || moneypool[1] || moneypool[2]) {
		saveback();
		if (confirm(6)) swapmoney(); /* STR# 135 #6: divide pooled treasure? */
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
#ifdef REALMZ_UNIFIED_BUILD
		updatemain(1, 0);
#else
		updatemain(0xFFFFL);
#endif
	}
}
