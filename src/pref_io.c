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

/************************* openpref (CODE 14 + 0x3D22, 214B) *****************************/
/* Updated in 5.1.5: removed legacy C&N Prefs / Finder File Tags modes; handles modes 0 and 6 */
short openpref(short mode)
{
	Str255 pref_file_name;
	short vol_ref;
	rmz_s32 dir_ID;
	FSSpec pref_FSSpec;
	short file_ref_num = -1;

	GetIndString(pref_file_name, 6002, 3);
	FindFolder(kOnSystemDisk, kPreferencesFolderType, kDontCreateFolder, &vol_ref, &dir_ID);

	if (!mode) {
		FSMakeFSSpec(vol_ref, dir_ID, pref_file_name, &pref_FSSpec);
		file_ref_num = FSpOpenResFile(&pref_FSSpec, fsCurPerm);
	} else if (mode == 3) {
		FSMakeFSSpec(vol_ref, dir_ID, pref_file_name, &pref_FSSpec);
	} else if (mode == 6) {
		FSMakeFSSpec(vol_ref, dir_ID, pref_file_name, &pref_FSSpec);
		FSpDelete(&pref_FSSpec);
		return 0;
	}

	/* Added in 6.1.2: mode 10 deletes legacy "Realmz Preferences" file */
	if (mode == 10) {
		FSMakeFSSpec(vol_ref, dir_ID, (StringPtr)"\pRealmz Preferences", &pref_FSSpec);
		FSpDelete(&pref_FSSpec);
	} else {
		if ((file_ref_num == -1) && ((!mode) || (mode == 3)))
			file_ref_num = createpref(pref_FSSpec, mode);

		if (mode) return 0;
	}
	return file_ref_num;
}
