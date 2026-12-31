/*
 * Realmz 1.2.2 -- Unified global types & extern declarations (variables.h)
 * Auto-generated for unified multi-segment Classic Mac builds.
 */

#ifndef REALMZ_VARIABLES_H
#define REALMZ_VARIABLES_H

#define REALMZ_UNIFIED_BUILD 1

#include <Sound.h>
#include <time.h>
#include "realmz_globals.h"

#ifdef REALMZ_UNIFIED_BUILD
typedef struct {
	short f_delayspeed;   /* +0  ($ffff2092) */
	short f_oldspeed;     /* +2  ($ffff2094) */
	short f_pad_2096;     /* +4  ($ffff2096) */
	short f_volume;       /* +6  ($ffff2098) */
	char  f_pref_9a;      /* +8  ($ffff209a) defaultspell */
	char  f_pref_9b;      /* +9  ($ffff209b) showcast */
	char  f_numchannel;   /* +10 ($ffff209c) pref_9c */
	char  f_maxchan;      /* +11 ($ffff209d) */
	char  f_lastgame;     /* +12 ($ffff209e) */
	char  f_pref_9f;      /* +13 ($ffff209f) forgettreasure */
	char  f_pref_a0;      /* +14 ($ffff20a0) */
	char  f_pref_a1;      /* +15 ($ffff20a1) */
	char  f_pref_a2;      /* +16 ($ffff20a2) */
	char  f_pref_a3;      /* +17 ($ffff20a3) */
	char  f_pref_a4;      /* +18 ($ffff20a4) */
	char  f_pref_a5;      /* +19 ($ffff20a5) */
} RealmzPrefs122;
extern RealmzPrefs122 gPrefs122;

typedef struct {
	short currentscenario;
	short howhard;
	short fat;
	short partycondition[10];
} SaveShorts122;

typedef struct {
	float percent;
	float hardpercent;
} SaveFloats122;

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
} SaveBytes122;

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
} SaveLongs122;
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
} MonRec2;

typedef struct {
	Str255 string;
	long id;
	Boolean isdung;
	Boolean wasdark;
	short x, y, level;
} NoteRecord;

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
} QueRecord;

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
	Boolean type[10];
	char modifer[8], codes[8], codef[8];
	short texts[8], textf[8], sounds[8], soundf[8];
	short spell, lowdamage, highdamage, tumblers;
	short prompt[3], sound[3];
} ThiefRecord;

typedef struct {
	short day;
	short door;
	short pad[4];
} TimeEncRecord;

