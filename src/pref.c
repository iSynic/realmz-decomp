/* Realmz 5.1.5 -- pref.c */

/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
 * First-launch ~33 ms (2-tick) CPU probe + screen-size check to auto-select
 * 640x480 + 22.05 kHz on slower 68k Macs vs 800x600 + 44.1 kHz on fast 68040 /
 * emulators when PRFN #128 blank3/blank4 are unset (0).
 */
#define FAST_MAC_ITER_THRESHOLD 1500L

static short profile_is_fast_mac(void)
{
#ifdef REALMZ_SDL_BUILD
	gProfileScore = 99999L;
	return 1;
#else
	rmz_s32 cpu;
	unsigned long t0, t1;
	register long iters;
	register short j;
	register unsigned long acc;
	volatile unsigned long sink;

	cpu = 0L;
	if (Gestalt('proc', &cpu) == noErr && cpu < 5L) {
		gProfileScore = 0L;
		return 0;
	}

	iters = 0L;
	acc = 0x12345678UL;
	t0 = TickCount();
	while ((t1 = TickCount()) == t0) ;
	t0 = t1;
	while ((unsigned long)(TickCount() - t0) < 2UL) {
		for (j = 0; j < 16; j++) {
			acc = (acc >> 3) + (acc ^ 0x5A5AUL);
			acc = (acc >> 3) + (acc ^ 0x3C3CUL);
			acc = (acc >> 3) + (acc ^ 0xA5A5UL);
			acc = (acc >> 3) + (acc ^ 0xC3C3UL);
		}
		iters++;
	}
	sink = acc;
	(void)sink;
	gProfileScore = iters;
	return (iters >= FAST_MAC_ITER_THRESHOLD) ? 1 : 0;
#endif
}
/* *** END CHANGES *** */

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
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Persist dual-viewport (blank3: 1=640x480, 2=800x600), music sample rate
	 * (blank4: 1=22.05 kHz, 2=44.1 kHz), and mono music (blank5: 1=Stereo,
	 * 2=Mono) in PRFN #128.
	 */
	(**(PrefHandle33)new_data_handle).blank3 = pref_screensize ? 2 : 1;
	(**(PrefHandle33)new_data_handle).blank4 = pref_hq_audio ? 2 : 1;
	(**(PrefHandle33)new_data_handle).blank5 = pref_mono_audio ? 2 : 1;
	/* *** END CHANGES *** */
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

	if (GetHandleSize(data_handle) >= (long)(sizeof(PrefRecord33) - 2)) {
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
	} else {
		autonote = 0;
		blank1 = 0;
		blank2 = 0;
		blank3 = 0;
		blank4 = blank5 = blank6 = blank7 = blank8 = blank9 = blank10 = 0;
	}
	/* *** CHANGED FROM ORIGINAL IMPLEMENTATION ***
	 * Load dual-viewport & audio rate prefs, running profile_is_fast_mac() once
	 * on first launch when blank3 or blank4 is unset (0).
	 */
	if (blank3 == 0 || blank4 == 0) {
		short fast_mac = profile_is_fast_mac();
		if (blank3 == 0)
			pref_screensize = (fast_mac && width >= 800 && depth >= 580) ? 1 : 0;
		else
			pref_screensize = (blank3 == 1) ? 0 : 1;
		if (blank4 == 0)
			pref_hq_audio = fast_mac ? 1 : 0;
		else
			pref_hq_audio = (blank4 == 2) ? 1 : 0;
	} else {
		pref_screensize = (blank3 == 1) ? 0 : 1;
		pref_hq_audio = (blank4 == 2) ? 1 : 0;
	}
	pref_mono_audio = (blank5 == 2) ? 1 : 0;
	screensize = pref_screensize;
	/* *** END CHANGES *** */

	if (!serial || !BitTst(&serial, 8)) {
		serial = Rand(21987);
		serial *= Rand(666);
		serial += Rand(32000);
		BitSet(&serial, 8);
		BitSet(&serial, 6);
		appnum = serial;
	}

	showserial = serial;
	BitSet(&showserial, 6);

	CloseResFile(pref_ref_num);
	UseResFile(oldresfile);
}
