/* Realmz 3.3 -- selectmusic.c */

/****************************** selectmusic (CODE 12 + 0x2A10, 94B) **************************/
/* Added in 3.3: chooses ambient music track based on dungeon/land type */
void selectmusic(void)
{
	if (!incombat_flag)
	{
		if (indung)
			music(-2, 2);
		else
		{
			switch (landtype33)
			{
				case 0: music(-2, 1); break;
				case 3: music(-2, 4); break;
				case 4: music(-2, 3); break;
			}
		}
	}
}
