/* Realmz 3.3 -- VBLSoundProc.c */

/* [46] 0x47D6 (92B) */
void VBLSoundProc(void)
{
	MyVBLTask *vbl;
	long oldA5;

	asm {
		move.l a0, vbl
	}
	{
		long newA5 = vbl->savedA5;
		asm {
			move.l newA5, d0
			exg d0, a5
			move.l d0, oldA5
		}
	}
	vbl->task.vblCount = 1;
	NoteTickUpdate();
	ASCSoundEnable();
	switch (gDriverMode) {
	case 2:
		Sampler8Stereo();
		ASCSoundWait();
		CopyASCStereo();
		ASCSoundClear();
		break;
	case 1:
		Sampler8Mono();
		ASCSoundWait();
		CopyASCMono();
		ASCSoundClear();
		break;
	}
	asm {
		move.l oldA5, d0
		exg d0, a5
	}
}
