/* Realmz 2.4 -- globals_1.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
RealmzPrefs204 gPrefs204 = {
	20, 5, 0, 3,
	1, 0, 1, 3, 7, 1,
	1, 1, 0, 0, 1, 0,
	1, 0, 1, 0, 1, 1,
	1, 0, 0, 0, 1, 0,
	{ 1, 1, 0, 0, 0, 0 },
	1601
};
#else
short delayspeed;
short oldspeed;
short volume;
char defaultspell;
char showcast;
char numchannel;
char lastgame;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char dropitemprotection;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char forgettreasure;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char autocash;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char autojoin;
#endif
short currentscenario;
short howhard;
short fat;
short partycondition[20];
float percent;
float hardpercent;
char deltax;
char deltay;
char scenarioname[50];
long x;
long y;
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
short GlobalLeft;
short GlobalTop;
Rect LEFT_PILLAR_RECT[4];
Rect PILLAR_RECT_SOURCE[4];
Rect RIGHT_PILLAR_RECT[4];
Rect VERTDEST[10];
Rect VERTSOURCE[3][10];
Rect WALL1[4];
Rect WALL2[4];
Rect WALL3[4];
Rect WALL4[4];
Rect WALLDEST[14];
DialogPtr about_dlg;
short actiontaken[8];
short actiontaken_204[8];
short adjdam;
char aimindex;
ItemRecord allarmor[2];
ItemRecord allhelms[2];
ItemRecord allmagic[2];
ItemRecord allsupply[2];
ItemRecord allweapons[2];
ControlHandle armor;
CCrsrHandle ask;
char attackloop;
ControlHandle attacks;
#ifndef REALMZ_UNIFIED_BUILD
char auto256;
#endif
char autoswitchmelee;
DialogPtr background;
Rect backrect;
ControlHandle barbut;
#ifndef REALMZ_UNIFIED_BUILD
char basepath[64];
#endif
BattleRecord battle;
short battlenum;
char behind;
Rect bigspellrect;
char blank;
char blankround;
short blankround_204;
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
#ifndef REALMZ_UNIFIED_BUILD
WindowPtr campwindow;
#endif
char canshop;
short canundo;
short canundo204;
char canundo_204;
#ifndef REALMZ_UNIFIED_BUILD
char cast_count_a49b;
#endif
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
#ifndef REALMZ_UNIFIED_BUILD
char colormenus;
#endif
char combat_abort_98c9;
char combat_flag_2242;
#ifndef REALMZ_UNIFIED_BUILD
Rect combatbtnrect;
#endif
ControlHandle combatitem;
char combatround;
char commandkey;
long compact_grow;
ControlHandle condition;
MenuHandle copy_menu;
Handle copywright;
short count;
char cr;
char ctd3_buf[0x28];
short ctd3_rec[20];
#ifndef REALMZ_UNIFIED_BUILD
ControlHandle ctrl_213a;
#endif
#ifndef REALMZ_UNIFIED_BUILD
ControlHandle ctrl_213e;
#endif
short curControlValue;
char curchan;
char curdir;
#ifndef REALMZ_UNIFIED_BUILD
DoorRec curdoor;
#endif
short curdoor_idx;
WindowPtr curitemswindow;
double currange;
char currentDepth;
char currentlog;
RGBColor cyancolor;
short dam_type;
short damage;
RGBColor darkgrey;
#ifndef REALMZ_UNIFIED_BUILD
short defaultfont;
#endif
char delaywho;
char demo;
#ifndef REALMZ_UNIFIED_BUILD
char demodata[40];
#endif
ControlHandle departshop;
short depth;
short didattack;
short didattack204;
short didattack_204;
float diffmult;
char displaytag;
long door_loc;
short dotime[6];
TimeEnc204 dotime204;
char dotime_buf[0x28];
short downshift;
char drawright_flag;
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
short duration;
char editon;
#ifndef REALMZ_UNIFIED_BUILD
Enc1Rec enc1;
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
long exp_dummy;
char extra_save[10];
char extra_save_a9d2[10];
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
char f721_off;
#endif
FInfo fileinfo;
char filename[256];
short first_s;
char flag_2239;
char flag_2240;
char flag_3343;
char flag_e700;
char flag_e74c;
char flag_e74d;
char flamestage;
short flashflag;
DialogPtr flashwindow;
long floorx204;
long floory204;
short font;
#ifndef REALMZ_UNIFIED_BUILD
short font2;
#endif
FILE *fp;
#ifndef REALMZ_UNIFIED_BUILD
long freemem;
#endif
MenuHandle gApple;
PixMapHandle gBackPix;
GWorldPtr gBackWorld;
MenuHandle gBeast;
CTabHandle gClut;
CTabHandle gColorTable;
ControlHandle gCurCtrl;
#ifndef REALMZ_UNIFIED_BUILD
short gCurTime;
#endif
DialogPtr gCurrent;
FInfo gFInfo;
MenuHandle gFile;
PixMapHandle gFloorPix;
GWorldPtr gFloorWorld;
MenuHandle gGame;
DialogPtr gGeneration;
PixMapHandle gHWallsPix;
GWorldPtr gHWallsWorld;
PixPatHandle gHilite;
PixPatHandle gNeutral;
PixPatHandle gShadow;
char gHasWaitNextEvent;
GDHandle gMainDevice;
PicHandle gMainPic1;
PicHandle gMainPic2;
#ifndef REALMZ_UNIFIED_BUILD
MenuHandle gMenu2216;
#endif
MenuHandle gOptions;
CTabHandle gOrigClut;
MenuHandle gParty;
#ifndef REALMZ_UNIFIED_BUILD
MenuHandle gPartyMenu;
#endif
PixMapHandle gPillarsPix;
GWorldPtr gPillarsWorld;
Player3D gPlayer;
char gQuit;
short gQuit204;
short gScenRes;
MenuHandle gScenario;
Rect gScreenRect;
MenuHandle gSound;
MenuHandle gSpeed;
#ifndef REALMZ_UNIFIED_BUILD
MenuHandle gSpellMenu;
#endif
char gStop;
#ifndef REALMZ_UNIFIED_BUILD
short gStop204;
short gStop_s;
#endif
short gStop_w;
Handle gTempHandle;
EventRecord gTheEvent;
PixMapHandle gVWallsPix;
GWorldPtr gVWallsWorld;
WindowPtr gWindow;
#ifndef REALMZ_UNIFIED_BUILD
BitMap **gbuff;
BitMap **gbuff1;
BitMap **gbuff2;
#endif
PixMapHandle gbuff2pm;
#ifndef REALMZ_UNIFIED_BUILD
BitMap **gbuff3d;
#endif
PixMapHandle gbuff3pm;
#ifndef REALMZ_UNIFIED_BUILD
PicHandle gen;
WindowPtr gitems;
#endif
BitMap gmaps;
#ifndef REALMZ_UNIFIED_BUILD
BitMap gmaps_bm;
#endif
ControlHandle goitems;
long gold_bonus;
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
short has_action_99b8;
char haveitem[32];
char head;
ControlHandle helms;
char hide;
#ifndef REALMZ_UNIFIED_BUILD
char hidedesktop;
#endif
short hm1;
short hm2;
short hm3;
short hm4;
short holdval;
short hp1;
short hp2;
short hp3;
short hp4;
Rect icon;
CIconHandle iconhand;
char in_enc2;
char in_scratch;
char inboat;
char inbooty;
char inbooty_204;
char incamp;
char incombat;
#ifndef REALMZ_UNIFIED_BUILD
short incombat204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
short incombat_204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
short incombat_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
short incombat_w;
#endif
unsigned char incr;
char incr204;
short incr_204;
char indung;
Rect info;
DialogPtr info2;
short infocombat;
DoorRecord infodoor;
Rect infosmall;
char initems;
char innotes;
char inscroll;
#ifndef REALMZ_UNIFIED_BUILD
Boolean inscroll_b;
#endif
char inshop;
Boolean inspell;
#ifndef REALMZ_UNIFIED_BUILD
short inspell_204;
#endif
char inswap;
char intemple;
short ischar;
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
short itemused204;
char journalindex2;
short key;
#ifndef REALMZ_UNIFIED_BUILD
short key_g;
#endif
char keypad_flag_a89f;
char keypad_flag_a947;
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
char lastpix;
short lastshown;
char lastspell[6][2];
ControlHandle leftarrow;
ControlHandle leftarrowr;
ControlHandle leftcharacter;
short leftscroll;
char levitate_flag;
char levitate_redraw;
char lg;
short lg204;
short lg_204;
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
#ifndef REALMZ_UNIFIED_BUILD
char manualbandage;
#endif
char map_e808[10];
char map_e812[10];
char map_known[20];
#ifndef REALMZ_UNIFIED_BUILD
Rect maprect;
#endif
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
WindowPtr mat;
short maxControlValue;
#ifndef REALMZ_UNIFIED_BUILD
char maxchan;
#endif
short maxmonsters;
#ifndef REALMZ_UNIFIED_BUILD
char maxsnd;
#endif
ControlHandle melee;
char memoryspell;
short memoryspell204;
long menuChoice;
#ifdef REALMZ_UNIFIED_BUILD
MenuPosArr *menupos_ptr;
#else
short menupos[256];
#endif
short messageafter;
short middle;
short minControlValue;
#ifndef REALMZ_UNIFIED_BUILD
short mon_group;
#endif
ControlHandle moneybut;
MonRec2 monpick;
MonsterRecord204 monpick204;
char monpos[40][2];
char monpos_flag;
ControlHandle monsterbut;
char monstercastblock;
char monstercasting;
short monsterturn204;
#ifndef REALMZ_UNIFIED_BUILD
short monsterturn_204;
short monsterturn_s;
#endif
char monsterup;
#ifndef REALMZ_UNIFIED_BUILD
char monsterup_204;
#endif
CCrsrHandle mouse;
ControlHandle movelook;
char multiview;
char mute_a4a7;
Handle myMenuBar;
char needdungeonupdate;
char needdungeonupdate_204;
MCTableHandle newmcinfo;
MCTableHandle oldmcinfo;
char needupdate;
char no_moveback;
char noattackfriend;
#ifndef REALMZ_UNIFIED_BUILD
CCrsrHandle nokeys;
PicHandle non;
#endif
char nosound;
short nospell204;
NoteRecord204 note204;
CCrsrHandle notecursor;
char nspells[7];
#ifndef REALMZ_UNIFIED_BUILD
char numchannel_204;
#endif
char numenemy;
#ifndef REALMZ_UNIFIED_BUILD
short numfoes;
char numhandles_a49b;
#endif
short numitems_g;
unsigned char nummon;
#ifndef REALMZ_UNIFIED_BUILD
short nummon204;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char nummon_204;
short nummon_w;
#endif
char numoftar;
#ifndef REALMZ_UNIFIED_BUILD
char numsound;
#endif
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
#ifndef REALMZ_UNIFIED_BUILD
WindowPtr otherwin_a43c;
#endif
ControlHandle overviewbut;
DialogPtr party;
char party_fled;
char party_icon_9927;
char partyflag;
#ifndef REALMZ_UNIFIED_BUILD
PicHandle pic203;
PicHandle picButton;
#endif
PicHandle picGen;
PicHandle picLightGreen;
PicHandle picLightRed;
PicHandle picLightYellow;
PicHandle pic_handle;
char pick;
Point point;
short poisoned;
short poisoned204;
ControlHandle poolshop;
char pos[10][2];
#ifndef REALMZ_UNIFIED_BUILD
short poss;
#endif
short poss204;
char powerlevel;
char pref_active;
#ifndef REALMZ_UNIFIED_BUILD
char pref[40];
char pref_a49d;
char pref_auto256;
char pref_autocash;
char pref_autoid;
char pref_autojoin;
char pref_autoweapswitch;
char pref_buf[40];
char pref_colormenus;
char pref_defaultspell;
char pref_dropitemprotection;
char pref_fasttrade;
char pref_forgettreasure;
char pref_hidedesktop;
char pref_manualbandage;
char pref_quickshow;
char pref_reducesound;
char pref_showbleedmessage;
char pref_showcast;
char pref_showcaste;
char pref_showdescript;
char pref_shownextroundmessage;
char pref_usedefaultfont;
char pref_usehashmarks;
char prefdata[40];
#endif
MenuHandle prefer;
char putup;
char q[60];
QueRecord que[20];
QueRecord204 que204[20];
char quest[128];
#ifndef REALMZ_UNIFIED_BUILD
char quest_flag[128];
#endif
char quest_val;
char quitbuf[16];
#ifndef REALMZ_UNIFIED_BUILD
long randSeed;
#endif
short rand_rect[20][4];
short rand_tiles[20];
short rand_xy[20][2];
#ifdef REALMZ_UNIFIED_BUILD
RandLevelRecord *randlevel_ptr;
RandLevel204 *randlevel204_ptr;
#else
RandLevelRecord randlevel;
RandLevel204 randlevel204;
#endif
char range[62];
char reRender;
#ifndef REALMZ_UNIFIED_BUILD
char rec1_0b38[0x6A];
#endif
#ifndef REALMZ_UNIFIED_BUILD
char rec2_0b38[0xA0];
#endif
#ifndef REALMZ_UNIFIED_BUILD
char reducesound;
char reducesound_204;
#endif
long reg_a;
long reg_b;
char reg_flag;
long reg_num;
char reg_ok;
Str255 reg_str;
short regenerate;
short regenerate204;
Str255 regname;
char reply;
short reply204;
short reply_204;
char reply_pad;
short reply_s;
short reply_w;
#ifndef REALMZ_UNIFIED_BUILD
short resetvolume;
#endif
ControlHandle rest;
#ifndef REALMZ_UNIFIED_BUILD
Rect resultrect;
#endif
char revertgame;
ControlHandle rightarrow;
ControlHandle rightarrowr;
ControlHandle rightcharacter;
char rotate;
short scen_item;
MenuHandle scen_menu;
Str255 scen_name;
long scratch_flag;
#ifndef REALMZ_UNIFIED_BUILD
WindowPtr screen;
#endif
#ifndef REALMZ_UNIFIED_BUILD
BitMap screenBits;
#endif
char scribing;
short scribing204;
#ifndef REALMZ_UNIFIED_BUILD
short scribing_s;
#endif
#ifndef REALMZ_UNIFIED_BUILD
short scribing_w;
#endif
DialogPtr scroll;
ControlHandle search;
char secret_abort_98c9;
char seemless;
char seenit;
char select[10];
Rect selectrect;
ControlHandle shareshop;
#ifdef REALMZ_UNIFIED_BUILD
ShopCountsArr *shop_counts_ptr;
ShopItemsArr *shop_items_ptr;
#else
char shop_counts[1000];
short shop_items[1000];
#endif
char shop_flag_a9f0;
short shop_mode;
short shop_step;
char shopavail;
ControlHandle shopbut;
RGBColor shopcolor;
ControlHandle shopctl_f17e;
char shopdir;
char shopequip;
short shopindex;
short shopitems[10];
ControlHandle shopitemsvert;
short shopselection;
#ifndef REALMZ_UNIFIED_BUILD
WindowPtr shopwindow;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char showbleedmessage;
#endif
#ifndef REALMZ_UNIFIED_BUILD
char showcaste;
#endif
ControlHandle showconditionbut;
ControlHandle showitembut;
ControlHandle showitems;
CIconHandle showmagic;
#ifndef REALMZ_UNIFIED_BUILD
char shownextroundmessage;
#endif
char showreg;
Rect showspell;
char showspellhelp_a4a8;
char size;
Rect sizestore;
short skip;
char skip_flag;
short skiptest;
SndChannelPtr sndchan[8];
Handle sndhandle;
char soundchan[4];
char soundchan_cur;
#ifndef REALMZ_UNIFIED_BUILD
char soundoff;
#endif
short soundon;
short specdamage;
Rect spell;
char spell_bonus;
char spell_e18;
char spell_e1b;
char spell_e1c;
char spell_flag;
SpellField spellfield[20];
SpellField204 spellfield204[20];
char spellinfo[30];
char spelllook1;
char spellrange;
Rect spellrect;
Rect spellrect2;
DialogPtr spellwindow;
char spellx;
char spelly;
char stepdx;
char stepdy;
CCrsrHandle stop;
CCrsrHandle stopcursor;
#ifdef REALMZ_UNIFIED_BUILD
StrBuf9 *str_buf_ptr;
#else
char str_buf[9][256];
#endif
short stringindex;
char summonid;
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
#ifndef REALMZ_UNIFIED_BUILD
char tarindex;
#endif
short temp;
short tempid;
short temple_id;
char templeavail;
short templecost;
DialogPtr templewindow;
long templong;
short tempselection;
Str255 tempstr;
long tempvalue;
#ifndef REALMZ_UNIFIED_BUILD
short textfont204;
#endif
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
#ifdef REALMZ_UNIFIED_BUILD
TheShopArr *theshop_id_ptr;
ShopCountsArr *theshop_num_ptr;
#else
short theshop_id[1000];
char theshop_num[1000];
#endif
#ifndef REALMZ_UNIFIED_BUILD
char thief_mod[6];
short thief_tumblers;
#endif
#ifdef REALMZ_UNIFIED_BUILD
TileBase60 *tile_base_ptr;
TileRoad40 *tile_road_ptr;
TileSpec20 *tile_spec1_ptr;
TileSpec20 *tile_spec2_ptr;
#else
short tile_base[60][3][3];
short tile_road[40][3][3];
short tile_spec1[20][3][3];
short tile_spec2[20][3][3];
#endif
short tile_spec3[5][3][3];
Rect tiny[24];
ControlHandle torch;
long totalexp;
char trace[3][60];
char track[60];
ControlHandle tradebut;
char traitorcount;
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
#ifndef REALMZ_UNIFIED_BUILD
Tyme204 tyme204;
short tyme_yday;
#endif
char undead;
short undead204;
short undead_204;
char undox204;
char undoy204;
#ifndef REALMZ_UNIFIED_BUILD
char up;
#endif
Boolean updatedir;
char updateshop_flag;
char use3d;
char usescroll;
short var_20ee;
#ifdef REALMZ_UNIFIED_BUILD
Str255 versionstr = "\pVersion 2.4";
#else
Str255 versionstr;
#endif
short viewdung[14];
ControlHandle viewspellsbut;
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
ControlHandle weapons;
short whichchar;
short width;
#ifndef REALMZ_UNIFIED_BUILD
short winx;
short winx_a4c8;
short winy;
short winy_a4c6;
#endif

void in(void) { saveback(); }
void out(void) { restoreback(); }
void portrait(mode) short mode; { pickportrait(mode); }
short checkdead(void) { return checkdemo(); }
short seeshop(mode) short mode; { openshop(mode); return 0; }
short do_order(void) { return items(); }
short checkcombatend(body) short body; { return inwindow(body); }
short canuse(a, b, c_arg) short a, b, c_arg; { return item.caste[c_arg]; }
short toweap_ret(who) char who; { toweap(who); return 0; }
short spelllist_ret(a, b) short a, b; { spelllist((Boolean)a); return 0; }
short moveparty_ret(dir) short dir; { moveparty(dir); return 0; }

void main(void)
{
#ifdef REALMZ_UNIFIED_BUILD
	field_ptr = (FieldGrid90 *)NewPtrClear(sizeof(FieldGrid90));
	tempfield_ptr = (TempFieldGrid90 *)NewPtrClear(sizeof(TempFieldGrid90));
	monster_ptr = (MonArr20 *)NewPtrClear(sizeof(MonArr20));
	monster204_ptr = (Mon204Arr20 *)monster_ptr;
	logdata_ptr = (LogDataBuf *)NewPtrClear(sizeof(LogDataBuf));
	theshop_id_ptr = (TheShopArr *)&logdata[0];
	shop_items_ptr = (ShopItemsArr *)&logdata[0];
	theshop_num_ptr = (ShopCountsArr *)&logdata[2000];
	shop_counts_ptr = (ShopCountsArr *)&logdata[2000];
	str_buf_ptr = (StrBuf9 *)NewPtrClear(sizeof(StrBuf9));
	menupos_ptr = (MenuPosArr *)NewPtrClear(sizeof(MenuPosArr));
	themap_ptr = (MapRecord *)NewPtrClear(sizeof(MapRecord));
	randlevel_ptr = (RandLevelRecord *)NewPtrClear(sizeof(RandLevelRecord));
	randlevel204_ptr = (RandLevel204 *)randlevel_ptr;
	buf_ed1c = NewPtrClear(0x2880L);
	tile_base_ptr = (TileBase60 *)buf_ed1c;
	tile_road_ptr = (TileRoad40 *)(buf_ed1c + sizeof(TileBase60));
	tile_spec1_ptr = (TileSpec20 *)(buf_ed1c + sizeof(TileBase60) + sizeof(TileRoad40));
	tile_spec2_ptr = (TileSpec20 *)(buf_ed1c + sizeof(TileBase60) + sizeof(TileRoad40) + sizeof(TileSpec20));
#endif
	realmz_main();
}

#ifdef REALMZ_UNIFIED_BUILD
#include "data0_tables_24.h"
#endif
