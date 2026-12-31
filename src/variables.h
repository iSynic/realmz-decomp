/*
 * Realmz 3.3 -- Unified global types & extern declarations (variables.h)
 * Auto-generated for unified multi-segment Classic Mac builds.
 */

#ifndef REALMZ_VARIABLES_H
#define REALMZ_VARIABLES_H

#define REALMZ_UNIFIED_BUILD 1
#ifndef NIL
#define NIL 0L
#endif

#include <Sound.h>
#include <Retrace.h>
#include <OSUtils.h>
#include <DiskInit.h>
#include <time.h>
#include "realmz_globals.h"
#include "PlayerPRO5.h"

#ifdef REALMZ_SDL_BUILD
#pragma pack(push, 2)
#endif

typedef struct {
	short battle[13][13];
	char dist;
	char pad;
	short messagebefore;
	short messageafter;
	short battlemacro;
} BattleRec33;

typedef struct {
	char data[0x154];      /* +0x000 .. +0x153 */
	short messagebefore;   /* +0x154 .. +0x155 */
	short pad156;          /* +0x156 .. +0x157 */
	short pad158;          /* +0x158 .. +0x159 */
} BattleRecord;

/* PP4 Channel removed (using PlayerPRO5.h) */

typedef CharRecord CharRec33;

typedef struct {
	short sound;           /* +0x00 (0x7ffe71a8) */
	short movecost;        /* +0x02 (0x7ffe71aa) */
	short solid;           /* +0x04 (0x7ffe71ac) */
	short boatblock;       /* +0x06 (0x7ffe71ae) */
	short boatflag;        /* +0x08 (0x7ffe71b0) */
	short secret;          /* +0x0A (0x7ffe71b2) */
	short opaque;          /* +0x0C (0x7ffe71b4) */
	short extra[13];       /* +0x0E .. +0x27 (total 40 B) */
} TileDef515;

/* PP4 Cmd removed (using PlayerPRO5.h) */

typedef struct {
	short align;         /* +0x00 */
	short pad02[2];      /* +0x02 .. +0x05 */
	short x;             /* +0x06 */
	short pad08;         /* +0x08 */
	short y;             /* +0x0A */
	short pad0c;         /* +0x0C */
} CombatSlot33;

typedef struct {
	char pad0[3];
	unsigned char pict;
	char pad1[206];
} CustomMon33;

typedef struct {
	unsigned short pict;   /* +0x00 */
	short traiter;         /* +0x02 */
	short monnum;          /* +0x04 (added in 8r1, 14B -> 16B) */
	short eventid;         /* +0x06 */
	long x;                /* +0x08 */
	long y;                /* +0x0C */
} DeathQueueEntry;

typedef struct {
	long loc;            /* +0x00 */
	char level;          /* +0x04 */
	char x;              /* +0x05 */
	char y;              /* +0x06 */
	char pct;            /* +0x07 */
	short op[8];         /* +0x08 */
	short val[8];        /* +0x18 */
} DoorRec;

typedef struct {
	long doorid;
	char landid;
	char landx, landy;
	char percent;
	short code[8];
	short id[8];
} DoorRecord;

typedef struct {
	short pad0;
	char pad2;
	char percent;
	short pad4[2];
	short codes1[8];
	short codes2[8];
} DoorRecord33;

typedef struct {
	char op[4][8];       /* +0x00 */
	short val[4][8];     /* +0x20 */
	char opt[5];         /* +0x60 */
	char maxchoice;      /* +0x65 */
	char pad[4];         /* +0x66 */
} Enc1Rec;

typedef struct {
	char op[4][8];       /* +0x00 */
	short val[4][8];     /* +0x20 */
	char pad[57];        /* +0x60 */
	char maxchoice;      /* +0x99 */
	char pad2[6];        /* +0x9A */
} Enc2Rec;

typedef struct {
	char op[4][8];         /* +0x00 .. +0x1F (32 B) */
	short val[4][8];       /* +0x20 .. +0x5F (64 B) */
	char choiceresult;     /* +0x60 */
	char wordresult;       /* +0x61 */
	char group[8];         /* +0x62 .. +0x69 */
	short spellid[10];     /* +0x6A .. +0x7D */
	char spellresult[10];  /* +0x7E .. +0x87 */
	short itemid[5];       /* +0x88 .. +0x91 */
	char itemresult[5];    /* +0x92 .. +0x96 */
	char canbackout;       /* +0x97 */
	char hasthief;         /* +0x98 */
	char maxchoice;        /* +0x99 (maxtimes) */
	char castesuccess;     /* +0x9A */
	char thiefsuccess;     /* +0x9B */
	char thieffail;        /* +0x9C */
	char pad9d;            /* +0x9D */
	short prompt;          /* +0x9E .. +0x9F (total 0xA0 = 160 B) */
} Enc2Record;

typedef struct {
	char pad[0x60];        /* +0x00 .. +0x5F */
	char choiceresult[4];  /* +0x60 .. +0x63 */
	char canbackout;       /* +0x64 */
	char pad65[3];         /* +0x65 .. +0x67 */
	short prompt;          /* +0x68 .. +0x69 */
} EncRecord;

/* PP4 InstrData removed (using PlayerPRO5.h) */

typedef struct {
#ifdef REALMZ_UNIFIED_BUILD
	short pad00[8];      /* +0x00 .. +0x0F */
#endif
	short ac;            /* +0x00 */
	short pad02;         /* +0x02 */
	short damage;        /* +0x04 */
	short pad06[24];     /* +0x06 .. +0x35 */
	short vssmall;       /* +0x36 */
	short pad38;         /* +0x38 */
	short heat;          /* +0x3A */
	short cold;          /* +0x3C */
	short electric;      /* +0x3E */
	short vsundead;      /* +0x40 */
	short vsdd;          /* +0x42 */
	short vsevil;        /* +0x44 */
} Item33;

typedef struct {
	short castcaste;
	short castlevel;
	short castnum;
	short powerlevel;
	char pad[72];
} LastSpellSlot;

/* PP4 MADSpec removed (using PlayerPRO5.h) */

/* PP4 MADSpec33 removed (using PlayerPRO5.h) */

/* PP4 MODCmd removed (using PlayerPRO5.h) */

/* PP4 MODSample removed (using PlayerPRO5.h) */

typedef struct {
	char hd;               /* +0x00 */
	char pad01[0x75];      /* +0x01 .. +0x75 */
	char hidden;           /* +0x76 */
	char pad77[0x33];      /* +0x77 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210B) */
} MonPickRecord;

typedef struct {
	unsigned char f00;      /* +0x00 */
	char pad0_1;            /* +0x01 */
	char pad0_2;            /* +0x02 */
	unsigned char pict;     /* +0x03 */
	unsigned char hd;       /* +0x04 */
	char ac;                /* +0x05 */
	char movementmax;       /* +0x06 */
	char weaponimmune;      /* +0x07 (Added in 3.3: -1 silver, -2 bludgeon, >0 specific weapon) */
	char traiter;           /* +0x08 */
	char size;              /* +0x09 */
	char type[7];           /* +0x0A .. +0x10 */
	char pad11_a;           /* +0x11 */
	char pad11_b;           /* +0x12 */
	char magres;            /* +0x13 */
	char attacks[5][4];     /* +0x14 .. +0x27 */
	char damplus;           /* +0x28 */
	char pad29_a;           /* +0x29 */
	char pad2a[4];          /* +0x2A .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad3a[26];         /* +0x3A .. +0x53 */
	short items[6];         /* +0x54 .. +0x5F */
	short weapon;           /* +0x60 .. +0x61 */
	short iconid;           /* +0x62 .. +0x63 */
	short pad64[2];         /* +0x64 .. +0x67 */
	short stamina;          /* +0x68 .. +0x69 */
	short staminamax;       /* +0x6A .. +0x6B */
	short underneath[2][2]; /* +0x6C .. +0x73 */
	char target;            /* +0x74 */
	char pad75;             /* +0x75 */
	char pad76;             /* +0x76 */
	char pad77;             /* +0x77 */
	char movement;          /* +0x78 */
	char pad79;             /* +0x79 */
	char condition[40];     /* +0x7A .. +0xA1 */
	char lr;                /* +0xA2 */
	char pad_a3;            /* +0xA3 */
	char pad_a4[6];         /* +0xA4 .. +0xA9 */
	char monname[40];       /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonRec2;

typedef struct {
	char pad0[0x15];
	char undead_flag;       /* +0x15 */
	char attacks[6][4];     /* +0x16 .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad2[0xD2 - 0x3A]; /* total 0xD2 = 210 */
} Monster33;

typedef struct {
	unsigned char hd;          /* +0x00 */
	unsigned char bonus;       /* +0x01 */
	unsigned char dx;          /* +0x02 */
	unsigned char pict;        /* +0x03 */
	unsigned char movementmax; /* +0x04 */
	char ac;                   /* +0x05 */
	char magres;               /* +0x06 */
	char dist;                 /* +0x07 */
	char traiter;              /* +0x08 */
	char size;                 /* +0x09 */
	char type[8];              /* +0x0A .. +0x11 */
	char noofattacks;          /* +0x12 */
	char noofmagattacks;       /* +0x13 */
	char attacks[5][4];        /* +0x14 .. +0x27 */
	char damplus;              /* +0x28 */
	char castpercent;          /* +0x29 */
	char runpercent;           /* +0x2A */
	char surrenderpercent;     /* +0x2B */
	char misslepercent;        /* +0x2C */
	char cansum;               /* +0x2D */
	char save[6];              /* +0x2E .. +0x33 */
	char immune[6];            /* +0x34 .. +0x39 */
	short money[3];            /* +0x3A .. +0x3F */
	short spells[10];          /* +0x40 .. +0x53 */
	short items[6];            /* +0x54 .. +0x5F */
	short weapon;              /* +0x60 .. +0x61 */
	short iconid;              /* +0x62 .. +0x63 */
	short spellpoints;         /* +0x64 .. +0x65 */
	short exp;                 /* +0x66 .. +0x67 */
	short stamina;             /* +0x68 .. +0x69 */
	short staminamax;          /* +0x6A .. +0x6B */
	short underneath[2][2];    /* +0x6C .. +0x73 */
	char target;               /* +0x74 */
	char guarding;             /* +0x75 */
	char notonmenu;            /* +0x76 */
	char beenattacked;         /* +0x77 */
	char movement;             /* +0x78 */
	char magtohit;             /* +0x79 */
	char condition[40];        /* +0x7A .. +0xA1 */
	char lr;                   /* +0xA2 */
	char up;                   /* +0xA3 */
	char attacknum;            /* +0xA4 */
	char bonusattack;          /* +0xA5 */
	short todoondeath;         /* +0xA6 .. +0xA7 */
	short maxspellpoints;      /* +0xA8 .. +0xA9 */
	char monname[40];          /* +0xAA .. +0xD1 */
} MonsterRecord;

typedef MonsterRecord MonsterRec33;
typedef MonsterRecord MonsterRecord33;

typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short underneath[2][2];
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6_a5[3];
	short maxsp_33;
	char monname[40];
} MonsterRecordOld;

typedef struct {
	unsigned char pad0_0;
	unsigned char pad0_1;
	unsigned char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char type0;
	char type1;
	char pad2a_0[10];
	char attacks[5][4];
	char pad2a_28[3];
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	short spells[10];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char guarding;
	char notonmenu;
	char beenattacked;
	char movement;
	char magtohit;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6_a5[3];
	short maxsp_33;
	char monname[40];
} MonsterRecord10;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;           /* +0x02 agility */
	unsigned char pict;    /* +0x03 */
	char movementmax;      /* +0x04 */
	char pad0_5[3];        /* +0x05 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char type0;            /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[6];       /* +0x0C .. +0x11 */
	char numattacks;       /* +0x12 */
	char pad2a_13;         /* +0x13 */
	char attacks[6][4];    /* +0x14 .. +0x2B */
	char pad2a_2c[2];      /* +0x2C .. +0x2D */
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
	char guarding;         /* +0x75 */
	char pad4_b;           /* +0x76 */
	char beenattacked;     /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char pad6_a5[5];       /* +0xA5 .. +0xA9 */
	char name[40];         /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

/* PP4 MyVBLTask removed (using PlayerPRO5.h) */

typedef struct {
	Str255 string;         /* +0x00 .. +0xFF */
	long id;               /* +0x100 .. +0x103 */
	Boolean isdung;        /* +0x104 */
	unsigned char wasdark; /* +0x105 */
	short x;               /* +0x106 */
	short y;               /* +0x108 */
	short level;           /* +0x10A */
} NoteRecord204;

typedef struct {
	unsigned char hd;
	char pad01[0x63];
	short sp;
	short pad66;
	short stamina;
	short staminamax;
	char pad6c[0x3C];
	short maxsp_33;
	char pad_aa[0x28];
} NpcRecord33;

/* PP4 PatData removed (using PlayerPRO5.h) */

/* PP4 PatHeader removed (using PlayerPRO5.h) */

typedef struct {
	Point loc;
	char pillar[8];
	char hWall[15];
	char vWall[10];
} Player3D;

typedef struct {
	char pad[9];           /* +0x00 .. +0x08 */
	char duration;         /* +0x09 */
	char pad2[2];          /* +0x0A .. +0x0B */
	char phase;            /* +0x0C */
	char pad3[7];          /* +0x0D .. +0x13 (total 0x14 = 20) */
} QueRecord;

typedef struct {
	Rect bounds;           /* +0x00 .. +0x07 */
	short spellnum;        /* +0x08 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	char powerlevel;       /* +0x10 */
	char rotate;           /* +0x11 */
	char pad12;            /* +0x12 */
	char caster;           /* +0x13 (20 bytes) */
} QueRecord33;

typedef struct {
	short caste;
	short level;
	short num;
	short power;
} QuickSpellEntry;

typedef struct {
	char pad0;
	char caste;
	char pad2;
	char level;
	char pad4;
	char num;
	char pad6;
	char power;
} QuickSpellSlot;

typedef struct {
	Rect randrect[20];
	short percent[20];
	short randdoor[20][3];
	short randdoorpercent[20][3];
} RandLevel33;

typedef struct {
	Rect randrect[20];            /* +0x000 .. +0x09F */
	short percent[20];            /* +0x0A0 .. +0x0C7 */
	short battlerange[20][2];     /* +0x0C8 .. +0x117 */
	short randdoor[20][3];        /* +0x118 .. +0x18F */
	short randdoorpercent[20][3]; /* +0x190 .. +0x207 */
	char landlook;                /* +0x208 */
	char pad209[3];               /* +0x209 .. +0x20B */
	char only[20];                /* +0x20C .. +0x21F */
	char option[20];              /* +0x220 .. +0x233 */
	short sound[20];              /* +0x234 .. +0x25B */
	short text[20];               /* +0x25C .. +0x283 */
} RandLevelFull;

/* PP4 SndOutParams removed (using PlayerPRO5.h) */

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	char powerlevel;
	char rotate;
	char active2;
	char castlevel;
} SpellField;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	char powerlevel;
	char rotate;
	char phase;
	char castlevel;
} SpellField204;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char phase;
	char pad10;
	char pad11;
	char active;
	char pad13;
} SpellField33;

typedef struct {
	char sound2;           /* +0x00 */
	char pad01;            /* +0x01 */
	char targettype;       /* +0x02 */
	char pad03;            /* +0x03 */
	char special;          /* +0x04 */
	char pad05;            /* +0x05 */
	char caste;            /* +0x06 */
	char pad07[23];
} SpellInfo33;

typedef struct {
	char data[30];
} SpellRec;

