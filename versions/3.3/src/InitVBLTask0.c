/* Realmz 3.3 -- InitVBLTask0.c */

/* [50a] 0x4A38 (34B) */
void InitVBLTask0(void)
{
	long curA5;

	gVBLTask.task.qLink = 0L;
	gVBLTask.task.qType = 0;
	gVBLTask.task.vblCount = 0;
	gVBLTask.task.vblPhase = 0;
	asm {
		move.l a5, curA5
	}
	gVBLTask.savedA5 = curA5;
}
