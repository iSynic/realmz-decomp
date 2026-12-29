/* Realmz 3.3 -- delay_seg16.c */

/******************* delay (CODE 16 + 0x216C, 58 B) **************************/
void delay(short timedelay)
{
	unsigned long oldtick;

	if (!timedelay) timedelay = delayspeed;
	oldtick = TickCount();
	while (!Button()) {
		if (TickCount() - oldtick > (unsigned long)timedelay) break;
	}
}
