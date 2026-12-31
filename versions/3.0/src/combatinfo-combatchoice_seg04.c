/* Realmz 3.3 -- combatinfo-combatchoice_seg04.c */
/*************************** combatinfo *******************/
void combatinfo(short tempold)
{
	short temp;
	CCrsrHandle shield;

	shield = GetCCursor(132);
	infocombat = TRUE;
	SetCCursor(sword);

	while (Button())
	{
		SetPort(look);
		GetMouse(&point);

		temp = abs(field[fieldx + (point.h) / 32][fieldy + (point.v) / 32]);

		/* Changed in 3.3: max entity index raised from 60 to 110 (100 monsters) */
		if ((temp <= 110) && (temp != tempold))
		{
			bodyground(tempold, 0);
			drawbody(tempold, 0, 0);
			drawbody(temp, 1, 0);

			if (temp < 9)
			{
				if (c[temp].pad1b) SetCCursor(shield);
				else SetCCursor(sword);
			}
			else
			{
				if (monster[temp - 10].pad4_a) SetCCursor(shield);
				else SetCCursor(sword);
			}
			combatupdate2(temp);
			tempold = temp;
		}
	}
	bodyground(tempold, 0);
	drawbody(tempold, 0, 0);
	if (inspell) combatupdate2(charup);
	infocombat = FALSE;
	FlushEvents(everyEvent, 0);
	DisposeCCursor(shield);
}

/************************* checkdelay ****************/
short checkdelay(scale)
char scale;
{
	if (TickCount() > oldtime + 2 * oldspeed * scale)
	{
		oldtime = TickCount();
		return (TRUE);
	}
	return (FALSE);
}
