/*
 * Realmz 3.3 - CODE 11 Part B (0xA00B255A..0xA00B2F99, 14 functions).
 * Shop gold/text helpers, party redraw/selection, viewport centering,
 * saving throws, attribute checks, targeting line, quit cleanup, and scenario open.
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
} Monster33;

extern pascal void stub_NumToString(long theNum, Str255 theString);
#define NumToString stub_NumToString
extern unsigned char *stub_CtoPstr(char *s);
#define CtoPstr stub_CtoPstr
extern pascal void stub_SetSoundVol(short level);
#define SetSoundVol stub_SetSoundVol
pascal OSErr SetDepth33(GDHandle gd, short depth, short whichFlags, short flags)
	= {0x203C, 0x000A, 0x0013, 0xAAA2};
#define SetDepth SetDepth33
pascal void DisposeGWorld33(Ptr offscreenGWorld)
	= {0x203C, 0x0004, 0x0004, 0xAB1D};
#define DisposeGWorld DisposeGWorld33

extern Monster33 mon33[];
extern short inspell_33;
extern PixPatHandle greypat;
extern PixPatHandle whitepat;
extern RGBColor shopcolor;
extern char partyflag;
extern char partyflag_2;
extern char monpos_flag;
extern char drawline_flag;
extern char linex, liney;
extern char spell_e18, spell_e1b, spell_e1c, caster_d58;
extern short save_bonus_flag;
extern char currentDepth;
extern char back_saved;
extern char flag_e700;
extern char music_active, music_disabled, fastquit, no_gamma;
extern short origvol, gScenRes;
extern BitMap **gbuff1;
extern BitMap linebm;
extern Rect backrect, liner1, liner2;
extern GDHandle gMainDevice;
extern Ptr gw1, gw2, gw3, gw4, gw5;
extern char basepath[64];

extern void string(short val);
extern void helper_44a(void);
extern void updatechar(short who, short mode);
extern void updatecharshort(short who, short mode);
extern void warn(short id);
extern short inview(short coord, short a, short b);
extern void centermap(short x, short y);
extern short Rand(short max);
extern void delay(short ticks);
extern void sound(short id);
extern void savechar(short who);
extern short checkdemo(void);
extern void DialogStr(short item, char *s);
extern void stub_118_seg09(void);
extern void stub_264_seg14(void);
extern void stub_310_seg16(void);
extern void stub_316_seg16(void);
extern void stub_314_seg16(void);
extern void stub_311_seg16(void);
extern void stub_304_seg16(short a, short b);
extern short ansi_gama_setup(void);
extern void ansi_gama_dispose(void);

void showgold(void);
void cleargoldboxes(short mode);
void clearshoptext(short side);
void drawparty();
void updatepartyselect(void);
void centeronwho();
short checksave(short kind, short who);
short checkstat(short stat, short who);
short drawline(void);
void quitgame(void);
void makepath(char *sub);
short saveback(void);
short restoreback(void);
short openscenario();

/****************************** showgold (CODE 11 + 0x255A, 220B) ****************************/
/* Changed in 3.3: uses BackPixPat + EraseRect instead of DrawString spaces */
void showgold(void)
{
	Rect r;

	SetPort(gshop);
	TextSize(16);
	TextMode(1);
	TextFace(0);
	BackPixPat(greypat);
	RGBForeColor(&shopcolor);
	r.left = 460;
	r.right = r.left + 45;
	if (moneypool[0] < 1) moneypool[0] = 0;
	if (moneypool[1] < 1) moneypool[1] = 0;
	if (moneypool[2] < 1) moneypool[2] = 0;
	r.top = 395;
	r.bottom = r.top + 15;
	EraseRect(&r);
	MoveTo(462, 405);
	string(characterl.money[0]);
	r.top = 414;
	r.bottom = r.top + 15;
	EraseRect(&r);
	MoveTo(462, 426);
	NumToString(moneypool[0], tempstr);
	DrawString(tempstr);
	BackPixPat(whitepat);
	BackColor(whiteColor);
}

/****************************** cleargoldboxes (CODE 11 + 0x2636, 122B) **********************/
/* Added in 3.3: erases gold/gems/jewelry numeric boxes in shop using greypat */
void cleargoldboxes(short mode)
{
	Rect r;

	TextFace(0);
	BackPixPat(greypat);
	r.top = 414;
	r.bottom = r.top + 15;
	r.left = 106;
	r.right = r.left + 45;
	if (mode)
	{
		EraseRect(&r);
		OffsetRect(&r, 0, 52);
		EraseRect(&r);
		OffsetRect(&r, 0, 52);
		EraseRect(&r);
	}
	else
	{
		OffsetRect(&r, 0, 104);
		EraseRect(&r);
	}
	BackPixPat(whitepat);
}

/****************************** clearshoptext (CODE 11 + 0x26B0, 108B) ***********************/
/* Added in 3.3: erases left (0) or right (1) status text strip in shop and positions pen */
void clearshoptext(short side)
{
	Rect r;

	TextFace(0);
	BackPixPat(greypat);
	r.top = 437;
	r.bottom = r.top + 18;
	if (!side)
	{
		r.left = 68;
		r.right = r.left + 183;
		EraseRect(&r);
		MoveTo(71, 449);
	}
	else
	{
		r.left = 420;
		r.right = r.left + 183;
		EraseRect(&r);
		MoveTo(423, 449);
	}
}

