/* Realmz 5.1.5 -- code08_b_segment.c */

/****************************** show_scenario_restrictions (CODE 08 + 0x36C6, 366B) ******************/
/* Display scenario character/race/caste restrictions dialog (DLOG -7931 / 0xE105). */
short show_scenario_restrictions(void)
{
	DialogPtr dlg;

	dlg = GetNewDialog(-7931, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	DrawDialog(dlg);
	DrawControls(dlg);
	DialogStr(2, scenarioname);
	DialogNum(3, scen_maxchar_515);
	DialogNum(4, scen_maxlvl_515);
	for (t = 0; t < 30; t++) {
		GetDItem(dlg, t + 5, &itemType, &itemHandle, &itemRect);
		SetCtlValue((ControlHandle)itemHandle, (short)scen_banrace_515[t]);
		GetDItem(dlg, t + 35, &itemType, &itemHandle, &itemRect);
		SetCtlValue((ControlHandle)itemHandle, (short)scen_bancaste_515[t]);
		GetIndString(tempstr, 129, t + 1);
		DialogStr(t + 67, tempstr);
		GetIndString(tempstr, 131, t + 1);
		DialogStr(t + 97, tempstr);
	}
	BeginUpdate(dlg);
	EndUpdate(dlg);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	DisposDialog(dlg);
	return 0;
}