typedef struct {
	char type[10];         /* +0x00 .. +0x09 */
	char modifer[8];       /* +0x0A .. +0x11 */
	char codes[8];         /* +0x12 .. +0x19 */
	char codef[8];         /* +0x1A .. +0x21 */
	short texts[8];        /* +0x22 .. +0x31 */
	short textf[8];        /* +0x32 .. +0x41 */
	short sounds[8];       /* +0x42 .. +0x51 */
	short soundf[8];       /* +0x52 .. +0x61 */
	short spell;           /* +0x62 .. +0x63 */
	short lowdamage;       /* +0x64 .. +0x65 */
	short highdamage;      /* +0x66 .. +0x67 */
	short tumblers;        /* +0x68 .. +0x69 */
	short prompt[3];       /* +0x6A .. +0x6F */
	short sound[3];        /* +0x70 .. +0x75 */
} ThiefRecord;

typedef struct {
	short day;
	short increment;
	short percent;
	short door;
	short reclevel;
	short recrect;
	short recx;
	short recy;
	short recitem;
	short recquest;
	short stuff[10];
} TimeEnc204;

typedef struct {
	short day;
	short pad02;
	short chance;
	short pad06;
	short f08;
	short f0a;
	short f0c;
	short f0e;
	short f10;
	short f12;
	short pad14[10];
} TimeEncRecord33;

typedef struct {
	short frommonid;
	short traiter;
	short monnum;          /* +0x04 (added in 8r1, 14B -> 16B) */
	short doorid;
	long x;
	long y;
} TodoQue33;

typedef struct {
	short sec, min, hour, mday, mon, year, wday, yday, isdst;
} Tyme204;

typedef struct {
	short pad[7];
	short tm_yday;
} TymeStruct33;

/* PP4 MADMusic removed (using PlayerPRO5.h) */

/* PP4 MODFile removed (using PlayerPRO5.h) */

typedef struct {
MonsterRecordOld m;
char pad_33[40];
} MonRec33;

