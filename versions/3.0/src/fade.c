/* Realmz 3.3 -- fade.c */
/******************* fade_gamma (CODE 16 + 0x2000, 78 B) *********************/
void fade_gamma(short dir, short step)
{
	short i;

	if (gama_setup()) {
		if (!dir) {
			for (i = 100; i >= 0; i -= step) {
				gama_set(GetMainDevice(), i);
			}
		} else {
			for (i = 0; i <= 100; i += step) {
				gama_set(GetMainDevice(), i);
			}
		}
	}
}
