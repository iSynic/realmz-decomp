/* Realmz 3.3 -- showtargets_seg10.c */

/****************************** showtargets_10 (CODE 10 + 0x146C, 442B) ****************************/
#ifdef REALMZ_UNIFIED_BUILD
short showtargets_10(where)
#else
#ifdef REALMZ_UNIFIED_BUILD
void showtargets(where)
#else
void showtargets_10(where)
#endif
#endif
char where;
{
	if (spellinfo[23] > 1)
#ifdef REALMZ_UNIFIED_BUILD
		return 0;
#else
		return;
#endif
	if (!targetnum)
#ifdef REALMZ_UNIFIED_BUILD
		return 0;
#else
		return;
#endif
	SetPort(look);

	for (t = 0; t < targetnum; t++) {
		if (target[t][1] == 1) {
			icon.top = 32 * pos[target[t][0]][1];
			icon.left = 32 * pos[target[t][0]][0];
		} else if (target[t][1] == 2) {
			icon.top = 32 * monpos[target[t][0] - 10][1];
			icon.left = 32 * monpos[target[t][0] - 10][0];
			size = monster[target[t][0] - 10].size;
			if ((size == 1) || (size == 3))
				icon.top -= 16;
			if (size > 1)
				icon.left -= 16;
		} else if (target[t][0] != -1) {
			icon.top = 32 * (target[t][1] - fieldy);
			icon.left = 32 * (target[t][0] - fieldx);
			size = monpick.size;
			if ((size == 1) || (size == 3))
				icon.top -= 16;
			if (size > 1)
				icon.left -= 16;
		}
		icon.bottom = icon.top + 32;
		icon.right = icon.left + 32;
		fastplot(5, icon, 36, where, 1);
	}
}

#ifdef REALMZ_UNIFIED_BUILD
void showtargets(char where)
{
	showtargets_10(where);
}
#endif
