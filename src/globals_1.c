/* Realmz 3.3 -- globals_1.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"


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
char scenarioname[256];
rmz_s32 x;
rmz_s32 dunglevel;
rmz_s32 partyx;
rmz_s32 partyy;
rmz_s32 reclevel[5];
rmz_s32 landlevel;
rmz_s32 lookx;
rmz_s32 looky;
rmz_s32 fieldx;
rmz_s32 fieldy;
rmz_s32 moneypool[3];
char tyme[18];
HB_Name_String_T *Name_String_ptr;
/* PP4 PeriodTable removed */
char allowfumble;
char allowunique;
HB_area_data_T *area_data_ptr;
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
Rect box;
Rect box3;
Rect buttonrect;
char campavail;
char castcaste;
char castlevel;
char castnum;
char castonfriends;
/* PP4 chan removed */
HB_char_extra_T *char_extra_ptr;
HB_characterl_T *characterl_ptr;
HB_characterr_T *characterr_ptr;
char charnum;
char charselectnew;
char charselectold;
DialogPtr charstat;
short charunder_33[10];
char charup;
char cl;
char colormenus;
HB_combat_slot_T *combat_slot_ptr;
ControlHandle condition;
short count;
char cr;
char curdir;
double currange;
char currentlog;
HB_custom_mon_T *custom_mon_ptr;
RGBColor cyancolor;
short damage;
short defaultfont = 1601;
short duration;
char editon;
char filename[256];
HB_filename_33_T *filename_33_ptr;
short font = 1602;
FILE *fp;
FILE *fp2;
/* PP4 gChan removed */
CTabHandle gClut;
DialogPtr gCurrent;
MenuHandle gGame;
DialogPtr gGeneration;
/* PP4 gMadMusic removed */
CTabHandle gOrigClut;
/* PP4 gPeriodTable removed */
char gQuit;
HB_tempfield_T *tempfield_ptr;
char gStop;
Handle gTempHandle;
EventRecord gTheEvent;
HB_gotword_T *gotword_ptr;
PicHandle grey;
RGBColor greycolor;
WindowPtr gshop;
DialogPtr gswap;
PixMapHandle gthePixels;
char haveitem[32];
char hidedesktop;
HB_holdover_T *holdover_ptr;
HB_tiledef_515_T *tiledef_515_ptr;
HB_tiledef2_515_T *tiledef2_515_ptr;
HB_scen_extra_515_T *scen_extra_515_ptr;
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
HB_journal_seen_T *journal_seen_ptr;
short key;
char killmon;
char killparty;
char lastdir;
char lastpix;
char lastspell[10][2];
char lg;
PixPatHandle light;
char logloaded;
short loop;
WindowPtr mainwin;
char manualbandage;
PicHandle marker;
HB_menupos_T *menupos_ptr;
short messageafter;
MonsterRecord33 monpick;
char monpos[100][2];
CCrsrHandle mouse;
char needupdate;
char nomusic;
char nosound;
HB_note204_T *note204_ptr;
HB_note_buf204_T *note_buf204_ptr;
HB_note_buf33_T *note_buf33_ptr;
HB_npc_T *npc_ptr;
HB_npc33_T *npc33_ptr;
unsigned char nummon;
char numoftar;
short oldvolume;
ControlHandle overviewbut;
DialogPtr party;
PicHandle picLightGreen;
PicHandle picLightRed;
PicHandle picLightYellow;
short pick;
Point point;
char pos[10][2];
char powerlevel;
char q[112];
QueRecord que[60];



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

/* Compile-time binary layout verification (68k, Win64 LLP64, and Linux64 LP64) */
typedef char rmz_chk_CharRecord[(sizeof(CharRecord) == 872) ? 1 : -1];
typedef char rmz_chk_ItemRecord[(sizeof(ItemRecord) == 100) ? 1 : -1];
typedef char rmz_chk_MonsterRecord[(sizeof(MonsterRecord) == 210) ? 1 : -1];
typedef char rmz_chk_DoorRec[(sizeof(DoorRec) == 40) ? 1 : -1];
typedef char rmz_chk_DoorRecord[(sizeof(DoorRecord) == 40) ? 1 : -1];
typedef char rmz_chk_DoorRecord33[(sizeof(DoorRecord33) == 40) ? 1 : -1];
typedef char rmz_chk_NoteRecord204[(sizeof(NoteRecord204) == 268) ? 1 : -1];
typedef char rmz_chk_TodoQue33[(sizeof(TodoQue33) == 16) ? 1 : -1];
typedef char rmz_chk_DeathQueueEntry[(sizeof(DeathQueueEntry) == 16) ? 1 : -1];
typedef char rmz_chk_RandLevelFull[(sizeof(RandLevelFull) == 644) ? 1 : -1];
typedef char rmz_chk_Enc1Rec[(sizeof(Enc1Rec) == 106) ? 1 : -1];
typedef char rmz_chk_Enc2Rec[(sizeof(Enc2Rec) == 160) ? 1 : -1];
typedef char rmz_chk_ThiefRecord[(sizeof(ThiefRecord) == 118) ? 1 : -1];

void main(void)
{
	MaxApplZone();
	gS_ptr = (RealmzState *)NewPtrClear(sizeof(RealmzState));
	custom_mon_ptr = (HB_custom_mon_T *)NewPtrClear(sizeof(HB_custom_mon_T));
	journal_seen_ptr = (HB_journal_seen_T *)NewPtrClear(sizeof(HB_journal_seen_T));
	holdover_ptr = (HB_holdover_T *)NewPtrClear(sizeof(HB_holdover_T));
	tiledef_515_ptr = (HB_tiledef_515_T *)NewPtrClear(sizeof(HB_tiledef_515_T));
	tiledef2_515_ptr = (HB_tiledef2_515_T *)NewPtrClear(sizeof(HB_tiledef2_515_T));
	scen_extra_515_ptr = (HB_scen_extra_515_T *)NewPtrClear(sizeof(HB_scen_extra_515_T));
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
	verstr33_ptr = (HB_verstr33_T *)NewPtrClear(sizeof(HB_verstr33_T));
	versionstr_ptr = (HB_versionstr_T *)NewPtrClear(sizeof(HB_versionstr_T));
	scenario_title_ptr = (HB_scenario_title_T *)NewPtrClear(sizeof(HB_scenario_title_T));
	save_extra2_ptr = (HB_save_extra2_T *)holdover_ptr;
	regname_ptr = (HB_regname_T *)NewPtrClear(sizeof(HB_regname_T));
	themap_ptr = (HB_themap_T *)NewPtrClear(sizeof(HB_themap_T));
	note_buf_ptr = (HB_note_buf_T *)note_buf204_ptr;
	{
		short mi;
		for (mi = 0; mi < 20; mi++) musictoggle[mi] = 1;
		currentplay = -1;
		screensize = 1;
		pref_screensize = 1;
		pref_hq_audio = 1;
	}
	realmz_main();
}
