/*
 * Shared Realmz 1.2.2 types, structs, and belowA5 globals.
 *
 * Every offset and struct stride here is verified against extracted/relocated/globals_below_a5.bin
 * and matched THINK C 5.0.1 codegen (docs/globals_map.json).
 */

#ifndef REALMZ_GLOBALS_H
#define REALMZ_GLOBALS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	short id;              /* +0x00 */
	char equip;            /* +0x02 */
	char ident;            /* +0x03 */
	short charge;          /* +0x04 */
} ItemSlot;

typedef struct {
	char castcaste;        /* +0x00 */
	char castlevel;        /* +0x01 */
	char castnum;          /* +0x02 */
	char powerlevel;       /* +0x03 */
} ScrollSlot;

/* 872-byte (0x368) Realmz 5.1.5 party character record (c[] @ 0x7FFFA7CC)
 * Keeps all 1.2.2/3.3/4.1.2 field names intact while widening condition/spec/caste/race/numitems/traiter
 * to short and adding 5.1.5 fields (iconset, spellcaste, agegroup, turn_pct, has_spec_spell,
 * 13 career-stat longs, quickspell[10][4], max_spells_round, spells_cast_round). */
typedef struct {
	long age;              /* +0x00 .. +0x03 */
	short tohit;           /* +0x04 .. +0x05 */
	char dodge;            /* +0x06 */
	char missile;          /* +0x07 */
	char pad0c;            /* +0x08 */
	char normattacks;      /* +0x09 */
	char pad1a;            /* +0x0A */
	char pad1b;            /* +0x0B */
	char target;           /* +0x0C */
	char weaponsound;      /* +0x0D */
	short traiter;         /* +0x0E */
	short numitems;        /* +0x10 */
	short iconset;         /* +0x12 (5.1.5) */
	short spellcaste;      /* +0x14 (5.1.5) */
	short agegroup;        /* +0x16 (5.1.5) */
	short turn_pct;        /* +0x18 (5.1.5) */
	char pad2_10;          /* +0x1A */
	char staminadice;      /* +0x1B */
	char attackbonus;      /* +0x1C */
	char magco;            /* +0x1D */
	char position;         /* +0x1E */
	char maglu;            /* +0x1F */
	char pad3_16;          /* +0x20 */
	char magst;            /* +0x21 */
	char pad3[2];          /* +0x22 .. +0x23 */
	char st;               /* +0x24 */
	char in;               /* +0x25 */
	char wi;               /* +0x26 */
	char de;               /* +0x27 */
	char co;               /* +0x28 */
	char lu;               /* +0x29 */
	char ch;               /* +0x2A */
	char movebonus;        /* +0x2B */
	char ac;               /* +0x2C */
	char magres;           /* +0x2D */
	char damage;           /* +0x2E */
	char pad3c_b;          /* +0x2F */
	char gender;           /* +0x30 */
	char level;            /* +0x31 */
	char pad3d;            /* +0x32 */
	char movementmax;      /* +0x33 */
	short race;            /* +0x34 */
	short caste;           /* +0x36 */
	char pad3b_odd;        /* +0x38 */
	char inbattle;         /* +0x39 */
	char pad3b[7];         /* +0x3A .. +0x40 */
	char toggle;           /* +0x41 */
	unsigned short load;   /* +0x42 */
	unsigned short loadmax;/* +0x44 */
	short stamina;         /* +0x46 */
	short staminamax;      /* +0x48 */
	short portrait;        /* +0x4A */
	short iconid;          /* +0x4C */
	short spellpoints;     /* +0x4E */
	short spellpointsmax;  /* +0x50 */
	short pad6a2;          /* +0x52 */
	long exp;              /* +0x54 .. +0x57 */
	char pad5_44[4];       /* +0x58 .. +0x5B */
	char name[30];         /* +0x5C .. +0x79 */
	unsigned short money[3]; /* +0x7A .. +0x7F */
	short condition[40];   /* +0x80 .. +0xCF */
	char spellbook[7][12]; /* +0xD0 .. +0x123 */
	char special[12];      /* +0x124 .. +0x12F */
	short nohands;         /* +0x130 .. +0x131 */
	short armor[20];       /* +0x132 .. +0x159 */
	short weaponnum;       /* +0x15A .. +0x15B */
	short missilenum;      /* +0x15C .. +0x15D */
	ItemSlot items[30];    /* +0x15E .. +0x211 */
	ScrollSlot scrollcase[5]; /* +0x212 .. +0x225 */
	char hasturned;        /* +0x226 */
	char f1ef;             /* +0x227 */
	char bleeding;         /* +0x228 */
	char f1f1;             /* +0x229 */
	short spec[14];        /* +0x22A .. +0x245 */
	char save[8];          /* +0x246 .. +0x24D */
	char has_spec_spell[3];/* +0x24E .. +0x250 */
	char pad_515_1;        /* +0x251 */
	short pad_515_align;   /* +0x252 .. +0x253 */
	long stat_damtaken;    /* +0x254 (5.1.5 career stats[0..12]) */
	long stat_damdealt;    /* +0x258 */
	long stat_hits;        /* +0x25C */
	long stat_timeshit;    /* +0x260 */
	long stat_misses;      /* +0x264 */
	long stat_dodges;      /* +0x268 */
	long stat_kills;       /* +0x26C */
	long stat_deaths;      /* +0x270 */
	long stat_unconscious; /* +0x274 */
	long stat_spellscast;  /* +0x278 */
	long stat_s10;         /* +0x27C */
	long stat_s11;         /* +0x280 */
	long stat_s12;         /* +0x284 */
	short quickspell_515[10][4]; /* +0x288 .. +0x2D7 */
	short max_spells_round;  /* +0x2D8 */
	short spells_cast_round; /* +0x2DA */
	char pad_515_tail[140];  /* +0x2DC .. +0x367 (total 0x368 = 872 B) */
} CharRecord;

