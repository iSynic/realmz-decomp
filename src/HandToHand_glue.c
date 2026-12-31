/* Realmz 3.3 -- HandToHand_glue.c */

/*********************** HandToHand_glue (CODE 15 + 0x4050, 22B) *************************/
OSErr HandToHand_glue(Handle *theHndl)
{
	Handle h = *theHndl;
	OSErr err;

	asm {
		movea.l h, A0
		dc.w    0xA9E1
		move.l  A0, h
		move.w  D0, err
	}
	*theHndl = h;
	return err;
}
