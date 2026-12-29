/* Realmz 3.3 -- pref_seg14.c */

/************************* createpref (CODE 14 + 0x3A6E, 194B) ***************************/
short createpref(FSSpec pref_FSSpec, short mode)
{
	short file_ref_num;
	Handle app_handle;
	short res_ID;
	ResType res_type;
	Str255 res_name;
	short res_attributes;
	short oldresfile;

	oldresfile = CurResFile();
	UseResFile(Appl_Rsrc_Fork_Ref_Num);
	app_handle = Get1Resource('PRFN', PREF_RES_ID);

	GetResInfo(app_handle, &res_ID, &res_type, res_name);
	res_attributes = GetResAttrs(app_handle);
	DetachResource(app_handle);

	if (!mode) FSpCreateResFile(&pref_FSSpec, 'RLMZ', 'PREF', smSystemScript);
	else FSpCreateResFile(&pref_FSSpec, 'MACS', 'pref', smSystemScript);

	file_ref_num = FSpOpenResFile(&pref_FSSpec, fsCurPerm);
	UseResFile(file_ref_num);

	AddResource(app_handle, res_type, res_ID, res_name);
	SetResAttrs(app_handle, res_attributes);
	ChangedResource(app_handle);
	WriteResource(app_handle);
	ReleaseResource(app_handle);

	UseResFile(oldresfile);
	return file_ref_num;
}

/************************* openpref (CODE 14 + 0x3B30, 448B) *****************************/
short openpref(short mode)
{
	Str255 pref_file_name;
	short vol_ref;
	long dir_ID;
	FSSpec pref_FSSpec;
	short file_ref_num;
	short dummyrefnum = 0;

	GetIndString(pref_file_name, 129, 114);
	FindFolder(kOnSystemDisk, kPreferencesFolderType, kDontCreateFolder, &vol_ref, &dir_ID);

	if (!mode) {
		FSMakeFSSpec(vol_ref, dir_ID, pref_file_name, &pref_FSSpec);
		file_ref_num = FSpOpenResFile(&pref_FSSpec, fsCurPerm);
	} else if (mode == 1) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pC&N Prefs", &pref_FSSpec);
		FSpOpenDF(&pref_FSSpec, fsRdPerm, &dummyrefnum);
		FSClose(dummyrefnum);
	} else if (mode == 2) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pC&N Prefs", &pref_FSSpec);
		FSpDelete(&pref_FSSpec);
		return 0;
	} else if (mode == 3) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pFinder File Tags", &pref_FSSpec);
		file_ref_num = FSpOpenResFile(&pref_FSSpec, fsCurPerm);
	} else if (mode == 4) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pFinder File Tags", &pref_FSSpec);
		FSpOpenDF(&pref_FSSpec, fsRdPerm, &dummyrefnum);
		FSClose(dummyrefnum);
	} else if (mode == 5) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pFinder File Tags", &pref_FSSpec);
		FSpDelete(&pref_FSSpec);
		return 0;
	}

	if ((file_ref_num == -1) && ((!mode) || (mode == 3)))
		file_ref_num = createpref(pref_FSSpec, mode);

	if (mode) return dummyrefnum;
	return file_ref_num;
}
