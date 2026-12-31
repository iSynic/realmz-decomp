/* Realmz 1.2.2 -- pool.c */

/****************************** poolmoney (CODE 8 + 0x16FE, 206B) ****************************/
/* Pool all party gold/gems/jewelry into moneypool[0..2], adjusting character encumbrance. */
void poolmoney(void)
{
	short t;

	for (t = 0; t <= charnum; t++) {
		moneypool[0] += c[t].money[0];
		moneypool[1] += c[t].money[1];
		moneypool[2] += c[t].money[2];
		c[t].load -= c[t].money[0];
		c[t].load -= c[t].money[1];
		c[t].load -= 15 * c[t].money[2];
		c[t].money[0] = c[t].money[1] = c[t].money[2] = 0;
		movecalc(t);
		characterl = c[cl];
		if (cr != -1) characterr = c[cr];
	}
	sound(128);
}
