/* Realmz 1.2.2 -- loaditem.c */
/****************************** loaditem (CODE 06 + 0x170C, 120B) ****************************/
/* Load 100-byte ItemRecord `id` from scenario Data I1 into global `item`. */
void loaditem(short id)
{
	FILE *fp;

	id = abs(id);
	getfilename("Data I1");
	if ((fp = fopen(filename, "rb")) == NULL) scratch();
	fseek(fp, id * (long)sizeof(item), SEEK_SET);
	if (!fread(&item, sizeof(item), 1, fp)) scratch();
	fclose(fp);
}
