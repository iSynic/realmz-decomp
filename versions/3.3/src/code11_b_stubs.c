/*
 * Cross-segment stubs, globals, and entry point compiled into CODE 3 (alongside ANSI)
 * for Realmz 3.3 CODE 11 Part B (0xA00B255A..0xA00B2F99, 14 functions).
 */

#include "realmz_globals.h"

typedef struct {
	char pad0[0x15];
	char undead_flag;
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2[0xD2 - 0x3A];
} Monster33;

Monster33 mon33[2];
short inspell_33;
PixPatHandle greypat;
PixPatHandle whitepat;
RGBColor shopcolor;
RGBColor greycolor;
char partyflag;
char partyflag_2;
char monpos_flag;
char drawline_flag;
char linex, liney;
char spell_e18, spell_e1b, spell_e1c, caster_d58;
short save_bonus_flag;
char currentDepth;
char back_saved;
char flag_e700;
char music_active, music_disabled, fastquit, no_gamma;
short origvol, gScenRes;
short currentscenario;
short t, temp;
char charnum, charup;
char select[10];
char monpos[40][2];
char pos[10][2];
long moneypool[3];
WindowPtr gshop, mainwin, look;
DialogPtr gCurrent, background;
BitMap **gbuff1;
BitMap linebm;
Rect backrect, liner1, liner2;
GDHandle gMainDevice;
Ptr gw1, gw2, gw3, gw4, gw5;
char basepath[64];
char filename[256];
char scenarioname[50];
Str255 tempstr;
CharRecord characterl;
CharRecord c[2];

pascal void stub_NumToString(long theNum, Str255 theString);
pascal void stub_NumToString(long theNum, Str255 theString) { (void)theNum; (void)theString; }
unsigned char *stub_CtoPstr(char *s);
unsigned char *stub_CtoPstr(char *s) { return (unsigned char *)s; }
pascal void stub_SetSoundVol(short level);
pascal void stub_SetSoundVol(short level) { (void)level; }

void string(short val);
void helper_44a(void);
void updatechar(short who, short mode);
void updatecharshort(short who, short mode);
void warn(short id);
short inview(short coord, short a, short b);
void centermap(short x, short y);
short Rand(short max);
void delay(short ticks);
void sound(short id);
void savechar(short who);
short checkdemo(void);
void DialogStr(short item, char *s);
void stub_118_seg09(void);
void stub_264_seg14(void);
void stub_310_seg16(void);
void stub_316_seg16(void);
void stub_314_seg16(void);
void stub_311_seg16(void);
void stub_304_seg16(short a, short b);
short ansi_gama_setup(void);
void ansi_gama_dispose(void);

void string(short val) { (void)val; }
void helper_44a(void) {}
void updatechar(short who, short mode) { (void)who; (void)mode; }
void updatecharshort(short who, short mode) { (void)who; (void)mode; }
void warn(short id) { (void)id; }
short inview(short coord, short a, short b) { (void)coord; (void)a; (void)b; return 0; }
void centermap(short x, short y) { (void)x; (void)y; }
short Rand(short max) { (void)max; return 0; }
void delay(short ticks) { (void)ticks; }
void sound(short id) { (void)id; }
void savechar(short who) { (void)who; }
short checkdemo(void) { return 1; }
void DialogStr(short item, char *s) { (void)item; (void)s; }
void stub_118_seg09(void) {}
void stub_264_seg14(void) {}
void stub_310_seg16(void) {}
void stub_316_seg16(void) {}
void stub_314_seg16(void) {}
void stub_311_seg16(void) {}
void stub_304_seg16(short a, short b) { (void)a; (void)b; }
short ansi_gama_setup(void) { return 0; }
void ansi_gama_dispose(void) {}

extern void showgold(void);
extern void cleargoldboxes(short mode);
extern void clearshoptext(short side);
extern void drawparty();
extern void updatepartyselect(void);
extern void centeronwho();
extern short checksave(short kind, short who);
extern short checkstat(short stat, short who);
extern short drawline(void);
extern void quitgame(void);
extern void makepath(char *sub);
extern short saveback(void);
extern short restoreback(void);
extern short openscenario();

void main(void)
{
	showgold();
	cleargoldboxes(0);
	clearshoptext(0);
	drawparty(0);
	updatepartyselect();
	centeronwho(0);
	checksave(0, 0);
	checkstat(0, 0);
	drawline();
	quitgame();
	makepath("");
	saveback();
	restoreback();
	openscenario("", 0);
}
