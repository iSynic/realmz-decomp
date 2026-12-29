/* Realmz 1.2.2 -- share-movecost-dialog.c */
/****************************** shareware (CODE 9 + 0x182A, 1240B) ***************************/
/* Displays the registration/about dialog (DLOG 166) and validates serial code in Data D */
void shareware(void)
{
	GrafPtr oldport;
	long unused;
	long num;
	DialogPtr dlg;
	FILE *fp;
	Boolean created = 0;

	sound(10107);
	GetPort(&oldport);
	if (look) saveback();
	num += Rand(32000);
	templong = num;
	fp = fopen(":Data Files:Data D", "rb");
	if (!fp) {
		fp = fopen(":Data Files:Data D", "w+b");
		if (!fp) scratch();
		created = 1;
	}
	if (!fread(&templong, 4, 1, fp)) {
		BitSet(&templong, 8);
		NumToString(templong, tempstr);
		fwrite(&templong, 4, 1, fp);
		ParamText(tempstr, "\pUnregistered Copy", versionstr, "\p");
	} else {
		if (BitTst(&templong, 8)) {
			NumToString(templong, tempstr);
			ParamText(tempstr, "\pUnregistered Copy", versionstr, "\p");
		} else {
			BitSet(&templong, 8);
			NumToString(templong, tempstr);
			fread(demodata, 40, 1, fp);
			ParamText(tempstr, (StringPtr)demodata, versionstr, "\p");
		}
	}
	fclose(fp);
	if (created) setfiletype(":Data Files:Data D", "data");

	dlg = GetNewDialog(166, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	ForeColor(yellowColor);
	GetDItem(dlg, 3, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	ploticon3(417, itemRect);
	sound(30000);
	delay(20);
	sound(10141);
	FlushEvents(everyEvent, 0);

	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent)) {
			if (DialogSelect(&gTheEvent, &gCurrent, &itemHit)) {
				if (itemHit == 11) {
					reg_helper_seg07(1);
					GetDItem(dlg, 16, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					StringToNum(tempstr, &num);
					fp = fopen(":Data Files:Data D", "rb");
					if (!fp) scratch();
					fread(&templong, 4, 1, fp);
					fclose(fp);
					BitSet(&templong, 8);
					templong /= 24;
					templong += 24;
					templong *= 15;
					templong -= 256;
					if (num == templong) {
						fp = fopen(":Data Files:Data D", "rb");
						if (!fp) scratch();
						fread(&templong, 4, 1, fp);
						fclose(fp);
						flashmessage((char *)"\pThanks for supporting Realmz!", 50, 50, 180, 20004);
						fp = fopen(":Data Files:Data D", "rb");
						if (!fp) scratch();
						fread(&templong, 4, 1, fp);
						fclose(fp);
						BitClr(&templong, 8);
						fp = fopen(":Data Files:Data D", "w+b");
						if (!fp) scratch();
						fwrite(&templong, 4, 1, fp);
						fwrite(demodata, 40, 1, fp);
						fclose(fp);
						for (t = 6; t < 20; t++) {
							GetIndString(tempstr, 3, 1);
							GetIndString(tempstr, 6000, t - 5);
							PtoCstr(tempstr);
							if (openscenario((char *)tempstr, 0)) EnableItem(gGame, t);
						}
						DrawMenuBar();
						break;
					} else {
						flashmessage((char *)"\pSorry That is incorrect", 50, 50, 400, 6000);
					}
				}
				if (itemHit == 12) break;
			}
		}
	}
	DisposDialog(dlg);
	SetPort(oldport);
	if (!look) {
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
	} else {
		updatemain(1, 1);
	}
	FlushEvents(everyEvent, 0);
}
