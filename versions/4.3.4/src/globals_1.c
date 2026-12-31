/* Realmz 4.3.4 -- globals_1.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"

#ifdef REALMZ_UNIFIED_BUILD
/* Exact 4.3.4 DATA 0 initialized constant tables (A5-0x28f31, -0x103bb, -0x0fe7d, -0x0fb9b, -0x0a4e1, -0x0972c) */
short data0_ones_434[19] = {
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};
short data0_spell_temple_434[16] = {
	1, 3, 6, 10, 15, 21, 28,
	250, 350, 850, 200, 750, 200, 350, 550, 1500
};
unsigned char data0_updatespec_tail_434[22] = {
	0x01, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
	0xfb, 0xfc, 0xfd, 0xfe, 0xff, 0x01, 0x02,
	0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x00
};
short data0_tohit_lvl_434[15] = {
	5, 4, 5, 5, 3, 2, 4, 3,
	1, 3, 6, 10, 18, 28, 40
};
unsigned char data0_init_scalars_434[32] = {
	0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x06, 0x41, 0xff, 0x01, 0x01, 0x00,
	0xff, 0xff, 0xff, 0xff, 0x06, 0x42, 0xff, 0x00
};
#endif


short delayspeed;
short oldspeed;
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
short currentscenario;
short customnames_ref = -1;
short fat;
short partycondition[20];
float percent;
char deltax;
char scenarioname[50];
long x;
long dunglevel;
long partyx;
long partyy;
long reclevel[5];
long landlevel;
long lookx;
long looky;
long fieldx;
long fieldy;
long moneypool[3];
char tyme[18];
#ifdef REALMZ_UNIFIED_BUILD
HB_Name_String_T *Name_String_ptr;
#else
Str255 Name_String;
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_PeriodTable_T *PeriodTable_ptr;
#else
short PeriodTable[84][16];
#endif
char allowfumble;
char allowunique;
#ifdef REALMZ_UNIFIED_BUILD
HB_area_data_T *area_data_ptr;
#else
char area_data[20][7][7];
#endif
ControlHandle armor;
ControlHandle attacks;
char auto256;
char autonote;
char autoweapswitch;
DialogPtr background;
PixPatHandle base;
BattleRecord battle;
char blank1;
short blank10;
char blank2;
char blank3;
short blank4;
short blank5;
short blank6;
short blank7;
short blank8;
short blank9;
WindowPtr bootywindow;
#ifndef box
Rect box;
#endif
Rect box3;
Rect buttonrect;
char campavail;
char canshop;
char castcaste;
char castlevel;
char castnum;
char castonfriends;
#ifdef REALMZ_UNIFIED_BUILD
HB_chan_T *chan_ptr;
#else
Channel chan[32];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_char_extra_T *char_extra_ptr;
#else
MonsterRecord char_extra[6];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_characterl_T *characterl_ptr;
#else
CharRecord characterl;
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_characterr_T *characterr_ptr;
#else
CharRecord characterr;
#endif
char charnum;
char charselectnew;
char charselectold;
DialogPtr charstat;
short charunder_33[10];
char charup;
char cl;
char colormenus;
#ifdef REALMZ_UNIFIED_BUILD
HB_combat_slot_T *combat_slot_ptr;
#else
CombatSlot33 combat_slot[20];
#endif
ControlHandle condition;
short count;
char cr;
char curdir;
double currange;
char currentlog;
#ifdef REALMZ_UNIFIED_BUILD
HB_custom_mon_T *custom_mon_ptr;
#else
CustomMon33 custom_mon[20];
#endif
RGBColor cyancolor;
short damage;
short defaultfont;
#ifndef REALMZ_UNIFIED_BUILD
char demodata[40];
#endif
short duration;
char editon;
#ifndef REALMZ_UNIFIED_BUILD
Enc2Rec enc2;
#endif
char filename[256];
#ifdef REALMZ_UNIFIED_BUILD
HB_filename_33_T *filename_33_ptr;
#else
char filename_33[256];
#endif
short font;
FILE *fp;
FILE *fp2;
#ifdef REALMZ_UNIFIED_BUILD
HB_gChan_T *gChan_ptr;
#else
Channel gChan[32];
#endif
CTabHandle gClut;
DialogPtr gCurrent;
MenuHandle gGame;
DialogPtr gGeneration;
#ifdef REALMZ_UNIFIED_BUILD
HB_gMadMusic_T *gMadMusic_ptr;
#else
MADMusic gMadMusic;
#endif
CTabHandle gOrigClut;
#ifdef REALMZ_UNIFIED_BUILD
HB_gPeriodTable_T *gPeriodTable_ptr;
#else
short gPeriodTable[88][16];
#endif
char gQuit;
#ifndef REALMZ_UNIFIED_BUILD
MenuHandle gSpellMenu;
#else
HB_tempfield_T *tempfield_ptr;
#endif
char gStop;
Handle gTempHandle;
EventRecord gTheEvent;
#ifndef REALMZ_UNIFIED_BUILD
BitMap **gbuff2;
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_gotword_T *gotword_ptr;
#else
char gotword[256];
#endif
PicHandle grey;
RGBColor greycolor;
WindowPtr gshop;
DialogPtr gswap;
PixMapHandle gthePixels;
char haveitem[32];
char hidedesktop;
#ifdef REALMZ_UNIFIED_BUILD
HB_holdover_T *holdover_ptr;
#else
MonsterRec33 holdover[10];
#endif
Rect icon;
CIconHandle iconhand;
char inbooty;
char incamp;
char incombat;
unsigned char incr;
char indung;
Rect info;
char initems;
char inscroll;
char inshop;
Boolean inspell;
char inswap;
char intemple;
ItemRecord item;
Handle itemHandle;
short itemHit;
Rect itemRect;
short itemType;
char iteminfo;
char itemselectnew;
WindowPtr itemswindow;
#ifdef REALMZ_UNIFIED_BUILD
HB_journal_seen_T *journal_seen_ptr;
#else
char journal_seen[3000];
#endif
short key;
char killmon;
char killparty;
char lastdir;
char lastpix;
char lastspell[10][2];
char lg;
PixPatHandle light;
#ifndef REALMZ_UNIFIED_BUILD
char lightthresh;
#endif
char logloaded;
short loop;
WindowPtr mainwin;
char manualbandage;
#ifndef REALMZ_UNIFIED_BUILD
char mapstats[0x2C];
#endif
PicHandle marker;
#ifdef REALMZ_UNIFIED_BUILD
HB_menupos_T *menupos_ptr;
#else
short menupos[256];
#endif
short messageafter;
MonsterRecord33 monpick;
#ifdef REALMZ_UNIFIED_BUILD
char monpos[100][2];
#else
char monpos[40][2];
#endif
CCrsrHandle mouse;
char needupdate;
char nomusic;
char nosound;
#ifdef REALMZ_UNIFIED_BUILD
HB_note204_T *note204_ptr;
#else
NoteRecord204 note204;
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_note_buf204_T *note_buf204_ptr;
#else
char note_buf204[0x10C];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_note_buf33_T *note_buf33_ptr;
#else
char note_buf33[0x10C];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_npc_T *npc_ptr;
#else
MonsterRec33 npc[6];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_npc33_T *npc33_ptr;
#else
NpcRecord33 npc33[6];
#endif
unsigned char nummon;
char numoftar;
short oldvolume;
#ifndef REALMZ_UNIFIED_BUILD
PicHandle on;
#endif
ControlHandle overviewbut;
DialogPtr party;
PicHandle picLightGreen;
PicHandle picLightRed;
PicHandle picLightYellow;
short pick;
Point point;
char pos[10][2];
char powerlevel;
#ifdef REALMZ_UNIFIED_BUILD
char q[112];
#else
char q[60];
#endif
QueRecord que[60];


