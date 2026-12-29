/* Realmz 1.2.2 -- threed.c */
/****************************** updatewalls (CODE 10 + 0x460A, 352B) ****************************/
/* Renders the 20x20 2D dungeon wall grid into gbuff2 and blits to look window */
#ifdef REALMZ_UNIFIED_BUILD
void updatewalls(x, y)
long x, y;
#else
void updatewalls(long x, long y)
#endif
{
	long t, tt;

	SetPort(look);
	CopyBits(*gthePixels, *gbuff2, &tiny[15], &backrect, 0, 0L);

	box.top = -16;
	box.bottom = 0;

	for (t = y; t < y + 20; t++) {
		box.top += 16;
		box.bottom += 16;
		box.left = -16;
		box.right = 0;
		for (tt = x; tt < x + 20; tt++) {
			box.left += 16;
			box.right += 16;
			if ((t > -1) && (t < 90) && (tt > -1) && (tt < 90))
				plotwall(field[t][tt]);
		}
	}

	if (!editon) {
		box.top = box.left = 160;
		box.right = box.bottom = 176;
		CopyBits(*gthePixels, *gbuff2, &tiny[head + 15], &box, 36, 0L);
	}

	CopyBits(*gbuff2, &thePort->portBits, &backrect, &backrect, 0, 0L);
	xy(0);
}

/****************************** plotwall (CODE 10 + 0x476A, 120B) ****************************/
/* Composites bit-flagged wall/door tiles from gthePixels onto gbuff2 at box */
void plotwall(short id)
{
	register char t;
	char stop = 7;

	if (!editon) {
		if (BitTst(&id, 8)) return;
	} else {
		stop += 5;
	}

	for (t = 0; t < stop; t++) {
		if (BitTst(&id, 15 - t))
			CopyBits(*gthePixels, *gbuff2, &tiny[t], &box, 36, 0L);
	}
}
