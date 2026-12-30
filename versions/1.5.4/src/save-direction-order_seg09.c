/* Realmz 2.0.4 -- save-direction-order_seg09.c */

/****************************** dividemoney (CODE 9 + 0x1B22, 288B) **************************/
/* Distributes pooled gems/jewelry/gold round-robin across party members within load limits */
void dividemoney(void)
{
	char kind = 2;
	char moved = 1;

	for (kind = 2; kind > -1; kind--) {
		while (moneypool[kind] > 0) {
			moved = 0;
			for (t = 0; t <= charnum; t++) {
				if ((c[t].load < c[t].loadmax) && (moneypool[kind])) {
					moved = 1;
					if (kind == 2) c[t].load += 15;
					else c[t].load++;
					c[t].money[kind]++;
					moneypool[kind]--;
				}
			}
			if (!moved) break;
		}
	}
	characterl.money[0] = c[swapchar].money[0];
	characterl.money[1] = c[swapchar].money[1];
	characterl.money[2] = c[swapchar].money[2];
	characterl.load = c[swapchar].load;
	for (t = 0; t <= charnum; t++) movecalc(t);
	sound(128);
}