#ifndef REALMZ_UNIFIED_BUILD
short howhard;
float hardpercent;
char deltay;
long maxlevel;
long floorx;
long floory;
short extracode[5];
short Appl_Rsrc_Fork_Ref_Num;
MADSpec *CurHeader;
short GlobalLeft;
short GlobalTop;
Rect LEFT_PILLAR_RECT[4];
short **NoteTable[10];
Rect PILLAR_RECT_SOURCE[4];
Rect RIGHT_PILLAR_RECT[4];
unsigned char *SamplePtr[10];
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
char *buf_ed1c;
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
short char_extra_1e0[240];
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
FILE *errfp;
Rect errrect;
long exp_dummy;
char extra_loss_flag;
char extra_save33[30];
char extra_save_a9d2[10];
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
long floorx204;
long floory204;
short font2;
FILE *fp_global_33;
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
unsigned char *gClipTab;
CTabHandle gColorTable;
ControlHandle gCurCtrl;
MADSpec *gCurMusic;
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
unsigned short **gFreqTable;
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
long *gMixBuf16;
short *gMixBuf8;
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
MyVBLTask gVBLTask;
PixMapHandle gVWallsPix;
GWorldPtr gVWallsWorld;
Ptr gVolTable;
WindowPtr gWindow;
BitMap **gbuff;
BitMap **gbuff1;
PixMapHandle gbuff1pm;
PixMapHandle gbuff2pm;
BitMap **gbuff3d;
PixMapHandle gbuff3pm;
BitMap **gdarkPixels;
PicHandle gen;
FILE *gfp;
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
BitMap **gstorePixels;
PixMapHandle gthePixels2;
BitMap **gthePixels_bm;
GWorldPtr gw1;
GWorldPtr gw2;
GWorldPtr gw3;
GWorldPtr gw4;
GWorldPtr gw5;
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
short lookupicontable[25][3];
short loop_g;
char lowdisk;
char lowdiskspace;
char lr_party;
char macro;
char *madHeaderPtr;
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
short musicvol;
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
#endif

