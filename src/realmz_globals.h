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

#ifdef REALMZ_SDL_BUILD
#pragma pack(push, 2)
#endif
#ifndef RMZ_S32_DEFINED
#define RMZ_S32_DEFINED
#ifdef REALMZ_SDL_BUILD
typedef SInt32 rmz_s32;
typedef UInt32 rmz_u32;
#elif defined(__LP64__) || defined(_LP64)
typedef int rmz_s32;
typedef unsigned int rmz_u32;
#else
typedef long rmz_s32;
typedef unsigned long rmz_u32;
#endif
#endif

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

/* 872-byte (0x368) Realmz 5.1.5+ on-disk party character record (matches Character Files/* byte-for-byte!) */
typedef struct {
	short version;         /* +0x00 (-3 in 5.1.5/6.1.2) */
	short verify1;         /* +0x02 */
	short tohit;           /* +0x04 */
	short dodge;           /* +0x06 */
	short missile;         /* +0x08 */
	short twohand;           /* +0x0A (twohand) */
	short traiter;         /* +0x0C */
	short normattacks;     /* +0x0E */
	short beenattacked;    /* +0x10 */
	short guarding;           /* +0x12 (guarding) */
	short target;          /* +0x14 */
	short numitems;        /* +0x16 */
	short weaponsound;     /* +0x18 */
	short underneath;         /* +0x1A (underneath) */
	short iconset;         /* +0x1C (face / iconset) */
	short attackbonus;     /* +0x1E */
	short magco;           /* +0x20 */
	short position;        /* +0x22 */
	short maglu;           /* +0x24 */
	short magst;           /* +0x26 */
	short magres;          /* +0x28 */
	short movebonus;       /* +0x2A */
	short ac;              /* +0x2C */
	short damage;          /* +0x2E */
	short race;            /* +0x30 */
	short caste;           /* +0x32 */
	short spellcaste;      /* +0x34 (spellcastertype) */
	short gender;          /* +0x36 */
	short level;           /* +0x38 */
	short movement;           /* +0x3A (movement) */
	short movementmax;     /* +0x3C */
	short attacks;       /* +0x3E (attacks) */
	short nspells[7];        /* +0x40 .. +0x4D (nspells[7]) */
	short stamina;         /* +0x4E */
	short staminamax;      /* +0x50 */
	short portrait;        /* +0x52 (pictid) */
	short iconid;          /* +0x54 */
	short spellpoints;     /* +0x56 */
	short spellpointsmax;  /* +0x58 */
	short nohands;         /* +0x5A */
	short weaponnum;       /* +0x5C */
	short missilenum;      /* +0x5E */
	short handtohand;          /* +0x60 (handtohand) */
	short condition[40];   /* +0x62 .. +0xB1 */
	short special[12];     /* +0xB2 .. +0xC9 */
	short armor[20];       /* +0xCA .. +0xF1 */
	short spec[15];        /* +0xF2 .. +0x10F (spec[13] @ +0x10C = turn_pct) */
	short save[8];         /* +0x110 .. +0x11F */
	short agegroup;        /* +0x120 (currentagegroup) */
	short verify2;         /* +0x122 */
	ItemSlot items[30];    /* +0x124 .. +0x1D7 */
	ScrollSlot scrollcase[5]; /* +0x1D8 .. +0x1EB */
	rmz_s32 age;           /* +0x1EC .. +0x1EF */
	rmz_s32 exp;           /* +0x1F0 .. +0x1F3 */
	unsigned short load;   /* +0x1F4 */
	unsigned short loadmax;/* +0x1F6 */
	unsigned short money[3]; /* +0x1F8 .. +0x1FD */
	char hasturned;        /* +0x1FE */
	char canheal;          /* +0x1FF (scalar chars avoid THINK C even-array pad!) */
	char canidentify;      /* +0x200 */
	char candetect;        /* +0x201 */
	char toggle;           /* +0x202 */
	char bleeding;         /* +0x203 */
	char inbattle;         /* +0x204 */
	char st;               /* +0x205 */
	char in;               /* +0x206 */
	char wi;               /* +0x207 */
	char de;               /* +0x208 */
	char co;               /* +0x209 */
	char ch;               /* +0x20A (Luck) */
	char pad_20b_align;    /* +0x20B (explicit pad matching THINK C even-array alignment) */
	char spellbook[7][12]; /* +0x20C .. +0x25F */
	char name[30];         /* +0x260 .. +0x27D */
	short verify3;   /* +0x27E .. +0x27F (verify3) */
	rmz_s32 stat_damtaken;    /* +0x280 (5.1.5 career stats[0..12]) */
	rmz_s32 stat_damdealt;    /* +0x284 */
	rmz_s32 stat_hits;        /* +0x288 */
	rmz_s32 stat_timeshit;    /* +0x28C */
	rmz_s32 stat_misses;      /* +0x290 */
	rmz_s32 stat_dodges;      /* +0x294 */
	rmz_s32 stat_kills;       /* +0x298 */
	rmz_s32 stat_deaths;      /* +0x29C */
	rmz_s32 stat_unconscious; /* +0x2A0 */
	rmz_s32 stat_spellscast;  /* +0x2A4 */
	rmz_s32 stat_s10;         /* +0x2A8 */
	rmz_s32 stat_s11;         /* +0x2AC */
	rmz_s32 stat_s12;         /* +0x2B0 */
	short quickspell_515[10][4]; /* +0x2B4 .. +0x303 */
	short max_spells_round;  /* +0x304 */
	short spells_cast_round; /* +0x306 */
	char pad_515_tail[96];   /* +0x308 .. +0x367 (total 0x368 = 872 B) */
} CharRecord;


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
extern char campavail;
extern char intemple;
extern char inshop;
extern char templeavail;
extern char shopequip;
extern short fat;
extern short partycondition[20];
extern rmz_s32 moneypool[3];
extern char select[10];
extern char haveitem[32];
extern char indung;
extern char editon;
extern char logloaded;
extern short currentscenario;
extern short customnames_ref;
extern float percent;
extern char deltax;
extern char scenarioname[256];
extern rmz_s32 x;
extern char tyme[18];
extern char treasure_buf[0x76];
extern char enc_buf[0x6A];
extern char *str_buf[9];
extern char enc2_buf[0xA0];
typedef char HB_note_buf_T[0x104];
extern HB_note_buf_T *note_buf_ptr;
#define note_buf (*note_buf_ptr)
extern MenuHandle gGame;
extern rmz_s32 dunglevel;
extern rmz_s32 lookx;
extern rmz_s32 looky;
extern rmz_s32 landlevel;
extern rmz_s32 partyx;
extern rmz_s32 partyy;
extern rmz_s32 fieldx;
extern rmz_s32 fieldy;
extern char filename[256];
extern rmz_s32 templong;
extern char needupdate;
extern CTabHandle gClut;
extern CTabHandle gOrigClut;
extern Handle gTempHandle;
extern char demodata[40];
extern DialogPtr scroll;
extern DialogPtr spellwindow;
extern DialogPtr templewindow;
typedef MapRecord HB_themap_T;
extern HB_themap_T *themap_ptr;
#define themap (*themap_ptr)
extern Rect buttonrect;
extern char mapstats[0x2C];
extern WindowPtr itemswindow;
typedef RandLevelRecord HB_randlevel_T;
extern HB_randlevel_T *randlevel_ptr;
#define randlevel (*randlevel_ptr)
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
extern short charunder_33[10];
extern char spellinfo[30];
extern char monpos[100][2];
extern char pos[10][2];
extern short delayspeed;
extern char q[112];
#define lightthresh up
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
typedef CharRecord HB_characterl_T;
extern HB_characterl_T *characterl_ptr;
#define characterl (*characterl_ptr)
typedef CharRecord HB_characterr_T;
extern HB_characterr_T *characterr_ptr;
#define characterr (*characterr_ptr)
extern CharRecord c[];
extern ItemRecord item;
extern unsigned char nummon;
extern Str255 tempstr;
typedef short HB_field_T[90][90];
extern HB_field_T *field_ptr;
#define field (*field_ptr)
extern char door[4000];
typedef char HB_logdata_T[3002];
extern HB_logdata_T *logdata_ptr;
#define logdata (*logdata_ptr)

#ifdef REALMZ_SDL_BUILD
#pragma pack(pop)
#endif

#endif
