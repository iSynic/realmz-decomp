/* Realmz 2.0.4 -- makepath.c */

/****************************** makepath (CODE 12 + 0x238C, 38B) *****************************/
/* Concatenates basepath + sub into global filename[] */
void makepath(char *sub)
{
	strcpy(filename, basepath);
	strcat(filename, sub);
}
