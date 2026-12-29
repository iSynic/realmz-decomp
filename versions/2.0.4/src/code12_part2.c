/*
 * Realmz 2.0.4 CODE 12 (part 2: 0x1A14..0x27D1) - Buffers, Party Helpers,
 * Saving Throws, Quit Cleanup, Scenario Loading, and Multi-Channel Sound.
 */

#include <string.h>
#include <Sound.h>
#include <Palettes.h>
#include "realmz_globals.h"

typedef struct {
	char pad0[0x15];
	char undead_flag;       /* +0x15 */
	char attacks[6][4];     /* +0x16 .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad2[0xD2 - 0x3A]; /* total 0xD2 = 210 */
} Monster204;

extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
extern pascal OSErr stub_HandToHand(Handle *theHndl);
#define HandToHand stub_HandToHand
pascal OSErr SetDepth204(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth204

extern Monster204 mon204[];
extern short incombat204;
extern char partyflag;
extern char monpos_flag;
extern char linex, liney;
extern char curchan, maxchan;
extern char spell_e18, spell_e1b, spell_e1c, caster_d58;
extern char currentDepth;
extern char flag_e700;
extern short soundvol, origvol, gScenRes;
extern PixMapHandle gbuff2pm, gbuff3pm;
extern BitMap **gbuff1;
extern BitMap linebm;
extern Rect backrect, liner1, liner2;
extern GDHandle gMainDevice;
extern CTabHandle gColorTable;
extern SndChannelPtr sndchan[8];
extern Handle sndhandle;
extern char basepath[64];
extern char quitbuf[16];

extern void helper_44a(void);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void warn(short id);
extern short inview(short coord, short a, short b);
extern void centermap(short x, short y);
extern short Rand(short max);
extern void delay(short ticks);
extern short checkdemo(void);
extern void savechar(short who, short mode);
extern void flashmessage(char *s, short x, short y, short a, short b);
extern void DialogStr(short item, char *s);
extern void stub_140_seg09(void);
extern void scratch(short id);

short allocbuffers(void);
void drawparty();
void updatepartyselect(void);
void centeronwho();
void memout(void);
short checksave(short kind, short who);
short checkstat(short stat, short who);
void initbuffers(void);
void drawline(void);
void quitgame(void);
void makepath(char *sub);
void saveback(void);
void restoreback(void);
short openscenario();
void quiet(short id);
void sound(short id);

/****************************** allocbuffers (CODE 12 + 0x1A14, 308B) ************************/
/* Allocates pixel storage for the 3 offscreen Color QuickDraw PixMaps (gthePixels, gbuff2/3) */
short allocbuffers(void)
{
	Rect r;
	long w, h, sz;
	short rb, err;
	Ptr p;

	r = (*gthePixels)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gthePixels)->pixelSize * ((w + 15) / 16)) * 2);
	p = NewPtrClear((long)rb * h);
	err = MemError();
	if (!err)
	{
		(*gthePixels)->rowBytes = rb | 0x8000;
		(*gthePixels)->baseAddr = p;
	}
	else
	{
		memout();
	}

	r = (*gbuff2pm)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gbuff2pm)->pixelSize * ((w + 15) / 16)) * 2);
	sz = (long)rb * h;
	p = NewPtrClear(sz);
	err = MemError();
	if (!err)
	{
		(*gbuff2pm)->rowBytes = rb | 0x8000;
		(*gbuff2pm)->baseAddr = p;
	}
	else
	{
		memout();
	}

	p = NewPtrClear(sz);
	err = MemError();
	if (!err)
	{
		(*gbuff3pm)->rowBytes = rb | 0x8000;
		(*gbuff3pm)->baseAddr = p;
	}
	else
	{
		memout();
	}
	return err;
}

/****************************** drawparty (CODE 12 + 0x1B48, 72B) ****************************/
/* Redraws all active party members (0..charnum) in the right-hand roster panel */
void drawparty(mode)
char mode;
{
	short m;

	partyflag = 0;
	helper_44a();
	for (t = 0, m = mode; t <= charnum; t++) updatechar(t, m);
}

