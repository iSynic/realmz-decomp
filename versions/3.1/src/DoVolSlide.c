/* Realmz 3.3 -- DoVolSlide.c */

/******************* DoVolSlide (CODE 16 + 0x21A6, 62 B) *********************/
void DoVolSlide(Channel *ch, unsigned char arg)
{
	short lo, hi;

	lo = arg & 0x0F;
	hi = arg;
	if (lo != 0) ch->volcmd = -lo;
	else ch->volcmd = hi >> 4;
}