#ifndef REALMZ_UNIFIED_BUILD
/* 170-byte (0xAA) monster record (monster[] @ 0x7FFEFeb4) */
typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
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
	short f62;             /* +0x62 .. +0x63 (iconid) */
	short pad64[2];        /* +0x64 .. +0x67 */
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
	char pad6[6];          /* +0xA4 .. +0xA9 (total 0xAA = 170) */
} MonsterRecord;
#endif

/* 340-byte (0x154) map metadata record (themap @ 0x7FFEEB28) */
typedef struct {
	short icon[10][3];     /* +0x00 */
	short startx;          /* +0x3C */
	short starty;          /* +0x3E */
	short level;           /* +0x40 */
	short pictid;          /* +0x42 */
	short iconsize;        /* +0x44 */
	short show;            /* +0x46 */
	short isdungeon;       /* +0x48 */
	short pad[5];          /* +0x4A */
	char note[256];        /* +0x54 */
} MapRecord;

/* 644-byte (0x284) random level metadata (randlevel @ 0x7FFEF88A) */
typedef struct {
	char pad[0x208];
	char landlook;         /* +0x208 */
	char tail_odd;         /* +0x209 */
	char tail[0x284 - 0x20A];
} RandLevelRecord;

/* 1,530-byte (0x5FA) CLUT fade step table (CODE 11) */
typedef struct {
	unsigned short r[255];
	unsigned short g[255];
	unsigned short b[255];
} FadeSteps;

#ifndef REALMZ_UNIFIED_BUILD
/* 18-byte (0x12) active spell field record (spellfield[20] @ 0x7FFEF722) */
typedef struct {
	char pad[10];          /* +0x00 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	short pad10;           /* +0x10 .. +0x11 */
} SpellField;
#endif

/* 100-byte (0x64) item record (item @ 0x7FFF32DE) */
typedef struct {
	short st;              /* +0x00 */
	short itemid;          /* +0x02 */
	short icon;            /* +0x04 */
	short type;            /* +0x06 */
	short pad08;           /* +0x08 */
	short nohands;         /* +0x0A */
	short lu;              /* +0x0C */
	short movement;        /* +0x0E */
	short ac;              /* +0x10 */
	short magres;          /* +0x12 */
	short damage;          /* +0x14 */
	short spellpoints;     /* +0x16 */
	short sound;           /* +0x18 */
	short pad1a[4];        /* +0x1A .. +0x21 */
	short race[9];         /* +0x22 .. +0x33 */
	short caste[17];       /* +0x34 .. +0x55 */
	short sp1;             /* +0x56 */
	short sp2;             /* +0x58 */
	short sp3;             /* +0x5A */
	short sp4;             /* +0x5C */
	short sp5;             /* +0x5E */
	short pad60[2];        /* +0x60 .. +0x63 */
} ItemRecord;