/****************************** updatepartyselect (CODE 12 + 0x1B90, 104B) *******************/
/* Flushes dirty per-character select[] flags via fast partial updatecharshort() redraws */
void updatepartyselect(void)
{
	for (t = 0; t <= charnum; t++)
	{
		if (select[t])
		{
			if (select[t] > 0) updatecharshort(t, 0);
			else updatecharshort(t, 1);
			select[t] = 0;
		}
	}
}

/****************************** centeronwho (CODE 12 + 0x1BF8, 222B) *************************/
/* Centers the 9x9 combat viewport on party member (<10) or monster (>=10) if near edge */
void centeronwho(who)
char who;
{
	short unused;

	if (who > 9)
	{
		who -= 10;
		if (!inview(monpos[who][0], 1, 8) || !inview(monpos[who][1], 1, 8))
		{
			centermap(monpos[who][0], monpos[who][1]);
		}
	}
	else
	{
		if (!inview(pos[who][0], 1, 8) || !inview(pos[who][1], 1, 8))
		{
			centermap(pos[who][0], pos[who][1]);
		}
	}
}

/****************************** memout (CODE 12 + 0x1CD6, 50B) *******************************/
/* Fatal out-of-memory handler: shows warn(56), restores monitor depth, and exits */
void memout(void)
{
	warn(56);
	SetDepth(gMainDevice, currentDepth, 4, 8);
	exit(0);
}

/****************************** checksave (CODE 12 + 0x1D08, 258B) ***************************/
/* Rolls a d100 saving throw (kind 0..5, or 7 = average of all 6; undead immunity in 2.0.4) */
short checksave(short kind, short who)
{
	short avg = 0;
	short mod = 0;
	short roll;

	roll = Rand(100);
	if (incombat204)
	{
		if (spell_e1c > 1) return 0;
		mod = caster_d58 * spell_e1b + spell_e18;
	}
	if (who < 9)
	{
		if (c[who].save[kind] + mod >= roll) return 1;
	}
	else if (kind == 7)
	{
		char *p;
		kind = 0;
		p = mon204[who - 10].save;
		for (; kind < 6; kind++) avg += p[kind];
		avg /= 6;
		if (avg + mod >= roll) return 1;
	}
	else
	{
		if ((mon204[who - 10].save[kind] + mod >= roll) || (mon204[who - 10].immune[kind])) return 1;
		if (mon204[who - 10].undead_flag && (kind == 5 || kind == 4 || kind == 0)) return 1;
	}
	return 0;
}

/****************************** checkstat (CODE 12 + 0x1E0A, 240B) ***************************/
/* Rolls a d100 attribute check against 4x the character's effective stat (0..6) */
short checkstat(short stat, short who)
{
	short val;

	switch (stat)
	{
		case 0: val = c[who].st + c[who].magst; break;
		case 1: val = c[who].in; break;
		case 2: val = c[who].wi; break;
		case 3: val = c[who].de; break;
		case 4: val = c[who].co + c[who].magco; break;
		case 5: val = c[who].lu; break;
		case 6: val = c[who].ch + c[who].maglu; break;
	}
	val *= 4;
	if (Rand(100) < val) return 1;
	return 0;
}

