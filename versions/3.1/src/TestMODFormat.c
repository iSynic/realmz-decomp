/* Realmz 3.3 -- TestMODFormat.c */

/* [85b] 0x5CD8 (968B) */
void TestMODFormat(OSType sig, short *numIns, long *patSize, short *numChn, Ptr modPtr)
{
	*numIns = 31;
	switch (sig) {
	case 'M.K.':
	case 'M!K!':
	case 'FLT4':
		*patSize = 0x400;
		*numChn = 4;
		break;
	case '5CHN':
		*patSize = 0x500;
		*numChn = 5;
		break;
	case '6CHN':
		*patSize = 0x600;
		*numChn = 6;
		break;
	case '7CHN':
		*patSize = 0x700;
		*numChn = 7;
		break;
	case '8CHN':
		*patSize = 0x800;
		*numChn = 8;
		break;
	case '9CHN':
		*patSize = 0x900;
		*numChn = 9;
		break;
	case '10CH':
		*patSize = 0xA00;
		*numChn = 10;
		break;
	case '11CH':
		*patSize = 0xB00;
		*numChn = 11;
		break;
	case '12CH':
		*patSize = 0xC00;
		*numChn = 12;
		break;
	case '13CH':
		*patSize = 0xD00;
		*numChn = 13;
		break;
	case '14CH':
		*patSize = 0xE00;
		*numChn = 14;
		break;
	case '15CH':
		*patSize = 0xF00;
		*numChn = 15;
		break;
	case '16CH':
		*patSize = 0x1000;
		*numChn = 16;
		break;
	case '17CH':
		*patSize = 0x1100;
		*numChn = 17;
		break;
	case '18CH':
		*patSize = 0x1200;
		*numChn = 18;
		break;
	case '19CH':
		*patSize = 0x1300;
		*numChn = 19;
		break;
	case '20CH':
		*patSize = 0x1400;
		*numChn = 20;
		break;
	case '21CH':
		*patSize = 0x1500;
		*numChn = 21;
		break;
	case '22CH':
		*patSize = 0x1600;
		*numChn = 22;
		break;
	case '23CH':
		*patSize = 0x1700;
		*numChn = 23;
		break;
	case '24CH':
		*patSize = 0x1800;
		*numChn = 24;
		break;
	case '25CH':
		*patSize = 0x1900;
		*numChn = 25;
		break;
	case '26CH':
		*patSize = 0x1A00;
		*numChn = 26;
		break;
	case '27CH':
		*patSize = 0x1B00;
		*numChn = 27;
		break;
	case '28CH':
		*patSize = 0x1C00;
		*numChn = 28;
		break;
	case '29CH':
		*patSize = 0x1D00;
		*numChn = 29;
		break;
	case '30CH':
		*patSize = 0x1E00;
		*numChn = 30;
		break;
	case '31CH':
		*patSize = 0x1F00;
		*numChn = 31;
		break;
	case '32CH':
		*patSize = 0x2000;
		*numChn = 32;
		break;
	default:
		{
			Boolean ok = true;
			long totalLen = 0;
			long i;
			MODSample *s;

			*patSize = 0x400;
			*numChn = 4;
			for (i = 0; i < 15; i++) {
				unsigned short len, lim;
				s = (MODSample *)(modPtr + 20 + i * 30);
				len = s->length;
				lim = len + 2;
				if (s->loopBeg > lim)
					ok = false;
				if (s->loopSize > lim)
					ok = false;
				if (s->vol > 64)
					ok = false;
				totalLen += len;
			}
			if (totalLen == 0)
				ok = false;
			if (ok)
				*numIns = 15;
			else
				*numIns = 0;
		}
		break;
	}
}
