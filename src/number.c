/* Realmz 3.3 -- number.c */
/****************************** number (CODE 8 + 0x16EE, 86B) ********************************/
/* Draws the "Enemies Left" counter during combat when not targeting a spell. */
void number(void)
{
	if (inspell) return;
	TextSize(20);
	ForeColor(yellowColor);
	TextMode(1);
	TextFont(font);
	MoveTo(430 + gHOffset, 440 + gVOffset);
	DrawString("\pEnemies Left");
	MoveTo(580 + gHOffset, 440 + gVOffset);
	string(numenemy - killmon);
}
