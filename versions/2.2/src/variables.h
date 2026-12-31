/*
 * Realmz 2.0.4 -- Unified global types & extern declarations (variables.h)
 * Auto-generated for unified multi-segment Classic Mac builds.
 */

#ifndef REALMZ_VARIABLES_H
#define REALMZ_VARIABLES_H

#define REALMZ_UNIFIED_BUILD 1

#include <Sound.h>
#include <time.h>
#include "realmz_globals.h"

#ifndef NIL
#define NIL 0L
#endif

#ifdef REALMZ_UNIFIED_BUILD
typedef struct {
	short f_delayspeed;               /* +0  ($ffffa490) */
	short f_oldspeed;                 /* +2  ($ffffa492) */
	short f_pad_a494;                 /* +4  ($ffffa494) */
	short f_volume;                   /* +6  ($ffffa496) */
	char  f_pref_defaultspell;        /* +8  ($ffffa498) */
	char  f_pref_showcast;            /* +9  ($ffffa499) */
	char  f_numchannel;               /* +10 ($ffffa49a) pref_usehashmarks */
	char  f_maxchan;                  /* +11 ($ffffa49b) */
	char  f_lastgame;                 /* +12 ($ffffa49c) */
	char  f_pref_a49d;                /* +13 ($ffffa49d) */
	char  f_pref_dropitemprotection;  /* +14 ($ffffa49e) */
	char  f_pref_forgettreasure;      /* +15 ($ffffa49f) */
	char  f_pref_fasttrade;           /* +16 ($ffffa4a0) */
	char  f_pref_autocash;            /* +17 ($ffffa4a1) */
	char  f_pref_autojoin;            /* +18 ($ffffa4a2) */
	char  f_pref_autoid;              /* +19 ($ffffa4a3) */
	char  f_pref_usedefaultfont;      /* +20 ($ffffa4a4) */
	char  f_pref_colormenus;          /* +21 ($ffffa4a5) */
	char  f_pref_showcaste;           /* +22 ($ffffa4a6) */
	char  f_pref_reducesound;         /* +23 ($ffffa4a7) */
	char  f_pref_showdescript;        /* +24 ($ffffa4a8) */
	char  f_pref_quickshow;           /* +25 ($ffffa4a9) */
	char  f_pref_hidedesktop;         /* +26 ($ffffa4aa) */
	char  f_pref_manualbandage;       /* +27 ($ffffa4ab) */
	char  f_pref_showbleedmessage;    /* +28 ($ffffa4ac) */
	char  f_pref_shownextroundmessage;/* +29 ($ffffa4ad) */
	char  f_pref_auto256;             /* +30 ($ffffa4ae) */
	char  f_pref_autoweapswitch;      /* +31 ($ffffa4af) */
	char  f_pref_disablemusic;        /* +32 (2.2 Disable Music) */
	char  f_pref_disablenpcs;         /* +33 (2.2 Disable NPCs) */
	char  f_pad_a4b2[4];              /* +34..+37 */
	short f_defaultfont;              /* +38 ($ffffa4b6) */
} RealmzPrefs204;
extern RealmzPrefs204 gPrefs204;

typedef struct {
	short currentscenario;
	short howhard;
	short fat;
	short partycondition[10];
} SaveShorts204;

typedef struct {
	float percent;
	float hardpercent;
} SaveFloats204;

typedef struct {
	char deltax;
	char deltay;
	char scenarioname[50];
	char killparty;
	char charnum;
	char pad_e782;
	char currentlog;
	char quest[128];
	char commandkey;
	char cl;
	char cr;
	char charselectnew;
	char map_e808[10];
	char map_e812[10];
	char inscroll;
	char indung;
	char pad_e81e;
	char editon;
	char incamp;
	char initems;
	char inswap;
	char inbooty;
	char logloaded;
	char campavail;
	char intemple;
	char inshop;
	char pad_e828;
	char templeavail;
	char pad_e82a;
	char canshop;
	char shopequip;
	char pad_e82d[15];
} SaveBytes204;

typedef struct {
	long x_save;
	long pad_e85a[3];
	long dunglevel;
	long lookx;
	long looky;
	long reclevel[5];
	long fieldx;
	long fieldy;
	long floorx;
	long floory;
	long moneypool[3];
} SaveLongs204;
#endif

typedef struct {
	short battle[13][13]; /* +0x000 */
	char dist;            /* +0x152 */
	char pad153;          /* +0x153 */
	short messagebefore;  /* +0x154 */
	short messageafter;   /* +0x156 */
	short pad158;         /* +0x158 */
} BattleRecord;

typedef struct {
long age;
short tohit;
char dodge, missile, pad0c, traiter, normattacks, pad1a, pad1b, target;
char numitems, weaponsound, pad2_10, staminadice, attackbonus, magco;
char position, maglu, pad3_16, magst, pad3[2];
char st, in, wi, de, co, lu, ch, movebonus, ac, magres, damage, race;
char pad3c_b,gender,level,pad3d,movementmax,pad3b_odd,pad3b[7];
char inbattle;
unsigned short load,loadmax;
short stamina,staminamax,portrait,iconid,spellpoints,spellpointsmax;
long exp;
char name[30];
unsigned short money[3];
char caste,pad5c,condition[40],spellbook[7][12],special[12];
char toggle,pad_f7;
short nohands,armor[20],weaponnum,missilenum;
ItemSlot items[30];
ScrollSlot scrollcase[5];
char hasturned,f1ef,bleeding,f1f1,spec[14],save[8];
} CharRec204;

