/* Realmz 6.1.2 -- contactinfo.c */

typedef struct {
	Str255 scenarioname;
	Str255 version;
	Str255 date;
	Str255 authorsname;
	Str255 email;
	Str255 web;
	Str255 fee;
	Str255 payinfo[5];
	Str255 titles[5];
	Str255 description;
} ContactData612;

static ContactData612 *gContactInfo612 = 0L;

/****************************** loadcontact (0xA003F772, 92B) ******************************/
/* Load 0x1200-byte scenario contact record from "Data CI". */
short loadcontact(void)
{
	FILE *fp;

	getfilename("Data CI");
	if ((fp = fopen(filename, "rb")) == NULL) return 0;
	if (!gContactInfo612) {
		gContactInfo612 = (ContactData612 *)NewPtrClear(sizeof(ContactData612));
		if (!gContactInfo612) {
			fclose(fp);
			return 0;
		}
	}
	fread(gContactInfo612, sizeof(ContactData612), 1, fp);
	fclose(fp);
	return 1;
}

/****************************** showcontact (0xA003F5FA, 362B) *****************************/
/* Populate contact dialog items 2..19 from loaded ContactData612 record. */
void showcontact(void)
{
	if (!gContactInfo612) return;

	DialogStr(2, gContactInfo612->scenarioname);
	DialogStr(3, gContactInfo612->authorsname);
	DialogStr(4, gContactInfo612->version);
	DialogStr(5, gContactInfo612->date);
	DialogStr(6, gContactInfo612->authorsname);
	if (!StringWidth(gContactInfo612->authorsname)) {
		DialogStr(3, "\pFantasoft");
		DialogStr(6, "\pFantasoft");
	}
	DialogStr(7, gContactInfo612->email);
	DialogStr(8, gContactInfo612->web);
	DialogStr(9, gContactInfo612->fee);
	DialogStr(10, gContactInfo612->payinfo[0]);
	DialogStr(11, gContactInfo612->payinfo[1]);
	DialogStr(12, gContactInfo612->payinfo[2]);
	DialogStr(13, gContactInfo612->payinfo[3]);
	DialogStr(14, gContactInfo612->titles[0]);
	DialogStr(15, gContactInfo612->titles[1]);
	DialogStr(16, gContactInfo612->titles[2]);
	DialogStr(17, gContactInfo612->titles[3]);
	DialogStr(18, gContactInfo612->titles[4]);
	DialogStr(19, gContactInfo612->description);
}

/****************************** showcontactinfo (0xA003F58E, 90B) **************************/
/* Display scenario author contact info dialog (DLOG -7930). */
void showcontactinfo(void)
{
	DialogPtr contact;

	if (!loadcontact()) return;

	contact = GetNewDialog(-7930, 0L, (WindowPtr)-1L);
	SetPort(contact);
	gCurrent = contact;
	DrawDialog(contact);
	showcontact();
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	DisposDialog(contact);
	if (gContactInfo612) {
		DisposPtr((Ptr)gContactInfo612);
		gContactInfo612 = 0L;
	}
}
