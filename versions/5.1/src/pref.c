/* Realmz 5.1.5 -- pref.c */

/************************* savepref (CODE 14 + 0x3658, 616B) *****************************/
void savepref(void)
{
	short pref_ref_num;
	Handle old_data_handle;
	Handle new_data_handle;
	short res_ID;
	ResType res_type;
	Str255 res_name;
	short res_attributes;
	StringPtr source_str;
	Size byte_count;
	short oldresfile;

	oldresfile = CurResFile();
	pref_ref_num = openpref(0);
	UseResFile(pref_ref_num);

	new_data_handle = NewHandleClear(sizeof(PrefRecord33));
	HLock(new_data_handle);

	(**(PrefHandle33)new_data_handle).delayspeed = delayspeed;
	(**(PrefHandle33)new_data_handle).oldspeed = oldspeed;
	(**(PrefHandle33)new_data_handle).oldvolume = oldvolume;
	(**(PrefHandle33)new_data_handle).volume = volume;
	(**(PrefHandle33)new_data_handle).defaultspell = defaultspell;
	(**(PrefHandle33)new_data_handle).showcast = showcast;
	(**(PrefHandle33)new_data_handle).usehashmarks = usehashmarks;
	(**(PrefHandle33)new_data_handle).numchannel = numchannel33;
	(**(PrefHandle33)new_data_handle).lastgame = lastgame;
	(**(PrefHandle33)new_data_handle).horseicon = horseicon;
	(**(PrefHandle33)new_data_handle).dropitemprotection = dropitemprotection;
	(**(PrefHandle33)new_data_handle).forgettreasure = forgettreasure;
	(**(PrefHandle33)new_data_handle).fasttrade = fasttrade;
	(**(PrefHandle33)new_data_handle).autocash = autocash;
	(**(PrefHandle33)new_data_handle).autojoin = autojoin;
	(**(PrefHandle33)new_data_handle).autoid = autoid;
	(**(PrefHandle33)new_data_handle).usedefaultfont = usedefaultfont;
	(**(PrefHandle33)new_data_handle).colormenus = colormenus;
	(**(PrefHandle33)new_data_handle).showcaste = showcaste;
	(**(PrefHandle33)new_data_handle).reducesound = reducesound33;
	(**(PrefHandle33)new_data_handle).showdescript = showdescript;
	(**(PrefHandle33)new_data_handle).quickshow = quickshow;
	(**(PrefHandle33)new_data_handle).hidedesktop = hidedesktop;
	(**(PrefHandle33)new_data_handle).manualbandage = manualbandage;
	(**(PrefHandle33)new_data_handle).showbleedmessage = showbleedmessage;
	(**(PrefHandle33)new_data_handle).shownextroundmessage = shownextroundmessage;
	(**(PrefHandle33)new_data_handle).auto256 = auto256;
	(**(PrefHandle33)new_data_handle).iteminfo = iteminfo;
	(**(PrefHandle33)new_data_handle).autoweapswitch = autoweapswitch;
	(**(PrefHandle33)new_data_handle).nomusic = nomusic;
	(**(PrefHandle33)new_data_handle).usenpc = usenpc;
	(**(PrefHandle33)new_data_handle).castonfriends = castonfriends;
	(**(PrefHandle33)new_data_handle).allowfumble = allowfumble;
	(**(PrefHandle33)new_data_handle).allowunique = allowunique;
	(**(PrefHandle33)new_data_handle).defaultfont = defaultfont;
	(**(PrefHandle33)new_data_handle).serial = serial;
	(**(PrefHandle33)new_data_handle).autonote = autonote;
	(**(PrefHandle33)new_data_handle).blank1 = blank1;
	(**(PrefHandle33)new_data_handle).blank2 = (char)currentscenario;
	(**(PrefHandle33)new_data_handle).blank3 = 0;
	(**(PrefHandle33)new_data_handle).blank4 = 0;
	(**(PrefHandle33)new_data_handle).blank5 = 0;
	(**(PrefHandle33)new_data_handle).blank6 = 0;
	(**(PrefHandle33)new_data_handle).blank7 = 0;
	(**(PrefHandle33)new_data_handle).blank8 = 0;
	(**(PrefHandle33)new_data_handle).blank9 = 0;
	(**(PrefHandle33)new_data_handle).blank10 = 0;

	showserial = serial;
	BitSet(&showserial, 6);

	source_str = Name_String;
	byte_count = Name_String[0] + 1;
	BlockMove(source_str, (**(PrefHandle33)new_data_handle).name_str, byte_count);

	old_data_handle = Get1Resource('PRFN', PREF_RES_ID);
	GetResInfo(old_data_handle, &res_ID, &res_type, res_name);
	res_attributes = GetResAttrs(old_data_handle);
	RmveResource(old_data_handle);

	AddResource(new_data_handle, res_type, res_ID, res_name);
	WriteResource(new_data_handle);
	HUnlock(new_data_handle);
	ReleaseResource(new_data_handle);

	CloseResFile(pref_ref_num);
	UseResFile(oldresfile);
}

