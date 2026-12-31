/* Realmz 3.3 -- KillVBLTask.c */

/* [52] 0x4A90 (34B) */
void KillVBLTask(void)
{
	OSErr err;

	err = VRemove((QElemPtr)&gVBLTask.task);
	(void)err;
	if (gVBLStubPtr) {
		DisposePtr(gVBLStubPtr);
		gVBLStubPtr = 0L;
	}
}
