/* Realmz 3.3 -- makepath.c */

/****************************** makepath (CODE 11 + 0x2D04, 38B) *****************************/
/* Concatenates basepath + sub into global filename[] */
void makepath(char *sub)
{
	strcpy(filename, basepath);
	strcat(filename, sub);
}
