/* Realmz 1.2.2 -- combaterrors.c */

/****************************** combaterror (CODE 3 + 0x3548, 216B) **************************/
/* Flash a combat error message in the bottom-right panel and restore the control panel. */
void combaterror(err)
char err;
{
	SetPort(mainwin);
	TextSize(18);
	TextMode(1);
	MoveTo(420, 440);
	ForeColor(yellowColor);
	pict(156, errrect); /* error banner backdrop */
	switch (err) {
		case 1: DrawString("\pError 1"); break;
		case 2: DrawString("\pError 2"); break;
		case 3: DrawString("\pError 3"); break;
		case 4: DrawString("\pError 4"); break;
		case 5: DrawString("\pError 5"); break;
	}
	sound(-143);
	pict(156 + inspell * 18, errrect); /* restore combat or spell panel */
	if (inspell) updatespell(1);
	else number();
#ifdef REALMZ_UNIFIED_BUILD
	upbutton(TRUE);
#else
	upbutton();
#endif
}
