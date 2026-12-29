/*
 * Canary byte-match verification functions for Realmz 1.2.2.
 *
 * Compiled headlessly with THINK C 5.0.1 (Ref/THINKC/Think C/THINK C 5.0.rsrc)
 * under the verified Realmz 1.2.2 compiler profile:
 *   - Generate 68020 instructions ON  (CNFG[11] |= 0x02)
 *   - Far DATA ON                     (KIND[2]  |= 0x80, CNFG[13] |= 0x01)
 *   - Macsbug Names OFF               (CNFG[12] &= ~0x80)
 *   - Honor 'register' first ON       (CNFG[12] |= 0x10)
 *   - Use Global Optimizer ON         (CNFG[13] |= 0x80)
 *   - 68881 OFF (SANE _FP68K), Far CODE OFF, Separate STRS OFF, 2-byte int
 *
 * Matched Realmz 1.2.2 targets (ALL 100.00% EXACT MATCH):
 *   - CODE 01 loader : CODE 01 + 0x0010 (1198 bytes) -> 1198 / 1198 bytes (100.00%)
 *   - getselection() : CODE 05 + 0x2E96 (28 bytes)   -> 24 / 24 non-CREL bytes (100.00%)
 *   - delay()        : CODE 04 + 0x5B04 (48 bytes)   -> 44 / 44 non-CREL bytes (100.00%)
 *   - Rand()         : CODE 09 + 0x14A6 (56 bytes)   -> 56 / 56 bytes (100.00%)
 */

extern short tempselection;
extern short delayspeed;

short getselection(short tempid)
{
	tempselection = (tempid / 200) * 200;
	return(tempselection);
}

void delay(short timedelay)
{
	long oldtick, newtick;

	if (!timedelay) timedelay = delayspeed;
	oldtick = TickCount();
	for (;;) if (TickCount() - oldtick > timedelay) return;
}

short Rand(register short range)
{
	long rawResult;

	rawResult = Random();
	if (rawResult < 0) rawResult *= -1;
	return(1 + (rawResult * range) / 32768);
}

void main(void)
{
	delay(Rand(getselection(450)));
}
