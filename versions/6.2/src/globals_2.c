/* Realmz 3.3 -- globals_2.c (unified global definitions) */
#include "variables.h"
#include "prototypes.h"


CharRecord c[6];
#ifdef REALMZ_UNIFIED_BUILD
HB_lastspell33_T *lastspell33_ptr;
#else
LastSpellSlot lastspell33[6];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_c33_T *c33_ptr;
#else
CharRec33 c33[6];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_explored_T *explored_ptr;
#else
char explored[90][90];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_field_T *field_ptr;
#else
short field[90][90];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_landmap_T *landmap_ptr;
#else
char landmap[8100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_mon33_T *mon33_ptr;
#else
MonRec33 mon33[100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_monster_T *monster_ptr;
#else
MonsterRecord monster[100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_monster2_T *monster2_ptr;
#else
MonRec2 monster2[100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_monster204_T *monster204_ptr;
#else
MonsterRecord204 monster204[100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_monster33_T *monster33_ptr;
#else
MonsterRec33 monster33[100];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_que33_T *que33_ptr;
#else
QueRecord33 que33[60];
#endif
char quickshow;
#ifdef REALMZ_UNIFIED_BUILD
HB_quickspells_T *quickspells_ptr;
#else
QuickSpellEntry quickspells[10][10];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_randlevel_T *randlevel_ptr;
#else
RandLevelRecord randlevel;
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_randlevel33_T *randlevel33_ptr;
#else
RandLevel33 randlevel33;
#endif
char range[112];
char reducesound;
#ifdef REALMZ_UNIFIED_BUILD
HB_regname_T *regname_ptr;
#else
Str255 regname;
#endif
char reply;
ControlHandle rest;
char rotate;
#ifdef REALMZ_UNIFIED_BUILD
HB_save_extra2_T *save_extra2_ptr;
#else
char save_extra2[0x1068];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_scenario_title_T *scenario_title_ptr;
#else
unsigned char scenario_title[256];
#endif
char scribing;
DialogPtr scroll;
#ifndef REALMZ_UNIFIED_BUILD
char seen[90][90];
#endif
char select[10];
Rect selectrect;
long serial;
char shopavail;
ControlHandle shopbut;
char shopequip;
char showbleedmessage;
char showcaste;
char showdescript;
char shownextroundmessage;
char size;
short skip;
short skiptest;
Rect spell;
#ifdef REALMZ_UNIFIED_BUILD
HB_spellarea33_T *spellarea33_ptr;
#else
char spellarea33[882];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_spellfield_T *spellfield_ptr;
#else
SpellField spellfield[60];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_spellfield204_T *spellfield204_ptr;
#else
SpellField204 spellfield204[60];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_spellfield33_T *spellfield33_ptr;
#else
SpellField33 spellfield33[20];
#endif
char spellinfo[30];
char spellrange;
Rect spellrect;
DialogPtr spellwindow;
char spellx;
char spelly;
CCrsrHandle stop;
CCrsrHandle sword;
short t;
char target[40][2];
char targetnum;
short temp;
short tempid;
char templeavail;
DialogPtr templewindow;
long templong;
short tempselection;
Str255 tempstr;
Rect textrect;
Str255 theString;
#ifdef REALMZ_UNIFIED_BUILD
HB_theshop_id_T *theshop_id_ptr;
#else
short theshop_id[1000];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_todoque33_T *todoque33_ptr;
#else
TodoQue33 todoque33[20];
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_trace_T *trace_ptr;
#else
char trace[3][110];
#endif
char track[112];
short tt;
short ttt;
char undead;
char up;
char usedefaultfont;
char usenpc;
#ifdef REALMZ_UNIFIED_BUILD
HB_versionstr_T *versionstr_ptr;
#else
Str255 versionstr;
#endif
#ifdef REALMZ_UNIFIED_BUILD
HB_verstr33_T *verstr33_ptr;
#else
Str255 verstr33;
#endif
ControlHandle viewspellsbut;
ControlHandle weapons;

#ifndef REALMZ_UNIFIED_BUILD
MCEntryPtr oldmcinfo;
MCEntryPtr newmcinfo;
char collide_skip[61];
char collide_idx;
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
FILE *reg_fp;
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
char var_081c[3000];
short var_20ee;
char var_3560[6];
short var_3b48;
char var_41da[0x28];
char var_5196[0x1e];
char var_51a8;
char var_51ba[0x1068];
short var_56a6[2];
short vibtab[64];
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
/* Realmz 6.2 globals */
char noholdover_62;
char ap_stack_flag;
short ap_stack_pos;
short ap_step_stack[20];
DoorRec ap_stack[20];
#endif