extern char actiontaken[8];
extern char aimindex;
extern ControlHandle armor;
extern CCrsrHandle ask;
extern char attackloop;
extern ControlHandle attacks;
extern Rect backrect;
extern ControlHandle barbut;
#define basepath scenarioname
extern BattleRecord battle;
extern short battlenum;
extern char behind;
extern Rect bigspellrect;
extern char blank;
extern char blankround;
extern BitMap bm288;
extern Rect bodyrect;
extern char *buf_ed1c;
extern Rect buttons;
extern ControlHandle campbut;
extern char canundo;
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
extern char cleanup;
extern char collidecheck[60];
extern char combat_flag_2242;
#ifdef REALMZ_UNIFIED_BUILD
#define combatbtnrect buttons
#else
extern Rect combatbtnrect;
#endif
extern ControlHandle combatitem;
extern char combatround;
extern char commandkey;
extern ControlHandle condition;
extern Handle copywright;
extern char coward;
extern char cr;
#define ctrl_213a leftarrowr
#define ctrl_213e rightarrowr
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
extern short curControlValue;
extern char curchan;
#ifdef REALMZ_UNIFIED_BUILD
#define curdoor (*((DoorRec *)&infodoor))
#else
extern DoorRec curdoor;
#endif
extern short curdoor_idx;
extern char cycle;
extern short dam_type;
extern short damage;
extern RGBColor darkgrey;
extern short day_a;
extern short day_b;
extern short day_enc1;
extern short day_enc2;
#ifdef REALMZ_UNIFIED_BUILD
#define defaultspell (gPrefs122.f_pref_9a)
#else
extern char defaultspell;
#endif
extern char delaywho;
extern char deltay;
extern ControlHandle departshop;
extern char didattack;
#ifdef REALMZ_UNIFIED_BUILD
#define diffmult hardpercent
#else
extern float diffmult;
#endif
extern char displaytag;
extern long door_loc;
#ifdef REALMZ_UNIFIED_BUILD
#define doorlist ((DoorRec *)door)
#else
extern DoorRec doorlist[4];
#endif
extern TimeEncRecord dotime;
extern char drawright_flag;
extern DialogPtr dummy;
extern short duration;
#ifdef REALMZ_UNIFIED_BUILD
#define enc1 (*(Enc1Rec *)enc_buf)
#define enc2 (*(Enc2Rec *)enc2_buf)
#else
extern Enc1Rec enc1;
extern Enc2Rec enc2;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define enc2_group (((Enc2Record *)enc2_buf)->group)
#else
extern char enc2_group[8];
#endif
extern char enc_left;
extern char enc_mode;
extern char encountflag;
extern char enemy[12];
#define equipbut swapbut
#define errrect infosmall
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
#define f71a_a (mapstats2[18][0])
#define f71a_b (mapstats2[18][1])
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
extern unsigned char f71a_a;
extern unsigned char f71a_b;
extern char f721_off;
#endif
extern char first;
extern char flag_2239;
extern char flag_2240;
extern char flag_3343;
extern char flag_e700;
extern char flag_e74c;
extern char flag_e74d;
extern char flamestage;
extern char flashflag;
extern DialogPtr flashwindow;
extern long floorx;
extern long floory;
#ifdef REALMZ_UNIFIED_BUILD
#define forgettreasure (gPrefs122.f_pref_9f)
#else
extern char forgettreasure;
#endif
extern FILE *fp;
extern MenuHandle gApple;
extern MenuHandle gBeast;
extern CTabHandle gColorTable;
extern ControlHandle gCurCtrl;
extern FInfo gFInfo;
extern MenuHandle gFile;
extern GDHandle gMainDevice;
#define gMainPic gMainPic2
extern PicHandle gMainPic1;
extern PicHandle gMainPic2;
/* Menu bar / submenu aliases unified with MenuInit() */
#define gMenu1 gSound
#define gMenu2 gSpeed
#ifdef REALMZ_UNIFIED_BUILD
#define gMenu2216 gGame
#else
extern MenuHandle gMenu2216;
#endif
#define gMenuBar myMenuBar
#ifdef REALMZ_UNIFIED_BUILD
#define gMonMenu gBeast
#else
extern MenuHandle gMonMenu;
#endif
extern MenuHandle gOptions;
extern MenuHandle gParty;
#ifdef REALMZ_UNIFIED_BUILD
#define gPartyMenu gParty
#else
extern MenuHandle gPartyMenu;
#endif
#define gRightCtrl shopitemsvert
extern short gScenRes;
extern MenuHandle gScenario;
#ifdef REALMZ_UNIFIED_BUILD
#define gSpellMenu gScenario
#endif
#define gShopMenuBar copywright
extern MenuHandle gSound;
extern MenuHandle gSpeed;
#ifdef REALMZ_UNIFIED_BUILD
#define gbuff ((BitMap **)gbuff2pm)
#define gbuff1 ((BitMap **)gbuff2pm)
#define gbuff2 ((BitMap **)gbuff3pm)
#define gthePixels_bm ((BitMap **)gthePixels)
#define gmaps_bm gmaps
#define maskbits bm288
#else
extern BitMap **gbuff;
extern BitMap **gbuff1;
#endif
extern PixMapHandle gbuff2pm;
extern PixMapHandle gbuff3pm;
#define gen picGen
extern BitMap gmaps;
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap gmaps_bm;
#endif
extern ControlHandle goitems;
extern short gold_bonus;
extern RGBColor goldcolor;
extern char gotword[256];
extern RGBColor greencolor;
extern Rect greybox;
extern short gshopitem;
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap **gthePixels_bm;
#endif
extern float hardpercent;
#ifdef REALMZ_UNIFIED_BUILD
#define hardscale hardpercent
#else
extern float hardscale;
#endif
extern char head;
extern ControlHandle helms;
extern char hide;
extern short howhard;
#define identified lg
extern char inboat;
extern Rect info;
extern DialogPtr info2;
extern char infocombat;
extern DoorRecord infodoor;
extern Rect infosmall;
extern char innotes;
extern char ischar;
extern short itemidx;
extern ControlHandle itemsbut;
extern short itemused;
extern short key;
#ifdef REALMZ_UNIFIED_BUILD
#define key_g key
#else
extern short key_g;
#endif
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
#define lastgame (gPrefs122.f_lastgame)
#else
extern char lastgame;
#endif
#ifdef REALMZ_UNIFIED_BUILD
#define lastkey key
#else
extern short lastkey;
#endif
extern short lastmonmenu;
extern char lastshown;
extern char lastspell[6][2];
extern ControlHandle leftarrow;
extern ControlHandle leftarrowr;
extern ControlHandle leftcharacter;
extern short leftscroll;
extern RGBColor lightgrey;
extern BitMap linebm;
extern Rect liner1;
extern Rect liner2;
extern char linex;
extern char liney;
#ifdef REALMZ_UNIFIED_BUILD
#define lookrect backrect
#else
extern Rect lookrect;
#endif
extern short loop;
extern short loop_g;
extern ControlHandle magic;
extern char map_e808[10];
extern char map_e812[10];
extern char map_known[20];
extern Rect maprect;
extern short mapshiftx;
extern short mapshifty;
extern unsigned char mapstats2[22][2];
#ifdef REALMZ_UNIFIED_BUILD
#define mapstats mapstats2
#endif
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap maskbits;
#endif
extern short maxControlValue;
#ifdef REALMZ_UNIFIED_BUILD
#define maxchan (gPrefs122.f_maxchan)
#else
extern char maxchan;
#endif
extern long maxlevel;
#ifdef REALMZ_UNIFIED_BUILD
#define maxmon nummon
#else
extern short maxmon;
#endif
extern short maxmonsters;
extern ControlHandle melee;
extern char memoryspell;
extern long menuChoice;
extern short messageafter;
extern unsigned char middle;
extern short minControlValue;
#ifdef REALMZ_UNIFIED_BUILD
#define mon_group battlenum
#else
extern short mon_group;
#endif
extern short moncount;
extern ControlHandle moneybut;
extern MonsterRecord monpick;
extern char monpos_flag;
extern unsigned char monrec[0xAA];
#ifdef REALMZ_UNIFIED_BUILD
#define monster2 ((MonRec2 *)monster)
#else
extern MonRec2 monster2[2];
#endif
extern ControlHandle monsterbut;
extern char monstercastblock;
extern char monstercasting;
extern char monsterset;
extern char monsterturn;
extern char monsterup;
extern ControlHandle movelook;
extern Handle myMenuBar;
#define non picLightYellow
extern char nospell;
extern char nspells[7];
#ifdef REALMZ_UNIFIED_BUILD
#define numchannel (gPrefs122.f_numchannel)
#else
extern char numchannel;
#endif
extern char numenemy;
#ifdef REALMZ_UNIFIED_BUILD
#define numfoes numenemy
#else
extern char numfoes;
#endif
extern char numitems_g;
extern Ptr oldCopyBits;
extern unsigned long oldflametick;
#ifdef REALMZ_UNIFIED_BUILD
#define oldspeed (gPrefs122.f_oldspeed)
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
extern DialogPtr party;
extern char partyflag;
extern char physical;
#define picButton picGen
extern PicHandle picGen;
extern PicHandle pic_handle;
extern char pick;
extern char poisoned;
extern ControlHandle poolshop;
extern char poss;
#ifdef REALMZ_UNIFIED_BUILD
#define pref_9a (gPrefs122.f_pref_9a)
#define pref_9b (gPrefs122.f_pref_9b)
#define pref_9c (gPrefs122.f_numchannel)
#define pref_9f (gPrefs122.f_pref_9f)
#define pref_a0 (gPrefs122.f_pref_a0)
#define pref_a1 (gPrefs122.f_pref_a1)
#define pref_a2 (gPrefs122.f_pref_a2)
#define pref_a3 (gPrefs122.f_pref_a3)
#define pref_a4 (gPrefs122.f_pref_a4)
#define pref_a5 (gPrefs122.f_pref_a5)
#else
extern char pref_9a;
extern char pref_9b;
extern char pref_9c;
extern char pref_9f;
extern char pref_a0;
extern char pref_a1;
extern char pref_a2;
extern char pref_a3;
extern char pref_a4;
extern char pref_a5;
#endif
extern MenuHandle prefer;
extern char putup;
#ifdef REALMZ_UNIFIED_BUILD
#define que ((QueRecord *)spellfield)
#else
extern QueRecord que[20];
#endif
extern char quest[128];
#ifdef REALMZ_UNIFIED_BUILD
#define quest_flag quest
#else
extern char quest_flag[128];
#endif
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
extern short rand_tiles[20];
extern short rand_xy[20][2];
extern char range[62];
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
extern char regenerate;
extern Str255 regname;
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
extern ControlHandle rightarrow;
extern ControlHandle rightarrowr;
extern ControlHandle rightcharacter;
extern char rotate;
#ifndef REALMZ_UNIFIED_BUILD
extern BitMap screenBits;
#endif
extern ControlHandle search;
#define searchbut search
extern ControlHandle shareshop;
extern char shop;
#define shop_counts ((char *)&logdata[2000])
#define shop_inflation (*(short *)&logdata[3000])
#define shop_items ((short *)&logdata[0])
extern short shop_mode;
extern short shop_step;
#define shopbtn1 leftarrowr
#define shopbtn2 rightarrowr
extern RGBColor shopcolor;
extern char shopdir;
extern char shopflag;
extern short shopindex;
#ifdef REALMZ_UNIFIED_BUILD
#define shopitems ((short *)logdata)
#else
extern short shopitems[10];
#endif
extern ControlHandle shopitemsvert;
extern short shopselection;
#ifdef REALMZ_UNIFIED_BUILD
#define showcast (gPrefs122.f_pref_9b)
#else
extern char showcast;
#endif
extern ControlHandle showconditionbut;
extern ControlHandle showitembut;
extern ControlHandle showitems;
extern CIconHandle showmagic;
extern char showreg;
extern Rect showspell;
extern Rect sizestore;
extern char skip;
extern char skip_flag;
extern char skiptest;
extern SndChannelPtr sndchan[8];
#ifdef REALMZ_UNIFIED_BUILD
#define soundvol volume
#else
extern short soundvol;
#endif
extern short specdamage;
extern Rect spell;
extern char spell_e18;
extern char spell_e1b;
extern char spell_e1c;
#define spellinfo_queicon (spellinfo[2])
extern char spelllook1;
extern char spelllook2;
extern Rect spellrect2;
extern char stepdx;
extern char stepdy;
extern CCrsrHandle stop;
#define stopcursor stop
extern short stringindex;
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
extern char targettype;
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
extern short tempfield[1][90];
#endif
extern short temple_id;
extern short templecost;
extern long tempvalue;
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
#define theshop_id ((short *)&logdata[0])
#define theshop_num ((char *)&logdata[2000])
#ifdef REALMZ_UNIFIED_BUILD
#define thief_mod (thief.modifer)
#define thief_tumblers (thief.tumblers)
#else
extern char thief_mod[8];
extern short thief_tumblers;
#endif
#ifdef REALMZ_UNIFIED_BUILD
typedef short TileBase60[60][3][3];
typedef short TileRoad40[40][3][3];
typedef short TileSpec20[20][3][3];
extern TileBase60 *tile_base_ptr;
extern TileRoad40 *tile_road_ptr;
extern TileSpec20 *tile_spec1_ptr;
extern TileSpec20 *tile_spec2_ptr;
#define tile_base  (*tile_base_ptr)
#define tile_road  (*tile_road_ptr)
#define tile_spec1 (*tile_spec1_ptr)
#define tile_spec2 (*tile_spec2_ptr)
#else
extern short tile_base[1][3][3];
extern short tile_road[1][3][3];
extern short tile_spec1[1][3][3];
extern short tile_spec2[1][3][3];
#endif
extern Rect tiny[24];
extern ControlHandle torch;
#define torchbut torch
extern long totalexp;
extern char trace[3][60];
extern char track[60];
extern ControlHandle tradebut;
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
extern short undox;
extern short undoy;
#ifdef REALMZ_UNIFIED_BUILD
#define up lightthresh
#else
extern char up;
#endif
extern char updateshop_flag;
extern char usescroll;
extern short var_20ee;
extern Str255 versionstr;
#ifdef REALMZ_UNIFIED_BUILD
#define delayspeed (gPrefs122.f_delayspeed)
#define volume (gPrefs122.f_volume)
#else
extern short volume;
#endif
extern ControlHandle weapons;
extern short whichchar;

#define MON2 monster2
#define ITEM_VSSMALL (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE (*(short *)((char *)&item + 0x48))
#define ITEM_HEAT    (*(short *)((char *)&item + 0x4A))
#define ITEM_COLD    (*(short *)((char *)&item + 0x4C))
#define ITEM_ELEC    (*(short *)((char *)&item + 0x4E))
#define ITEM_VSUNDEAD (*(short *)((char *)&item + 0x50))
#define ITEM_VSDD    (*(short *)((char *)&item + 0x52))
#define ITEM_VSEVIL  (*(short *)((char *)&item + 0x54))
#define CHAR_EXP(idx) (*(long *)((char *)&c[idx] + 0x44))
#ifndef NIL
#define NIL 0L
#endif
#define thief (*(ThiefRecord *)treasure_buf)
#define enc   (*(EncRecord *)enc_buf)


/* Binary-truth shop availability aliases (single flag in original 68k binaries) */
#ifndef canshop
#define canshop logloaded
#endif
#ifndef shopavail
#define shopavail logloaded
#endif

#endif /* REALMZ_VARIABLES_H */