/************************* getpref (CODE 14 + 0x38C0, 668B) ******************************/
void getpref(void)
{
	short pref_ref_num;
	Handle data_handle;
	PrefRecord33 *prefs;
	StringPtr source_str;
	Size byte_count;
	short oldresfile;

	oldresfile = CurResFile();
	pref_ref_num = openpref(0);
	UseResFile(pref_ref_num);

	data_handle = Get1Resource('PRFN', PREF_RES_ID);
	prefs = *(PrefHandle33)data_handle;

	delayspeed = prefs->delayspeed;
	oldspeed = prefs->oldspeed;
	oldvolume = prefs->oldvolume;
	volume = prefs->volume;
	defaultspell = prefs->defaultspell;
	showcast = prefs->showcast;
	usehashmarks = prefs->usehashmarks;
	numchannel33 = prefs->numchannel;
	lastgame = prefs->lastgame;
	horseicon = prefs->horseicon;
	dropitemprotection = prefs->dropitemprotection;
	forgettreasure = prefs->forgettreasure;
	fasttrade = prefs->fasttrade;
	autocash = prefs->autocash;
	autojoin = prefs->autojoin;
	autoid = prefs->autoid;
	usedefaultfont = prefs->usedefaultfont;
	colormenus = prefs->colormenus;
	showcaste = prefs->showcaste;
	reducesound33 = prefs->reducesound;
	showdescript = prefs->showdescript;
	quickshow = prefs->quickshow;
	hidedesktop = prefs->hidedesktop;
	manualbandage = prefs->manualbandage;
	showbleedmessage = prefs->showbleedmessage;
	shownextroundmessage = prefs->shownextroundmessage;
	auto256 = prefs->auto256;
	iteminfo = prefs->iteminfo;
	autoweapswitch = prefs->autoweapswitch;
	nomusic = prefs->nomusic;
	usenpc = prefs->usenpc;
	castonfriends = prefs->castonfriends;
	allowfumble = prefs->allowfumble;
	allowunique = prefs->allowunique;
	defaultfont = prefs->defaultfont;
	serial = prefs->serial;

	source_str = prefs->name_str;
	byte_count = prefs->name_str[0] + 1;
	BlockMove(source_str, Name_String, byte_count);

	autonote = prefs->autonote;
	blank1 = prefs->blank1;
	blank2 = prefs->blank2;
	blank3 = prefs->blank3;
	blank4 = prefs->blank4;
	blank5 = prefs->blank5;
	blank6 = prefs->blank6;
	blank7 = prefs->blank7;
	blank8 = prefs->blank8;
	blank9 = prefs->blank9;
	blank10 = prefs->blank10;

	if (!serial || BitTst(&serial, 8)) {
		serial = Rand(21987);
		serial *= Rand(666);
		serial += Rand(32000);
		appnum = serial;
		BitSet(&serial, 6);
		BitSet(&serial, 8);
		serial = appnum;

		getappname();
		if ((gfp = fopen((char *)tempstr, "r+b")) != NULL) {
			fwrite(&appnum, sizeof(appnum), 1, gfp);
			fclose(gfp);
		}
	}

	showserial = serial;
	BitSet(&showserial, 6);

	CloseResFile(pref_ref_num);
	UseResFile(oldresfile);
}
