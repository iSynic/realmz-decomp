/* Realmz 3.3 -- InitVBLTask.c */

/* [51] 0x4A5C (52B) */
void InitVBLTask(void)
{
	long curA5;

	gVBLTask.task.qLink = 0L;
	gVBLTask.task.qType = vType;
	gVBLTask.task.vblAddr = (ProcPtr)VBLSoundProc;
	gVBLTask.task.vblCount = 0;
	gVBLTask.task.vblPhase = 0;
	asm {
		move.l a5, curA5
	}
	gVBLTask.savedA5 = curA5;
	InstallVBLTask(&gVBLTask.task);
}
