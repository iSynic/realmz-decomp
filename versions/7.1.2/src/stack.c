/* Realmz 7.1.2 -- stack.c
 * Nested encounter macro stack (pushonstack / pulloffstack).
 * Reconstructed to 100% binary parity from Realmz 7.1.2 CODE 1 (0xA007E198..0xA007E230).
 */

/****************************** pushonstack (0xA007E198, 60B) ******************************/
void pushonstack(DoorRecord pushdoor, short counter)
{
	stackdoor[stackindex] = pushdoor;
	stackcounter[stackindex++] = counter;
}

/****************************** pulloffstack (0xA007E1E2, 78B) *****************************/
short pulloffstack(void)
{
	short index;

	if (stackindex == 0) return 8; /* stack is already empty */

	stackindex--;
	infodoor = stackdoor[stackindex];
	index = stackcounter[stackindex];
	return index;
}
