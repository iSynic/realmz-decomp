/* Realmz 3.3 -- combaterrors.c */

/****************************** combaterror (CODE 3 + 0x6050, 212B) **************************/
/* Flash a combat error message in the bottom-right panel and restore the control panel. */
void combaterror(err)
char err;
{
	SetPort(mainwin);
	TextSize(18);
	TextMode(1);
	MoveTo(420 + gHOffset, 440 + gVOffset);
	ForeColor(yellowColor);
	pict(156, errrect);
	switch (err) {
		case 1: DrawString("\pNeed To Select Target"); break;
		case 2: DrawString("\p    Out Of Range"); break;
		case 3: DrawString("\pTarget Is Blocked"); break;
		case 4: DrawString("\p  Not A Valid Target"); break;
		case 5: DrawString("\p  Too Many Targets"); break;
	}
	sound(-143);
	pict(156 + inspell_s * 18, errrect);
	if (inspell_s) updatespell(1);
	else number();
#ifdef REALMZ_UNIFIED_BUILD
	upbutton(FALSE);
#else
	upbutton();
#endif
}
