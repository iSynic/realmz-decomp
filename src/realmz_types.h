/*
 * Realmz 8.0.7 -- Structured record types and named condition enums (realmz_types.h)
 * Split from variables.h for readability; binary layouts match Classic Mac 68k & SDL3.
 */

#ifndef REALMZ_TYPES_H
#define REALMZ_TYPES_H

#ifdef REALMZ_SDL_BUILD
#pragma pack(push, 2)
#endif

/* Named character condition indices (STR# 133, 0..39) */
enum {
	COND_IN_RETREAT         = 0,
	COND_HELPLESS           = 1,
	COND_ENTANGLED          = 2,
	COND_CURSED             = 3,
	COND_MAGIC_AURA         = 4,
	COND_STUPID             = 5,
	COND_SLOW               = 6,
	COND_SHIELDED           = 7,
	COND_MISSILE_SHIELD     = 8,
	COND_POISONED           = 9,
	COND_REGENERATING       = 10,
	COND_FIRE_PROT          = 11,
	COND_COLD_PROT          = 12,
	COND_ELEC_PROT          = 13,
	COND_CHEM_PROT          = 14,
	COND_MENTAL_PROT        = 15,
	COND_1ST_LEVEL_PROT     = 16,
	COND_2ND_LEVEL_PROT     = 17,
	COND_3RD_LEVEL_PROT     = 18,
	COND_4TH_LEVEL_PROT     = 19,
	COND_5TH_LEVEL_PROT     = 20,
	COND_STRONG             = 21,
	COND_EVIL_PROT          = 22,
	COND_SPEEDY             = 23,
	COND_INVISIBLE          = 24,
	COND_ANIMATED           = 25,
	COND_PETRIFIED          = 26,
	COND_BLIND              = 27,
	COND_DISEASED           = 28,
	COND_CONFUSED           = 29,
	COND_REFLECT_SPELLS     = 30,
	COND_REFLECT_ATTACKS    = 31,
	COND_BONUS_ATTACK       = 32,
	COND_ENERGY_DRAIN_PROT  = 33,
	COND_HOLY_AURA          = 34,
	COND_ABSORB_SPELLS      = 35,
	COND_HINDERED_ATTACKS   = 36,
	COND_HINDERED_DEFENSE   = 37,
	COND_INCREASED_DEFENSE  = 38,
	COND_SILENCED           = 39
};

/* Named party condition indices (partycondition[0..8]) */
enum {
	PARTY_COND_LIGHT            = 0,
	PARTY_COND_DETECT_TRAPS     = 1,
	PARTY_COND_PROTECT_DAMAGE   = 2,
	PARTY_COND_DETECT_SECRET    = 3,
	PARTY_COND_LEVITATE         = 4,
	PARTY_COND_SEARCHING        = 5,
	PARTY_COND_WATER_BREATHING  = 6,
	PARTY_COND_AVOID_ENCOUNTERS = 7,
	PARTY_COND_CHARM_RESIST     = 8
};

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
	short twohand;         /* +0x0C */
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
	rmz_s32 x;             /* +0x08 */
	rmz_s32 y;             /* +0x0C */
} DeathQueueEntry;

typedef struct {
	rmz_s32 loc;           /* +0x00 */
	char level;          /* +0x04 */
	char x;              /* +0x05 */
	char y;              /* +0x06 */
	char pct;            /* +0x07 */
	short op[8];         /* +0x08 */
	short val[8];        /* +0x18 */
} DoorRec;

typedef struct {
	rmz_s32 doorid;
	char landid;
	char landx, landy;
	char percent;
	short code[8];
	short id[8];
} DoorRecord;

typedef struct {
	rmz_s32 pad0;
	char landid;
	char landx;
	char landy;
	char percent;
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
	short pad00[8];      /* +0x00 .. +0x0F */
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
	char pad0[0x0B];
	char undead_flag;       /* +0x0B (type[1] = Undead) */
	char pad1[0x2E - 0x0C];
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
	rmz_s32 id;            /* +0x100 .. +0x103 */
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
	short battlerange[20][2];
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
	char pad00[22];        /* +0x00 .. +0x15 */
	char sound2;           /* +0x16 (spellinfo[22]) */
	char targettype;       /* +0x17 (spellinfo[23]) */
	char size;             /* +0x18 (spellinfo[24]) */
	unsigned char special; /* +0x19 (spellinfo[25]) */
	char damagetype;       /* +0x1A (spellinfo[26]) */
	unsigned char caste;   /* +0x1B (spellinfo[27] = spellclass) */
	char incombat;         /* +0x1C (spellinfo[28]) */
	char incamp;           /* +0x1D (spellinfo[29]) */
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
	rmz_s32 x;
	rmz_s32 y;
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
} MonRec33;


#ifdef REALMZ_SDL_BUILD
#pragma pack(pop)
#endif

#endif /* REALMZ_TYPES_H */
