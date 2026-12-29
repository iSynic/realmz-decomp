/* Realmz 3.3 -- share-movecost-dialog.c */

/****************************** shareware (CODE 9 + 0x2250, 1546B) ***************************/
/* Displays registration/about dialog (DLOG 166); Changed in 3.3 to use seg14 reg helpers. */
void shareware(void)
{
	GrafPtr oldport;
	long num = 0;

	for (;;) {
		sound(10107);
		GetPort(&oldport);
		if (look) saveback();
		stub_seg14_264();
		stub_seg14_266();
		NumToString(regserial, tempstr);
		if (BitTst(&regnum, 8)) {
			ParamText(tempstr, "\pUnregistered Copy", versionstr, "\p");
		} else {
			ParamText(tempstr, (StringPtr)regname_buf, versionstr, "\p");
		}

		about_dlg = GetNewDialog(166, 0L, (WindowPtr)-1L);
		SetPort(about_dlg);
		BackPixPat(backpat);
		TextFont(font);
		ForeColor(yellowColor);
		MoveWindow(about_dlg, leftshift, topshift + 20, 0);
		ShowWindow(about_dlg);
		EraseRect(&thePort->portRect);
		DrawDialog(about_dlg);
		GetDItem(about_dlg, 3, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		gCurrent = about_dlg;
		ploticon3(732, itemRect);
		sound(30000);
		delay(20);
		sound(10141);
		BeginUpdate(about_dlg);
		EndUpdate(about_dlg);
		FlushEvents(everyEvent, 0);

		for (;;) {
			SystemTask();
			GetNextEvent(everyEvent, &gTheEvent);
			if (IsDialogEvent(&gTheEvent)) {
				if (BitAnd(gTheEvent.message, 0xFF) == 13) {
					FlushEvents(everyEvent, 0);
					itemHit = 0;
					gTheEvent.what = 0;
					gTheEvent.message = 0;
					gTheEvent.when = 0;
				}
				t = DialogSelect(&gTheEvent, &dummy_dlg, &itemHit);
				if (itemHit == 13) {
					stub_seg14_262();
					itemHit = 0;
					DisposDialog(about_dlg);
					about_dlg = 0L;
					goto restart;
				}
				if (itemHit == 11) {
					GetDItem(about_dlg, 16, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					StringToNum(tempstr, &num);
					if (StringWidth(tempstr) != 0) break;
				}
				if (itemHit == 12) goto done;
			}
		}

		if (num == 911) {
			flashmessage((char *)"\pEnter the SERIAL NUMBER, (Not registration code) of your old copy.", 40, 30, -1, 0);
			stub_seg05_061();
			flashmessage("", 40, 30, -1, 0);
			StringToNum((StringPtr)demodata, &templong);
			stub_seg02_015(templong);
			if (!BitTst(&templong, 8)) {
				warn(77);
				DisposDialog(about_dlg);
				about_dlg = 0L;
				continue;
			}
			FlushEvents(everyEvent, 0);
			GetNextEvent(everyEvent, &gTheEvent);
			regnum = templong;
			BitSet(&regnum, 8);
			regserial = templong;
			stub_seg14_263();
			if ((reg_fp = fopen((char *)tempstr, "w+b")) != NULL) {
				fwrite(&regserial, 4, 1, reg_fp);
				fclose(reg_fp);
			}
			stub_seg14_264();
			stub_seg14_266();
			flashmessage((char *)"\pResetting this copy to the old serial number.  You may now register with your old registration code.", 40, 30, 0, 0);
			flashmessage((char *)"\pYou will now have to run Realmz again.", 40, 30, 0, 0);
			exit(0);
		} else if (num == 123) {
			flashmessage((char *)"\pEnter the code you got from Fantasoft.", 40, 30, -1, 0);
			stub_seg05_061();
			flashmessage("", 40, 30, -1, 0);
			StringToNum((StringPtr)demodata, &templong);
			if (regserial / 666 == templong) {
				stub_seg14_265(5);
				flashmessage((char *)"\pStay Honest.", 40, 30, 60, 0);
			}
			exit(0);
		}

		reg_helper_seg07(1);
		templong = (regserial / 24 + 24) * 15 - 256;
		if (num == templong) {
			FlushEvents(everyEvent, 0);
			GetNextEvent(everyEvent, &gTheEvent);
			if (stub_seg14_265(1)) {
				if (BitAnd(gTheEvent.modifiers, alphaLock)) stub_seg14_265(2);
				else stub_seg11_175(6);
			}
			BitClr(&regnum, 8);
			checkscenarios();
			stub_seg14_264();
			rename(":Data Files:CU", ":Data Files:CL");
			flashmessage((char *)"\pCopy down your Serial Number and Registration Code.  You will need them to re-register future versions.", 150, 50, 0, 1101);
			flashmessage((char *)"\pWe are really serious. You will NEED those codes. Copy them down and put them under your pillow.", 150, 50, 0, 10141);
			break;
		} else {
			GetIndString(tempstr, 3, 1);
			GetIndString(tempstr, 6002, 2);
			flashmessage((char *)tempstr, 150, 50, 400, 6000);
			DisposDialog(about_dlg);
			about_dlg = 0L;
		}
restart:;
	}

done:
	SetPort(oldport);
	if (!look) {
		SetPort(background);
		BackColor(blackColor);
		gCurrent = background;
		DialogStr(2, "\p");
		DialogStr(3, "\p");
		DisposDialog(about_dlg);
		about_dlg = 0L;
		DrawDialog(background);
	} else {
		DisposDialog(about_dlg);
		about_dlg = 0L;
		if (!incombat) updatemain(1, 1);
	}
	FlushEvents(everyEvent, 0);
}