#ifdef REALMZ_UNIFIED_BUILD
RealmzState *gS_ptr;
short vibtab[64] = {
	   0,   50,  100,  149,  196,  241,  284,  325,
	 362,  396,  426,  452,  473,  490,  502,  510,
	 512,  510,  502,  490,  473,  452,  426,  396,
	 362,  325,  284,  241,  196,  149,  100,   50,
	   0,  -49,  -99, -148, -195, -240, -283, -324,
	-361, -395, -425, -451, -472, -489, -501, -509,
	-511, -509, -501, -489, -472, -451, -425, -395,
	-361, -324, -283, -240, -195, -148,  -99,  -49
};
short lookupicontable[25][3] = {
	{    1,    10,     2},
	{   12,    19,    12},
	{   20,    34,    20},
	{   35,    39,    35},
	{   50,    56,    50},
	{   82,    85,    82},
	{   89,    95,    89},
	{  517,   527,   527},
	{  545,   548,   546},
	{ 6100,  6109,  6100},
	{ 6110,  6121,  6110},
	{ 6122,  6127,  6122},
	{ 6137,  6139,  6137},
	{ 6185,  6187,  6183},
	{ 6190,  6195,  6190},
	{ 6196,  6200,  6197},
	{ 6202,  6206,  6202},
	{ 6208,  6209, 12009},
	{ 6162,  6163,  6162},
	{ 6176,  6177,  6177},
	{    0,     0,     0},
	{    0,     0,     0},
	{    0,     0,     0},
	{    0,     0,     0},
	{    0,     0,     0}
};
#endif