typedef struct {
	long age;
	short tohit;
	char dodge;
	char missile;
	char pad0c;
	char traiter;
	char normattacks;
	char pad1a;
	char pad1b;
	char target;
	char numitems;
	char weaponsound;
	char pad2_10;
	char staminadice;
	char attackbonus;
	char magco;
	char position;
	char maglu;
	char pad3_16;
	char magst;
	char pad3[2];
	char st;
	char in;
	char wi;
	char de;
	char co;
	char lu;
	char ch;
	char movebonus;
	char ac;
	char magres;
	char damage;
	char race;
	char pad3c_b;
	char gender;
	char level;
	char pad3d;
	char movementmax;
	char pad3b_odd;
	char pad3b[7];
	char inbattle;
	unsigned short load;
	unsigned short loadmax;
	short stamina;
	short staminamax;
	short portrait;
	short iconid;
	short spellpoints;
	short spellpointsmax;
	char pad5_44[4];
	char name[30];
	unsigned short money[3];
	char caste;
	char pad5c;
	char condition[40];
	char spellbook[7][12];
	char special[12];
	char toggle;
	char pad6a3;
	short nohands;
	short armor[20];
	short weaponnum;
	short missilenum;
	ItemSlot items[30];
	ScrollSlot scrollcase[5];
	char hasturned;
	char f1ef;
	char bleeding;
	char f1f1;
	char spec[14];
	char save[8];
} CharRecord204;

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
	char code[4][8];
	short id[4][8];
	char choiceresult;
	char wordresult;
	char group[8];
	short spellid[10];
	char spellresult[10];
	short itemid[5];
	char itemresult[5];
	Boolean canbackout;
	Boolean hasthief;
	char maxtimes, castesuccess, thiefsuccess, thieffail;
	short prompt;
} Enc2Record;

typedef struct {
	char code[4][8];
	short id[4][8];
	char choiceresult[4];
	Boolean canbackout;
	char maxtimes;
	char castesuccess;
	short prompt;
} EncRecord;

typedef struct {
	char hd;               /* +0x00 */
	char pad01[0xA9];      /* +0x01 .. +0xA9 */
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
	char pad07;             /* +0x07 */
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
} Monster204;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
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
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[6];
	char monname[40];
} MonsterRec204;

typedef MonsterRec204 MonsterRecord;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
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
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char pad6[6];
} MonsterRecordOld;

typedef struct {
	MonsterRecordOld m;
	char pad_204[40];
} MonRec204;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;           /* +0x02 agility */
	unsigned char pict;    /* +0x03 */
	char pad0_4[4];        /* +0x04 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char type0;            /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[8];       /* +0x0C .. +0x13 */
	char attacks[6][4];    /* +0x14 .. +0x2B */
	char pad2a_post;       /* +0x2C */
	char cansum;           /* +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	short money[3];        /* +0x3A .. +0x3F */
	char pad2b[20];        /* +0x40 .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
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
	char attacknum;        /* +0xA4 */
	char pad6[5];          /* +0xA5 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char movementmax;
	char pad0_5[3];
	char traiter;
	char size;
	char type0;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short spellpoints;
	short pad66;
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char guarding;
	char pad4_b;
	char beenattacked;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6[45];
} MonsterRecord204_getup;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char type0;
	char type1;
	char pad2a_0[8];
	char attacks[6][4];
	char pad2a_post;
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	char pad2b[20];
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
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6[5];
	char name[40];
} MonsterRecord204_name;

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
	short pad12;           /* +0x12 .. +0x13 (20 bytes in 2.0.4) */
} QueRecord204;

typedef struct {
	Rect randrect[20];
	short percent[20];
	short randdoor[20][3];
	short randdoorpercent[20][3];
} RandLevel204;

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
	char pad13;
} SpellField204;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	short pad10;
	char active2;
	char pad13;
} SpellField204_8;

typedef struct {
	char sound2;       /* +0x00 */
	char targettype;   /* +0x01 */
	char pad02;        /* +0x02 */
	char special;      /* +0x03 */
	char pad04[26];
} SpellInfo204;

typedef struct {
	Boolean type[10];
	char modifer[8], codes[8], codef[8];
	short texts[8], textf[8], sounds[8], soundf[8];
	short spell, lowdamage, highdamage, tumblers;
	short prompt[3], sound[3];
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
	short sec, min, hour, mday, mon, year, wday, yday, isdst;
} Tyme204;

/* Shared Realmz 2.0.4 field accessor macros */
#define ITEM_VSSMALL  (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE  (*(short *)((char *)&item + 0x48))
#define ITEM_HEAT     (*(short *)((char *)&item + 0x4A))
#define ITEM_COLD     (*(short *)((char *)&item + 0x4C))
#define ITEM_ELEC     (*(short *)((char *)&item + 0x4E))
#define ITEM_VSUNDEAD (*(short *)((char *)&item + 0x50))
#define ITEM_VSDD     (*(short *)((char *)&item + 0x52))
#define ITEM_VSEVIL   (*(short *)((char *)&item + 0x54))
#define CHAR_EXP(idx) (*(long *)((char *)&c[idx] + 0x44))
#define MON2 monster2
#define MON monster204
#define M mon204
#define MP monpick204
#define C c204
#define enc (*(EncRecord *)enc_buf)
#define enc2 (*(Enc2Record *)enc2_buf)
#define thief (*(ThiefRecord *)treasure_buf)
#define spellinfo2 (*(SpellInfo204 *)spellinfo)
#define c204 ((CharRec204 *)c)
#define monster2 ((MonRec2 *)monster204)
#define mon204 ((Monster204 *)monster204)
#define doorlist ((DoorRec *)door)