/****************************** drawparty (CODE 11 + 0x271C, 72B) ****************************/
/* Redraws all active party members (0..charnum) in the right-hand roster panel */
void drawparty(mode)
char mode;
{
	short m;

	partyflag = 0;
	helper_44a();
	for (t = 0, m = mode; t <= charnum; t++) updatechar(t, m);
}

/****************************** updatepartyselect (CODE 11 + 0x2764, 104B) *******************/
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

/****************************** centeronwho (CODE 11 + 0x27CC, 222B) *************************/
/* Centers the 9x9 combat viewport on party member (<10) or monster (>=10) if near edge */
void centeronwho(who)
char who;
{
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

/****************************** checksave (CODE 11 + 0x28AA, 274B) ***************************/
/* Changed in 3.3: gates on inspell, adds +50 save bonus for kind==0 when save_bonus_flag set */
short checksave(short kind, short who)
{
	short avg = 0;
	short mod = 0;
	short roll;

	roll = Rand(100);
	if (inspell_33)
	{
		if (spell_e1c > 1) return 0;
		mod = caster_d58 * spell_e1b + spell_e18;
	}
	if (who < 9)
	{
		if (kind == 0 && save_bonus_flag) mod += 50;
		if (c[who].save[kind] + mod >= roll) return 1;
	}
	else if (kind == 7)
	{
		char *p;
		kind = 0;
		p = mon33[who - 10].save;
		for (; kind < 6; kind++) avg += p[kind];
		avg /= 6;
		if (avg + mod >= roll) return 1;
	}
	else
	{
		if ((mon33[who - 10].save[kind] + mod >= roll) || (mon33[who - 10].immune[kind])) return 1;
		if (mon33[who - 10].undead_flag && (kind == 5 || kind == 4 || kind == 0)) return 1;
	}
	return 0;
}

/****************************** checkstat (CODE 11 + 0x29BC, 240B) ***************************/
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

/****************************** drawline (CODE 11 + 0x2AAC, 158B) ****************************/
/* Changed in 3.3: also skips drawing if drawline_flag == 0 */
short drawline(void)
{
	if (monpos_flag == 5 || !drawline_flag) return 0;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(linex * 32 + 16, liney * 32 + 16);
	CopyBits(&linebm, &look->portBits, &liner1, &liner2, 2, 0L);
}

/****************************** quitgame (CODE 11 + 0x2B4A, 442B) ****************************/
/* Changed in 3.3: disposes 5 GWorlds, stops music, gamma cleanup, ExitToShell */
void quitgame(void)
{
	WindowPtr w;

	DisposeGWorld(gw1);
	DisposeGWorld(gw2);
	DisposeGWorld(gw3);
	DisposeGWorld(gw4);
	DisposeGWorld(gw5);
	stub_264_seg14();
	if (music_active == 1 && !music_disabled)
	{
		stub_310_seg16();
		stub_316_seg16();
		stub_314_seg16();
		stub_311_seg16();
	}
	sound(26260);
	if (!fastquit) delay(90);
	if (charnum > -1)
	{
		for (t = 0; t <= charnum; t++) savechar(t);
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
	temp = origvol;
	SetSoundVol(temp);
	FlushEvents(everyEvent, 0);
	SetDepth(gMainDevice, currentDepth, 4, 8);
	for (t = 0; t < 60; t++)
	{
		if (FrontWindow()) DisposeWindow(FrontWindow());
	}
	if (!no_gamma) stub_304_seg16(2, 1);
	if (ansi_gama_setup()) ansi_gama_dispose();
	ExitToShell();
}

/****************************** makepath (CODE 11 + 0x2D04, 38B) *****************************/
/* Concatenates basepath + sub into global filename[] */
void makepath(char *sub)
{
	strcpy(filename, basepath);
	strcat(filename, sub);
}

/****************************** saveback (CODE 11 + 0x2D2A, 118B) ****************************/
/* Changed in 3.3: marks back_saved = 1 */
short saveback(void)
{
	Rect r;

	if (!look) return 0;
	r = backrect;
	r.right += 320;
	r.left += 320;
	back_saved = 1;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&look->portBits, *gbuff1, &r, &backrect, 0, 0L);
	RGBBackColor(&greycolor);
}

/****************************** restoreback (CODE 11 + 0x2DA0, 144B) *************************/
/* Changed in 3.3: lazily initializes saved backdrop via drawparty(0) + saveback() if !back_saved */
short restoreback(void)
{
	Rect r;

	if (!look) return 0;
	if (!back_saved)
	{
		partyflag_2 = back_saved = 1;
		drawparty(0);
		saveback();
	}
	r = backrect;
	r.right += 320;
	r.left += 320;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(*gbuff1, &look->portBits, &backrect, &r, 0, 0L);
	RGBBackColor(&greycolor);
}

/****************************** openscenario (CODE 11 + 0x2E30, 362B) ************************/
/* Changed in 3.3: checks currentscenario > 5 in demo mode instead of Data D bit 8 */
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
		stub_118_seg09();
		return 0;
	}
	if (!checkdemo() && currentscenario > 5)
	{
		if (mode) warn(65);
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
		if (gScenRes > 0)
		{
			CloseResFile(gScenRes);
			gScenRes = -1;
		}
		CtoPstr(respath);
		gScenRes = OpenResFile((StringPtr)respath);
		return 1;
	}
	else
	{
		if (mode) warn(61);
		return 0;
	}
}