#ifndef REALMZ_UNIFIED_BUILD
extern short Appl_Rsrc_Fork_Ref_Num;
#endif
#ifndef REALMZ_UNIFIED_BUILD
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short GlobalLeft;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short GlobalTop;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect LEFT_PILLAR_RECT[4];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef Str255 HB_Name_String_T;
extern HB_Name_String_T *Name_String_ptr;
#define Name_String (*Name_String_ptr)
#else
extern Str255 Name_String;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short **NoteTable[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect PILLAR_RECT_SOURCE[4];
#endif
/* PP4 PeriodTable removed */
#ifndef REALMZ_UNIFIED_BUILD
extern Rect RIGHT_PILLAR_RECT[4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char *SamplePtr[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char Stopmusic;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect VERTDEST[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect VERTSOURCE[3][10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect WALL1[4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect WALL2[4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect WALL3[4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect WALL4[4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect WALLDEST[14];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DialogPtr about_dlg;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short actiontaken[8];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short actiontaken_33[8];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char active_mon;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char active_target;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short adjdam;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char aimindex;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef ItemRecord HB_allarmor_T[200];
extern HB_allarmor_T *allarmor_ptr;
#define allarmor (*allarmor_ptr)
#else
extern ItemRecord allarmor[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_allarmor33_T[20000];
extern HB_allarmor33_T *allarmor33_ptr;
#define allarmor33 (*allarmor33_ptr)
#else
extern char allarmor33[20000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef ItemRecord HB_allhelms_T[200];
extern HB_allhelms_T *allhelms_ptr;
#define allhelms (*allhelms_ptr)
#else
extern ItemRecord allhelms[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_allhelms33_T[20000];
extern HB_allhelms33_T *allhelms33_ptr;
#define allhelms33 (*allhelms33_ptr)
#else
extern char allhelms33[20000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef ItemRecord HB_allmagic_T[200];
extern HB_allmagic_T *allmagic_ptr;
#define allmagic (*allmagic_ptr)
#else
extern ItemRecord allmagic[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_allmagic33_T[20000];
extern HB_allmagic33_T *allmagic33_ptr;
#define allmagic33 (*allmagic33_ptr)
#else
extern char allmagic33[20000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char allowdup;
#endif
extern char allowfumble;
extern char allowunique;
#ifdef REALMZ_UNIFIED_BUILD
typedef SpellRec HB_allspells_T[4][7][15];
extern HB_allspells_T *allspells_ptr;
#define allspells (*allspells_ptr)
#else
extern SpellRec allspells[4][7][15];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef ItemRecord HB_allsupply_T[200];
extern HB_allsupply_T *allsupply_ptr;
#define allsupply (*allsupply_ptr)
#else
extern ItemRecord allsupply[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef ItemRecord HB_allweapons_T[200];
extern HB_allweapons_T *allweapons_ptr;
#define allweapons (*allweapons_ptr)
#else
extern ItemRecord allweapons[200];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_allweapons33_T[20000];
extern HB_allweapons33_T *allweapons33_ptr;
#define allweapons33 (*allweapons33_ptr)
#else
extern char allweapons33[20000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char alt_cursor_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char alt_md_num;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern CCrsrHandle altcursor;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short applResRef;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long appnum;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long appnum33;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_area_data_T[20][7][7];
extern HB_area_data_T *area_data_ptr;
#define area_data (*area_data_ptr)
#else
extern char area_data[20][7][7];
#endif
extern ControlHandle armor;
#ifndef REALMZ_UNIFIED_BUILD
extern CCrsrHandle ask;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char attackloop;
#endif
extern ControlHandle attacks;
extern char auto256;
extern char autocash;
#ifndef REALMZ_UNIFIED_BUILD
extern char autocombat[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle autoctrl[10];
#endif
extern char autoid;
extern char autojoin;
extern char autonote;
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle autoone[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char autoswitchmelee;
#endif
extern char autoweapswitch;
#ifndef REALMZ_UNIFIED_BUILD
extern char back_saved;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle backpat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect backrect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long bankmoney[3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle barbut;
#endif
extern PixPatHandle base;
#ifndef REALMZ_UNIFIED_BUILD
extern char basepath[64];
#endif
extern BattleRecord battle;
#ifndef REALMZ_UNIFIED_BUILD
extern short battlenum;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char behind;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect bigspellrect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char blank;
#endif
extern char blank1;
extern short blank10;
extern char blank2;
extern char blank3;
extern short blank4;
extern short blank5;
extern short blank6;
extern short blank7;
extern short blank8;
extern short blank9;
#ifndef REALMZ_UNIFIED_BUILD
extern char blankround;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short blankround_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap bm288;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short boatbumps;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect bodyrect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short booty_extra;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short booty_items[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3ac;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3bc;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3c0;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3c4;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3cc;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3d0;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3e4;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3e8;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3ec;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_a3f0;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_items;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_turn;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle btn_weapon;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char *buf_ed1c;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect buttons;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef CharRec33 HB_c33_T[6];
extern HB_c33_T *c33_ptr;
#define c33 (*c33_ptr)
#else
extern CharRec33 c33[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle campbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr campwindow;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short canundo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short canundo204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char canundo_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char cast_count_a49b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle castbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char caster_d58;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char caster_flag;
#endif
extern char castonfriends;
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle castspellsbut;
#endif
/* PP4 chan removed */
#ifndef REALMZ_UNIFIED_BUILD
extern char char_casted[10];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef MonsterRecord HB_char_extra_T[6];
extern HB_char_extra_T *char_extra_ptr;
#define char_extra (*char_extra_ptr)
#else
extern MonsterRecord char_extra[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char char_extra6[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short char_extra_1e0[240];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short char_ground[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char charactive[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle charbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle charitemsvert;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle charmainbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect charrects[6][10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect charselectrect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short charunder[10];
#endif
extern short charunder_33[10];
#ifndef REALMZ_UNIFIED_BUILD
extern Rect chr;
#endif
extern char cl;
#ifndef REALMZ_UNIFIED_BUILD
extern char cleanage;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char clerical_ok;
#endif
extern char colormenus;
#ifndef REALMZ_UNIFIED_BUILD
extern char combat_abort;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char combat_drawn_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short combat_flag_auto;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short combat_round;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef CombatSlot33 HB_combat_slot_T[20];
extern HB_combat_slot_T *combat_slot_ptr;
#define combat_slot (*combat_slot_ptr)
#else
extern CombatSlot33 combat_slot[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect combatbtnrect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle combatitem;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char combatround;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char commandkey;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long compactResult;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle compbut[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char compcast;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char compctrl[6];
#endif
extern ControlHandle condition;
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle copy_menu;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Handle copywright;
#endif
extern short count;
#ifndef REALMZ_UNIFIED_BUILD
extern short coward;
#endif
extern char cr;
#ifndef REALMZ_UNIFIED_BUILD
extern char ctd3_buf[0x28];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short ctd3_rec[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_213a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_213e;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_2142;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_2146;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_214e;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_2152;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_2156;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_215a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_215e;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_217a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_217e;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_2182;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_2186;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_2192;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_21b6;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_21ba;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_21be;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_21c2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle ctrl_f17e;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short curControlValue;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char cur_mode;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char curchan;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DoorRec curdoor;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short curdoor_idx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr curitemswindow;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char currentDepth;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short currentplay;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef CustomMon33 HB_custom_mon_T[20];
extern HB_custom_mon_T *custom_mon_ptr;
#define custom_mon (*custom_mon_ptr)
#else
extern CustomMon33 custom_mon[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short dam_type;
#endif
extern short damage;
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle dark;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect dark_src_rect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern RGBColor darkgrey;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle darkgrey_ppat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DeathQueueEntry deathq[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short deathq_count;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short deathq_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short deathq_mon;
#endif
extern short defaultfont;
extern char defaultspell;
#ifndef REALMZ_UNIFIED_BUILD
extern char delaywho;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char deltay;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char demo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle departshop;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short depth;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char development;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short didattack;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short didattack204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short didattack_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short didattack_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short difficulty;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern float diffmult;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern CCrsrHandle dir_cursor;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char disarm_ok;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char displaytag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DialogPtr dlg_4bca;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char doingque;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DoorRecord33 door_buf;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long door_loc;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef DoorRec HB_doorlist_T[100];
extern HB_doorlist_T *doorlist_ptr;
#define doorlist ((DoorRec *)door)
#else
extern DoorRec doorlist[100];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DoorRecord33 doors[4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short dotime[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern TimeEnc204 dotime204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char dotime_buf[0x28];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short downshift;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char drawline_flag;
#endif
extern char dropitemprotection;
#ifndef REALMZ_UNIFIED_BUILD
extern short dropped_cnt;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short dropped_count;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short dropped_items[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short dropped_items_33[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DialogPtr dummy;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DialogPtr dummyDialog;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DialogPtr dummy_dlg;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short dung3d_mode;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char dung_dark;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char dung_dir;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char dung_flag_95d4;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char dung_flag_98c8;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char dung_light;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char dung_torch;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long dungx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long dungy;
#endif
extern short duration;
#ifndef REALMZ_UNIFIED_BUILD
extern Enc1Rec enc1;
#endif
extern Enc2Rec enc2;
#ifndef REALMZ_UNIFIED_BUILD
extern char enc2_group[8];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char enc_left;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char enc_mode;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char encountflag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short enemy[12];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle equipbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long errflags;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern FILE *errfp;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect errrect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long exp_dummy;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_explored_T[90][90];
extern HB_explored_T *explored_ptr;
#define explored (*explored_ptr)
#else
extern char explored[90][90];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char extra_loss_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char extra_save33[30];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char extra_save_a9d2[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short extracode[5];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f70d_solid2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f70e_a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f70f_b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f70f_solid;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f710_base;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f712_a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f712_b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f714_a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f714_b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f716_a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f716_b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f718_a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char f718_b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char f721_off;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char fastcombat_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char fastquit;
#endif
extern char fasttrade;
#ifndef REALMZ_UNIFIED_BUILD
extern FInfo fileinfo;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_filename_33_T[256];
extern HB_filename_33_T *filename_33_ptr;
#define filename_33 filename
#else
extern char filename_33[256];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short first_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_07c1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_07cc;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_2240;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_3343;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_3b3e;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_3b3f;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_3b42;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_3c71;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_3c72;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_3f8a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short flag_4010;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_50e5;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_50e9;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_5105;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_5197;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_5198;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_51a8;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_67d2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_e700;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_e74c;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flag_e74d;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char flamestage;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short flashflag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DialogPtr flashwindow;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char fled_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long floorx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long floorx204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long floory;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long floory204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short font2;
#endif
extern char forgettreasure;
extern FILE *fp;
extern FILE *fp2;
#ifndef REALMZ_UNIFIED_BUILD
extern FILE *fp_global_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long freemem;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char fullcolor;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char fumble_disabled;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short fumble_idx_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short fumble_loop;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short fumque[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short fumtotal;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Boolean gAntiAliasing;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gApple;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char gAutoRepeat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle gBackPat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle gBackPat2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gBackPix;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle gBackPixPat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gBackWorld;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gBaseOffset;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gBeast;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gBits;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gBufBytes;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gBufCounter;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gBufSize;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gBufSizeW;
#endif
/* PP4 gChan removed */
#ifndef REALMZ_UNIFIED_BUILD
extern short gChanVol[32];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char *gClipTab;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern CTabHandle gColorTable;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle gCurCtrl;
#endif
#ifndef REALMZ_UNIFIED_BUILD
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gCurTick;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gCurTime;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gCurTrackCount;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern SndDoubleBufferHeader gDBHeader;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gDriverMode;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char gEndReached;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern FInfo gFInfo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gFile;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gFloorPix;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gFloorWorld;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gFreqBase;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned short **gFreqTable;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gHWallsPix;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gHWallsWorld;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char gHasWaitNextEvent;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle gHilite;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gInsChan[64];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gInsVol[64];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Ptr gIntDataPtr;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Ptr gIntDataPtr2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char gLoopMusic;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gMIDIIns[32];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gMIDINote[32];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gMIDIRefNum;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gMIDIVel[32];
#endif
/* PP4 gMadMusic removed */
#ifndef REALMZ_UNIFIED_BUILD
extern short gMadSpeed;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GDHandle gMainDevice;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle gMainPic;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle gMainPic1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle gMainPic2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gMapMenu;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gMasterVol1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gMasterVol2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gMaxTick;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gMenu1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gMenu145;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gMenu146;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gMenu2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gMenu2216;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Handle gMenuBar;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long *gMixBuf16;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short *gMixBuf8;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Ptr gMixOutBuf;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Ptr gMixOutBuf2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gMixTracks;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gMode;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gMusic;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Boolean gMusicEnd;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gNPC;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle gNeutral;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gNumTracks;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gOptions;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gOptionsMenu;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gOrderPos;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gOutBits;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gPL;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gPartitionReader;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gParty;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gPartyMenu;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gPat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gPatIdx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gPatPos;
#endif
/* PP4 gPeriodTable removed */
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gPillarsPix;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gPillarsWorld;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Boolean gPlayMode;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Player3D gPlayer;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char gPlaying;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gQuit33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Boolean gReading;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Boolean gRepeatMusic;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle gRightCtrl;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gSampleRateDiv;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gScenMenu;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gScenMenu_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gScenRes;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gScenario;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle gShadow;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Handle gShopMenuBar;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern SndChannelPtr gSndChan;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern SndChannelPtr gSndChanDB;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gSndOutRef;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gSndRateFixed;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gSound;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle gSpeed;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gSpeedCounter;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern EventRecord gSplashEvent;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Boolean gStereo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gStop204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gStop33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gStop_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gStop_w;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Boolean gSysHeap;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gTempo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gTempoDiv;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gTickCounter;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gTickDiv;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gTrackPan[32];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gTrackVol[32];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char gUseFilter;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char gUseSysHeap;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Ptr gVBLStubPtr;
#endif
#ifndef REALMZ_UNIFIED_BUILD
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gVWallsPix;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gVWallsWorld;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Ptr gVolTable;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr gWindow;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap **gbuff;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap **gbuff1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gbuff1pm;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gbuff2pm;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap **gbuff3d;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gbuff3pm;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap **gdarkPixels;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle gen;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern FILE *gfp;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr gitems;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap gmaps;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap gmaps_bm;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle goitems;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long gold_bonus;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern RGBColor goldcolor;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_gotword_T[256];
extern HB_gotword_T *gotword_ptr;
#define gotword (*gotword_ptr)
#else
extern char gotword[256];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char gotword_33[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern RGBColor greencolor;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle greyPat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle grey_ppat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect greybox;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle greypat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle greyppat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long grow_g;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short gshopitem;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap **gstorePixels;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixMapHandle gthePixels2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap **gthePixels_bm;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gw1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gw2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gw3;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gw4;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GWorldPtr gw5;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern float hardpercent;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char has16Bit;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char hasASC;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char hasSndMgr3;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char hasStereo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short has_action;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char head;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short heldover;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle helms;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char hide;
#endif
extern char hidedesktop;
#ifndef REALMZ_UNIFIED_BUILD
extern short hm1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short hm2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short hm3;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short hm4;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef MonsterRec33 HB_holdover_T[20];
extern HB_holdover_T *holdover_ptr;
#define holdover (*holdover_ptr)
#else
extern MonsterRec33 holdover[20];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef TileDef515 HB_tiledef_515_T[201];
extern HB_tiledef_515_T *tiledef_515_ptr;
#define tiledef_515 (*tiledef_515_ptr)
typedef unsigned char HB_tiledef2_515_T[0x1F68];
extern HB_tiledef2_515_T *tiledef2_515_ptr;
#define tiledef2_515 (*tiledef2_515_ptr)
typedef unsigned char HB_scen_extra_515_T[3150];
extern HB_scen_extra_515_T *scen_extra_515_ptr;
#define scen_extra_515 (*scen_extra_515_ptr)
#define item_bank5_515 ((char *)allsupply)
#else
extern TileDef515 tiledef_515[201];
extern unsigned char tiledef2_515[0x1F68];
extern unsigned char scen_extra_515[3150];
#define item_bank5_515 ((char *)allsupply)
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short holdval;
#endif
extern char horseicon;
#ifndef REALMZ_UNIFIED_BUILD
extern short howhard;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short hp1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short hp2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short hp3;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short hp4;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect iconrect33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short identified;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char in_enc2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char in_horse;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char inbank;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char inboat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char inbooty_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short incombat204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short incombat33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short incombat_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char incombat_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short incombat_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short incombat_w;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short incr_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short incr_w;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char indeathevent;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char indung33;
#endif
extern Rect info;
#ifndef REALMZ_UNIFIED_BUILD
extern DialogPtr info2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short infocombat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern DoorRecord infodoor;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect infosmall;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char innotes;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Boolean inscroll_b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short inspell204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short inspell33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short inspell_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short inspell_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short inspell_w;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char isbeta;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short ischar;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short ischar_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Item33 item33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short item_drop;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short item_vslarge;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short item_vssmall;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short item_weight;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short itemidx;
#endif
extern char iteminfo;
#ifndef REALMZ_UNIFIED_BUILD
extern char iteminfo33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle itemsbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short itemstr_offset;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short itemused;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short itemused204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short journal_idx;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_journal_seen_T[3000];
extern HB_journal_seen_T *journal_seen_ptr;
#define journal_seen (*journal_seen_ptr)
#else
extern char journal_seen[3000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char journalindex2;
#endif
extern short key;
#ifndef REALMZ_UNIFIED_BUILD
extern short key_g;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char keypad_flag_a89f;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char keypad_flag_a947;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_base_hi;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_base_lo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char land_chance[8];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char land_look_idx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_max_wall;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_min_wall;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_pair[8][2];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_rubble_hi;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_rubble_lo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_solid_max;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_solid_min;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_spec_hi;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_spec_lo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char land_tileset;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char land_tree_chance;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char land_tree_delta;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_tree_hi;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char land_tree_lo;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_landmap_T[8100];
extern HB_landmap_T *landmap_ptr;
#define landmap (*landmap_ptr)
#else
extern char landmap[8100];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char landtype33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short last_power[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char last_spell[10][2];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char lastcaste;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char lastdeltax;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char lastdeltay;
#endif
extern char lastgame;
#ifndef REALMZ_UNIFIED_BUILD
extern short lastkey;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short lastpower[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short lastshown;
#endif
extern char lastspell[10][2];
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle leftarrow;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle leftarrowr;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle leftcharacter;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short leftscroll;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short leftshift;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char levitate_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char levitate_redraw;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short lg33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short lg_33;
#endif
extern PixPatHandle light;
#ifndef REALMZ_UNIFIED_BUILD
extern RGBColor lightgrey;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle lightgrey_ppat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap linebm;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect liner1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect liner2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char linex;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char liney;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect lookrect;
#endif
extern short lookupicontable[25][3];
extern short loop;
#ifndef REALMZ_UNIFIED_BUILD
extern short loop_g;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char lowdisk;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char lowdiskspace;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char lr_party;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char macro;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char *madHeaderPtr;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle magic;
#endif
extern char manualbandage;
#ifndef REALMZ_UNIFIED_BUILD
extern char map_e808[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char map_e812[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char map_known[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect maprect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle maps_menu;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short mapshiftx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short mapshifty;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char mapstats2[22][2];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap maskbits;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr mat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short maxControlValue;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char maxchan;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long maxlevel;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short maxmonsters;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char maxsnd;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char md_suffix;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle melee;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char memoryspell;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short memoryspell204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long menuChoice;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef short HB_menupos_T[256];
extern HB_menupos_T *menupos_ptr;
#define menupos (*menupos_ptr)
#else
extern short menupos[256];
#endif
extern short messageafter;
#ifndef REALMZ_UNIFIED_BUILD
extern short middle;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short midi_vol[32];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short minControlValue;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef MonRec33 HB_mon33_T[100];
extern HB_mon33_T *mon33_ptr;
#define mon33 (*mon33_ptr)
#else
extern MonRec33 mon33[100];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char mon_alive_cnt;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short mon_group;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char mon_target_idx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char mon_turn_idx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle moneybut;
#endif
extern MonsterRecord33 monpick;
#ifndef REALMZ_UNIFIED_BUILD
extern MonsterRecord204 monpick204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MonRec33 monpick33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char monpos33[100][2];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char monpos_flag;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef MonRec2 HB_monster2_T[100];
extern HB_monster2_T *monster2_ptr;
#define monster2 (*monster2_ptr)
#else
extern MonRec2 monster2[100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef MonsterRecord204 HB_monster204_T[100];
extern HB_monster204_T *monster204_ptr;
#define monster204 (*monster204_ptr)
#else
extern MonsterRecord204 monster204[100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef MonsterRec33 HB_monster33_T[100];
extern HB_monster33_T *monster33_ptr;
#define monster33 (*monster33_ptr)
#else
extern MonsterRec33 monster33[100];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle monsterbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short monstercastblock;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short monstercasting;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char monsterset;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short monsterturn204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short monsterturn_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short monsterturn_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char monsterup;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char monsterup_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle movelook;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char multiview;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern OSType musicFileType;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char music_active;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char music_disabled;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char music_off;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char music_on;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle musicmenu;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char musicplaying;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short musictoggle[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned short musictracks;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short musicvol;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char mute_a4a7;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Handle myMenuBar;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle myPixPat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char name_extra_str[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char needdungeonupdate;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char needupdate_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char no_gamma;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char no_moveback;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char noattackfriend;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char nodelay;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char nodispose;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char nofade;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char nofumble_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern CCrsrHandle nokeys;
#endif
extern char nomusic;
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle non;
#endif
extern char nosound;
#ifndef REALMZ_UNIFIED_BUILD
extern short nospell204;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef NoteRecord204 HB_note204_T;
extern HB_note204_T *note204_ptr;
#define note204 (*note204_ptr)
#else
extern NoteRecord204 note204;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_note_buf204_T[0x10C];
extern HB_note_buf204_T *note_buf204_ptr;
#define note_buf204 (*note_buf204_ptr)
#else
extern char note_buf204[0x10C];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_note_buf33_T[0x10C];
extern HB_note_buf33_T *note_buf33_ptr;
#define note_buf33 (*note_buf33_ptr)
#else
extern char note_buf33[0x10C];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern CCrsrHandle notecursor;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef MonsterRec33 HB_npc_T[6];
extern HB_npc_T *npc_ptr;
#define npc (*npc_ptr)
#else
extern MonsterRec33 npc[6];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef NpcRecord33 HB_npc33_T[6];
extern HB_npc33_T *npc33_ptr;
#define npc33 (*npc33_ptr)
#else
extern NpcRecord33 npc33[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char nspells[7];
#endif
extern char numchannel;
#ifndef REALMZ_UNIFIED_BUILD
extern char numchannel33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short numdropped_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char numenemy;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short numenemy_w;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short numfoes;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char numhandles_a49b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char numitems_g;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short nummon204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short nummon33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char nummon_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short nummon_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short nummon_w;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short numnpc;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short numnpcs;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char numsound;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Ptr oldCopyBits;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern RgnHandle oldGrayRgn;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short oldMBarHeight;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned long oldflametick;
#endif
extern short oldspeed;
#ifndef REALMZ_UNIFIED_BUILD
extern char oldspellx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char oldspelly;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long oldtime;
#endif
extern short oldvolume;
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle on;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char onlynpcs;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle orderbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char orderlist[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short origvol;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr otherwin_a43c;
#endif
extern DialogPtr party;
#ifndef REALMZ_UNIFIED_BUILD
extern char party_fled;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char party_icon_9927;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char party_lost;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char party_pict;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char partyattacked_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char partyflag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char partyflag_2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char partyicon;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle pic203;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle picButton;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle picGen;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle picLightYellow2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PicHandle pic_handle;
#endif
extern short pick;
#ifndef REALMZ_UNIFIED_BUILD
extern RgnHandle pictbox[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short poisoned;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short poisoned204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long pool_add[3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle poolshop;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short poss;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short poss204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char pref[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char pref_buf[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char pref_c75;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MenuHandle prefer;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short prevtile[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char prevx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char prevy;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char putup;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char q33[112];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short q_idx;
#endif
extern QueRecord que[60];
#ifdef REALMZ_UNIFIED_BUILD
typedef QueRecord33 HB_que33_T[60];
extern HB_que33_T *que33_ptr;
#define que33 (*que33_ptr)
#else
extern QueRecord33 que33[60];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char quest[128];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char quest_flag[128];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char quest_val;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char questflags[130];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short quetodo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char quickcast_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short quickmode;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect quickrect;
#endif
extern char quickshow;
#ifndef REALMZ_UNIFIED_BUILD
extern unsigned char quickslot_b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short quickspell;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef QuickSpellEntry HB_quickspells_T[10][10];
extern HB_quickspells_T *quickspells_ptr;
#define quickspells (*quickspells_ptr)
#else
extern QuickSpellEntry quickspells[10][10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long randSeed;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char rand_enabled;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short rand_rect[20][4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short rand_tiles[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short rand_xy[20][2];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef RandLevel33 HB_randlevel33_T;
extern HB_randlevel33_T *randlevel33_ptr;
#define randlevel33 (*(RandLevel33 *)&randlevel)
#else
extern RandLevel33 randlevel33;
#endif
extern char range[112];
#ifndef REALMZ_UNIFIED_BUILD
extern char reRender;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char rec1_0b38[0x6A];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char rec2_0b38[0xA0];
#endif
extern long reclevel[5];
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle redpat;
#endif
extern char reducesound;
#ifndef REALMZ_UNIFIED_BUILD
extern char reducesound33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long reg_check_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char reg_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char reg_flag_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern FILE *reg_fp;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char reg_name_buf[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char reg_name_cur[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long reg_num_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char reg_ok;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char reg_override;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long reg_serial;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long reg_serial_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char reg_status_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short regenerate;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short regenerate204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short regflag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long regflags;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef Str255 HB_regname_T;
extern HB_regname_T *regname_ptr;
#define regname (*regname_ptr)
#else
extern Str255 regname;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char regname33[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char regname_33[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char regname_buf[40];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long regnum;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long regserial;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short reply204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short reply33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short reply_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short reply_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short resetvolume;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect resultrect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char revertgame;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle rightarrow;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle rightarrowr;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle rightcharacter;
#endif
extern char rotate;
#ifndef REALMZ_UNIFIED_BUILD
extern short round_trigger;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short save_bonus_flag;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_save_buf_3000_T[3000];
extern HB_save_buf_3000_T *save_buf_3000_ptr;
#define save_buf_3000 (*save_buf_3000_ptr)
#else
extern char save_buf_3000[3000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_save_extra2_T[0x1068];
extern HB_save_extra2_T *save_extra2_ptr;
#define save_extra2 (*save_extra2_ptr)
#else
extern char save_extra2[0x1068];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short save_extra3[2];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char save_flag_c1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short save_opts[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GDHandle savedDevice33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern CGrafPtr savedPort33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GrafPtr savedPortGlobal;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short saved_a[8];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short saved_b[8];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char savemoneyflag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long scen_key1_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long scen_key2_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short scen_num_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char scenario_md_num;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef unsigned char HB_scenario_title_T[256];
extern HB_scenario_title_T *scenario_title_ptr;
#define scenario_title (*scenario_title_ptr)
#else
extern unsigned char scenario_title[256];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr screen;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap screenBits;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short screenHeight;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short screenWidth;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short scribing33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short scribing_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short scribing_w;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle search;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle searchbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char secret_abort_98c9;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char seemless;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define seen explored
#define gSpellMenu gScenario
typedef short HB_tempfield_T[90][90];
extern HB_tempfield_T *tempfield_ptr;
#else
extern char seen[90][90];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char seenit;
#endif
extern long serial;
#ifndef REALMZ_UNIFIED_BUILD
extern long serial33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle shareshop;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short shop;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_shop_counts_T[1000];
extern HB_shop_counts_T *shop_counts_ptr;
#define shop_counts (*shop_counts_ptr)
#else
extern char shop_counts[1000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char shop_flag_a9f0;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short shop_inflation;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef short HB_shop_items_T[1000];
extern HB_shop_items_T *shop_items_ptr;
#define shop_items (*shop_items_ptr)
#else
extern short shop_items[1000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short shop_step;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle shopbgpat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern RGBColor shopcolor;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle shopctl_f17e;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char shopdir;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short shopindex;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef short HB_shopitems_T[1000];
extern HB_shopitems_T *shopitems_ptr;
#define shopitems (*shopitems_ptr)
#else
extern short shopitems[1000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle shopitemsvert;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short shopselection;
#endif
extern char showbleedmessage;
extern char showcast;
extern char showcaste;
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle showconditionbut;
#endif
extern char showdescript;
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle showitembut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle showitems;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern CIconHandle showmagic;
#endif
extern char shownextroundmessage;
#ifndef REALMZ_UNIFIED_BUILD
extern char showreg;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long showserial;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect showspell;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char showspellhelp_a4a8;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char site_buf[10][10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect sizestore;
#endif
extern short skip;
#ifndef REALMZ_UNIFIED_BUILD
extern short skip_s;
#endif
extern short skiptest;
#ifndef REALMZ_UNIFIED_BUILD
extern SndChannelPtr sndchan[8];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short snderr33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Handle sndhandle33[4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char soundchan[4];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char soundoff;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short soundon;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short soundvol;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short specdamage;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short special_enc;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char speedmode;
#endif
extern Rect spell;
#ifndef REALMZ_UNIFIED_BUILD
extern short spell_active_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spell_allow_camp;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spell_bonus;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short spell_caste_idx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short spell_cost;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spell_e18;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spell_e1b;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spell_e1c;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spell_f44;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spell_f45;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spell_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short spell_lvl_idx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short spell_num_idx;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_spellarea33_T[882];
extern HB_spellarea33_T *spellarea33_ptr;
#define spellarea33 (*spellarea33_ptr)
#else
extern char spellarea33[882];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_spelldata33_T[12600];
extern HB_spelldata33_T *spelldata33_ptr;
#define spelldata33 (*spelldata33_ptr)
#else
extern char spelldata33[12600];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef SpellField204 HB_spellfield204_T[60];
extern HB_spellfield204_T *spellfield204_ptr;
#define spellfield204 (*spellfield204_ptr)
#else
extern SpellField204 spellfield204[60];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef SpellField33 HB_spellfield33_T[20];
extern HB_spellfield33_T *spellfield33_ptr;
#define spellfield33 (*spellfield33_ptr)
#else
extern SpellField33 spellfield33[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spellinfo_queicon;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern SpellRec spellinfo_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spelllook1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char spellmask[2][7][7];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect spellrect2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect splash_rect_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr splash_win_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long startinfo[5];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char stepdx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char stepdy;
#endif
extern CCrsrHandle stop;
#ifndef REALMZ_UNIFIED_BUILD
extern short stringindex;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char summon_mode;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char summon_side;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char summon_src;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char summonid;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle supplies;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char suspended;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long swap_pending[3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char swap_pending_flag;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle swapbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char swapchar;
#endif
extern char target[40][2];
#ifndef REALMZ_UNIFIED_BUILD
extern char target_g[20][2];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char tarindex;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MonsterRecord33 temp_mon;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tempfield[1][90];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short temple_id;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short templecost;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MonsterRec33 tempmon;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long tempvalue;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short textfont204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle theControl;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short theItem;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short theMenu;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short thePart;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern GrafPtr thePort;
#endif
extern Str255 theString;
#ifdef REALMZ_UNIFIED_BUILD
typedef short HB_theshop_id_T[1000];
extern HB_theshop_id_T *theshop_id_ptr;
#define theshop_id (*theshop_id_ptr)
#else
extern short theshop_id[1000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_theshop_num_T[1000];
extern HB_theshop_num_T *theshop_num_ptr;
#define theshop_num (*theshop_num_ptr)
#else
extern char theshop_num[1000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char thief_mod[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short thief_tumblers;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tile_base[1][3][3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tile_custom4[1][3][3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tile_flag_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tile_road[1][3][3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tile_spec1[1][3][3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tile_spec2[1][3][3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tile_spec3[1][3][3];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern TimeEncRecord33 timeenc;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Rect tiny[24];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef TodoQue33 HB_todoque33_T[20];
extern HB_todoque33_T *todoque33_ptr;
#define todoque33 (*todoque33_ptr)
#else
extern TodoQue33 todoque33[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short todoqueindex;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short topshift;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle torch;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle torchbut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern long totalexp;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef char HB_trace_T[3][110];
extern HB_trace_T *trace_ptr;
#define trace (*trace_ptr)
#else
extern char trace[3][110];
#endif
extern char track[112];
#ifndef REALMZ_UNIFIED_BUILD
extern short track_disable[10];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle tradebut;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char traitorcount;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short treasure_data[24];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short treasure_exp;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short treasure_gems;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short treasure_gold;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short treasure_items[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short treasure_jew;
#endif
extern short ttt;
#ifndef REALMZ_UNIFIED_BUILD
extern ControlHandle turn;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char turnundead_avail;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern Tyme204 tyme204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern TymeStruct33 tyme33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tyme_day;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short tyme_yday;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short undead33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short undead_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char undox204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char undoy204;
#endif
extern char up;
#ifndef REALMZ_UNIFIED_BUILD
extern char up_g;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char updatedir;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char use3d;
#endif
extern char usedefaultfont;
extern char usehashmarks;
extern char usenpc;
#ifndef REALMZ_UNIFIED_BUILD
extern char usescroll;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char var_07d8[0x28];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char var_081c[3000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short var_20ee;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char var_3560[6];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short var_3b48;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char var_41da[0x28];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char var_5196[0x1e];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char var_51a8;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char var_51ba[0x1068];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short var_56a6[2];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef Str255 HB_versionstr_T;
extern HB_versionstr_T *versionstr_ptr;
#define versionstr (*versionstr_ptr)
#else
extern Str255 versionstr;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef Str255 HB_verstr33_T;
extern HB_verstr33_T *verstr33_ptr;
#define verstr33 (*verstr33_ptr)
#else
extern Str255 verstr33;
#endif
extern short vibtab[64];
#ifndef REALMZ_UNIFIED_BUILD
extern short viewdung[14];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern char viewtype;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short vm1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short vm2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short vm3;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short vm4;
#endif
extern short volume;
#ifndef REALMZ_UNIFIED_BUILD
extern short vp1;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short vp2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short vp3;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short vp4;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short vviewdung[10];
#endif
extern ControlHandle weapons;
#ifndef REALMZ_UNIFIED_BUILD
extern DialogPtr whichDialog;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short whichchar;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle whitepat;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short width;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr win_3f58;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern WindowPtr win_4052;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short winx;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short winx_a4c8;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short winy;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern short winy_a4c6;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern RGBColor yellowcolor_33;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern PixPatHandle yellowpat;
#endif

#ifdef REALMZ_UNIFIED_BUILD
typedef MonsterRecord HB_monster_T[100];
extern HB_monster_T *monster_ptr;
#define monster (*monster_ptr)
#else
extern MonsterRecord monster[100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef SpellField HB_spellfield_T[60];
extern HB_spellfield_T *spellfield_ptr;
#define spellfield (*spellfield_ptr)
#else
extern SpellField spellfield[60];
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MCEntryPtr oldmcinfo;
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern MCEntryPtr newmcinfo;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef LastSpellSlot HB_lastspell33_T[6];
extern HB_lastspell33_T *lastspell33_ptr;
#define lastspell33 (*lastspell33_ptr)
#else
extern LastSpellSlot lastspell33[6];
#endif

#define CHAR_EXP(idx)    (*(long *)((char *)&c[idx] + 0x44))
#define CHAR_TOGGLE(idx) (*(char *)&c[idx].pad6a2)

#define LINE_SPACING_TEXT 15
#define PREF_RES_ID 128

typedef struct {
	short delayspeed;
	short oldspeed;
	short oldvolume;
	short volume;
	char defaultspell;
	char showcast;
	char usehashmarks;
	char numchannel;
	char lastgame;
	char horseicon;
	char dropitemprotection;
	char forgettreasure;
	char fasttrade;
	char autocash;
	char autojoin;
	char autoid;
	char usedefaultfont;
	char colormenus;
	char showcaste;
	char reducesound;
	char showdescript;
	char quickshow;
	char hidedesktop;
	char manualbandage;
	char showbleedmessage;
	char shownextroundmessage;
	char auto256;
	char iteminfo;
	char autoweapswitch;
	char nomusic;
	char usenpc;
	char castonfriends;
	char allowfumble;
	char allowunique;
	short defaultfont;
	long serial;
	Str255 name_str;
	char autonote;
	char blank1;
	char blank2;
	char blank3;
	short blank4;
	short blank5;
	short blank6;
	short blank7;
	short blank8;
	short blank9;
	short blank10;
	short blank11; /* Realmz 8r1: PrefRecord33 grew 0x13E -> 0x140 */
} PrefRecord33, *PrefPtr33, **PrefHandle33;

#define MON monster33
#define MON2 monster2
#define ITEM_ID      (*(short *)((char *)&item + 0x02))
#define ITEM_MAT     (*(short *)((char *)&item + 0x08))
#define ITEM_VSSMALL (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE (*(short *)((char *)&item + 0x48))
#define ITEM_HEAT    (*(short *)((char *)&item + 0x4A))
#define ITEM_COLD    (*(short *)((char *)&item + 0x4C))
#define ITEM_ELEC    (*(short *)((char *)&item + 0x4E))
#define ITEM_VSUNDEAD (*(short *)((char *)&item + 0x50))
#define ITEM_VSDD    (*(short *)((char *)&item + 0x52))
#define ITEM_VSEVIL  (*(short *)((char *)&item + 0x54))
#define ITEM_SP3     (*(short *)((char *)&item + 0x5A))
#define ITEM_SP4     (*(short *)((char *)&item + 0x5C))
#define ITEM_SP5     (*(short *)((char *)&item + 0x5E))
#define thief        (*(ThiefRecord *)treasure_buf)
#define spellinfo2   (*(SpellInfo33 *)spellinfo)
#define monsterturn  monsterturn_33


#ifdef REALMZ_UNIFIED_BUILD
typedef struct {
	short Appl_Rsrc_Fork_Ref_Num;
	short GlobalLeft;
	short GlobalTop;
	Rect LEFT_PILLAR_RECT[4];
	short ** NoteTable[10];
	Rect PILLAR_RECT_SOURCE[4];
	Rect RIGHT_PILLAR_RECT[4];
	unsigned char * SamplePtr[10];
	char Stopmusic;
	Rect VERTDEST[10];
	Rect VERTSOURCE[3][10];
	Rect WALL1[4];
	Rect WALL2[4];
	Rect WALL3[4];
	Rect WALL4[4];
	Rect WALLDEST[14];
	DialogPtr about_dlg;
	short actiontaken[8];
	short actiontaken_33[8];
	char active_mon;
	char active_target;
	short adjdam;
	char aimindex;
	char allowdup;
	char alt_cursor_flag;
	char alt_md_num;
	CCrsrHandle altcursor;
	short applResRef;
	long appnum;
	long appnum33;
	CCrsrHandle ask;
	char attackloop;
	char autocombat[10];
	ControlHandle autoctrl[10];
	ControlHandle autoone[6];
	char autoswitchmelee;
	char back_saved;
	PixPatHandle backpat;
	Rect backrect;
	long bankmoney[3];
	ControlHandle barbut;
	char basepath[64];
	short battlenum;
	char behind;
	Rect bigspellrect;
	char blank;
	char blankround;
	short blankround_33;
	BitMap bm288;
	short boatbumps;
	Rect bodyrect;
	short booty_extra;
	short booty_items[20];
	ControlHandle btn_a3ac;
	ControlHandle btn_a3bc;
	ControlHandle btn_a3c0;
	ControlHandle btn_a3c4;
	ControlHandle btn_a3cc;
	ControlHandle btn_a3d0;
	ControlHandle btn_a3e4;
	ControlHandle btn_a3e8;
	ControlHandle btn_a3ec;
	ControlHandle btn_a3f0;
	ControlHandle btn_items;
	ControlHandle btn_turn;
	ControlHandle btn_weapon;
	char * buf_ed1c;
	Rect buttons;
	ControlHandle campbut;
	WindowPtr campwindow;
	short canundo;
	short canundo204;
	char canundo_33;
	char cast_count_a49b;
	ControlHandle castbut;
	char caster_d58;
	char caster_flag;
	ControlHandle castspellsbut;
	char char_casted[10];
	char char_extra6[6];
	short char_extra_1e0_unused;
	short char_ground[10];
	char charactive[6];
	ControlHandle charbut;
	ControlHandle charitemsvert;
	ControlHandle charmainbut;
	Rect charrects[6][10];
	Rect charselectrect;
	short charunder[10];
	Rect chr;
	char cleanage;
	char clerical_ok;
	char combat_abort;
	char combat_drawn_flag;
	short combat_flag_auto;
	short combat_round;
	Rect combatbtnrect;
	ControlHandle combatitem;
	char combatround;
	char commandkey;
	long compactResult;
	ControlHandle compbut[6];
	char compcast;
	char compctrl[6];
	MenuHandle copy_menu;
	Handle copywright;
	short coward;
	char ctd3_buf[0x28];
	short ctd3_rec[20];
	ControlHandle ctrl_213a;
	ControlHandle ctrl_213e;
	ControlHandle ctrl_2142;
	ControlHandle ctrl_2146;
	ControlHandle ctrl_214e;
	ControlHandle ctrl_2152;
	ControlHandle ctrl_2156;
	ControlHandle ctrl_215a;
	ControlHandle ctrl_215e;
	ControlHandle ctrl_217a;
	ControlHandle ctrl_217e;
	ControlHandle ctrl_2182;
	ControlHandle ctrl_2186;
	ControlHandle ctrl_2192;
	ControlHandle ctrl_21b6;
	ControlHandle ctrl_21ba;
	ControlHandle ctrl_21be;
	ControlHandle ctrl_21c2;
	ControlHandle ctrl_f17e;
	short curControlValue;
	char cur_mode;
	char curchan;
	DoorRec curdoor;
	short curdoor_idx;
	WindowPtr curitemswindow;
	char currentDepth;
	short currentplay;
	short dam_type;
	PixPatHandle dark;
	Rect dark_src_rect;
	RGBColor darkgrey;
	PixPatHandle darkgrey_ppat;
	DeathQueueEntry deathq[10];
	short deathq_count;
	short deathq_flag;
	short deathq_mon;
	char delaywho;
	char deltay;
	char demo;
	ControlHandle departshop;
	short depth;
	char development;
	short didattack;
	short didattack204;
	short didattack_33;
	short didattack_s;
	short difficulty;
	float diffmult;
	CCrsrHandle dir_cursor;
	char disarm_ok;
	char displaytag;
	DialogPtr dlg_4bca;
	char doingque;
	DoorRecord33 door_buf;
	long door_loc;
	DoorRecord33 doors[4];
	short dotime[6];
	TimeEnc204 dotime204;
	char dotime_buf[0x28];
	short downshift;
	char drawline_flag;
	short dropped_cnt;
	short dropped_count;
	short dropped_items[20];
	short dropped_items_33[20];
	DialogPtr dummy;
	DialogPtr dummyDialog;
	DialogPtr dummy_dlg;
	short dung3d_mode;
	char dung_dark;
	char dung_dir;
	char dung_flag_95d4;
	char dung_flag_98c8;
	char dung_light;
	char dung_torch;
	long dungx;
	long dungy;
	Enc1Rec enc1;
	char enc2_group[8];
	char enc_left;
	char enc_mode;
	char encountflag;
	short enemy[12];
	ControlHandle equipbut;
	long errflags;
	FILE * errfp;
	Rect errrect;
	long exp_dummy;
	char extra_loss_flag;
	char extra_save33[30];
	char extra_save_a9d2[10];
	short extracode[5];
	unsigned char f70d_solid2;
	unsigned char f70e_a;
	unsigned char f70f_b;
	unsigned char f70f_solid;
	unsigned char f710_base;
	unsigned char f712_a;
	unsigned char f712_b;
	unsigned char f714_a;
	unsigned char f714_b;
	unsigned char f716_a;
	unsigned char f716_b;
	unsigned char f718_a;
	unsigned char f718_b;
	char f721_off;
	char fastcombat_flag;
	char fastquit;
	FInfo fileinfo;
	short first_s;
	char flag_07c1;
	char flag_07cc;
	char flag_2240;
	char flag_3343;
	char flag_3b3e;
	char flag_3b3f;
	char flag_3b42;
	char flag_3c71;
	char flag_3c72;
	char flag_3f8a;
	short flag_4010;
	char flag_50e5;
	char flag_50e9;
	char flag_5105;
	char flag_5197;
	char flag_5198;
	char flag_51a8;
	char flag_67d2;
	char flag_e700;
	char flag_e74c;
	char flag_e74d;
	char flamestage;
	short flashflag;
	DialogPtr flashwindow;
	char fled_flag;
	long floorx;
	long floorx204;
	long floory;
	long floory204;
	short font2;
	FILE * fp_global_33;
	long freemem;
	char fullcolor;
	char fumble_disabled;
	short fumble_idx_33;
	short fumble_loop;
	short fumque[20];
	short fumtotal;
	Boolean gAntiAliasing;
	MenuHandle gApple;
	char gAutoRepeat;
	PixPatHandle gBackPat;
	PixPatHandle gBackPat2;
	PixMapHandle gBackPix;
	PixPatHandle gBackPixPat;
	GWorldPtr gBackWorld;
	long gBaseOffset;
	MenuHandle gBeast;
	short gBits;
	long gBufBytes;
	long gBufCounter;
	long gBufSize;
	short gBufSizeW;
	short gChanVol[32];
	unsigned char * gClipTab;
	CTabHandle gColorTable;
	ControlHandle gCurCtrl;
	long gCurTick;
	short gCurTime;
	short gCurTrackCount;
	SndDoubleBufferHeader gDBHeader;
	short gDriverMode;
	char gEndReached;
	FInfo gFInfo;
	MenuHandle gFile;
	PixMapHandle gFloorPix;
	GWorldPtr gFloorWorld;
	long gFreqBase;
	unsigned short ** gFreqTable;
	PixMapHandle gHWallsPix;
	GWorldPtr gHWallsWorld;
	char gHasWaitNextEvent;
	PixPatHandle gHilite;
	short gInsChan[64];
	short gInsVol[64];
	Ptr gIntDataPtr;
	Ptr gIntDataPtr2;
	char gLoopMusic;
	short gMIDIIns[32];
	short gMIDINote[32];
	short gMIDIRefNum;
	short gMIDIVel[32];
	short gMadSpeed;
	GDHandle gMainDevice;
	PicHandle gMainPic;
	PicHandle gMainPic1;
	PicHandle gMainPic2;
	MenuHandle gMapMenu;
	short gMasterVol1;
	short gMasterVol2;
	long gMaxTick;
	MenuHandle gMenu1;
	MenuHandle gMenu145;
	MenuHandle gMenu146;
	MenuHandle gMenu2;
	MenuHandle gMenu2216;
	Handle gMenuBar;
	long * gMixBuf16;
	short * gMixBuf8;
	Ptr gMixOutBuf;
	Ptr gMixOutBuf2;
	short gMixTracks;
	short gMode;
	MenuHandle gMusic;
	Boolean gMusicEnd;
	MenuHandle gNPC;
	PixPatHandle gNeutral;
	short gNumTracks;
	MenuHandle gOptions;
	MenuHandle gOptionsMenu;
	short gOrderPos;
	short gOutBits;
	short gPL;
	short gPartitionReader;
	MenuHandle gParty;
	MenuHandle gPartyMenu;
	short gPat;
	short gPatIdx;
	short gPatPos;
	PixMapHandle gPillarsPix;
	GWorldPtr gPillarsWorld;
	Boolean gPlayMode;
	Player3D gPlayer;
	char gPlaying;
	short gQuit33;
	Boolean gReading;
	Boolean gRepeatMusic;
	ControlHandle gRightCtrl;
	long gSampleRateDiv;
	MenuHandle gScenMenu;
	MenuHandle gScenMenu_33;
	short gScenRes;
	MenuHandle gScenario;
	PixPatHandle gShadow;
	Handle gShopMenuBar;
	SndChannelPtr gSndChan;
	SndChannelPtr gSndChanDB;
	long gSndOutRef;
	long gSndRateFixed;
	MenuHandle gSound;
	MenuHandle gSpeed;
	short gSpeedCounter;
	EventRecord gSplashEvent;
	Boolean gStereo;
	short gStop204;
	short gStop33;
	short gStop_s;
	short gStop_w;
	Boolean gSysHeap;
	short gTempo;
	short gTempoDiv;
	long gTickCounter;
	long gTickDiv;
	short gTrackPan[32];
	short gTrackVol[32];
	char gUseFilter;
	char gUseSysHeap;
	Ptr gVBLStubPtr;
	PixMapHandle gVWallsPix;
	GWorldPtr gVWallsWorld;
	Ptr gVolTable;
	WindowPtr gWindow;
	BitMap ** gbuff;
	BitMap ** gbuff1;
	PixMapHandle gbuff1pm;
	PixMapHandle gbuff2pm;
	BitMap ** gbuff3d;
	PixMapHandle gbuff3pm;
	BitMap ** gdarkPixels;
	PicHandle gen;
	FILE * gfp;
	WindowPtr gitems;
	BitMap gmaps;
	BitMap gmaps_bm;
	ControlHandle goitems;
	long gold_bonus;
	RGBColor goldcolor;
	char gotword_33[40];
	RGBColor greencolor;
	PixPatHandle greyPat;
	PixPatHandle grey_ppat;
	Rect greybox;
	PixPatHandle greypat;
	PixPatHandle greyppat;
	long grow_g;
	short gshopitem;
	BitMap ** gstorePixels;
	PixMapHandle gthePixels2;
	BitMap ** gthePixels_bm;
	GWorldPtr gw1;
	GWorldPtr gw2;
	GWorldPtr gw3;
	GWorldPtr gw4;
	GWorldPtr gw5;
	float hardpercent;
	char has16Bit;
	char hasASC;
	char hasSndMgr3;
	char hasStereo;
	short has_action;
	char head;
	short heldover;
	ControlHandle helms;
	char hide;
	short hm1;
	short hm2;
	short hm3;
	short hm4;
	short holdval;
	short howhard;
	short hp1;
	short hp2;
	short hp3;
	short hp4;
	Rect iconrect33;
	short identified;
	char in_enc2;
	char in_horse;
	char inbank;
	char inboat;
	char inbooty_33;
	short incombat204;
	short incombat33;
	short incombat_33;
	char incombat_flag;
	short incombat_s;
	short incombat_w;
	short incr_33;
	short incr_w;
	char indeathevent;
	char indung33;
	DialogPtr info2;
	short infocombat;
	DoorRecord infodoor;
	Rect infosmall;
	char innotes;
	Boolean inscroll_b;
	short inspell204;
	short inspell33;
	short inspell_33;
	short inspell_s;
	short inspell_w;
	char isbeta;
	short ischar;
	short ischar_s;
	Item33 item33;
	short item_drop;
	short item_vslarge;
	short item_vssmall;
	short item_weight;
	short itemidx;
	char iteminfo33;
	ControlHandle itemsbut;
	short itemstr_offset;
	short itemused;
	short itemused204;
	short journal_idx;
	char journalindex2;
	short key_g;
	char keypad_flag_a89f;
	char keypad_flag_a947;
	unsigned char land_base_hi;
	unsigned char land_base_lo;
	char land_chance[8];
	char land_look_idx;
	unsigned char land_max_wall;
	unsigned char land_min_wall;
	unsigned char land_pair[8][2];
	unsigned char land_rubble_hi;
	unsigned char land_rubble_lo;
	unsigned char land_solid_max;
	unsigned char land_solid_min;
	unsigned char land_spec_hi;
	unsigned char land_spec_lo;
	char land_tileset;
	char land_tree_chance;
	char land_tree_delta;
	unsigned char land_tree_hi;
	unsigned char land_tree_lo;
	char landtype33;
	short last_power[10];
	char last_spell[10][2];
	char lastcaste;
	char lastdeltax;
	char lastdeltay;
	short lastkey;
	short lastpower[10];
	short lastshown;
	ControlHandle leftarrow;
	ControlHandle leftarrowr;
	ControlHandle leftcharacter;
	short leftscroll;
	short leftshift;
	char levitate_flag;
	char levitate_redraw;
	short lg33;
	short lg_33;
	RGBColor lightgrey;
	PixPatHandle lightgrey_ppat;
	BitMap linebm;
	Rect liner1;
	Rect liner2;
	char linex;
	char liney;
	Rect lookrect;
	short loop_g;
	char lowdisk;
	char lowdiskspace;
	char lr_party;
	char macro;
	char * madHeaderPtr;
	ControlHandle magic;
	char map_e808[10];
	char map_e812[10];
	char map_known[20];
	Rect maprect;
	MenuHandle maps_menu;
	short mapshiftx;
	short mapshifty;
	unsigned char mapstats2[22][2];
	BitMap maskbits;
	WindowPtr mat;
	short maxControlValue;
	char maxchan;
	long maxlevel;
	short maxmonsters;
	char maxsnd;
	char md_suffix;
	ControlHandle melee;
	char memoryspell;
	short memoryspell204;
	long menuChoice;
	short middle;
	short midi_vol[32];
	short minControlValue;
	char mon_alive_cnt;
	short mon_group;
	char mon_target_idx;
	char mon_turn_idx;
	ControlHandle moneybut;
	MonsterRecord204 monpick204;
	MonRec33 monpick33;
	char monpos33[100][2];
	char monpos_flag;
	ControlHandle monsterbut;
	short monstercastblock;
	short monstercasting;
	char monsterset;
	short monsterturn204;
	short monsterturn_33;
	short monsterturn_s;
	char monsterup;
	char monsterup_33;
	ControlHandle movelook;
	char multiview;
	OSType musicFileType;
	char music_active;
	char music_disabled;
	char music_off;
	char music_on;
	MenuHandle musicmenu;
	char musicplaying;
	short musictoggle[20];
	unsigned short musictracks;
	char mute_a4a7;
	Handle myMenuBar;
	PixPatHandle myPixPat;
	char name_extra_str[40];
	char needdungeonupdate;
	char needupdate_flag;
	char no_gamma;
	char no_moveback;
	char noattackfriend;
	char nodelay;
	char nodispose;
	char nofade;
	char nofumble_33;
	CCrsrHandle nokeys;
	PicHandle non;
	short nospell204;
	CCrsrHandle notecursor;
	char nspells[7];
	char numchannel33;
	short numdropped_33;
	char numenemy;
	short numenemy_w;
	short numfoes;
	char numhandles_a49b;
	char numitems_g;
	short nummon204;
	short nummon33;
	char nummon_33;
	short nummon_s;
	short nummon_w;
	short numnpc;
	short numnpcs;
	char numsound;
	Ptr oldCopyBits;
	RgnHandle oldGrayRgn;
	short oldMBarHeight;
	unsigned long oldflametick;
	char oldspellx;
	char oldspelly;
	long oldtime;
	char onlynpcs;
	ControlHandle orderbut;
	char orderlist[10];
	short origvol;
	WindowPtr otherwin_a43c;
	char party_fled;
	char party_icon_9927;
	char party_lost;
	char party_pict;
	char partyattacked_33;
	char partyflag;
	char partyflag_2;
	char partyicon;
	PicHandle pic203;
	PicHandle picButton;
	PicHandle picGen;
	PicHandle picLightYellow2;
	PicHandle pic_handle;
	RgnHandle pictbox[6];
	short poisoned;
	short poisoned204;
	long pool_add[3];
	ControlHandle poolshop;
	short poss;
	short poss204;
	char pref[40];
	char pref_buf[40];
	char pref_c75;
	MenuHandle prefer;
	short prevtile[10];
	char prevx;
	char prevy;
	char putup;
	char q33[112];
	short q_idx;
	char quest[128];
	char quest_flag[128];
	char quest_val;
	char questflags[130];
	short quetodo;
	char quickcast_flag;
	short quickmode;
	Rect quickrect;
	unsigned char quickslot_b;
	short quickspell;
	long randSeed;
	char rand_enabled;
	short rand_rect[20][4];
	short rand_tiles[20];
	short rand_xy[20][2];
	char reRender;
	char rec1_0b38[0x6A];
	char rec2_0b38[0xA0];
	PixPatHandle redpat;
	char reducesound33;
	long reg_check_33;
	char reg_flag;
	char reg_flag_33;
	FILE * reg_fp;
	char reg_name_buf[40];
	char reg_name_cur[40];
	long reg_num_33;
	char reg_ok;
	char reg_override;
	long reg_serial;
	long reg_serial_33;
	char reg_status_33;
	short regenerate;
	short regenerate204;
	short regflag;
	long regflags;
	char regname33[40];
	char regname_33[40];
	char regname_buf[40];
	long regnum;
	long regserial;
	short reply204;
	short reply33;
	short reply_33;
	short reply_s;
	short resetvolume;
	Rect resultrect;
	char revertgame;
	ControlHandle rightarrow;
	ControlHandle rightarrowr;
	ControlHandle rightcharacter;
	short round_trigger;
	short save_bonus_flag;
	short save_extra3[2];
	char save_flag_c1;
	short save_opts[20];
	GDHandle savedDevice33;
	CGrafPtr savedPort33;
	GrafPtr savedPortGlobal;
	short saved_a[8];
	short saved_b[8];
	char savemoneyflag;
	long scen_key1_33;
	long scen_key2_33;
	short scen_num_33;
	char scenario_md_num;
	WindowPtr screen;
	BitMap screenBits;
	short screenHeight;
	short screenWidth;
	short scribing33;
	short scribing_s;
	short scribing_w;
	ControlHandle search;
	ControlHandle searchbut;
	char secret_abort_98c9;
	char seemless;
	char seenit;
	long serial33;
	ControlHandle shareshop;
	short shop;
	char shop_flag_a9f0;
	short shop_inflation;
	short shop_s;
	short shop_step;
	PixPatHandle shopbgpat;
	RGBColor shopcolor;
	ControlHandle shopctl_f17e;
	char shopdir;
	short shopindex;
	ControlHandle shopitemsvert;
	short shopselection;
	ControlHandle showconditionbut;
	ControlHandle showitembut;
	ControlHandle showitems;
	CIconHandle showmagic;
	char showreg;
	long showserial;
	Rect showspell;
	char showspellhelp_a4a8;
	char site_buf[10][10];
	Rect sizestore;
	short skip_s;
	SndChannelPtr sndchan[8];
	short snderr33;
	Handle sndhandle33[4];
	char soundchan[4];
	char soundoff;
	short soundon;
	short soundvol;
	short specdamage;
	short special_enc;
	char speedmode;
	short spell_active_flag;
	char spell_allow_camp;
	char spell_bonus;
	short spell_caste_idx;
	short spell_cost;
	char spell_e18;
	char spell_e1b;
	char spell_e1c;
	char spell_f44;
	char spell_f45;
	char spell_flag;
	short spell_lvl_idx;
	short spell_num_idx;
	char spellinfo_queicon;
	SpellRec spellinfo_s;
	char spelllook1;
	char spellmask[2][7][7];
	Rect spellrect2;
	Rect splash_rect_33;
	WindowPtr splash_win_33;
	long startinfo[5];
	char stepdx;
	char stepdy;
	short stringindex;
	char summon_mode;
	char summon_side;
	char summon_src;
	char summonid;
	ControlHandle supplies;
	char suspended;
	long swap_pending[3];
	char swap_pending_flag;
	ControlHandle swapbut;
	char swapchar;
	char target_g[20][2];
	char tarindex;
	MonsterRecord33 temp_mon;
	short tempfield[1][90];
	short temple_id;
	short templecost;
	MonsterRec33 tempmon;
	long tempvalue;
	short textfont204;
	ControlHandle theControl;
	short theItem;
	short theMenu;
	short thePart;
	GrafPtr thePort;
	char thief_mod[6];
	short thief_tumblers;
	short tile_base[1][3][3];
	short tile_custom4[1][3][3];
	short tile_flag_s;
	short tile_road[1][3][3];
	short tile_spec1[1][3][3];
	short tile_spec2[1][3][3];
	short tile_spec3[1][3][3];
	TimeEncRecord33 timeenc;
	Rect tiny[24];
	short todoqueindex;
	short topshift;
	ControlHandle torch;
	ControlHandle torchbut;
	long totalexp;
	short track_disable[10];
	ControlHandle tradebut;
	char traitorcount;
	short treasure_data[24];
	short treasure_exp;
	short treasure_gems;
	short treasure_gold;
	short treasure_items[20];
	short treasure_jew;
	ControlHandle turn;
	char turnundead_avail;
	Tyme204 tyme204;
	TymeStruct33 tyme33;
	short tyme_day;
	short tyme_yday;
	short undead33;
	short undead_33;
	char undox204;
	char undoy204;
	char up_g;
	char updatedir;
	char use3d;
	char usescroll;
	char var_07d8[0x28];
	char var_081c_unused;
	short var_20ee;
	char var_3560[6];
	short var_3b48;
	char var_41da[0x28];
	char var_5196[0x1e];
	char var_51a8;
	char var_51ba_unused;
	short var_56a6[2];
	short viewdung[14];
	char viewtype;
	short vm1;
	short vm2;
	short vm3;
	short vm4;
	short vp1;
	short vp2;
	short vp3;
	short vp4;
	short vviewdung[10];
	DialogPtr whichDialog;
	short whichchar;
	PixPatHandle whitepat;
	short width;
	WindowPtr win_3f58;
	WindowPtr win_4052;
	short winx;
	short winx_a4c8;
	short winy;
	short winy_a4c6;
	RGBColor yellowcolor_33;
	PixPatHandle yellowpat;
	MCEntryPtr oldmcinfo;
	MCEntryPtr newmcinfo;
	char collide_skip[61];
	char collide_idx;
	/* Realmz 5.1.5 additions */
	unsigned char race_rec_515[0x198];
	unsigned char caste_rec_515[0x240];
	FILE *race_caste_fp;
	short land_type_515;
	short base_tile_515[20];
	short custom_party_icon_515[20];
	char fog_flag_515;
	char party_icon_alt_515;
	short res_file_403a;
	short res_file_403c;
	short res_file_4052;
	short res_file_4054;
	short save_block_88ec[10];
	unsigned char save_block_4442[0x438];
	long save_block_487a[3];
	unsigned char save_block_7f04[40];
	short canuse_caste_err_515;
	short canuse_race_err_515;
	char hidexy_515;
	short mapgrid_515[8][16];
	char scen_extra1_515[20];
	char scen_extra2_515[20];
	char simspell_515;
	char no_regen_515;
	unsigned char scen_global_515[1024];
	char last_cast_flag_515;
	short music_track_mode_515[16];
	unsigned char scen_ri_desc_515[256];
	short scen_maxchar_515;
	short scen_maxlvl_515;
	char scen_banrace_515[30];
	char scen_bancaste_515[30];
	short race_maxage_515[30];
	short found_item_slot_515;
	char nomagic_party_515;
	char nomagic_mon_515;
	char cheat_666_515;
	char pref_extra_515;
	char lastscenario_515;
	/* Realmz 6.1.2 additions */
	short jewelsrefnum;
	short itemrefnum;
	short portraitrefnum;
	short tacticalrefnum;
	short divineref;
	short acceptlowrange1;
	short accepthighrange1;
	short acceptlowrange2;
	short accepthighrange2;
	short globalmacro[30];
	char revivepartyflag;
	/* Realmz 7.1.2 additions */
	DoorRecord stackdoor[20];
	short stackcounter[20];
	short stackindex;
	short topfantasoftsceanrio;
	short customspellresnum;
	short holdcode[5];
	/* Realmz 8r1 (8.0.7) 800x600 UI globals */
	short gVOffset;
	short gHOffset;
	ControlHandle quickinfo_btn_8r1;
	Rect threed_up_8r1;
	Rect threed_down_8r1;
	Rect threed_left_8r1;
	Rect threed_right_8r1;
	char inpartyselect_8r1;
	short monbattleid_8r1[100];
	short summon_monid_8r1;
	char no_npc_combat_8r1;
	/* PlayerPRO 5 (MADH) runtime state */
	MADDriverSettings gMADInit;
	MADDriverRec *MADDriver;
	MADMusic *musicfile;
	Boolean musicloaded;
	long musicpostionsave[20];
	/* Dual 640x480 / 800x600 viewport & audio quality state */
	short screensize;
	short pref_screensize;
	short gScreenSizeMenuItem;
	short pref_hq_audio;
	short gAudioRateMenuItem;
	long gProfileScore;
} RealmzState;
extern RealmzState *gS_ptr;
#define gS (*gS_ptr)
#define Appl_Rsrc_Fork_Ref_Num (gS.Appl_Rsrc_Fork_Ref_Num)
#define GlobalLeft (gS.GlobalLeft)
#define GlobalTop (gS.GlobalTop)
#define LEFT_PILLAR_RECT (gS.LEFT_PILLAR_RECT)
#define NoteTable (gS.NoteTable)
#define PILLAR_RECT_SOURCE (gS.PILLAR_RECT_SOURCE)
#define RIGHT_PILLAR_RECT (gS.RIGHT_PILLAR_RECT)
#define SamplePtr (gS.SamplePtr)
#define Stopmusic (gS.Stopmusic)
#define VERTDEST (gS.VERTDEST)
#define VERTSOURCE (gS.VERTSOURCE)
#define WALL1 (gS.WALL1)
#define WALL2 (gS.WALL2)
#define WALL3 (gS.WALL3)
#define WALL4 (gS.WALL4)
#define WALLDEST (gS.WALLDEST)
#define about_dlg (gS.about_dlg)
#define actiontaken (gS.actiontaken)
#define actiontaken_33 (gS.actiontaken_33)
#define active_mon monsterup
#define active_target charup
#define adjdam (gS.adjdam)
#define aimindex (gS.aimindex)
#define allowdup allowunique
#define alt_cursor_flag innotes /* unify Note Keeper cursor */
#define alt_md_num (gS.alt_md_num)
#define altcursor mouse
#define applResRef Appl_Rsrc_Fork_Ref_Num
#define appnum (gS.appnum)
#define appnum33 appnum
#define ask (gS.ask)
#define attackloop (gS.attackloop)
#define autocombat (gS.autocombat)
#define autoctrl autoone
#define autoone (gS.autoone)
#define autoswitchmelee autoweapswitch
#define back_saved (gS.back_saved)
#define backpat base
#define backrect (gS.backrect)
#define bankmoney (gS.bankmoney)
#define barbut (gS.barbut)
#define basepath scenarioname
#define battlenum (gS.battlenum)
#define behind (gS.behind)
#define bigspellrect (gS.bigspellrect)
#define blank (gS.blank)
#define blankround (gS.blankround)
#define blankround_33 (gS.blankround_33)
#define bm288 (gS.bm288)
#define boatbumps (gS.boatbumps)
#define bodyrect (gS.bodyrect)
#define booty_extra killmon /* unify end-battle killmon count */
#define booty_items (gS.booty_items)
#define btn_a3ac shopbut
#define btn_a3bc tradebut
#define btn_a3c0 overviewbut
#define btn_a3c4 swapbut
#define btn_a3cc campbut
#define btn_a3d0 itemsbut
#define btn_a3e4 castspellsbut
#define btn_a3e8 viewspellsbut
#define btn_a3ec rest
#define btn_a3f0 barbut
#define btn_items itemsbut
#define btn_turn turn
#define btn_weapon melee
#define buf_ed1c (gS.buf_ed1c)
#define buttons (gS.buttons)
#define campbut (gS.campbut)
#define campwindow mainwin
#define canundo (gS.canundo)
#define canundo204 canundo /* unify undo flag */
#define canundo_33 canundo /* unify undo flag */
#define cast_count_a49b numchannel /* unify sound channel count */
#define castbut castspellsbut
#define caster_d58 powerlevel /* unify caster powerlevel */
#define caster_flag (gS.caster_flag)
#define castspellsbut (gS.castspellsbut)
#define char_casted (gS.char_casted)
#define char_extra6 autocombat /* unify auto-combat toggle array */
#define char_extra_1e0 charrects
#define char_ground charunder_33
#define charactive autocombat /* unify auto-combat toggle array */
#define charbut charmainbut
#define charitemsvert (gS.charitemsvert)
#define charmainbut (gS.charmainbut)
#define charrects (gS.charrects)
#define charselectrect (gS.charselectrect)
#define charunder charunder_33
#define chr (gS.chr)
#define cleanage (gS.cleanage)
#define clerical_ok (gS.clerical_ok)
#define combat_abort (gS.combat_abort)
#define combat_drawn_flag (gS.combat_drawn_flag)
#define combat_flag_auto (gS.combat_flag_auto)
#define combat_round combatround /* unify combatround */
#define combatbtnrect buttons
#define combatitem (gS.combatitem)
#define combatround (gS.combatround)
#define commandkey (gS.commandkey)
#define compactResult (gS.compactResult)
#define compbut autoone
#define compcast (gS.compcast)
#define compctrl (gS.compctrl)
#define copy_menu (gS.copy_menu)
#define copywright (gS.copywright)
#define coward (gS.coward)
#define ctd3_buf (gS.ctd3_buf)
#define ctd3_rec (gS.ctd3_rec)
#define ctrl_213a (gS.ctrl_213a)
#define ctrl_213e (gS.ctrl_213e)
#define ctrl_2142 shopitemsvert
#define ctrl_2146 charitemsvert
#define ctrl_214e weapons
#define ctrl_2152 armor
#define ctrl_2156 helms
#define ctrl_215a supplies
#define ctrl_215e magic
#define ctrl_217a leftarrow
#define ctrl_217e rightarrow
#define ctrl_2182 rightcharacter
#define ctrl_2186 leftcharacter
#define ctrl_2192 moneybut
#define ctrl_21b6 goitems
#define ctrl_21ba departshop
#define ctrl_21be poolshop
#define ctrl_21c2 shareshop
#define ctrl_f17e shopctl_f17e
#define curControlValue (gS.curControlValue)
#define cur_mode (gS.cur_mode)
#define curchan (gS.curchan)
#define curdoor (*((DoorRec *)&infodoor))
#define curdoor_idx (gS.curdoor_idx)
#define curitemswindow (gS.curitemswindow)
#define currentDepth (gS.currentDepth)
#define currentplay (gS.currentplay)
#define dam_type (gS.dam_type)
#define dark (gS.dark)
#define dark_src_rect (gS.dark_src_rect)
#define darkgrey (gS.darkgrey)
#define darkgrey_ppat dark
#define deathq (gS.deathq)
#define deathq_count (gS.deathq_count)
#define deathq_flag (gS.deathq_flag)
#define deathq_mon (gS.deathq_mon)
#define delaywho (gS.delaywho)
#define deltay (gS.deltay)
#define demo reducesound /* unify partyloss reducesound */
#define departshop (gS.departshop)
#define depth (gS.depth)
#define development (gS.development)
#define didattack (gS.didattack)
#define didattack204 didattack /* unify didattack flag */
#define didattack_33 (gS.didattack_33)
#define didattack_s didattack /* unify shop/combat didattack */
#define difficulty howhard /* unify difficulty scaling */
#define diffmult (gS.diffmult)
#define dir_cursor (gS.dir_cursor)
#define disarm_ok partyattacked_33
#define displaytag (gS.displaytag)
#define dlg_4bca (gS.dlg_4bca)
#define doingque (gS.doingque)
#define door_buf (gS.door_buf)
#define door_loc (gS.door_loc)
#define doors ((DoorRecord33 *)door)
#define dotime (gS.dotime)
#define dotime204 (gS.dotime204)
#define dotime_buf (gS.dotime_buf)
#define downshift GlobalTop
#define drawline_flag spellrange /* unify drawspell spellrange */
#define dropped_cnt (gS.dropped_cnt)
#define dropped_count (gS.dropped_count)
#define dropped_items (gS.dropped_items)
#define dropped_items_33 (gS.dropped_items_33)
#define dummy (gS.dummy)
#define dummyDialog (gS.dummyDialog)
#define dummy_dlg (gS.dummy_dlg)
#define dung3d_mode (gS.dung3d_mode)
#define dung_dark updatedir /* unify compass enabled flag */
#define dung_dir head /* unify dungeon opcode facing */
#define dung_flag_95d4 viewtype /* unify centerpict viewtype */
#define dung_flag_98c8 needdungeonupdate /* unify centerpict needdungeonupdate */
#define dung_light viewtype /* unify dungeon 3D/2D viewtype */
#define dung_torch multiview /* unify dungeon multiview flag */
#define dungx floorx /* unify dungeon opcode floorx */
#define dungy floory /* unify dungeon opcode floory */
#define enc1 (*((Enc1Rec *)enc_buf))
#ifndef enc2
#define enc2 (*((Enc2Rec *)enc2_buf))
#endif
#define enc2_group (((Enc2Record *)enc2_buf)->group)
#define enc_left (gS.enc_left)
#define enc_mode (gS.enc_mode)
#define encountflag (gS.encountflag)
#define enemy (gS.enemy)
#define equipbut swapbut
#define errflags (gS.errflags)
#define errfp (gS.errfp)
#define errrect infosmall
#define exp_dummy (gS.exp_dummy)
#define extra_loss_flag (gS.extra_loss_flag)
#define extra_save33 (gS.extra_save33)
#define extra_save_a9d2 (gS.extra_save_a9d2)
#define extracode (gS.extracode)
#define f70d_solid2 (gS.f70d_solid2)
#define f70e_a (gS.f70e_a)
#define f70f_b (gS.f70f_b)
#define f70f_solid (mapstats2[12][1])
#define f710_base (gS.f710_base)
#define f712_a (gS.f712_a)
#define f712_b (gS.f712_b)
#define f714_a (gS.f714_a)
#define f714_b (gS.f714_b)
#define f716_a (gS.f716_a)
#define f716_b (gS.f716_b)
#define f718_a (gS.f718_a)
#define f718_b (gS.f718_b)
#define f721_off (gS.f721_off)
#define fastcombat_flag (gS.fastcombat_flag)
#define fastquit (gS.fastquit)
#define fileinfo (gS.fileinfo)
#define first_s (gS.first_s)
#define flag_07c1 (gS.flag_07c1)
#define flag_07cc (gS.flag_07cc)
#define flag_2240 (gS.flag_2240)
#define flag_3343 (gS.flag_3343)
#define flag_3b3e (gS.flag_3b3e)
#define flag_3b3f (gS.flag_3b3f)
#define flag_3b42 (gS.flag_3b42)
#define flag_3c71 (gS.flag_3c71)
#define flag_3c72 (gS.flag_3c72)
#define flag_3f8a (gS.flag_3f8a)
#define flag_4010 (gS.flag_4010)
#define flag_50e5 (gS.flag_50e5)
#define flag_50e9 (gS.flag_50e9)
#define flag_5105 (gS.flag_5105)
#define flag_5197 (gS.flag_5197)
#define flag_5198 savemoneyflag
#define flag_51a8 (gS.flag_51a8)
#define flag_67d2 (gS.flag_67d2)
#define flag_e700 seenit
#define flag_e74c deltax /* unify shift/scatter deltax */
#define flag_e74d deltay /* unify shift/scatter deltay */
#define flamestage (gS.flamestage)
#define flashflag (gS.flashflag)
#define flashwindow (gS.flashwindow)
#define fled_flag (gS.fled_flag)
#define floorx (gS.floorx)
#define floorx204 floorx /* unify Note Keeper floorx */
#define floory (gS.floory)
#define floory204 floory /* unify Note Keeper floory */
#define font2 font
#define fp_global_33 (gS.fp_global_33)
#define freemem (gS.freemem)
#define fullcolor (gS.fullcolor)
#define fumble_disabled allowfumble
#define fumble_idx_33 (gS.fumble_idx_33)
#define fumble_loop (gS.fumble_loop)
#define fumque dropped_items_33 /* unify fumble drop queue */
#define fumtotal numdropped_33 /* unify fumble drop count */
#define gAntiAliasing gUseFilter
#define gApple (gS.gApple)
#define gAutoRepeat gSysHeap
#define gBackPat base
#define gBackPat2 whitepat
#define gBackPix (gS.gBackPix)
#define gBackPixPat base
#define gBackWorld (gS.gBackWorld)
#define gBaseOffset gSpeedCounter
#define gBeast (gS.gBeast)
#define gBits gOutBits
#define gBufBytes gTickDiv
#define gBufCounter gCurTick
#define gBufSize (gS.gBufSize)
#define gBufSizeW ((short)gBufSize)
#define gChanVol gTrackVol
#define gClipTab (gS.gClipTab)
#define gColorTable (gS.gColorTable)
#define gCurCtrl (gS.gCurCtrl)
#define gCurTick (gS.gCurTick)
#define gCurTime (gS.gCurTime)
#define gCurTrackCount gMixTracks
#define gDBHeader (gS.gDBHeader)
#define gDriverMode gMode
#define gEndReached gMusicEnd
#define gFInfo (gS.gFInfo)
#define gFile (gS.gFile)
#define gFloorPix (gS.gFloorPix)
#define gFloorWorld (gS.gFloorWorld)
#define gFreqBase (gS.gFreqBase)
#define gFreqTable (gS.gFreqTable)
#define gHWallsPix (gS.gHWallsPix)
#define gHWallsWorld (gS.gHWallsWorld)
#define gHasWaitNextEvent (gS.gHasWaitNextEvent)
#define gHilite (gS.gHilite)
#define gInsChan (gS.gInsChan)
#define gInsVol (gS.gInsVol)
#define gIntDataPtr gMixOutBuf
#define gIntDataPtr2 gMixOutBuf2
#define gLoopMusic gRepeatMusic
#define gMIDIIns (gS.gMIDIIns)
#define gMIDINote (gS.gMIDINote)
#define gMIDIRefNum (gS.gMIDIRefNum)
#define gMIDIVel (gS.gMIDIVel)
#define gMadSpeed (gS.gMadSpeed)
#define gMainDevice (gS.gMainDevice)
#define gMainPic gMainPic2
#define gMainPic1 (gS.gMainPic1)
#define gMainPic2 (gS.gMainPic2)
#define gMapMenu gScenario
#define gMasterVol1 gTempoDiv
#define gMasterVol2 (gS.gMasterVol2)
#define gMaxTick (gS.gMaxTick)
#define gMenu1 gSound
#define gMenu145 (gS.gMenu145)
#define gMenu146 (gS.gMenu146)
#define gMenu2 gSpeed
#define gMenu2216 gOptions
#define gMenuBar myMenuBar
#define gMixBuf16 (gS.gMixBuf16)
#define gMixBuf8 (gS.gMixBuf8)
#define gMixOutBuf (gS.gMixOutBuf)
#define gMixOutBuf2 (gS.gMixOutBuf2)
#define gMixTracks (gS.gMixTracks)
#define gMode (gS.gMode)
#define gMusic gMenu145
#define gMusicEnd (gS.gMusicEnd)
#define gNPC gMenu146
#define gNeutral (gS.gNeutral)
#define gNumTracks (gS.gNumTracks)
#define gOptions (gS.gOptions)
#define gOptionsMenu gOptions
#define gOrderPos gPL
#define gOutBits (gS.gOutBits)
#define gPL (gS.gPL)
#define gPartitionReader (gS.gPartitionReader)
#define gParty (gS.gParty)
#define gPartyMenu gParty
#define gPat (gS.gPat)
#define gPatIdx gPat
#define gPatPos gPartitionReader
#define gPillarsPix (gS.gPillarsPix)
#define gPillarsWorld (gS.gPillarsWorld)
#define gPlayMode (gS.gPlayMode)
#define gPlayer (gS.gPlayer)
#define gPlaying gReading
#define gQuit33 (gS.gQuit33)
#define gReading (gS.gReading)
#define gRepeatMusic (gS.gRepeatMusic)
#define gRightCtrl shopitemsvert
#define gSampleRateDiv gFreqBase
#define gScenMenu gGame
#define gScenMenu_33 gGame
#define gScenRes (gS.gScenRes)
#define gScenario (gS.gScenario)
#define gShadow (gS.gShadow)
#define gShopMenuBar copywright
#define gSndChan (gS.gSndChan)
#define gSndChanDB (gS.gSndChanDB)
#define gSndOutRef (gS.gSndOutRef)
#define gSndRateFixed (gS.gSndRateFixed)
#define gSound (gS.gSound)
#define gSpeed (gS.gSpeed)
#define gSpeedCounter (gS.gSpeedCounter)
#define gSplashEvent (gS.gSplashEvent)
#define gStereo (gS.gStereo)
#define gStop204 gStop /* unify gStop */
#define gStop33 gStop /* unify gStop */
#define gStop_s gStop /* unify gStop */
#define gStop_w gStop /* unify gStop */
#define gSysHeap (gS.gSysHeap)
#define gTempo (gS.gTempo)
#define gTempoDiv (gS.gTempoDiv)
#define gTickCounter gMaxTick
#define gTickDiv (gS.gTickDiv)
#define gTrackPan (gS.gTrackPan)
#define gTrackVol (gS.gTrackVol)
#define gUseFilter (gS.gUseFilter)
#define gUseSysHeap gSysHeap
#define gVBLStubPtr (gS.gVBLStubPtr)
#define gVWallsPix (gS.gVWallsPix)
#define gVWallsWorld (gS.gVWallsWorld)
#define gVolTable (gS.gVolTable)
#define gWindow (gS.gWindow)
#define gbuff ((BitMap **)gbuff2pm)
#define gbuff1 ((BitMap **)gbuff2pm)
#define gbuff2 ((BitMap **)gbuff3pm)
#define gbuff1pm gthePixels
#define gbuff2pm (gS.gbuff2pm)
#define gbuff3d ((BitMap **)gbuff3pm)
#define gbuff3pm (gS.gbuff3pm)
#define gdarkPixels ((BitMap **)gthePixels)
#define gen picGen
#define gfp (gS.gfp)
#define gitems itemswindow
#define gmaps (gS.gmaps)
#define gmaps_bm gmaps
#define goitems (gS.goitems)
#define gold_bonus (gS.gold_bonus)
#define goldcolor (gS.goldcolor)
#define gotword_33 gotword
#define demodata gotword
#define greencolor (gS.greencolor)
#define greyPat base
#define grey_ppat base
#define greybox (gS.greybox)
#define greypat base
#define greyppat base
#define grow_g (gS.grow_g)
#define gshopitem (gS.gshopitem)
#define gstorePixels ((BitMap **)gthePixels)
#define gthePixels2 gbuff1pm
#define gthePixels_bm ((BitMap **)gbuff1pm)
#define gw1 (gS.gw1)
#define gw2 (gS.gw2)
#define gw3 (gS.gw3)
#define gw4 (gS.gw4)
#define gw5 (gS.gw5)
#define hardpercent (gS.hardpercent)
#define has16Bit (gS.has16Bit)
#define hasASC (gS.hasASC)
#define hasSndMgr3 (gS.hasSndMgr3)
#define hasStereo (gS.hasStereo)
#define has_action canundo /* unify undo/bandage flag */
#define head (gS.head)
#define heldover (gS.heldover)
#define helms (gS.helms)
#define hide (gS.hide)
#define hm1 (gS.hm1)
#define hm2 (gS.hm2)
#define hm3 (gS.hm3)
#define hm4 (gS.hm4)
#define holdval (gS.holdval)
#define howhard (gS.howhard)
#define hp1 (gS.hp1)
#define hp2 (gS.hp2)
#define hp3 (gS.hp3)
#define hp4 (gS.hp4)
#define iconrect33 icon
#define identified lg
#define in_enc2 (gS.in_enc2)
#define in_horse inboat /* unify party boat icon */
#define inbank savemoneyflag
#define inboat (gS.inboat)
#define inbooty_33 (gS.inbooty_33)
#define incombat204 incombat
#define incombat33 incombat
#define incombat_33 incombat
#define incombat_flag incombat
#define incombat_s incombat
#define incombat_w incombat
#define incr_33 (gS.incr_33)
#define incr_w incr
#define indeathevent (gS.indeathevent)
#define indung33 indung
#define info2 (gS.info2)
#define infocombat (gS.infocombat)
#define infodoor (gS.infodoor)
#define infosmall (gS.infosmall)
#define innotes (gS.innotes)
#define inscroll_b (gS.inscroll_b)
#define inspell204 inspell /* unify inspell */
#define inspell33 inspell /* unify inspell */
#define inspell_33 inspell
#define inspell_s inspell
#define inspell_w inspell /* unify inspell */
#define isbeta (gS.isbeta)
#define ischar (gS.ischar)
#define ischar_s ischar /* unify ischar */
#define item33 (*(Item33 *)&item)
#define item_drop (*(short *)((char *)&item + 0x62)) /* item.drop (+0x62) */
#define item_vslarge (gS.item_vslarge)
#define item_vssmall ITEM_VSSMALL /* item.vssmall (+0x46) */
#define item_weight (*(short *)((char *)&item + 0x60)) /* item.xcharge (+0x60) */
#define itemidx (gS.itemidx)
#define iteminfo33 iteminfo
#define itemsbut (gS.itemsbut)
#define itemstr_offset tempselection /* unify item string base offset */
#define itemused (gS.itemused)
#define itemused204 itemused /* unify itemused flag */
#define journal_idx (gS.journal_idx)
#define journalindex2 (gS.journalindex2)
#define key_g key
#define keypad_flag_a89f (gS.keypad_flag_a89f)
#define keypad_flag_a947 (gS.keypad_flag_a947)
#define land_base_hi (mapstats2[13][1])
#define land_base_lo (mapstats2[13][0])
#define land_chance ((char *)&mapstats2[17][0])
#define land_look_idx (gS.land_look_idx)
#define land_max_wall (mapstats2[5][1])
#define land_min_wall (mapstats2[5][0])
#define land_pair ((unsigned char (*)[2])&mapstats2[10][0])
#define land_rubble_hi (mapstats2[15][1])
#define land_rubble_lo (mapstats2[15][0])
#define land_solid_max (gS.land_solid_max)
#define land_solid_min (gS.land_solid_min)
#define land_spec_hi (mapstats2[14][1])
#define land_spec_lo (mapstats2[14][0])
#define land_tileset (randlevel.landlook)
#define land_tree_chance ((char)mapstats2[21][0])
#define land_tree_delta ((char)mapstats2[21][1])
#define land_tree_hi (mapstats2[18][1])
#define land_tree_lo (mapstats2[18][0])
#define landtype33 lastpix
#define last_power (gS.last_power)
#define last_spell (gS.last_spell)
#define lastcaste (gS.lastcaste)
#define lastdeltax (gS.lastdeltax)
#define lastdeltay (gS.lastdeltay)
#define lastkey key
#define lastpower (gS.lastpower)
#define lastshown (gS.lastshown)
#define leftarrow (gS.leftarrow)
#define leftarrowr (gS.leftarrowr)
#define leftcharacter (gS.leftcharacter)
#define leftscroll (gS.leftscroll)
#define leftshift GlobalLeft
#define levitate_flag multiview /* unify Wizard Eye wear-off check */
#define levitate_redraw (gS.levitate_redraw)
#define lg33 (gS.lg33)
#define lg_33 (gS.lg_33)
#define lightgrey (gS.lightgrey)
#define lightgrey_ppat light
#define linebm (gS.linebm)
#define liner1 (gS.liner1)
#define liner2 (gS.liner2)
#define linex oldspellx /* unify drawspell oldspellx */
#define liney oldspelly /* unify drawspell oldspelly */
#define lookrect backrect
#define loop_g (gS.loop_g)
#define lowdisk (gS.lowdisk)
#define lowdiskspace flag_3c71 /* unify lowHD disk-space warning */
#define lr_party (gS.lr_party)
#define macro quickcast_flag /* unify fastspell menu-key guard */
#define magic (gS.magic)
#define map_e808 haveitem /* unify map[0..9] */
#define map_e812 (haveitem + 10) /* unify map[10..19] */
#define map_known haveitem /* unify map[0..19] */
#define maprect textrect
#define maps_menu gScenario
#define mapshiftx (gS.mapshiftx)
#define mapshifty (gS.mapshifty)
#define mapstats mapstats2
#define mapstats2 (gS.mapstats2)
#define maskbits (gS.maskbits)
#define mat (gS.mat)
#define maxControlValue (gS.maxControlValue)
#define maxchan (gS.maxchan)
#define maxlevel (gS.maxlevel)
#define maxmonsters (gS.maxmonsters)
#define maxsnd numchannel /* unify sound channel count */
#define md_suffix (gS.md_suffix)
#define melee (gS.melee)
#define memoryspell (gS.memoryspell)
#define memoryspell204 memoryspell /* unify memoryspell flag */
#define menuChoice (gS.menuChoice)
#define middle (gS.middle)
#define midi_vol (gS.midi_vol)
#define minControlValue (gS.minControlValue)
#define mon_alive_cnt numenemy
#define mon_group battlenum
#define mon_target_idx monsterup
#define mon_turn_idx lightthresh
#define moneybut (gS.moneybut)
#define monpick204 (gS.monpick204)
#define monpick33 (gS.monpick33)
#define monpos33 (gS.monpos33)
#define monpos_flag (spellinfo[23]) /* spellinfo.targettype */
#define monsterbut (gS.monsterbut)
#define monstercastblock didattack /* unify monster cast-after-melee block */
#define monstercasting (gS.monstercasting)
#define monsterset (gS.monsterset)
#define monsterturn204 (gS.monsterturn204)
#define monsterturn_33 monsterturn204
#define monsterturn_s monsterturn204
#define monsterup (gS.monsterup)
#define monsterup_33 monsterup
#define movelook (gS.movelook)
#define multiview (gS.multiview)
#define musicFileType (gS.musicFileType)
#define music_active (gS.music_active)
#define music_disabled (gS.music_disabled)
#define music_off (gS.music_off)
#define music_on (gS.music_on)
#define musicmenu gMenu145
#define musicplaying (gS.musicplaying)
#define musictoggle (gS.musictoggle)
#define musictracks (gS.musictracks)
#define mute_a4a7 reducesound /* unify reducesound */
#define myMenuBar (gS.myMenuBar)
#define myPixPat base
#define name_extra_str Name_String
#define needdungeonupdate (gS.needdungeonupdate)
#define needupdate_flag (gS.needupdate_flag)
#define no_gamma nofade /* unify nofade */
#define no_moveback (gS.no_moveback)
#define noattackfriend (gS.noattackfriend)
#define nodelay (gS.nodelay)
#define nodispose (gS.nodispose)
#define nofade (gS.nofade)
#define nofumble_33 allowfumble
#define nokeys stop
#define non picLightYellow
#define nospell204 (gS.nospell204)
#define notecursor (gS.notecursor)
#define nspells (gS.nspells)
#define numchannel33 numchannel
#define numdropped_33 (gS.numdropped_33)
#define numenemy (gS.numenemy)
#define numenemy_w (gS.numenemy_w)
#define numfoes numenemy
#define numhandles_a49b numchannel /* unify sound channel count */
#define numitems_g (gS.numitems_g)
#define nummon204 nummon
#define nummon33 nummon
#define nummon_33 nummon
#define nummon_s nummon
#define nummon_w nummon
#define numnpc (gS.numnpc)
#define numnpcs (gS.numnpcs)
#define numsound numchannel /* unify sound channel count */
#define oldCopyBits (gS.oldCopyBits)
#define oldGrayRgn (gS.oldGrayRgn)
#define oldMBarHeight (gS.oldMBarHeight)
#define oldflametick (gS.oldflametick)
#define oldspellx (gS.oldspellx)
#define oldspelly (gS.oldspelly)
#define oldtime (gS.oldtime)
#define on picLightGreen
#define onlynpcs (gS.onlynpcs)
#define orderbut itemsbut
#define orderlist track /* unify party reorder track array */
#define origvol (gS.origvol)
#define otherwin_a43c mainwin
#define party_fled combat_abort
#define party_icon_9927 innotes /* unify Note Keeper party icon */
#define party_lost flag_3f8a
#define party_pict horseicon /* unify party horse/icon choice */
#define partyattacked_33 (gS.partyattacked_33)
#define partyflag (gS.partyflag)
#define partyflag_2 (gS.partyflag_2)
#define partyicon (gS.partyicon)
#define pic203 gMainPic
#define picButton picGen
#define picGen (gS.picGen)
#define picLightYellow2 picLightYellow
#define pic_handle (gS.pic_handle)
#define pictbox (gS.pictbox)
#define poisoned (gS.poisoned)
#define poisoned204 poisoned /* unify poisoned flag */
#define pool_add bankmoney
#define poolshop (gS.poolshop)
#define poss (gS.poss)
#define poss204 poss /* unify possessed flag */
#define pref (gS.pref)
#define pref_buf (gS.pref_buf)
#define pref_c75 (gS.pref_c75)
#define prefer (gS.prefer)
#define prevtile charunder_33
#define prevx undox204 /* unify undo start X */
#define prevy undoy204 /* unify undo start Y */
#define putup (gS.putup)
#define q33 q
#define q_idx up /* unify active combatant queue index */
#define quest (gS.quest)
#define quest_flag quest
#define quest_val (gS.quest_val)
#define questflags (gS.questflags)
#define quetodo (gS.quetodo)
#define quickcast_flag (gS.quickcast_flag)
#define quickmode (gS.quickmode)
#define quickrect (gS.quickrect)
#define quickslot_b (gS.quickslot_b)
#define quickspell (gS.quickspell)
#ifndef REALMZ_SDL_BUILD
#define randSeed (gS.randSeed)
#endif
#define rand_enabled flag_07cc /* unify canencounter random battles */
#define rand_rect (gS.rand_rect)
#define rand_tiles (gS.rand_tiles)
#define rand_xy (gS.rand_xy)
#define reRender (gS.reRender)
#define rec1_0b38 enc_buf
#define rec2_0b38 enc2_buf
#define redpat gNeutral
#define reducesound33 reducesound
#define reg_check_33 showserial
#define reg_flag (gS.reg_flag)
#define reg_flag_33 (gS.reg_flag_33)
#define reg_fp (gS.reg_fp)
#define reg_name_buf (gS.reg_name_buf)
#define reg_name_cur (gS.reg_name_cur)
#define reg_num_33 (gS.reg_num_33)
#define reg_ok (quest[127]) /* unify scenario registration flag */
#define reg_override (gS.reg_override)
#define reg_serial serial
#define reg_serial_33 serial
#define reg_status_33 (quest[127])
#define regenerate (gS.regenerate)
#define regenerate204 regenerate /* unify regenerate flag */
#define regflag (gS.regflag)
#define regflags (gS.regflags)
#define regname33 ((char *)Name_String)
#define regname_33 (gS.regname_33)
#define regname_buf Name_String
#define regnum serial
#define regserial showserial
#define reply204 reply /* unify reply */
#define reply33 reply /* unify reply */
#define reply_33 reply /* unify reply */
#define reply_s reply /* unify reply */
#define resetvolume (gS.resetvolume)
#define resultrect (gS.resultrect)
#define revertgame (gS.revertgame)
#define rightarrow (gS.rightarrow)
#define rightarrowr (gS.rightarrowr)
#define rightcharacter (gS.rightcharacter)
#define round_trigger (gS.round_trigger)
#define save_bonus_flag (gS.save_bonus_flag)
#define save_extra3 (gS.save_extra3)
#define save_flag_c1 flag_07c1 /* unify saved canpriestturn flag */
#define savedDevice33 (gS.savedDevice33)
#define savedPort33 (gS.savedPort33)
#define savedPortGlobal (gS.savedPortGlobal)
#define saved_a (gS.saved_a)
#define saved_b (gS.saved_b)
#define savemoneyflag (gS.savemoneyflag)
#define scen_key1_33 (gS.scen_key1_33)
#define scen_key2_33 (gS.scen_key2_33)
#define scen_num_33 currentscenario /* unify currentscenario */
#define scenario_md_num (gS.scenario_md_num)
#define screen mainwin
#ifndef REALMZ_SDL_BUILD
#define screenBits (gS.screenBits)
#endif
#define screenHeight depth /* unify screen height */
#define screenWidth width /* unify screen width */
#define scribing33 scribing
#define scribing_s scribing
#define scribing_w scribing
#define search (gS.search)
#define searchbut search
#define secret_abort_98c9 revertgame /* unify checkforsecret revertgame */
#define seemless (gS.seemless)
#define seenit (gS.seenit)
#define serial33 serial
#define shareshop (gS.shareshop)
#define shop (gS.shop)
#define shop_flag_a9f0 (gS.shop_flag_a9f0)
#define shop_inflation (*(short *)&logdata[3000])
#define shop_s shop
#define shop_step (gS.shop_step)
#define shopbgpat base
#define shopcolor (gS.shopcolor)
#define shopctl_f17e (gS.shopctl_f17e)
#define shopdir (gS.shopdir)
#define shopindex (gS.shopindex)
#define shopitemsvert (gS.shopitemsvert)
#define shopselection (gS.shopselection)
#define showconditionbut (gS.showconditionbut)
#define showitembut (gS.showitembut)
#define showitems (gS.showitems)
#define showmagic (gS.showmagic)
#define showreg (gS.showreg)
#define showserial (gS.showserial)
#define showspell (gS.showspell)
#define showspellhelp_a4a8 showdescript
#define site_buf explored
#define sizestore (gS.sizestore)
#define skip_s (gS.skip_s)
#define sndchan (gS.sndchan)
#define snderr33 (gS.snderr33)
#define sndhandle33 (gS.sndhandle33)
#define soundchan (gS.soundchan)
#define soundoff reducesound
#define soundon (gS.soundon)
#define soundvol volume
#define specdamage (gS.specdamage)
#define special_enc (gS.special_enc)
#define speedmode (gS.speedmode)
#define spell_active_flag inspell /* unify inspell */
#define spell_allow_camp (spellinfo[29]) /* spellinfo.incamp */
#define spell_bonus (gS.spell_bonus)
#define spell_caste_idx castcaste
#define spell_cost (spellinfo[10]) /* spellinfo.cost */
#define spell_e18 (spellinfo[4]) /* spellinfo.savebonus */
#define spell_e1b (spellinfo[7]) /* spellinfo.saveadjust */
#define spell_e1c (spellinfo[8]) /* spellinfo.cannot */
#define spell_f44 (gS.spell_f44)
#define spell_f45 (gS.spell_f45)
#define spell_flag (gS.spell_flag)
#define spell_lvl_idx castlevel
#define spell_num_idx castnum
#define spellinfo_queicon (spellinfo[2])
#define spellinfo_s (*(SpellRec *)spellinfo)
#define spelllook1 (spellinfo[19]) /* spellinfo.spelllook1 */
#define spellmask ((char (*)[7][7])(spellarea33)) /* point spellmask to loaded Data AD spellarea33 */
#define spellrect2 (gS.spellrect2)
#define splash_rect_33 (gS.splash_rect_33)
#define splash_win_33 background
#define startinfo (gS.startinfo)
#define stepdx (gS.stepdx)
#define stepdy (gS.stepdy)
#define stringindex (gS.stringindex)
#define summon_mode doingque /* unify queued macro summon mode */
#define summon_side (gS.summon_side)
#define summon_src flag_3b3f /* unify battlemacro summon source */
#define summonid (gS.summonid)
#define supplies (gS.supplies)
#define suspended (gS.suspended)
#define swap_pending bankmoney
#define swap_pending_flag savemoneyflag
#define swapbut (gS.swapbut)
#define swapchar charselectnew
#define target_g (gS.target_g)
#define tarindex aimindex
#define temp_mon (gS.temp_mon)
#define tempfield (*tempfield_ptr)
#define temple_id (gS.temple_id)
#define templecost temple_id /* unify temple price percentage */
#define tempmon (gS.tempmon)
#define tempvalue (gS.tempvalue)
#define textfont204 font
#define theControl gCurCtrl
#define theItem (gS.theItem)
#define theMenu (gS.theMenu)
#define thePart (gS.thePart)
#ifndef REALMZ_SDL_BUILD
#define thePort (gS.thePort)
#endif
#define thief_mod (thief.modifer) /* unify thief.modifer */
#define thief_tumblers (thief.tumblers) /* unify thief.tumblers */
#define tile_base (gS.tile_base)
#define tile_custom4 (gS.tile_custom4)
#define tile_flag_s back_saved
#define tile_road (gS.tile_road)
#define tile_spec1 (gS.tile_spec1)
#define tile_spec2 (gS.tile_spec2)
#define tile_spec3 (gS.tile_spec3)
#define timeenc (gS.timeenc)
#define tiny (gS.tiny)
#define todoqueindex (gS.todoqueindex)
#define topshift GlobalTop
#define torch (gS.torch)
#define torchbut torch
#define totalexp (gS.totalexp)
#define track_disable (gS.track_disable)
#define tradebut (gS.tradebut)
#define traitorcount (gS.traitorcount)
#define treasure_data (gS.treasure_data)
#define treasure_exp (treasure_data[20])
#define treasure_gems (treasure_data[22])
#define treasure_gold (treasure_data[21])
#define treasure_items treasure_data
#define treasure_jew (treasure_data[23])
#define turn (gS.turn)
#define turnundead_avail (gS.turnundead_avail)
#define tyme204 (gS.tyme204)
#define tyme33 (*(TymeStruct33 *)tyme)
#define tyme_day (((short *)tyme)[7])
#define tyme_yday tyme_day
#define undead33 (gS.undead33)
#define undead_33 (gS.undead_33)
#define undox204 (gS.undox204)
#define undoy204 (gS.undoy204)
#define up_g up
#define updatedir (gS.updatedir)
#define use3d viewtype /* unify threed.c 3D/2D viewtype */
#define usescroll (gS.usescroll)
#define var_081c save_buf_3000
#define var_20ee (gS.var_20ee)
#define var_3560 autocombat /* unify auto-combat toggle array */
#define var_3b48 (gS.var_3b48)
#define var_41da save_block_7f04 /* unify saved music position block */
#define var_5196 (gS.var_5196)
#define var_51a8 flag_51a8
#define var_51ba save_extra2
#define var_56a6 save_extra3 /* unify saved heldover/deduction */
#define viewdung (gS.viewdung)
#define viewtype (gS.viewtype)
#define vm1 (gS.vm1)
#define vm2 (gS.vm2)
#define vm3 (gS.vm3)
#define vm4 (gS.vm4)
#define vp1 (gS.vp1)
#define vp2 (gS.vp2)
#define vp3 (gS.vp3)
#define vp4 (gS.vp4)
#define vviewdung (gS.vviewdung)
#define whichDialog (gS.whichDialog)
#define whichchar (gS.whichchar)
#define whitepat (gS.whitepat)
#define width (gS.width)
#define win_3f58 mainwin
#define win_4052 mat
#define winx GlobalLeft
#define winx_a4c8 GlobalLeft
#define winy GlobalTop
#define winy_a4c6 GlobalTop
#define yellowcolor_33 (gS.yellowcolor_33)
#define yellowpat gHilite
#define oldmcinfo (gS.oldmcinfo)
#define newmcinfo (gS.newmcinfo)
#define collide_skip (gS.collide_skip)
#define collide_idx (gS.collide_idx)
#define spellfield_hit collide_skip
#define cur_spellfield collide_idx
/* Realmz 5.1.5 global macros & aliases */
#define race_rec_515 (gS.race_rec_515)
#define caste_rec_515 (gS.caste_rec_515)
#define race_caste_fp (gS.race_caste_fp)
#define land_type_515 lastpix
#define base_tile_515 (gS.base_tile_515)
#define tile_base_515 base_tile_515
#define custom_party_icon_515 (gS.custom_party_icon_515)
#define tile_alt_515 custom_party_icon_515
#define fog_flag_515 (randlevel.tail[0])
#define party_icon_alt_515 (gS.party_icon_alt_515)
#define res_file_403a (gS.res_file_403a)
#define res_file_403c (gS.res_file_403c)
#define res_file_4052 (gS.res_file_4052)
#define res_file_4054 (gS.res_file_4054)
#define save_block_88ec (gS.save_block_88ec)
#define save_flag_88ec (save_block_88ec[0])
#define save_block_4442 (gS.save_block_4442)
#define save_block_487a (gS.save_block_487a)
#define save_block_7f04 (gS.save_block_7f04)
#define canuse_caste_err_515 (gS.canuse_caste_err_515)
#define canuse_race_err_515 (gS.canuse_race_err_515)
#define hidexy_515 (gS.hidexy_515)
#define mapgrid_515 (gS.mapgrid_515)
#define scen_extra1_515 (gS.scen_extra1_515)
#define scen_extra2_515 (gS.scen_extra2_515)
#define simspell_515 (gS.simspell_515)
#define spell_anim_all_515 simspell_515
#define fastspell_515 collide_idx
#define no_regen_515 (((char *)save_block_88ec)[5])
#define scen_global_515 (gS.scen_global_515)
#define tile_block_515 scen_global_515
#define last_cast_flag_515 (gS.last_cast_flag_515)
#define scen_ri_desc_515 (gS.scen_ri_desc_515)
#define scen_maxchar_515 (gS.scen_maxchar_515)
#define scen_maxlvl_515 (gS.scen_maxlvl_515)
#define scen_banrace_515 (gS.scen_banrace_515)
#define scen_bancaste_515 (gS.scen_bancaste_515)
#define race_maxage_515 (gS.race_maxage_515)
#define found_item_slot_515 (gS.found_item_slot_515)
#define nomagic_party_515 (((char *)save_block_88ec)[4])
#define nomagic_mon_515 (((char *)save_block_88ec)[6])
#define cheat_666_515 (gS.cheat_666_515)
#define pref_extra_515 (gS.pref_extra_515)
#define lastscenario_515 blank2 /* unify saved last scenario pref */
/* Realmz 6.1.2 global macros & aliases */
#define jewelsrefnum (gS.jewelsrefnum)
#define itemrefnum (gS.itemrefnum)
#define portraitrefnum (gS.portraitrefnum)
#define tacticalrefnum (gS.tacticalrefnum)
#define divineref (gS.divineref)
#define acceptlowrange1 (gS.acceptlowrange1)
#define accepthighrange1 (gS.accepthighrange1)
#define acceptlowrange2 (gS.acceptlowrange2)
#define accepthighrange2 (gS.accepthighrange2)
#define globalmacro (gS.globalmacro)
#define revivepartyflag (gS.revivepartyflag)
#define gedge gbuff3pm
/* Realmz 7.1.2 global macros */
#define stackdoor (gS.stackdoor)
#define stackcounter (gS.stackcounter)
#define stackindex (gS.stackindex)
#define topfantasoftsceanrio (gS.topfantasoftsceanrio)
#define customspellresnum (gS.customspellresnum)
#define holdcode (gS.holdcode)
/* Realmz 8r1 (8.0.7) global macros */
#define gVOffset (gS.gVOffset)
#define gHOffset (gS.gHOffset)
#define quickinfo_btn_8r1 (gS.quickinfo_btn_8r1)
#define threed_up_8r1 (gS.threed_up_8r1)
#define threed_down_8r1 (gS.threed_down_8r1)
#define threed_left_8r1 (gS.threed_left_8r1)
#define threed_right_8r1 (gS.threed_right_8r1)
#define inpartyselect_8r1 (gS.inpartyselect_8r1)
#define monbattleid_8r1 (gS.monbattleid_8r1)
#define summon_monid_8r1 (gS.summon_monid_8r1)
#define no_npc_combat_8r1 (gS.no_npc_combat_8r1)
#endif


/* Binary-truth shop availability aliases (single flag in original 68k binaries) */
#ifndef canshop
#define canshop logloaded
#endif
#ifndef shopavail
#define shopavail logloaded
#endif
#ifndef shop_s
#define shop_s shop
#endif


/* PlayerPRO 5 & Dual Viewport unified macros */
#define gMADInit (gS.gMADInit)
#define MADDriver (gS.MADDriver)
#define musicfile (gS.musicfile)
#define musicloaded (gS.musicloaded)
#define musicpostionsave (gS.musicpostionsave)
#define screensize (gS.screensize)
#define pref_screensize (gS.pref_screensize)
#define gScreenSizeMenuItem (gS.gScreenSizeMenuItem)
#define pref_hq_audio (gS.pref_hq_audio)
#define gAudioRateMenuItem (gS.gAudioRateMenuItem)
#define gProfileScore (gS.gProfileScore)
#define musicvol oldvolume
#define music_track_mode_515 musictoggle
#define save_opts musictoggle
#define var_07d8 ((char *)musictoggle)
#ifdef REALMZ_SDL_BUILD
#pragma pack(pop)
#endif
#endif /* REALMZ_VARIABLES_H */
