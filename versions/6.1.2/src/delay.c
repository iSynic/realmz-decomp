/* Realmz 3.3 -- delay.c */

/********************* delay *******************/
void delay(short timedelay)
{
	unsigned long oldtick;

	if (!timedelay) timedelay = delayspeed;
	oldtick = TickCount();
	/* Changed in 3.3: unsigned tick comparison */
	for (;;) if (TickCount() - oldtick > (unsigned long)timedelay) return;
}