/**************************** initbuffers (CODE 12 + 0x1EFA, 700B) ***************************/
/* Allocates and configures the 3 offscreen 8-bit Color QuickDraw PixMaps and color table */
void initbuffers(void)
{
	long unused;
	Rect r;
	register short err;

	r.top = 0;
	r.left = 0;
	r.right = 640;
	r.bottom = 320;
	gMainDevice = GetMainDevice();
	gthePixels = NewPixMap();
	gbuff2pm = NewPixMap();
	gbuff3pm = NewPixMap();
	(**gthePixels).bounds = r;
	(**gthePixels).pixelSize = 8;

	r.top = 0;
	r.left = 0;
	r.right = 320;
	r.bottom = 320;
	(**gbuff2pm).bounds = r;
	(**gbuff2pm).pixelSize = 8;
	(**gbuff3pm).bounds = r;
	(**gbuff3pm).pixelSize = 8;

	allocbuffers();

	gColorTable = (**(**gMainDevice).gdPMap).pmTable;
	err = HandToHand((Handle *)&gColorTable);
	if (err == noErr)
	{
		(**gColorTable).ctFlags = 0;
		for (err = 0; err <= (**gColorTable).ctSize; err++)
			(**gColorTable).ctTable[err].value = err;
		DisposHandle((Handle)(**gthePixels).pmTable);
		(**gthePixels).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff2pm).pmTable);
		(**gbuff2pm).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff3pm).pmTable);
		(**gbuff3pm).pmTable = gColorTable;
	}
	else
		memout();

	(**gthePixels).pixelType = 0;
	(**gthePixels).cmpCount = 1;
	(**gthePixels).cmpSize = 8;
	(**gthePixels).packType = 0;
	(**gthePixels).packSize = 0;
	(**gthePixels).planeBytes = 0;
	(**gthePixels).pmVersion = 0;

	(**gbuff2pm).pixelType = 0;
	(**gbuff2pm).cmpCount = 1;
	(**gbuff2pm).cmpSize = 8;
	(**gbuff2pm).packType = 0;
	(**gbuff2pm).packSize = 0;
	(**gbuff2pm).planeBytes = 0;
	(**gbuff2pm).pmVersion = 0;

	(**gbuff3pm).pixelType = 0;
	(**gbuff3pm).cmpCount = 1;
	(**gbuff3pm).cmpSize = 8;
	(**gbuff3pm).packType = 0;
	(**gbuff3pm).packSize = 0;
	(**gbuff3pm).planeBytes = 0;
	(**gbuff3pm).pmVersion = 0;

	HNoPurge((Handle)gthePixels);
	HNoPurge((Handle)gbuff2pm);
	HNoPurge((Handle)gbuff3pm);
	HLock((Handle)gthePixels);
	HLock((Handle)gbuff2pm);
	HLock((Handle)gbuff3pm);
}

/****************************** drawline (CODE 12 + 0x21B6, 146B) ****************************/
/* Draws a targeting line from active character to (linex, liney) and XOR-blits reticle */
void drawline(void)
{
	if (monpos_flag == 5) return;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(linex * 32 + 16, liney * 32 + 16);
	CopyBits(&linebm, &look->portBits, &liner1, &liner2, 2, 0L);
}

/****************************** quitgame (CODE 12 + 0x2248, 324B) ****************************/
/* Saves party characters, deletes Current temp files, restores sound/depth, closes windows */
void quitgame(void)
{
	WindowPtr w;

	flashmessage("Thank you for playing Realmz", 190, 200, -1, 26260);
	delay(120);
	if (charnum > -1)
	{
		for (t = 0; t <= charnum; t++) savechar(t, 0);
	}
	remove(":Current:CTD2");
	remove(":Current:CTD3");
	remove(":Current:CE");
	remove(":Current:CLD");
	remove(":Current:CE2");
	remove(":Current:CL");
	remove(":Current:DN");
	remove(":Current:WN");
	remove(":Current:CD");
	remove(":Current:CT");
	remove(":Current:CS");
	remove(":Current:Journal");
	temp = origvol;
	SetSoundVol(temp);
	delay(60);
	SetDepth(gMainDevice, currentDepth, 4, 8);
	for (t = 0; t < 20; t++)
	{
		w = 0L;
		w = FrontWindow();
		if (w) DisposeWindow(w);
	}
	exit(0);
}

/****************************** makepath (CODE 12 + 0x238C, 38B) *****************************/
/* Concatenates basepath + sub into global filename[] */
void makepath(char *sub)
{
	strcpy(filename, basepath);
	strcat(filename, sub);
}