void main(void)
{
#ifdef REALMZ_UNIFIED_BUILD
	MaxApplZone();
	gS_ptr = (RealmzState *)NewPtrClear(sizeof(RealmzState));
	custom_mon_ptr = (HB_custom_mon_T *)NewPtrClear(sizeof(HB_custom_mon_T));
	journal_seen_ptr = (HB_journal_seen_T *)NewPtrClear(sizeof(HB_journal_seen_T));
	gPeriodTable_ptr = (HB_gPeriodTable_T *)NewPtrClear(sizeof(HB_gPeriodTable_T));
	gChan_ptr = (HB_gChan_T *)NewPtrClear(sizeof(HB_gChan_T));
	chan_ptr = (HB_chan_T *)NewPtrClear(sizeof(HB_chan_T));
	PeriodTable_ptr = (HB_PeriodTable_T *)NewPtrClear(sizeof(HB_PeriodTable_T));
	holdover_ptr = (HB_holdover_T *)NewPtrClear(sizeof(HB_holdover_T));
	npc_ptr = (HB_npc_T *)NewPtrClear(sizeof(HB_npc_T));
	npc33_ptr = (HB_npc33_T *)npc_ptr;
	char_extra_ptr = (HB_char_extra_T *)npc_ptr;
	menupos_ptr = (HB_menupos_T *)NewPtrClear(sizeof(HB_menupos_T));
	monster_ptr = (HB_monster_T *)NewPtrClear(sizeof(HB_monster_T));
	mon33_ptr = (HB_mon33_T *)monster_ptr;
	monster33_ptr = (HB_monster33_T *)monster_ptr;
	monster204_ptr = (HB_monster204_T *)monster_ptr;
	monster2_ptr = (HB_monster2_T *)monster_ptr;
	field_ptr = (HB_field_T *)NewPtrClear(sizeof(HB_field_T));
	explored_ptr = (HB_explored_T *)NewPtrClear(sizeof(HB_explored_T));
	landmap_ptr = (HB_landmap_T *)explored_ptr;
	tempfield_ptr = (HB_tempfield_T *)NewPtrClear(sizeof(HB_tempfield_T));
	buf_ed1c = NewPtrClear(0x2880L);
	lastpix = -1;
	c33_ptr = (HB_c33_T *)c;
	spellfield_ptr = (HB_spellfield_T *)NewPtrClear(sizeof(HB_spellfield_T));
	spellfield204_ptr = (HB_spellfield204_T *)spellfield_ptr;
	que33_ptr = (HB_que33_T *)que;
	spellarea33_ptr = (HB_spellarea33_T *)NewPtrClear(sizeof(HB_spellarea33_T));
	area_data_ptr = (HB_area_data_T *)spellarea33_ptr;
	quickspells_ptr = (HB_quickspells_T *)NewPtrClear(sizeof(HB_quickspells_T));
	allweapons_ptr = (HB_allweapons_T *)NewPtrClear(sizeof(HB_allweapons_T));
	allweapons33_ptr = (HB_allweapons33_T *)allweapons_ptr;
	allsupply_ptr = (HB_allsupply_T *)NewPtrClear(sizeof(HB_allsupply_T));
	allmagic_ptr = (HB_allmagic_T *)NewPtrClear(sizeof(HB_allmagic_T));
	allmagic33_ptr = (HB_allmagic33_T *)allmagic_ptr;
	allhelms_ptr = (HB_allhelms_T *)NewPtrClear(sizeof(HB_allhelms_T));
	allhelms33_ptr = (HB_allhelms33_T *)allhelms_ptr;
	allarmor_ptr = (HB_allarmor_T *)NewPtrClear(sizeof(HB_allarmor_T));
	allarmor33_ptr = (HB_allarmor33_T *)allarmor_ptr;
	spelldata33_ptr = (HB_spelldata33_T *)NewPtrClear(sizeof(HB_spelldata33_T));
	allspells_ptr = (HB_allspells_T *)spelldata33_ptr;
	doorlist_ptr = (HB_doorlist_T *)NewPtrClear(sizeof(HB_doorlist_T));
	logdata_ptr = (HB_logdata_T *)NewPtrClear(sizeof(HB_logdata_T));
	theshop_id_ptr = (HB_theshop_id_T *)&logdata[0];
	shopitems_ptr = (HB_shopitems_T *)&logdata[0];
	shop_items_ptr = (HB_shop_items_T *)&logdata[0];
	theshop_num_ptr = (HB_theshop_num_T *)&logdata[2000];
	shop_counts_ptr = (HB_shop_counts_T *)&logdata[2000];
	save_buf_3000_ptr = (HB_save_buf_3000_T *)journal_seen_ptr;
	{
		char *sb = NewPtrClear(9L * 256L);
		short sbi;
		for (sbi = 0; sbi < 9; sbi++) str_buf[sbi] = sb + (long)sbi * 256L;
	}
	gMadMusic_ptr = (HB_gMadMusic_T *)NewPtrClear(sizeof(HB_gMadMusic_T));
	characterr_ptr = (HB_characterr_T *)NewPtrClear(sizeof(HB_characterr_T));
	characterl_ptr = (HB_characterl_T *)NewPtrClear(sizeof(HB_characterl_T));
	todoque33_ptr = (HB_todoque33_T *)NewPtrClear(sizeof(HB_todoque33_T));
	combat_slot_ptr = (HB_combat_slot_T *)todoque33_ptr;
	note_buf204_ptr = (HB_note_buf204_T *)NewPtrClear(sizeof(HB_note_buf204_T));
	note_buf33_ptr = (HB_note_buf33_T *)note_buf204_ptr;
	note204_ptr = (HB_note204_T *)NewPtrClear(sizeof(HB_note204_T));
	gotword_ptr = (HB_gotword_T *)NewPtrClear(sizeof(HB_gotword_T));
	filename_33_ptr = (HB_filename_33_T *)NewPtrClear(sizeof(HB_filename_33_T));
	Name_String_ptr = (HB_Name_String_T *)NewPtrClear(sizeof(HB_Name_String_T));
	randlevel_ptr = (HB_randlevel_T *)NewPtrClear(sizeof(HB_randlevel_T));
	lastspell33_ptr = (HB_lastspell33_T *)NewPtrClear(sizeof(HB_lastspell33_T));
	randlevel33_ptr = (HB_randlevel33_T *)randlevel_ptr;
	spellfield33_ptr = (HB_spellfield33_T *)spellfield_ptr;
	trace_ptr = (HB_trace_T *)NewPtrClear(sizeof(HB_trace_T));
	versionstr_ptr = (HB_versionstr_T *)NewPtrClear(sizeof(HB_versionstr_T));
	verstr33_ptr = (HB_verstr33_T *)versionstr_ptr;
	scenario_title_ptr = (HB_scenario_title_T *)versionstr_ptr;
	save_extra2_ptr = (HB_save_extra2_T *)NewPtrClear(sizeof(HB_save_extra2_T));
	regname_ptr = (HB_regname_T *)Name_String_ptr;
	themap_ptr = (HB_themap_T *)NewPtrClear(sizeof(HB_themap_T));
	note_buf_ptr = (HB_note_buf_T *)note_buf204_ptr;
#endif
	realmz_main();
}
