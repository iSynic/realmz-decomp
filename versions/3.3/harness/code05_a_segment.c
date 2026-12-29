/*
 * Realmz 3.3 -- CODE 5 Unit A (0xA0050004..0xA00517C4, 3 functions).
 *
 * Tactical combat map expansion (combatmap), movement/stamina HUD refresh (combatupdate),
 * and full combatant info panel refresh (combatupdate2).
 */

#include "realmz_globals.h"

extern pascal void stub_GetIndString(Str255 theString, short strListID, short index);
#define GetIndString stub_GetIndString
extern unsigned char *stub_CtoPstr(char *s);
extern char *stub_PtoCstr(unsigned char *s);
#define CtoPstr stub_CtoPstr
#define PtoCstr stub_PtoCstr

/* 210-byte (0xD2) 3.3 monster record */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	unsigned char movementmax; /* +0x04 */
	char pad0_5[3];        /* +0x05 ac */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char pad1;             /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[10];      /* +0x0C .. +0x15 */
	char attacks[6][4];    /* +0x16 .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short spellpoints;     /* +0x64 .. +0x65 */
	short pad66;           /* +0x66 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char pad4_a;           /* +0x75 */
	char pad4_b;           /* +0x76 */
	char pad4_c;           /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char pad6_a5[3];       /* +0xA5 .. +0xA7 */
	short spellpointsmax;  /* +0xA8 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 */
} MonsterRecord33;

extern MonsterRecord33 monster33[];
#define monster monster33

/* In CharRecord, pad6a2 at +0xF6 has toggle byte at +0xF6 */
#define CHAR_TOGGLE(idx) (*(char *)&c[idx].pad6a2)

extern short mapshiftx, mapshifty;
extern short lastshown;
extern short inspell33, reply33;
#define inspell inspell33
#define reply reply33
extern char infocombat, land_tileset;
extern unsigned char land_min_wall, land_max_wall;
extern unsigned char land_base_lo, land_base_hi, land_rubble_lo, land_rubble_hi;
extern unsigned char land_tree_lo, land_tree_hi, land_spec_lo, land_spec_hi;
extern unsigned char land_pair[8][2];
extern char land_chance[8];
extern char land_tree_chance, land_tree_delta;
extern long floorx, floory;
extern char q33[110];
#define q q33
extern short tile_road[1][3][3];
extern short tile_base[1][3][3];
extern short tile_spec1[1][3][3];
extern short tile_spec2[1][3][3];
extern short tile_spec3[1][3][3];
extern short tile_custom4[1][3][3];
extern short tempfield[1][90];
extern Rect buttons, infosmall, info;
extern ControlHandle melee, combatitem;
extern char gotword[256];

extern short Rand(short max);
extern short twixt(short val, short lo, short hi);
extern short randrange(short lo, short hi);
extern void string(short val);
extern void pict(short id, Rect r);
extern void number(void);
extern void flashrange(short which, short who);
extern short cansee(short fx, short fy, short tx, short ty);
extern void upbutton(short mode);
extern void loaditem(short id);
extern short getselection(short tid);

void combatupdate(short body);

#include "combatmap.c"
#include "combatupdate-2.c"
