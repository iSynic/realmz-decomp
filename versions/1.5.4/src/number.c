/* Realmz 2.0.4 -- number.c */
/****************************** number (CODE 8 + 0x0004, 86B) ********************************/
/* Draws the "Enemies Left" counter during combat when not targeting a spell. */
void number(void)
{
	if (inspell) return;
	TextSize(20);
	ForeColor(yellowColor);
	TextMode(1);
	TextFont(font);
	MoveTo(430, 440);
	DrawString("\pEnemies Left");
	MoveTo(580, 440);
	string(numenemy - killmon);
}
