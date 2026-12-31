/* Realmz 7.0.4 -- stack.c */

/****************************** pushonstack (0xA007DBFA, 60B) ********************************/
void pushonstack(DoorRecord pushdoor, short counter)
{
	stackdoor[stackindex] = pushdoor;
	stackcounter[stackindex++] = counter;
}

/****************************** pulloffstack (0xA007DC44, 78B) *******************************/
short pulloffstack(void)
{
	short index;

	if (stackindex == 0) return (8); /* stack is already empty */

	stackindex--;
	infodoor = stackdoor[stackindex];
	index = stackcounter[stackindex];
	return (index);
}