/* ---- Verified belowA5 globals ---- */
extern short font;
extern char lastpix;
extern char killparty;
extern char charnum;
extern char currentlog;
extern char charselectnew;
extern char inscroll;
extern char incamp;
extern char initems;
extern char inswap;
extern char inbooty;
extern char shopavail;
extern char campavail;
extern char intemple;
extern char inshop;
extern char templeavail;
extern char canshop;
extern char shopequip;
extern short fat;
extern short partycondition[20];
extern long moneypool[3];
extern char select[10];
extern char haveitem[32];
extern char indung;
extern char editon;
extern char logloaded;
extern short currentscenario;
extern short customnames_ref;
extern float percent;
extern char deltax;
extern char scenarioname[50];
extern long x;
extern char tyme[18];
extern char treasure_buf[0x76];
extern char enc_buf[0x6A];
#ifdef REALMZ_UNIFIED_BUILD
extern char *str_buf[9];
#else
extern char str_buf[9][256];
#endif
extern char enc2_buf[0xA0];
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_note_buf_T[0x104];
extern HB_note_buf_T *note_buf_ptr;
#define note_buf (*note_buf_ptr)
#else
extern char note_buf[0x104];
#endif
extern MenuHandle gGame;
extern long dunglevel;
extern long lookx;
extern long looky;
extern long landlevel;
extern long partyx;
extern long partyy;
extern long fieldx;
extern long fieldy;
#ifndef REALMZ_UNIFIED_BUILD
extern SpellField spellfield[20];
#endif
extern char filename[256];
extern long templong;
extern char needupdate;
extern CTabHandle gClut;
extern CTabHandle gOrigClut;
extern Handle gTempHandle;
extern char demodata[40];
extern DialogPtr scroll;
extern DialogPtr spellwindow;
extern DialogPtr templewindow;
#ifdef REALMZ_UNIFIED_BUILD
typedef MapRecord HB_themap_T;
extern HB_themap_T *themap_ptr;
#define themap (*themap_ptr)
#else
extern MapRecord themap;
#endif
extern Rect buttonrect;
extern char mapstats[0x2C];
extern WindowPtr itemswindow;
#ifdef REALMZ_UNIFIED_BUILD
typedef RandLevelRecord HB_randlevel_T;
extern HB_randlevel_T *randlevel_ptr;
#define randlevel (*randlevel_ptr)
#else
extern RandLevelRecord randlevel;
#endif
extern BitMap **gbuff2;
extern RGBColor greycolor;
extern RGBColor cyancolor;
extern PicHandle grey;
extern CCrsrHandle sword;
extern CCrsrHandle mouse;
extern PixMapHandle gthePixels;
extern double currange;
extern short tempid;
extern short temp;
extern short t;
extern short tt;
extern short itemType;
extern short itemHit;
extern Rect itemRect;
extern Handle itemHandle;
extern char powerlevel;
extern char scribing;
extern char gStop;
extern char gQuit;
extern char castcaste;
extern char castlevel;
extern char castnum;
extern char size;
extern char spellrange;
extern char numoftar;
extern char targetnum;
extern char charselectold;
extern char charup;
extern PicHandle picLightGreen;
extern PicHandle picLightYellow;
extern PicHandle picLightRed;
extern PicHandle marker;
extern Rect spellrect;
extern char killmon;
#ifdef REALMZ_UNIFIED_BUILD
extern short charunder_33[10];
#endif
extern char spellinfo[30];
#ifdef REALMZ_UNIFIED_BUILD
extern char monpos[100][2];
#else
extern char monpos[40][2];
#endif
extern char pos[10][2];
#ifndef REALMZ_UNIFIED_BUILD
extern MonsterRecord monster[];
#endif
extern short delayspeed;
#ifdef REALMZ_UNIFIED_BUILD
extern char q[112];
#define lightthresh up
#else
extern char q[60];
extern char lightthresh;
#endif
extern unsigned char incr;
extern char spellx;
extern char spelly;
extern char itemselectnew;
extern Rect box3;
extern Rect box;
extern char curdir;
extern char lastdir;
extern Rect textrect;
extern CIconHandle iconhand;
extern DialogPtr gCurrent;
extern DialogPtr gGeneration;
extern DialogPtr background;
extern DialogPtr charstat;
extern DialogPtr gswap;
extern ControlHandle shopbut;
extern ControlHandle overviewbut;
extern ControlHandle viewspellsbut;
extern ControlHandle rest;
extern MenuHandle gSpellMenu;
extern short tempselection;
extern char reply;
extern Boolean inspell;
extern char lg;
extern char incombat;
extern char undead;
extern Point point;
extern Rect icon;
extern Rect selectrect;
extern WindowPtr gshop;
extern WindowPtr mainwin;
extern WindowPtr look;
extern WindowPtr bootywindow;
extern EventRecord gTheEvent;
#ifdef REALMZ_UNIFIED_BUILD
typedef CharRecord HB_characterl_T;
extern HB_characterl_T *characterl_ptr;
#define characterl (*characterl_ptr)
#else
extern CharRecord characterl;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef CharRecord HB_characterr_T;
extern HB_characterr_T *characterr_ptr;
#define characterr (*characterr_ptr)
#else
extern CharRecord characterr;
#endif
extern CharRecord c[];
extern ItemRecord item;
extern unsigned char nummon;
extern Str255 tempstr;
#ifdef REALMZ_UNIFIED_BUILD
typedef short HB_field_T[90][90];
extern HB_field_T *field_ptr;
#define field (*field_ptr)
#else
extern short field[90][90];
#endif
extern char door[4000];
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_logdata_T[3002];
extern HB_logdata_T *logdata_ptr;
#define logdata (*logdata_ptr)
#else
extern char logdata[3002];
#endif

#endif
