/* Realmz 1.2.2 -- globals_1.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
RealmzPrefs122 gPrefs122;
#else
short delayspeed;
short oldspeed;
short volume;
char defaultspell;
char showcast;
char numchannel;
char lastgame;
char forgettreasure;
#endif
short currentscenario;
short howhard;
short fat;
short partycondition[20];
float percent;
#ifdef REALMZ_UNIFIED_BUILD
float hardpercent = 1.0f;
#else
float hardpercent;
#endif
char deltax;
char deltay;
char scenarioname[50];
long x;
long dunglevel;
long partyx;
long partyy;
long reclevel[5];
long maxlevel;
long landlevel;
long lookx;
long looky;
long fieldx;
long fieldy;
long floorx;
long floory;
long moneypool[3];
char tyme[18];
short extracode[5];
char actiontaken[8];
char aimindex;
ControlHandle armor;
CCrsrHandle ask;
char attackloop;
ControlHandle attacks;
DialogPtr background;
Rect backrect;
ControlHandle barbut;
BattleRecord battle;
short battlenum;
char behind;
Rect bigspellrect;
char blank;
char blankround;
BitMap bm288;
Rect bodyrect;
WindowPtr bootywindow;
Rect box;
Rect box3;
char *buf_ed1c;
Rect buttonrect;
Rect buttons;
char campavail;
ControlHandle campbut;
char canshop;
char canundo;
char castcaste;
char caster_d58;
char castlevel;
char castnum;
ControlHandle castspellsbut;
CharRecord characterl;
CharRecord characterr;
ControlHandle charitemsvert;
ControlHandle charmainbut;
char charnum;
char charselectnew;
char charselectold;
Rect charselectrect;
DialogPtr charstat;
char charup;
Rect chr;
char cl;
char cleanage;
char cleanup;
char collidecheck[60];
char combat_flag_2242;
#ifndef REALMZ_UNIFIED_BUILD
Rect combatbtnrect;
#endif
ControlHandle combatitem;
char combatround;
char commandkey;
ControlHandle condition;
Handle copywright;
char coward;
char cr;
short curControlValue;
char curchan;
char curdir;
#ifndef REALMZ_UNIFIED_BUILD
DoorRec curdoor;
#endif
short curdoor_idx;
double currange;
char currentlog;
RGBColor cyancolor;
char cycle;
short dam_type;
short damage;
RGBColor darkgrey;
short day_a;
short day_b;
short day_enc1;
short day_enc2;
char delaywho;
char demodata[40];
ControlHandle departshop;
char didattack;
#ifndef REALMZ_UNIFIED_BUILD
float diffmult;
#endif
char displaytag;
long door_loc;
#ifndef REALMZ_UNIFIED_BUILD
DoorRec doorlist[4];
#endif
TimeEncRecord dotime;
char drawright_flag;
DialogPtr dummy;
short duration;
char editon;
#ifndef REALMZ_UNIFIED_BUILD
Enc1Rec enc1;
Enc2Rec enc2;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char enc2_group[8];
#endif
char enc_left;
char enc_mode;
char encountflag;
char enemy[12];
#ifndef REALMZ_UNIFIED_BUILD
Rect errrect;
#endif
#ifndef REALMZ_UNIFIED_BUILD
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
unsigned char f71a_a;
unsigned char f71a_b;
char f721_off;
#endif
char filename[256];
char first;
char flag_2239;
char flag_2240;
char flag_3343;
char flag_e700;
char flag_e74c;
char flag_e74d;
char flamestage;
char flashflag;
DialogPtr flashwindow;
short font;
FILE *fp;
MenuHandle gApple;
MenuHandle gBeast;
CTabHandle gClut;
CTabHandle gColorTable;
ControlHandle gCurCtrl;
DialogPtr gCurrent;
FInfo gFInfo;
MenuHandle gFile;
MenuHandle gGame;
DialogPtr gGeneration;
GDHandle gMainDevice;
PicHandle gMainPic1;
PicHandle gMainPic2;
#ifndef REALMZ_UNIFIED_BUILD
MenuHandle gMenu2216;
#endif
#ifndef REALMZ_UNIFIED_BUILD
MenuHandle gMonMenu;
#endif
MenuHandle gOptions;
CTabHandle gOrigClut;
MenuHandle gParty;
#ifndef REALMZ_UNIFIED_BUILD
MenuHandle gPartyMenu;
#endif
char gQuit;
short gScenRes;
MenuHandle gScenario;
MenuHandle gSound;
MenuHandle gSpeed;
#ifndef REALMZ_UNIFIED_BUILD
MenuHandle gSpellMenu;
#endif
char gStop;
Handle gTempHandle;
EventRecord gTheEvent;
#ifndef REALMZ_UNIFIED_BUILD
BitMap **gbuff;
BitMap **gbuff1;
BitMap **gbuff2;
#endif
PixMapHandle gbuff2pm;
PixMapHandle gbuff3pm;
#ifndef REALMZ_UNIFIED_BUILD
PicHandle gen;
#endif
BitMap gmaps;
#ifndef REALMZ_UNIFIED_BUILD
BitMap gmaps_bm;
#endif
ControlHandle goitems;
short gold_bonus;
RGBColor goldcolor;
char gotword[256];
RGBColor greencolor;
PicHandle grey;
Rect greybox;
RGBColor greycolor;
WindowPtr gshop;
short gshopitem;
DialogPtr gswap;
PixMapHandle gthePixels;
#ifndef REALMZ_UNIFIED_BUILD
BitMap **gthePixels_bm;
#endif
#ifndef REALMZ_UNIFIED_BUILD
float hardscale;
#endif
char haveitem[32];
char head;
ControlHandle helms;
char hide;
Rect icon;
CIconHandle iconhand;
char inboat;
char inbooty;
char incamp;
char incombat;
unsigned char incr;
char indung;
Rect info;
DialogPtr info2;
char infocombat;
DoorRecord infodoor;
Rect infosmall;
char initems;
char innotes;
char inscroll;
char inshop;
Boolean inspell;
char inswap;
char intemple;
char ischar;
ItemRecord item;
Handle itemHandle;
short itemHit;
Rect itemRect;
short itemType;
short itemidx;
ControlHandle itemsbut;
char itemselectnew;
WindowPtr itemswindow;
short itemused;
short key;
#ifndef REALMZ_UNIFIED_BUILD
short key_g;
#endif
char killmon;
char killparty;
#ifndef REALMZ_UNIFIED_BUILD
unsigned char land_base_hi;
unsigned char land_base_lo;
char land_chance[8];
unsigned char land_max_wall;
unsigned char land_min_wall;
unsigned char land_pair[8][2];
unsigned char land_rubble_hi;
unsigned char land_rubble_lo;
unsigned char land_solid_max;
unsigned char land_solid_min;
unsigned char land_spec_hi;
unsigned char land_spec_lo;
char land_tree_chance;
char land_tree_delta;
unsigned char land_tree_hi;
unsigned char land_tree_lo;
#endif
char lastcaste;
char lastdir;
#ifndef REALMZ_UNIFIED_BUILD
short lastkey;
#endif
short lastmonmenu;
char lastpix;
char lastshown;
char lastspell[6][2];
ControlHandle leftarrow;
ControlHandle leftarrowr;
ControlHandle leftcharacter;
short leftscroll;
char lg;
RGBColor lightgrey;
char lightthresh;
BitMap linebm;
Rect liner1;
Rect liner2;
char linex;
char liney;
char logloaded;
#ifndef REALMZ_UNIFIED_BUILD
Rect lookrect;
#endif
short loop;
short loop_g;
ControlHandle magic;
WindowPtr mainwin;
char map_e808[10];
char map_e812[10];
char map_known[20];
Rect maprect;
short mapshiftx;
short mapshifty;
#ifndef REALMZ_UNIFIED_BUILD
char mapstats[0x2C];
#endif
unsigned char mapstats2[22][2];
PicHandle marker;
#ifndef REALMZ_UNIFIED_BUILD
BitMap maskbits;
#endif
short maxControlValue;
#ifndef REALMZ_UNIFIED_BUILD
char maxchan;
#endif
#ifndef REALMZ_UNIFIED_BUILD
short maxmon;
#endif
short maxmonsters;
ControlHandle melee;
char memoryspell;
long menuChoice;
short messageafter;
unsigned char middle;
short minControlValue;
#ifndef REALMZ_UNIFIED_BUILD
short mon_group;
#endif
short moncount;
ControlHandle moneybut;
MonsterRecord monpick;
char monpos[40][2];
char monpos_flag;
#ifndef REALMZ_UNIFIED_BUILD
MonRec2 monster2[2];
#endif
ControlHandle monsterbut;
char monstercastblock;
char monstercasting;
char monsterset;
char monsterturn;
char monsterup;
CCrsrHandle mouse;
ControlHandle movelook;
Handle myMenuBar;
char needupdate;
#ifndef REALMZ_UNIFIED_BUILD
PicHandle non;
#endif
char nospell;
char nspells[7];
char numenemy;
#ifndef REALMZ_UNIFIED_BUILD
char numfoes;
#endif
char numitems_g;
unsigned char nummon;
char numoftar;
Ptr oldCopyBits;
unsigned long oldflametick;
char oldspellx;
char oldspelly;
long oldtime;
#ifndef REALMZ_UNIFIED_BUILD
PicHandle on;
#endif
char orderlist[10];
short origvol;
ControlHandle overviewbut;
DialogPtr party;
char partyflag;
char physical;
#ifndef REALMZ_UNIFIED_BUILD
PicHandle picButton;
#endif
PicHandle picGen;
PicHandle picLightGreen;
PicHandle picLightRed;
PicHandle picLightYellow;
PicHandle pic_handle;
char pick;
Point point;
char poisoned;
ControlHandle poolshop;
char pos[10][2];
char poss;
char powerlevel;
#ifndef REALMZ_UNIFIED_BUILD
char pref_9a;
char pref_9b;
char pref_9c;
char pref_9f;
char pref_a0;
char pref_a1;
char pref_a2;
char pref_a3;
char pref_a4;
char pref_a5;
#endif
MenuHandle prefer;
char putup;
char q[60];
#ifndef REALMZ_UNIFIED_BUILD
QueRecord que[20];
#endif
char quest[128];
#ifndef REALMZ_UNIFIED_BUILD
char quest_flag[128];
#endif
char quitbuf[16];
#ifndef REALMZ_UNIFIED_BUILD
long randSeed;
#endif
short rand_tiles[20];
short rand_xy[20][2];
char range[62];
#ifndef REALMZ_UNIFIED_BUILD
char rec1_0b38[0x6A];
#endif
#ifndef REALMZ_UNIFIED_BUILD
char rec2_0b38[0xA0];
#endif
char regenerate;
Str255 regname;
char reply;
#ifndef REALMZ_UNIFIED_BUILD
short resetvolume;
#endif
ControlHandle rest;
#ifndef REALMZ_UNIFIED_BUILD
Rect resultrect;
#endif
ControlHandle rightarrow;
ControlHandle rightarrowr;
ControlHandle rightcharacter;
char rotate;
#ifndef REALMZ_UNIFIED_BUILD
BitMap screenBits;
#endif
char scribing;
DialogPtr scroll;
ControlHandle search;
char select[10];
Rect selectrect;
ControlHandle shareshop;
short shop_mode;
short shop_step;
char shopavail;
ControlHandle shopbut;
RGBColor shopcolor;
char shopdir;
char shopequip;
char shopflag;
short shopindex;
#ifndef REALMZ_UNIFIED_BUILD
short shopitems[10];
#endif
ControlHandle shopitemsvert;
short shopselection;
ControlHandle showconditionbut;
ControlHandle showitembut;
ControlHandle showitems;
CIconHandle showmagic;
char showreg;
Rect showspell;
char size;
Rect sizestore;
char skip;
char skip_flag;
char skiptest;
SndChannelPtr sndchan[8];
#ifndef REALMZ_UNIFIED_BUILD
short soundvol;
#endif
short specdamage;
Rect spell;
char spell_e18;
char spell_e1b;
char spell_e1c;
char spellinfo[30];
char spelllook1;
char spelllook2;
char spellrange;
Rect spellrect;
Rect spellrect2;
DialogPtr spellwindow;
char spellx;
char spelly;
char stepdx;
char stepdy;
CCrsrHandle stop;
#ifndef REALMZ_UNIFIED_BUILD
CCrsrHandle stopcursor;
#endif
short stringindex;
ControlHandle supplies;
char suspended;
ControlHandle swapbut;
#ifndef REALMZ_UNIFIED_BUILD
char swapchar;
#endif
CCrsrHandle sword;
short t;
char target[40][2];
char target_g[20][2];
char targetnum;
char targettype;
#ifndef REALMZ_UNIFIED_BUILD
char tarindex;
#endif
short temp;
#ifdef REALMZ_UNIFIED_BUILD
TempFieldGrid90 *tempfield_ptr;
#else
short tempfield[1][90];
#endif
short tempid;
short temple_id;
char templeavail;
short templecost;
DialogPtr templewindow;
long templong;
short tempselection;
Str255 tempstr;
long tempvalue;
Rect textrect;
#ifndef REALMZ_UNIFIED_BUILD
ControlHandle theControl;
#endif
short theItem;
short theMenu;
short thePart;
#ifndef REALMZ_UNIFIED_BUILD
GrafPtr thePort;
#else
RealmzQDGlobals gQD;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char thief_mod[8];
short thief_tumblers;
#endif
#ifdef REALMZ_UNIFIED_BUILD
TileBase60 *tile_base_ptr;
TileRoad40 *tile_road_ptr;
TileSpec20 *tile_spec1_ptr;
TileSpec20 *tile_spec2_ptr;
#else
short tile_base[1][3][3];
short tile_road[1][3][3];
short tile_spec1[1][3][3];
short tile_spec2[1][3][3];
#endif
Rect tiny[24];
ControlHandle torch;
long totalexp;
char trace[3][60];
char track[60];
ControlHandle tradebut;
short treasure_data[24];
#ifndef REALMZ_UNIFIED_BUILD
short treasure_exp;
#endif
#ifndef REALMZ_UNIFIED_BUILD
short treasure_gems;
#endif
#ifndef REALMZ_UNIFIED_BUILD
short treasure_gold;
#endif
#ifndef REALMZ_UNIFIED_BUILD
short treasure_items[20];
#endif
#ifndef REALMZ_UNIFIED_BUILD
short treasure_jew;
#endif
short tt;
short ttt;
ControlHandle turn;
char undead;
short undox;
short undoy;
#ifndef REALMZ_UNIFIED_BUILD
char up;
#endif
char updateshop_flag;
char usescroll;
short var_20ee;
#ifdef REALMZ_UNIFIED_BUILD
Str255 versionstr = "\pVersion 1.2.2";
#else
Str255 versionstr;
#endif
ControlHandle viewspellsbut;
ControlHandle weapons;
short whichchar;

void main(void)
{
#ifdef REALMZ_UNIFIED_BUILD
	field_ptr = (FieldGrid90 *)NewPtrClear(sizeof(FieldGrid90));
	tempfield_ptr = (TempFieldGrid90 *)NewPtrClear(sizeof(TempFieldGrid90));
	monster_ptr = (MonArr40 *)NewPtrClear(sizeof(MonArr40));
	logdata_ptr = (LogDataBuf *)NewPtrClear(sizeof(LogDataBuf));
	buf_ed1c = NewPtrClear(0x2880L);
	tile_base_ptr = (TileBase60 *)buf_ed1c;
	tile_road_ptr = (TileRoad40 *)(buf_ed1c + sizeof(TileBase60));
	tile_spec1_ptr = (TileSpec20 *)(buf_ed1c + sizeof(TileBase60) + sizeof(TileRoad40));
	tile_spec2_ptr = (TileSpec20 *)(buf_ed1c + sizeof(TileBase60) + sizeof(TileRoad40) + sizeof(TileSpec20));
#endif
	realmz_main();
}
