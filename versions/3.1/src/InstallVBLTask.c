/* Realmz 3.3 -- InstallVBLTask.c */

/* [53] 0x4AB2 (80B) */
void InstallVBLTask(VBLTask *vbl)
{
	OSErr err;

	gVBLStubPtr = NewPtrSys(6);
	if (!gVBLStubPtr)
		DebugStr("\pNewPtrSys Error");
	*(short *)gVBLStubPtr = 0x4EF9;
	*(long *)(gVBLStubPtr + 2) = (long)vbl->vblAddr;
	vbl->vblAddr = (ProcPtr)gVBLStubPtr;
	err = VInstall((QElemPtr)vbl);
	if (err)
		DebugStr("\pError in VInstall");
}