/****************************** saveback (CODE 12 + 0x23B2, 106B) ****************************/
/* Snapshots the right-hand party panel of mainwin into offscreen buffer gbuff1 */
void saveback(void)
{
	Rect r;

	if (look)
	{
		r = backrect;
		r.right += 320;
		r.left += 320;
		SetPort(mainwin);
		ForeColor(blackColor);
		BackColor(whiteColor);
		CopyBits(&look->portBits, *gbuff1, &r, &backrect, 0, 0L);
		RGBBackColor(&greycolor);
	}
}

/****************************** restoreback (CODE 12 + 0x241C, 106B) *************************/
/* Blits the cached party panel backdrop from gbuff1 back onto mainwin */
void restoreback(void)
{
	Rect r;

	if (look)
	{
		r = backrect;
		r.right += 320;
		r.left += 320;
		SetPort(mainwin);
		ForeColor(blackColor);
		BackColor(whiteColor);
		CopyBits(*gbuff1, &look->portBits, &backrect, &r, 0, 0L);
		RGBBackColor(&greycolor);
	}
}

/****************************** openscenario (CODE 12 + 0x2486, 496B) ************************/
/* Checks demo/registration lock, sets scenarioname path, and opens :Scenarios:<name>:Scenario */
short openscenario(name, mode)
char *name;
char mode;
{
	FILE *fp = 0L;
	char path[80];
	char respath[80];

	if (!checkdemo() && !flag_e700)
	{
		if (FrontWindow() == background)
		{
			gCurrent = background;
			SetPort(background);
			BackColor(blackColor);
			DialogStr(2, "");
			DialogStr(3, "");
		}
		stub_140_seg09();
		return 0;
	}
	if ((fp = fopen(":Data Files:Data D", "rb")) == 0L)
		scratch(1);
	fread(&templong, 4, 1, fp);
	fclose(fp);
	if (mode && BitTst(&templong, 8))
	{
		warn(65);
		return 0;
	}
	strcpy(path, ":Scenarios:");
	strcat(path, name);
	strcpy(scenarioname, path);
	strcpy(respath, path);
	strcat(scenarioname, ":");
	strcat(path, ":");
	strcat(respath, ":Scenario");
	strcat(path, name);
	if ((fp = fopen(path, "rb")) != 0L)
	{
		fclose(fp);
		CloseResFile(gScenRes);
		CtoPstr(respath);
		gScenRes = OpenResFile((StringPtr)respath);
		strcpy(path, scenarioname);
		strcat(path, "Data D");
		if ((fp = fopen(path, "rb")) != 0L)
		{
			fclose(fp);
			if (currentscenario == 5)
				scratch(1);
		}
		return 1;
	}
	else
	{
		if (mode) warn(61);
		return 0;
	}
}

/****************************** quiet (CODE 12 + 0x2676, 74B) ********************************/
/* Immediately quiets and flushes a Sound Manager channel */
void quiet(short id)
{
	SndCommand cmd;
	short bug;

	if (maxchan > -1);
	cmd.cmd = quietCmd;
	cmd.param1 = 0;
	cmd.param2 = 0L;
	SndDoImmediate(sndchan[id], &cmd);
	cmd.cmd = flushCmd;
	SndDoImmediate(sndchan[id], &cmd);
}

/****************************** sound (CODE 12 + 0x26C0, 274B) *******************************/
/* Plays 'snd ' resource |id| round-robin across sndchan[] with retry on memory pressure */
void sound(short id)
{
	short retried = 0;

	if (!soundvol || maxchan < 0)
	{
		if (id < 0) delay(30);
		return;
	}
	curchan++;
	if (curchan > maxchan) curchan = 0;
	HUnlock(sndhandle);
	HPurge(sndhandle);
retry:
	sndhandle = 0L;
	sndhandle = GetResource('snd ', abs(id));
	if (sndhandle)
	{
		HLock(sndhandle);
		HNoPurge(sndhandle);
		quiet(curchan);
		if (id > 0) SndPlay(sndchan[curchan], sndhandle, TRUE);
		else SndPlay(sndchan[curchan], sndhandle, FALSE);
	}
	else if (!retried)
	{
		retried = 1;
		CompactMem(0);
		delay(10);
		goto retry;
	}
}