extern short GlobalLeft;
extern short GlobalTop;
extern Rect LEFT_PILLAR_RECT[4];
extern Rect PILLAR_RECT_SOURCE[4];
extern Rect RIGHT_PILLAR_RECT[4];
extern Rect VERTDEST[10];
extern Rect VERTSOURCE[3][10];
extern Rect WALL1[4];
extern Rect WALL2[4];
extern Rect WALL3[4];
extern Rect WALL4[4];
extern Rect WALLDEST[14];
extern DialogPtr about_dlg;
extern short actiontaken[8];
extern short actiontaken_204[8];
extern short adjdam;
extern char aimindex;
extern ItemRecord allarmor[2];
extern ItemRecord allhelms[2];
extern ItemRecord allmagic[2];
extern ItemRecord allsupply[2];
extern ItemRecord allweapons[2];
extern ControlHandle armor;
extern CCrsrHandle ask;
extern char attackloop;
extern ControlHandle attacks;
#ifdef REALMZ_UNIFIED_BUILD
#define auto256 (gPrefs204.f_pref_auto256)
#else
extern char auto256;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define autocash pref_autocash
#else
extern char autocash;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define autojoin pref_autojoin
#else
extern char autojoin;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define autoswitchmelee pref_autoweapswitch
#else
extern char autoswitchmelee;
#endif
extern Rect backrect;
extern ControlHandle barbut;
#ifdef REALMZ_UNIFIED_BUILD
#define basepath scenarioname
#else
extern char basepath[64];
#endif
extern BattleRecord battle;
extern short battlenum;
extern char behind;
extern Rect bigspellrect;
extern char blank;
extern char blankround;
extern short blankround_204;
extern BitMap bm288;
extern Rect bodyrect;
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
extern char *buf_ed1c;
extern Rect buttons;
extern ControlHandle campbut;
#define campwindow mainwin
extern short canundo;
extern short canundo204;
extern char canundo_204;
#ifdef REALMZ_UNIFIED_BUILD
#define cast_count_a49b numchannel
#else
extern char cast_count_a49b;
#endif
#define castbut castspellsbut
extern char caster_d58;
extern ControlHandle castspellsbut;
#define charbut charmainbut
extern ControlHandle charitemsvert;
extern ControlHandle charmainbut;
extern Rect charselectrect;
extern Rect chr;
extern char cl;
extern char cleanage;
#ifdef REALMZ_UNIFIED_BUILD
#define colormenus pref_colormenus
#else
extern char colormenus;
#endif
extern char combat_abort_98c9;
extern char combat_flag_2242;
#ifdef REALMZ_UNIFIED_BUILD
#define combatbtnrect buttons
#else
extern Rect combatbtnrect;
#endif
extern ControlHandle combatitem;
extern char combatround;
extern char commandkey;
extern long compact_grow;
extern ControlHandle condition;
extern MenuHandle copy_menu;
extern Handle copywright;
extern short count;
extern char cr;
extern char ctd3_buf[0x28];
extern short ctd3_rec[20];
#ifdef REALMZ_UNIFIED_BUILD
#define ctrl_213a leftarrowr
#else
extern ControlHandle ctrl_213a;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define ctrl_213e rightarrowr
#else
extern ControlHandle ctrl_213e;
#endif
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
extern short curControlValue;
extern char curchan;
#ifdef REALMZ_UNIFIED_BUILD
#define curdoor (*((DoorRec *)&infodoor))
#else
extern DoorRec curdoor;
#endif
extern short curdoor_idx;
extern WindowPtr curitemswindow;
extern char currentDepth;
extern short dam_type;
extern short damage;
extern RGBColor darkgrey;
#ifdef REALMZ_UNIFIED_BUILD
#define defaultfont (gPrefs204.f_defaultfont)
#define font defaultfont
#else
extern short defaultfont;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define defaultspell pref_defaultspell
#else
extern char defaultspell;
#endif
extern char delaywho;
extern char deltay;
extern char demo;
extern ControlHandle departshop;
extern short depth;
extern short didattack;
extern short didattack204;
extern short didattack_204;
extern float diffmult;
extern char displaytag;
extern long door_loc;
extern short dotime[6];
extern TimeEnc204 dotime204;
extern char dotime_buf[0x28];
extern short downshift;
extern char drawright_flag;
#ifdef REALMZ_UNIFIED_BUILD
#define dropitemprotection pref_dropitemprotection
#else
extern char dropitemprotection;
#endif
extern DialogPtr dummy;
extern DialogPtr dummyDialog;
extern DialogPtr dummy_dlg;
extern short dung3d_mode;
extern char dung_dark;
extern char dung_dir;
extern char dung_flag_95d4;
extern char dung_flag_98c8;
extern char dung_light;
extern char dung_torch;
extern long dungx;
extern long dungy;
extern short duration;
#ifdef REALMZ_UNIFIED_BUILD
#define enc1 (*(Enc1Rec *)enc_buf)
#else
extern Enc1Rec enc1;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define enc2_group (enc2.group)
#else
extern char enc2_group[8];
#endif
extern char enc_left;
extern char enc_mode;
extern char encountflag;
extern char enemy[12];
#define equipbut swapbut
#define errrect infosmall
extern long exp_dummy;
extern char extra_save[10];
extern char extra_save_a9d2[10];
extern short extracode[5];
#ifdef REALMZ_UNIFIED_BUILD
#define f70d_solid2 (mapstats2[11][1])
#define f70e_a (mapstats2[12][0])
#define f70f_b (mapstats2[12][1])
#define f70f_solid (mapstats2[12][1])
#define f710_base (mapstats2[13][0])
#define f712_a (mapstats2[14][0])
#define f712_b (mapstats2[14][1])
#define f714_a (mapstats2[15][0])
#define f714_b (mapstats2[15][1])
#define f716_a (mapstats2[16][0])
#define f716_b (mapstats2[16][1])
#define f718_a (mapstats2[17][0])
#define f718_b (mapstats2[17][1])
#define f721_off ((char)mapstats2[21][1])
#else
extern unsigned char f70d_solid2;
extern unsigned char f70e_a;
extern unsigned char f70f_b;
extern unsigned char f70f_solid;
extern unsigned char f710_base;
extern unsigned char f712_a;
extern unsigned char f712_b;
extern unsigned char f714_a;
extern unsigned char f714_b;
extern unsigned char f716_a;
extern unsigned char f716_b;
extern unsigned char f718_a;
extern unsigned char f718_b;
extern char f721_off;
#endif
extern FInfo fileinfo;
extern short first_s;
extern char flag_2239;
extern char flag_2240;
extern char flag_3343;
extern char flag_e700;
extern char flag_e74c;
extern char flag_e74d;
extern char flamestage;
extern short flashflag;
extern DialogPtr flashwindow;
extern long floorx;
extern long floorx204;
extern long floory;
extern long floory204;
#ifdef REALMZ_UNIFIED_BUILD
#define font2 font
#else
extern short font2;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define forgettreasure pref_forgettreasure
#else
extern char forgettreasure;
#endif
extern FILE *fp;
#ifdef REALMZ_UNIFIED_BUILD
#define freemem templong
#else
extern long freemem;
#endif
extern MenuHandle gApple;
extern PixMapHandle gBackPix;
extern GWorldPtr gBackWorld;
extern MenuHandle gBeast;
extern CTabHandle gColorTable;
extern ControlHandle gCurCtrl;
#ifdef REALMZ_UNIFIED_BUILD
#define gCurTime (((Tyme204 *)tyme)->yday)
#else
extern short gCurTime;
#endif
extern FInfo gFInfo;
extern MenuHandle gFile;
extern PixMapHandle gFloorPix;
extern GWorldPtr gFloorWorld;
extern PixMapHandle gHWallsPix;
extern GWorldPtr gHWallsWorld;
extern PixPatHandle gHilite;
extern PixPatHandle gNeutral;
extern PixPatHandle gShadow;
extern char gHasWaitNextEvent;
extern GDHandle gMainDevice;
#define gMainPic gMainPic2
extern PicHandle gMainPic1;
extern PicHandle gMainPic2;
#define gMenu1 gSound
#define gMenu2 gSpeed
#ifdef REALMZ_UNIFIED_BUILD
#define gMenu2216 gGame
#else
extern MenuHandle gMenu2216;
#endif
#define gMenuBar myMenuBar
extern MenuHandle gOptions;
extern MenuHandle gParty;
#ifdef REALMZ_UNIFIED_BUILD
#define gPartyMenu gParty
#else
extern MenuHandle gPartyMenu;
#endif
extern PixMapHandle gPillarsPix;
extern GWorldPtr gPillarsWorld;
extern Player3D gPlayer;
extern short gQuit204;
#define gRightCtrl shopitemsvert
extern short gScenRes;
extern MenuHandle gScenario;
#ifdef REALMZ_UNIFIED_BUILD
#ifndef gSpellMenu
#define gSpellMenu gScenario
#endif
#endif
extern Rect gScreenRect;
#define gShopMenuBar copywright
extern MenuHandle gSound;
extern MenuHandle gSpeed;
#ifdef REALMZ_UNIFIED_BUILD
#define gStop204 gStop_w
#define gStop_s gStop_w
#else
extern short gStop204;
extern short gStop_s;
#endif
extern short gStop_w;
extern PixMapHandle gVWallsPix;
extern GWorldPtr gVWallsWorld;
extern WindowPtr gWindow;
#ifdef REALMZ_UNIFIED_BUILD
#define gbuff ((BitMap **)gbuff2pm)
#define gbuff1 ((BitMap **)gbuff2pm)
#define gbuff2 ((BitMap **)gbuff3pm)
#define gthePixels_bm ((BitMap **)gthePixels)
#define gmaps_bm gmaps
#define lookrect backrect
#define maskbits bm288
#else
extern BitMap **gbuff;
extern BitMap **gbuff1;
#endif
extern PixMapHandle gbuff2pm;
#ifdef REALMZ_UNIFIED_BUILD
#define gbuff3d ((BitMap **)gbuff3pm)
#else
extern BitMap **gbuff3d;
#endif
extern PixMapHandle gbuff3pm;
#define gen picGen
#define gitems itemswindow
extern BitMap gmaps;
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap gmaps_bm;
#endif
extern ControlHandle goitems;
extern long gold_bonus;
extern RGBColor goldcolor;
extern char gotword[256];
#define demodata gotword
extern RGBColor greencolor;
extern Rect greybox;
extern short gshopitem;
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap **gthePixels_bm;
#endif
extern float hardpercent;
extern short has_action_99b8;
extern char head;
extern ControlHandle helms;
extern char hide;
#ifdef REALMZ_UNIFIED_BUILD
#define hidedesktop pref_hidedesktop
#else
extern char hidedesktop;
#endif
extern short hm1;
extern short hm2;
extern short hm3;
extern short hm4;
extern short holdval;
extern short howhard;
extern short hp1;
extern short hp2;
extern short hp3;
extern short hp4;
#define identified lg
extern char in_enc2;
extern char in_scratch;
extern char inboat;
extern char inbooty_204;
#ifdef REALMZ_UNIFIED_BUILD
#define incombat204 incombat
#else
extern short incombat204;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define incombat_204 incombat
#else
extern short incombat_204;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define incombat_s incombat
#else
extern short incombat_s;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define incombat_w incombat
#else
extern short incombat_w;
#endif
extern char incr204;
extern short incr_204;
#define incr_w incr
extern Rect info;
extern DialogPtr info2;
extern short infocombat;
extern DoorRecord infodoor;
extern Rect infosmall;
extern char innotes;
#ifdef REALMZ_UNIFIED_BUILD
#define inscroll_b inscroll
#define inspell_204 inspell
#else
extern Boolean inscroll_b;
extern short inspell_204;
#endif
#define inspell204 inspell
#define inspell_s inspell
#define inspell_w inspell
extern short ischar;
extern short itemidx;
extern ControlHandle itemsbut;
extern short itemused;
extern short itemused204;
extern char journalindex2;
extern short key;
#ifdef REALMZ_UNIFIED_BUILD
#define key_g key
#else
extern short key_g;
#endif
extern char keypad_flag_a89f;
extern char keypad_flag_a947;
#ifdef REALMZ_UNIFIED_BUILD
#define land_base_hi     (mapstats2[13][1])
#define land_base_lo     (mapstats2[13][0])
#define land_chance      ((char *)&mapstats2[17][0])
#define land_max_wall    (mapstats2[5][1])
#define land_min_wall    (mapstats2[5][0])
#define land_pair        ((unsigned char (*)[2])&mapstats2[10][0])
#define land_rubble_hi   (mapstats2[15][1])
#define land_rubble_lo   (mapstats2[15][0])
#define land_solid_max   (((unsigned char *)&mapstats)[1])
#define land_solid_min   (((unsigned char *)&mapstats)[0])
#define land_spec_hi     (mapstats2[14][1])
#define land_spec_lo     (mapstats2[14][0])
#define land_tree_chance ((char)mapstats2[21][0])
#define land_tree_delta  ((char)mapstats2[21][1])
#define land_tree_hi     (mapstats2[18][1])
#define land_tree_lo     (mapstats2[18][0])
#else
extern unsigned char land_base_hi;
extern unsigned char land_base_lo;
extern char land_chance[8];
extern unsigned char land_max_wall;
extern unsigned char land_min_wall;
extern unsigned char land_pair[8][2];
extern unsigned char land_rubble_hi;
extern unsigned char land_rubble_lo;
extern unsigned char land_solid_max;
extern unsigned char land_solid_min;
extern unsigned char land_spec_hi;
extern unsigned char land_spec_lo;
extern char land_tree_chance;
extern char land_tree_delta;
extern unsigned char land_tree_hi;
extern unsigned char land_tree_lo;
#endif
extern char lastcaste;
#ifdef REALMZ_UNIFIED_BUILD
#define lastgame (gPrefs204.f_lastgame)
#else
extern char lastgame;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define lastkey key
#else
extern short lastkey;
#endif
extern short lastshown;
extern char lastspell[6][2];
extern ControlHandle leftarrow;
extern ControlHandle leftarrowr;
extern ControlHandle leftcharacter;
extern short leftscroll;
#define leftshift GlobalLeft
extern char levitate_flag;
extern char levitate_redraw;
extern short lg204;
extern short lg_204;
extern RGBColor lightgrey;
extern BitMap linebm;
extern Rect liner1;
extern Rect liner2;
extern char linex;
extern char liney;
#ifndef REALMZ_UNIFIED_BUILD
extern Rect lookrect;
#endif
extern short loop;
extern short loop_g;
extern ControlHandle magic;
#ifdef REALMZ_UNIFIED_BUILD
#define manualbandage pref_manualbandage
#else
extern char manualbandage;
#endif
extern char map_e808[10];
extern char map_e812[10];
extern char map_known[20];
#define maprect textrect
extern short mapshiftx;
extern short mapshifty;
extern unsigned char mapstats2[22][2];
#ifdef REALMZ_UNIFIED_BUILD
#define mapstats mapstats2
#else
extern BitMap maskbits;
#endif
extern WindowPtr mat;
extern short maxControlValue;
#ifdef REALMZ_UNIFIED_BUILD
#define maxchan (gPrefs204.f_maxchan)
#else
extern char maxchan;
#endif
extern long maxlevel;
extern short maxmonsters;
#ifdef REALMZ_UNIFIED_BUILD
#define maxsnd numchannel
#else
extern char maxsnd;
#endif
extern ControlHandle melee;
extern char memoryspell;
extern short memoryspell204;
extern long menuChoice;
#ifdef REALMZ_UNIFIED_BUILD
typedef short MenuPosArr[256];
extern MenuPosArr *menupos_ptr;
#define menupos (*menupos_ptr)
#else
extern short menupos[256];
#endif
extern short messageafter;
extern short middle;
extern short minControlValue;
#ifdef REALMZ_UNIFIED_BUILD
#define mon_group battlenum
#else
extern short mon_group;
#endif
extern ControlHandle moneybut;
extern MonRec2 monpick;
extern MonsterRecord204 monpick204;
extern char monpos_flag;
#ifdef REALMZ_UNIFIED_BUILD
typedef MonsterRecord MonArr20[50];
extern MonArr20 *monster_ptr;
#define monster (*monster_ptr)
typedef MonsterRecord204 Mon204Arr20[50];
extern Mon204Arr20 *monster204_ptr;
#define monster204 (*monster204_ptr)
#else
extern MonsterRecord monster[20];
extern MonsterRecord204 monster204[20];
#endif
extern ControlHandle monsterbut;
extern char monstercastblock;
extern char monstercasting;
extern short monsterturn204;
#ifdef REALMZ_UNIFIED_BUILD
#define monsterturn_204 monsterturn204
#define monsterturn_s monsterturn204
#else
extern short monsterturn_204;
extern short monsterturn_s;
#endif
extern char monsterup;
#ifdef REALMZ_UNIFIED_BUILD
#define monsterup_204 monsterup
#else
extern char monsterup_204;
#endif
extern ControlHandle movelook;
extern char multiview;
extern char mute_a4a7;
extern Handle myMenuBar;
extern char needdungeonupdate;
extern char needdungeonupdate_204;
extern MCTableHandle newmcinfo;
extern MCTableHandle oldmcinfo;
extern char no_moveback;
extern char noattackfriend;
#define nokeys stop
#define non picLightYellow
extern char nosound;
extern short nospell204;
extern NoteRecord204 note204;
extern char note_buf204[0x10C];
extern CCrsrHandle notecursor;
extern char nspells[7];
#ifdef REALMZ_UNIFIED_BUILD
#define numchannel (gPrefs204.f_numchannel)
#else
extern char numchannel;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define numchannel_204 numchannel
#else
extern char numchannel_204;
#endif
extern char numenemy;
#ifdef REALMZ_UNIFIED_BUILD
#define numfoes numenemy
#define numhandles_a49b numchannel
#else
extern short numfoes;
extern char numhandles_a49b;
#endif
extern short numitems_g;
#ifdef REALMZ_UNIFIED_BUILD
#define nummon204 nummon
#else
extern short nummon204;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define nummon_204 nummon
#define nummon_w nummon
#define numsound numchannel
#else
extern char nummon_204;
extern short nummon_w;
extern char numsound;
#endif
extern Ptr oldCopyBits;
extern unsigned long oldflametick;
#ifdef REALMZ_UNIFIED_BUILD
#define oldspeed (gPrefs204.f_oldspeed)
#else
extern short oldspeed;
#endif
extern char oldspellx;
extern char oldspelly;
extern long oldtime;
#define on picLightGreen
#define orderbut itemsbut
extern char orderlist[10];
extern short origvol;
#define otherwin_a43c mainwin
extern DialogPtr party;
extern char party_fled;
extern char party_icon_9927;
extern char partyflag;
#define pic203 gMainPic
#define picButton picGen
extern PicHandle picGen;
extern PicHandle pic_handle;
extern char pick;
extern short poisoned;
extern short poisoned204;
extern ControlHandle poolshop;
#ifdef REALMZ_UNIFIED_BUILD
#define poss poss204
#else
extern short poss;
#endif
extern short poss204;
#ifdef REALMZ_UNIFIED_BUILD
#define pref ((char *)&gPrefs204)
#define pref_a49d (gPrefs204.f_pref_a49d)
extern char pref_active;
#define pref_auto256 (gPrefs204.f_pref_auto256)
#define pref_autocash (gPrefs204.f_pref_autocash)
#define pref_autoid (gPrefs204.f_pref_autoid)
#define pref_autojoin (gPrefs204.f_pref_autojoin)
#define pref_autoweapswitch (gPrefs204.f_pref_autoweapswitch)
#define pref_disablemusic (gPrefs204.f_pref_disablemusic)
#define pref_disablenpcs (gPrefs204.f_pref_disablenpcs)
#define pref_buf ((char *)&gPrefs204)
#define pref_colormenus (gPrefs204.f_pref_colormenus)
#define pref_defaultspell (gPrefs204.f_pref_defaultspell)
#define pref_dropitemprotection (gPrefs204.f_pref_dropitemprotection)
#define pref_fasttrade (gPrefs204.f_pref_fasttrade)
#define pref_forgettreasure (gPrefs204.f_pref_forgettreasure)
#define pref_hidedesktop (gPrefs204.f_pref_hidedesktop)
#define pref_manualbandage (gPrefs204.f_pref_manualbandage)
#define pref_quickshow (gPrefs204.f_pref_quickshow)
#define pref_reducesound (gPrefs204.f_pref_reducesound)
#define pref_showbleedmessage (gPrefs204.f_pref_showbleedmessage)
#define pref_showcast (gPrefs204.f_pref_showcast)
#define pref_showcaste (gPrefs204.f_pref_showcaste)
#define pref_showdescript (gPrefs204.f_pref_showdescript)
#define pref_shownextroundmessage (gPrefs204.f_pref_shownextroundmessage)
#define pref_usedefaultfont (gPrefs204.f_pref_usedefaultfont)
#define pref_usehashmarks (gPrefs204.f_numchannel)
#define prefdata ((char *)&gPrefs204)
#else
extern char pref[40];
extern char pref_a49d;
extern char pref_active;
extern char pref_auto256;
extern char pref_autocash;
extern char pref_autoid;
extern char pref_autojoin;
extern char pref_autoweapswitch;
extern char pref_disablemusic;
extern char pref_disablenpcs;
extern char pref_buf[40];
extern char pref_colormenus;
extern char pref_defaultspell;
extern char pref_dropitemprotection;
extern char pref_fasttrade;
extern char pref_forgettreasure;
extern char pref_hidedesktop;
extern char pref_manualbandage;
extern char pref_quickshow;
extern char pref_reducesound;
extern char pref_showbleedmessage;
extern char pref_showcast;
extern char pref_showcaste;
extern char pref_showdescript;
extern char pref_shownextroundmessage;
extern char pref_usedefaultfont;
extern char pref_usehashmarks;
extern char prefdata[40];
#endif
extern MenuHandle prefer;
extern char putup;
extern QueRecord que[20];
extern QueRecord204 que204[20];
extern char quest[128];
#ifdef REALMZ_UNIFIED_BUILD
#define quest_flag quest
#else
extern char quest_flag[128];
#endif
extern char quest_val;
extern char quitbuf[16];
#ifdef REALMZ_UNIFIED_BUILD
typedef struct {
	char priv[76];
	long randSeed;
	BitMap screenBits;
	Cursor arrow;
	Pattern dkGray;
	Pattern ltGray;
	Pattern gray;
	Pattern black;
	Pattern white;
	GrafPtr thePort;
} RealmzQDGlobals;
extern RealmzQDGlobals gQD;
#define randSeed   (gQD.randSeed)
#define screenBits (gQD.screenBits)
#define thePort    (gQD.thePort)
#else
extern long randSeed;
#endif
extern short rand_rect[20][4];
extern short rand_tiles[20];
extern short rand_xy[20][2];
#ifdef REALMZ_UNIFIED_BUILD
extern RandLevel204 *randlevel204_ptr;
#define randlevel204 (*randlevel204_ptr)
#else
extern RandLevel204 randlevel204;
#endif
extern char range[62];
extern char reRender;
#ifdef REALMZ_UNIFIED_BUILD
#define rec1_0b38 enc_buf
#else
extern char rec1_0b38[0x6A];
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define rec2_0b38 enc2_buf
#else
extern char rec2_0b38[0xA0];
#endif
extern long reclevel[5];
#ifdef REALMZ_UNIFIED_BUILD
#define reducesound pref_reducesound
#define reducesound_204 pref_reducesound
#else
extern char reducesound;
extern char reducesound_204;
#endif
extern long reg_a;
extern long reg_b;
extern char reg_flag;
extern long reg_num;
extern char reg_ok;
extern Str255 reg_str;
extern short regenerate;
extern short regenerate204;
extern Str255 regname;
extern short reply204;
extern short reply_204;
extern char reply_pad;
extern short reply_s;
extern short reply_w;
#ifdef REALMZ_UNIFIED_BUILD
#define resetvolume origvol
#else
extern short resetvolume;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define resultrect bodyrect
#else
extern Rect resultrect;
#endif
extern char revertgame;
extern ControlHandle rightarrow;
extern ControlHandle rightarrowr;
extern ControlHandle rightcharacter;
extern char rotate;
extern short scen_item;
extern MenuHandle scen_menu;
extern Str255 scen_name;
extern long scratch_flag;
#define screen mainwin
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap screenBits;
#endif
extern short scribing204;
#ifdef REALMZ_UNIFIED_BUILD
#define scribing_s scribing
#else
extern short scribing_s;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define scribing_w scribing
#else
extern short scribing_w;
#endif
extern ControlHandle search;
#define searchbut search
extern char secret_abort_98c9;
extern char seemless;
extern char seenit;
extern ControlHandle shareshop;
extern short shop;
#ifdef REALMZ_UNIFIED_BUILD
typedef char ShopCountsArr[1000];
typedef short ShopItemsArr[1000];
extern ShopCountsArr *shop_counts_ptr;
extern ShopItemsArr *shop_items_ptr;
#define shop_counts (*shop_counts_ptr)
#define shop_items (*shop_items_ptr)
#else
extern char shop_counts[1000];
extern short shop_items[1000];
#endif
extern char shop_flag_a9f0;
#define shop_inflation (*(short *)&logdata[3000])
extern short shop_mode;
extern short shop_step;
extern RGBColor shopcolor;
extern ControlHandle shopctl_f17e;
extern char shopdir;
extern short shopindex;
extern short shopitems[10];
extern ControlHandle shopitemsvert;
extern short shopselection;
#define shopwindow gshop
#ifdef REALMZ_UNIFIED_BUILD
#define showbleedmessage pref_showbleedmessage
#else
extern char showbleedmessage;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define showcast pref_showcast
#else
extern char showcast;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define showcaste pref_showcaste
#else
extern char showcaste;
#endif
extern ControlHandle showconditionbut;
extern ControlHandle showitembut;
extern ControlHandle showitems;
extern CIconHandle showmagic;
#ifdef REALMZ_UNIFIED_BUILD
#define shownextroundmessage pref_shownextroundmessage
#else
extern char shownextroundmessage;
#endif
extern char showreg;
extern Rect showspell;
extern char showspellhelp_a4a8;
extern Rect sizestore;
extern short skip;
extern char skip_flag;
extern short skiptest;
extern SndChannelPtr sndchan[8];
extern Handle sndhandle;
extern char soundchan[4];
extern char soundchan_cur;
#ifdef REALMZ_UNIFIED_BUILD
#define soundoff pref_reducesound
#else
extern char soundoff;
#endif
extern short soundon;
#define soundvol volume
extern short specdamage;
extern Rect spell;
extern char spell_bonus;
extern char spell_e18;
extern char spell_e1b;
extern char spell_e1c;
extern char spell_flag;
extern SpellField204 spellfield204[20];
#define spellinfo_queicon (spellinfo[2])
extern char spelllook1;
extern Rect spellrect2;
extern char stepdx;
extern char stepdy;
extern CCrsrHandle stop;
extern CCrsrHandle stopcursor;
extern short stringindex;
extern char summonid;
extern ControlHandle supplies;
extern char suspended;
extern ControlHandle swapbut;
#ifdef REALMZ_UNIFIED_BUILD
#define swapchar charselectnew
#else
extern char swapchar;
#endif
extern char target[40][2];
extern char target_g[20][2];
#ifdef REALMZ_UNIFIED_BUILD
#define tarindex aimindex
#else
extern char tarindex;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef short TempFieldGrid90[90][90];
extern TempFieldGrid90 *tempfield_ptr;
#define tempfield (*tempfield_ptr)
#else
extern short tempfield[90][90];
#endif
extern short temple_id;
extern short templecost;
extern long tempvalue;
#ifdef REALMZ_UNIFIED_BUILD
#define textfont204 font
#else
extern short textfont204;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define theControl gCurCtrl
#else
extern ControlHandle theControl;
#endif
extern short theItem;
extern short theMenu;
extern short thePart;
#ifndef REALMZ_UNIFIED_BUILD
extern GrafPtr thePort;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef short TheShopArr[1000];
extern TheShopArr *theshop_id_ptr;
extern ShopCountsArr *theshop_num_ptr;
#define theshop_id (*theshop_id_ptr)
#define theshop_num (*theshop_num_ptr)
#else
extern short theshop_id[1000];
extern char theshop_num[1000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define thief_mod (thief.modifer)
#define thief_tumblers (thief.tumblers)
#else
extern char thief_mod[6];
extern short thief_tumblers;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef short TileBase61[61][3][3];
typedef short TileRoad40[40][3][3];
typedef short TileSpec20[20][3][3];
extern TileBase61 *tile_base_ptr;
extern TileRoad40 *tile_road_ptr;
extern TileSpec20 *tile_spec1_ptr;
extern TileSpec20 *tile_spec2_ptr;
#define tile_base (*tile_base_ptr)
#define tile_road (*tile_road_ptr)
#define tile_spec1 (*tile_spec1_ptr)
#define tile_spec2 (*tile_spec2_ptr)
#else
extern short tile_base[61][3][3];
extern short tile_road[40][3][3];
extern short tile_spec1[20][3][3];
extern short tile_spec2[20][3][3];
#endif
extern short tile_spec3[5][3][3];
extern Rect tiny[24];
#define topshift GlobalTop
extern ControlHandle torch;
#define torchbut torch
extern long totalexp;
extern char trace[3][60];
extern char track[60];
extern ControlHandle tradebut;
extern char traitorcount;
extern short treasure_data[24];
#ifdef REALMZ_UNIFIED_BUILD
#define treasure_exp (treasure_data[20])
#else
extern short treasure_exp;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define treasure_gems (treasure_data[22])
#else
extern short treasure_gems;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define treasure_gold (treasure_data[21])
#else
extern short treasure_gold;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define treasure_items treasure_data
#else
extern short treasure_items[20];
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define treasure_jew (treasure_data[23])
#else
extern short treasure_jew;
#endif
extern short ttt;
extern ControlHandle turn;
#ifdef REALMZ_UNIFIED_BUILD
#define tyme204 (*(Tyme204 *)tyme)
#define tyme_yday (((Tyme204 *)tyme)->yday)
#else
extern Tyme204 tyme204;
extern short tyme_yday;
#endif
extern short undead204;
extern short undead_204;
extern char undox204;
extern char undoy204;
#ifdef REALMZ_UNIFIED_BUILD
#define up lightthresh
#else
extern char up;
#endif
extern Boolean updatedir;
extern char updateshop_flag;
extern char use3d;
extern char usescroll;
extern short var_20ee;
extern Str255 versionstr;
extern short viewdung[14];
extern char viewtype;
extern short vm1;
extern short vm2;
extern short vm3;
extern short vm4;
#ifdef REALMZ_UNIFIED_BUILD
#define delayspeed (gPrefs204.f_delayspeed)
#define volume (gPrefs204.f_volume)
#else
extern short volume;
#endif
extern short vp1;
extern short vp2;
extern short vp3;
extern short vp4;
extern short vviewdung[10];
extern ControlHandle weapons;
extern short whichchar;
extern short width;
#ifdef REALMZ_UNIFIED_BUILD
#define winx GlobalLeft
#define winx_a4c8 GlobalLeft
#define winy GlobalTop
#define winy_a4c6 GlobalTop
#else
extern short winx;
extern short winx_a4c8;
extern short winy;
extern short winy_a4c6;
#endif
extern long y;


/* Binary-truth shop availability aliases (single flag in original 68k binaries) */
#ifndef canshop
#define canshop logloaded
#endif
#ifndef shopavail
#define shopavail logloaded
#endif

#endif /* REALMZ_VARIABLES_H */
