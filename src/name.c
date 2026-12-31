/* Realmz 5.1.5 -- name.c */

/****************************** Name (CODE 8 + 0x06A8, 1006B) ****************************/
/* Prompts for a new character name (mode 0) or generic string input (mode != 0). */
short Name(short mode)
{
	FILE *fp = NULL;
	char ok = TRUE;
	char cname[30];
	DialogPtr namewindow;

	namewindow = GetNewDialog(132, 0L, (WindowPtr)-1L);
	gCurrent = namewindow;
tryagain:
	SetPort(namewindow);
	BackPixPat(gBackPat);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	gStop = 0;
	MoveWindow(namewindow, GlobalLeft + 132, GlobalTop + 125, FALSE);
	ShowWindow(namewindow);
	EraseRect(&thePort->portRect);
	sound(30005);
	GetDItem(namewindow, 2, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");

over:
	DrawDialog(namewindow);
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if ((itemHit == 1) || (itemHit == 4)) {
			GetDItem(namewindow, 4, &itemType, &itemHandle, &buttonrect);
			GetDItem(namewindow, 2, &itemType, &itemHandle, &itemRect);
			if (!mode) GetIText(itemHandle, (StringPtr)cname);
			else {
				GetIText(itemHandle, tempstr);
				GetIText(itemHandle, (StringPtr)name_extra_str);
			}
			ploticon3(133, buttonrect);

			if (mode) {
				PtoCstr(tempstr);
				if (!(short)strlen((char *)tempstr)) {
					warn(70);
					SetPort(namewindow);
					ForeColor(yellowColor);
					SetIText(itemHandle, "\p");
					goto over;
				} else {
					GetIText(itemHandle, (StringPtr)demodata);
					goto out;
				}
			}

			if (StringWidth((StringPtr)cname)) {
				PtoCstr((StringPtr)cname);
				strcpy(characterl.name, cname);
				TextFont(font);
				TextSize(15);
				CtoPstr(characterl.name);
				temp = StringWidth((StringPtr)characterl.name);
				if (temp > 133) {
					warn(44);
					goto over;
				}
				PtoCstr((StringPtr)characterl.name);
				if ((short)strlen(cname) > 28) {
					warn(44);
					goto over;
				}
				strcpy(filename, ":Character Files:");
				strncat(filename, cname, 30);
				if ((fp = fopen(filename, "rb")) != NULL) {
					fclose(fp);
					flashmessage((StringPtr)"\pIf you play a saved game which has a character by this name, this one may change to match that one.", 100, 200, 0, 6000);
					if (yesno(4)) {
						sound(6001);
						DrawDialog(namewindow);
						goto out;
					} else {
						goto tryagain;
					}
				} else {
					/* Changed in 5.1.5: scratch2(10) if Data CD creation fails */
					if ((fp = fopen(":Character Files:Data CD", "r+b")) == NULL) {
						if ((fp = fopen(":Character Files:Data CD", "w+b")) == NULL) scratch2(10);
					}
					for (t = 0; t < 5000; t++) {
						strcpy(cname, "");
						fread(cname, 30, 1, fp);
						fread(&temp, 2, 1, fp);
						if (!strcmp(cname, "")) {
							gStop = 1;
							sound(6001);
							fseek(fp, (long)(t * 32), 0);
							fwrite(characterl.name, 30, 1, fp);
#ifdef REALMZ_SDL_BUILD
							BE_Swap16(&characterl.level);
							fwrite(&characterl.level, 2, 1, fp);
							BE_Swap16(&characterl.level);
#else
							fwrite(&characterl.level, 2, 1, fp);
#endif
							fclose(fp);
							setfiletype(":Character Files:Data CD", "CDat");
							goto out;
						}
					}
				}
			} else {
				sound(6000);
				if (!yesno(11)) goto over;
				ok = FALSE;
				goto out;
			}
		}
	}
out:
	DisposDialog(namewindow);
	return ok;
}
