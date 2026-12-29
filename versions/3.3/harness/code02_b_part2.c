/*
 * Realmz 3.3 -- CODE 2b part 2 (0xA0026AC0..0xA002770D).
 *
 * Added in 3.3: checkpirate, checkpiratename, registergame.
 */

#include "realmz_globals.h"
#include <ctype.h>

extern pascal void stub_NumToString(long theNum, Str255 theString);
extern pascal void stub_StringToNum(Str255 theString, long *theNum);
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define NumToString stub_NumToString
#define StringToNum stub_StringToNum
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

extern long reg_serial_33, reg_check_33, reg_num_33;
extern long scen_key1_33, scen_key2_33;
extern short scen_num_33;
extern char reg_flag_33, reg_status_33;
extern char gotword_33[40], regname_33[40];
extern char filename_33[256];
extern FILE *fp_global_33;
extern MenuHandle gScenMenu_33;
extern Rect splash_rect_33;
extern WindowPtr splash_win_33;

extern short Rand(short max);
extern void save_prefs_a(void);
extern short save_prefs_b(short mode);
extern void scratch2(short code);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void getword(void);
extern void makepath(char *name);
extern void warn(short id);
extern void save_game_prompt(void);
extern void redraw_splash(short mode);

void checkpirate(long serial);
void checkpiratename(void);
short registergame(short mode);

#include "checkpirate.c"
#include "checkpiratename.c"
#include "registergame.c"
