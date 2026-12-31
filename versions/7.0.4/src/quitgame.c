/* Realmz 7.0.4 -- quitgame.c */

/****************************** quitgame (0xA005A058, 16B) *****************************/
/* Updated in 7.0.4: delegates cleanup to DoFreeBeforeQuit(), then exits. */
void quitgame(void)
{
	DoFreeBeforeQuit();
	ExitToShell();
}
