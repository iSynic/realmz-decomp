/* Realmz 1.2.2 -- number.c */
/****************************** number (0xA0075A26, 86B) *******************************/
/* Draws the "Enemies Left" counter during combat when not targeting a spell. */
void number(void)
{
	if (inspell) return;
	TextSize(24);
	ForeColor(yellowColor);
	TextMode(1);
	TextFont(font);
	MoveTo(430, 440);
	DrawString("\pEnemies Left");
	MoveTo(580, 440);
	string(numenemy - killmon);
}
