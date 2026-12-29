/* Realmz 2.0.4 -- makepath.c */

/****************************** makepath (CODE 12 + 0x238C, 38B) *****************************/
/* Concatenates basepath + sub into global filename[] */
#ifdef REALMZ_UNIFIED_BUILD
void makepath(sub)
char *sub;
#else
void makepath(char *sub)
#endif
{
	strcpy(filename, basepath);
	strcat(filename, sub);
}
