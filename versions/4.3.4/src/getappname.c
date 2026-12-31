/* Realmz 3.3 -- getappname.c */

/************************* getappname (CODE 14 + 0x345C, 34B) ****************************/
void getappname(void)
{
	short refNum;
	Handle appParam;

	GetAppParms(tempstr, &refNum, &appParam);
	PtoCstr(tempstr);
}
