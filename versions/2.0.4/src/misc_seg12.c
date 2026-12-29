/* Realmz 2.0.4 -- misc_seg12.c */

/****************************** memout (CODE 12 + 0x1CD6, 50B) *******************************/
/* Fatal out-of-memory handler: shows warn(56), restores monitor depth, and exits */
void memout(void)
{
	warn(56);
	SetDepth(gMainDevice, currentDepth, 4, 8);
	exit(0);
}
