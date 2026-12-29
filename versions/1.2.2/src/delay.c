/* Realmz 1.2.2 -- delay.c */

/********************* delay *******************/
void delay(short timedelay)
{
	long oldtick, newtick;

	if (!timedelay) timedelay = delayspeed;
	oldtick = TickCount();
	for (;;) if (TickCount() - oldtick > timedelay) return;
}
