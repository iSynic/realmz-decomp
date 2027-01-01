/*
 * Realmz 3.3 -- Unified cross-segment function prototypes (prototypes.h)
 */

#ifndef REALMZ_PROTOTYPES_H
#define REALMZ_PROTOTYPES_H

#include <math.h>

/* Inline SoundDispatch / ResourceDispatch traps used by PlayerPRO (CODE 16) */

extern short CharacterGen(); /* charactergen.c */
extern void Copy_Part_Of_String(); /* orderform.c */
extern unsigned char * CtoPstr_glue(); /* CtoPstr_glue.c */
extern void DialogNum(); /* dialog_and_rng.c */
extern void DialogNumLong(); /* dialog_and_rng.c */
extern void DialogStr(); /* dialog_and_rng.c */
extern void Display(); /* Display.c */
extern OSErr FSClose_glue(); /* FSClose_glue.c */
extern OSErr FSOpen_glue(); /* FSOpen_glue.c */
extern OSErr FSRead_glue(); /* FSRead_glue.c */
extern OSErr FindFolder_glue(); /* FindFolder_glue.c */
extern void GWorldInit(); /* gworld_setup.c */
extern void Gender(); /* getword-gender.c */
extern OSErr Gestalt_glue(); /* Gestalt_glue.c */
extern short GetDialogNum(); /* misc_helpers.c */
extern OSErr GetEOF_glue(); /* GetEOF_glue.c */
extern OSErr GetFInfo_glue(); /* GetFInfo_glue.c */
extern void GetIndString_glue(); /* GetIndString_glue.c */
extern Size GetPtrSize_glue(); /* GetPtrSize_glue.c */
extern void GetSoundVol_glue(); /* GetSoundVol_glue.c */
extern OSErr GetVInfo_glue(); /* GetVInfo_glue.c */
extern OSErr GetVol_glue(); /* GetVol_glue.c */
extern OSErr HandToHand_glue(); /* HandToHand_glue.c */
extern void HandleEvent(); /* centercursor.c */
extern short HandleMenuChoice(); /* handlemenuchoice.c */
extern void HideMenuBar(); /* showlogo.c */
extern void MainLoop(); /* centercursor.c */
extern void MenuInit(); /* menuinit.c */
extern long NGetTrapAddress_glue(); /* NGetTrapAddress_glue.c */
extern short Name(); /* name.c */
extern void NumToString_glue(); /* NumToString_glue.c */
extern OSErr PBControl_glue(); /* PBControl_glue.c */
extern OSErr PBStatus_glue(); /* PBStatus_glue.c */
extern char * PtoCstr_glue(); /* PtoCstr_glue.c */
extern short Rand(); /* dialog_and_rng.c */
extern void Render(); /* dungeon_render.c */
extern OSErr SetFInfo_glue(); /* SetFInfo_glue.c */
extern OSErr SetFPos_glue(); /* SetFPos_glue.c */
extern void SetSoundVol_glue(); /* SetSoundVol_glue.c */
extern void SetViewVariables(); /* dungeon_view.c */
extern OSErr SetVol_glue(); /* SetVol_glue.c */
extern void ShowMenuBar(); /* showlogo.c */
extern void ShowStats(); /* showstats.c */
extern short Spellselect(); /* spellselect.c */
extern void StringToNum_glue(); /* StringToNum_glue.c */
extern void ToolBoxInit(); /* centercursor.c */
extern void UpdateWindow(); /* MacrocosmMain.c */
extern short actionpicker(); /* actionpicker.c */
extern void addcharlist(); /* addcharlist.c */
extern short allocbuffers(); /* allocbuffers.c */
extern short attack(); /* attack_player.c */
extern short attack2(); /* attack.c */
extern void beast(); /* beast.c */
extern void bodycount(); /* bodycount.c */
extern short bodyfield(); /* bodyfield.c */
#ifdef DEFINING_BODYGROUND
extern short bodyground(); /* bodyground.c */
#else
extern short bodyground(short who, ...); /* bodyground.c */
#endif
extern void booty(); /* booty.c */
extern void buildmonster(); /* buildmonster.c */
extern short buttonchoice(); /* buttonchoice.c */
extern void calcw(); /* calcw.c */
extern short cancast(); /* modify-cancast.c */
extern short cansee(); /* cansee.c */
extern void cansee2(); /* cansee.c */
extern short castspell(); /* castspell.c */
extern void centercursor(); /* centercursor.c */
extern void centerfield(); /* centerfield.c */
extern void centeronwho(); /* centeronwho.c */
extern void centerpict(); /* centerpict.c */
extern void change(); /* change.c */
extern void checkcomputer(); /* checkcomputer.c */
extern short checkdelay(); /* combatinfo.c */
extern short checkdemo(); /* checkdemo.c */
extern short checkforenemy(); /* checkforenemy.c */
extern short checkforitem(); /* checkrange-checkforitem.c */
extern short checkforsecret(); /* checkforsecret.c */
extern short checkfortype(); /* checkfortype.c */
extern char checkkeypad(); /* checkkeypad.c */
extern short checkmoney(); /* checkmoneypool.c */
extern void checkpirate(); /* checkpirate.c */
extern void checkpiratename(); /* checkpiratename.c */
extern Boolean checkrange(); /* checkrange-checkforitem.c */
extern short checksave(); /* checksave.c */
extern short checkscenarios(); /* checkscenarios.c */
extern void checkserial(); /* checkserial.c */
extern short checkstat(); /* checkstat.c */
extern short choice2(); /* question.c */
extern void chooseclass(); /* class.c */
extern void cleargoldboxes(); /* cleargoldboxes.c */
extern void clearshoptext(); /* clearshoptext.c */
extern void cleartarget(); /* misc_helpers.c */
extern short collide(); /* collide.c */
extern void combat(); /* combat.c */
extern void combatchoice(); /* combatinfo-combatchoice.c */
extern void combaterror(); /* combaterrors.c */
extern void combatinfo(); /* combatinfo.c */
extern void combatmap(); /* combatmap.c */
extern short combatsetup(); /* combatsetup.c */
extern void combatupdate(); /* combatupdate-2.c */
extern void combatupdate2(); /* combatupdate-2.c */
extern void compactitems(); /* compactitems.c */
extern short createpref(); /* pref_io.c */
extern void delay(); /* delay.c */
extern void delay_seg16(); /* delay_aux.c */
extern void deletechar(); /* addcharlist.c */
extern void destroymonster(); /* destroymonster.c */
extern short direction(); /* save-direction-order.c */
extern void dividemoney(); /* dividemoney.c */
extern void convertchars(); /* charconvert_412.c */
extern short editracenames(); /* charconvert_412.c */
extern short editspellnames(); /* charconvert_412.c */
extern void downbutton(); /* downbutton.c */
extern void drawbody(); /* drawbody.c */
extern short drawline(); /* GWorldInit.c */
extern void drawparty(); /* drawparty.c */
extern void drawquickslot(); /* drawquickslot.c */
extern void drawspellfields(); /* showitems-showspecial.c */
extern void drawspell(); /* showspellinfo.c */
extern void ploticon2(); /* ploticon.c */
extern void dropitem(); /* dropitem.c */
extern void emptyque(); /* emptyque.c */
extern short encounter(); /* thief_encounter.c */
extern short encounter2(); /* encounters.c */
extern void fade_gamma(); /* fade.c */
extern short fastplot(); /* fastplot.c */
extern short fastplotmap(); /* mapstuff.c */
extern short fileprep(); /* fileprep.c */
extern void finddxdy(); /* tomissle-weap.c */
extern short flashmessage(); /* flashmessage.c */
extern void flashrange(); /* flashrange-loaddoor.c */
extern void getappname(); /* getappname.c */
extern void getbattleorder(); /* getbattleorder.c */
extern void getcharrange(); /* misc_helpers.c */
extern short getchoice(); /* getchoice.c */
extern void getexp(); /* misc_helpers.c */
extern short getnumspells(); /* getnumspells.c */
extern void getpref(); /* pref.c */
extern short getrange(); /* getrange.c */
extern short getscroll(); /* getscroll.c */
extern short getselection(); /* getselection.c */
extern short getup(); /* getup.c */
extern short getversion(); /* GetVersStr.c */
extern void getword(); /* getword-gender.c */
extern void heal(); /* heal.c */
extern void iconselect(); /* partyselect.c */
extern void initbuffers(); /* initbuffers.c */
extern void initscenario(); /* setupnewgame.c */
extern short inwindow(); /* inwindow.c */
extern void itemcost(); /* itemcost.c */
extern void showiteminfo(); /* showiteminfo.c */
extern short items(); /* items.c */
extern void killbody(); /* killbody.c */
extern short levelup(); /* levelup.c */
extern void loaddoor(); /* flashrange-loaddoor.c */
extern void loaddoor2(); /* flashrange-loaddoor.c */
extern void loadextracode(); /* misc_helpers.c */
extern void loaditem(); /* loaditem.c */
extern void loadland(); /* loadland-loadpixmap.c */
extern void loadlog(); /* loadsavedgame.c */
extern short loadpixmap(); /* loadland-loadpixmap.c */
extern short loadsavedgame(); /* loadsavedgame_entry.c */
extern void loadspell(); /* loadspell.c */
extern void loadspell2(); /* loadspell.c */
extern short lookupicon(); /* lookupicon.c */
extern void mainloop2(); /* openmain.c */
extern void makepath(); /* makepath.c */
extern void makescroll(); /* makescroll.c */
extern void memout(); /* memout.c */
extern void missileset(); /* tomissle-weap.c */
extern short modify(); /* modify-cancast.c */
extern short monsterupdate(); /* bodycount.c */
extern void movecalc(); /* misc_helpers.c */
extern short moveicon(); /* moveicon.c */
extern short movemonster(); /* movemonster.c */
extern void moveparty(); /* moveparty.c */
extern void music(); /* music.c */
extern void newcharacter(); /* newcharacter.c */
extern short newland(); /* newland.c */
extern void ecap_op7_replace(); /* ecap_ext.c */
extern void ecap_op36_store_equip(); /* ecap_ext.c */
extern void ecap_op_misc(); /* ecap_ext.c */
extern short ecap_op_combat(); /* ecap_ext.c */
extern short nexttarget(); /* centerpict.c */
extern void number(); /* number.c */
extern void openmain(); /* openmain.c */
extern short openpref(); /* pref_io.c */
extern short openscenario(); /* openscenario.c */
extern short openshop(); /* saveshop.c */
extern short order(); /* save-direction-order.c */
extern void orderform(); /* orderform.c */
extern short partyloss(); /* partyloss.c */
extern void partyselect(); /* partyselect_dialog.c */
extern short pickclass(); /* pickclass.c */
extern short picklock(); /* portrait-picklock.c */
extern void pickportrait(); /* portrait-picklock.c */
extern void pickrace(); /* race.c */
extern void pict(); /* misc_helpers.c */
extern void placemonster(); /* placemonster.c */
extern void ploticon(); /* ploticon.c */
extern void ploticon3(); /* ploticon.c */
extern void plotitem(); /* ploticon.c */
extern void plotportrait(); /* ploticon.c */
extern short plotwall(); /* threed.c */
extern void poolmoney(); /* pool.c */
extern void preferences(); /* preferences.c */
extern void printstat(); /* orderform.c */
extern void quiet(); /* quiet.c */
extern void quitgame(); /* quitgame.c */
extern short randrange(); /* misc_helpers.c */
extern void realmz_main(); /* centercursor.c */
extern void reduce(); /* reduce.c */
extern short registergame(); /* registergame.c */
extern short removeitem(); /* removeitem.c */
extern short resist(); /* resist.c */
extern short resolvespell(); /* resolvespell.c */
extern short restoreback(); /* backbuffer.c */
extern void save_0b38(); /* save-direction-order.c */
extern short saveback(); /* backbuffer.c */
extern void savechar(); /* files.c */
extern void savedoor2(); /* flashrange-loaddoor.c */
extern void savegame(); /* save-direction-order.c */
extern short saveland(); /* save-direction-order.c */
extern void savelog(); /* loadsavedgame.c */
extern void savepref(); /* pref.c */
extern void scatter(); /* dialog_and_rng.c */
extern void scratch(); /* misc_helpers.c */
extern void scratch2(); /* misc_helpers.c */
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode); /* scrollitems.c */
extern void scrolltext(); /* scrolltext.c */
extern short check_los_weight(); /* dialog_and_rng.c */
extern void load_dark_mask(); /* showmoninfo_and_dark.c */
extern BitMap *get_dark_mask_bm(); /* showmoninfo_and_dark.c */
extern void selectmusic(); /* selectmusic.c */
extern short selectportrait(); /* selectportrait.c */
extern void setfilekind(); /* files.c */
extern void setfiletype(); /* files.c */
extern void setspellsmenu(); /* mapstuff.c */
extern void shareware(); /* share-movecost-dialog.c */
extern short shopchoice(); /* main.c */
extern short shoploop(); /* shoploop.c */
extern void show_splash(); /* show_splash.c */
extern void showcharge2(); /* showcharge.c */
extern void showgold(); /* showgold.c */
extern void showitemstats(); /* showitemstats.c */
extern void showmap(); /* mapstuff.c */
extern void showmoninfo(); /* showmoninfo_and_dark.c */
extern short showpartyinfo(); /* showresults.c */
extern void showresult(); /* showmoninfo_and_dark.c */
extern void showresults(); /* showresults_combat.c */
extern void showspecial(); /* showitems-showspecial.c */
extern void showspellinfo(); /* showspellinfo.c */
extern short showspelllist(); /* showspelllist.c */
extern void showtargets(); /* showtargets.c */
extern short showtargets_10(); /* showtargets_aux.c */
extern short sound(); /* sound.c */
extern void spellanim(); /* spellanim.c */
extern short spelleffect(); /* spelleffect.c */
extern void spellinfoupdate(); /* showspellinfo.c */
extern short spelllist(); /* spelllist.c */
extern short spelltargets(); /* spelltargets.c */
extern short strength(); /* misc_helpers.c */
extern void string(); /* misc_helpers.c */
extern short swap(); /* swap.c */
extern short takegold(); /* takegold.c */
extern short temple(); /* temple.c */
#ifdef DEFINING_TEXTBOX
extern void textbox(); /* textbox-time.c */
#else
extern void textbox(short a, short b, ...); /* textbox-time.c */
#endif
extern short thiefenc(); /* thief_encounter.c */
extern short threed(); /* threed.c */
extern void tickcheck(); /* tickcheck_updatetorch.c */
extern short timeclick(); /* textbox-time.c */
extern short tomissle(); /* tomissle-weap.c */
extern short toweap(); /* tomissle-weap.c */
extern short tween(); /* misc_helpers.c */
extern short twixt(); /* misc_helpers.c */
extern short upbutton(); /* upbutton.c */
extern void updatearrow(); /* updatearrow.c */
extern void updatebooty(); /* updatebooty.c */
extern void updatebootymoney(); /* booty.c */
extern void updatechar(); /* updatechar.c */
extern void updatecharinfo(); /* updatecharinfo.c */
extern void updatecharshort(); /* updatecharshort.c */
extern void updatecompass(); /* MacrocosmMain.c */
extern void updatecontrols(); /* updatecontrols.c */
extern void updatefat(); /* updatefat.c */
extern void updateitems(); /* updateitems.c */
extern void updatelight(); /* updatelight.c */
extern void updatemain(); /* updatemain.c */
extern void updatemoney(); /* updatemoney.c */
extern void updatemonstermenu(); /* menuinit.c */
extern void updatenpcmenu(); /* bodycount.c */
extern void updatepartyselect(); /* updatepartyselect.c */
extern void updatepictbox(); /* updatepictbox.c */
extern void updateport(); /* ploticon.c */
extern void updateprep(); /* misc_helpers.c */
extern void updatespec(); /* updatespec.c */
extern void updatespell(); /* updatespell.c */
extern void updatetorch(); /* tickcheck_updatetorch.c */
extern void updatewalls(); /* threed.c */
extern void viewcharacter(); /* viewcharacter.c */
extern void warn(); /* warn.c */
extern short wear(); /* wear.c */
extern void xy(); /* misc_helpers.c */
extern short yesno(); /* question.c */

/* Cross-segment symbol aliases verified against Realmz 3.3 A5 jump table & CODE reloc JSRs */
#define CtoPstr_s CtoPstr_glue
#define DoMenu HandleMenuChoice
#define GetVersStr getversion
#define PtoCstr_s PtoCstr_glue
#define ScrollProc(step) scrollitems(0L, (step))
#define Showitems openshop
#define UpdateWindow3D UpdateWindow
#define _GetIndString GetIndString_glue
#define _GetVInfo GetVInfo_glue
#define addspells getnumspells
#define buttonchoice204 buttonchoice
#define canuse canuseitem
#define cast spellanim
#define castspell_anim spellanim
#define center centeronwho
#define center_who centeronwho
#define centermap centerfield
#define centerpict_2 centerpict
#define centerstage nexttarget
#define check_067_seg03 checkmoney
#define check_43a twixt
#define check_combat_hook emptyque
#define check_registered checkdemo
#define checkdead() (killparty > charnum)
#define checkmoneypool checkmoney
#define checkparty partyloss
#define checkpref_flag openpref
#define checkpref_path getappname
#define checkscenario_file openscenario
#define checksolid twixt
#define combaterrors combaterror
#define confirm yesno
#define countaoe showtargets_10
#define dispose_handle_idx quiet
#define do_enc_macro(a, b, c, d) newland((a), (b), (c), (d), 0)
#define do_equip swap
#define do_order order
#define doreg checkdemo
#define draw_dungeon updatewalls
#define drawbody1(b) drawbody((b), 0, 0)
#define drawmap UpdateWindow
#define drawstr flashmessage
#define enc1_dialog encounter
#define enc2_dialog encounter2
#define eraseshopname clearshoptext
#define eraseshopstats cleargoldboxes
#define fatalerr scratch2
#define flashmessage5 flashmessage
#define flee_helper combaterror
#define gama_fade fade_gamma
#define getfilename makepath
#define getitemicon lookupicon
#define getitemstr getselection
#define getmovecost getmovecost_515
#define getnumber getword
#define getorder getchoice
#define getup0() getup(0)
#define hide_menubar HideMenuBar
#define highlightbox downbutton
#define iconpicture iconselect
#define in() saveback()
#define in_func saveback
#define init_summon_mon buildmonster
#define inrange twixt
#define inview twixt
#define item_icon_lookup lookupicon
#define items_func items
#define kill_monster_33 destroymonster
#define killchar(x) partyloss(0)
#define loaddark load_dark_mask
#define loadpref_aux getpref
#define loadspell3 loadspell2
#define mainscreeninit openmain
#define monhasatt twixt
#define moveparty_hook selectmusic
#define music_init() ((void)0)
#define music_play() music(-2, 0)
#define music_start() ((void)0)
#define myexit ExitToShell
#define out() restoreback()
#define out_func restoreback
#define pan_before centercursor
#define pickchar getchoice
#define playmusic music
#define pool poolmoney
#define portrait(x) pickportrait(x)
#define post_combatchoice emptyque
#define pre_combatchoice checkcomputer
#define preference preferences
#define prep_spell updateprep
#define question yesno
#define question2 choice2
/* Realmz 7.1.2: File->Quit delegates directly to DoQuitRealmz() */
#define redraw_splash centerpict
#define register_dlg shareware
#define register_scenario registergame
#define regmenu checkscenarios
#define resolvespell_combat resolvespell
#define runencounter newland
#define save_game_prompt() openpref(0)
#define save_prefs_a savepref
#define save_prefs_b openpref
#define savecharacter savechar
#define saveprefs savepref
#define saveshop savelog
#define savevs checksave
#define seeshop shoploop
#define seg17_219 SetViewVariables
#define seg17_220 UpdateWindow
#define seg17_221 Render
#define seg17_222 updatecompass
#define selectscenario openscenario
#define set_sound_vol SetSoundVol_glue
#define setftype setfiletype
#define setupnewgame initscenario
#define share dividemoney
#define shift scatter
#define shop_choice shopchoice
#define shortupdate drawparty
#define show_help orderform
#define show_menubar ShowMenuBar
#define show_shop_name_pos clearshoptext
#define showcondition2 showmoninfo
#define showlogo show_splash
#define showresults2(a, b) showresults((a), (b), 0)
#define stopmusic music
#define stopsound quiet
#define swap_func swap
#define swap_money swap
#define swapmoney swap
#define takedamage reduce
#define textmsg(a, b, c, d) textbox((a), (b), (c), (d), textrect)
#define unequip_check(a, b, c) removeitem((a), (b), (c), 0)
#define upbutton_1 upbutton
#define update_light updatelight
#define update_npcs updatenpcmenu
/* Realmz 7.1.2: updatecanlist() is now a dedicated function in updatecanlist.c */
#define updatechar3 updatefat
#define updatecharshort2 updatecharshort
#define updatenpcs updatenpcmenu
#define updateshop showgold
#define viewchar viewcharacter
#define update_cond1 spelleffect
#define update_cond2 showresults
#define check_52_4 checkstat
#define check_52_5 checksave
#define lookup_mon_weapon toweap
#define strip_done drawparty
#define disarm_update combatupdate2

/* Realmz 5.1.5 new cross-segment prototypes & canonical aliases */
extern short getmovecost_515(); /* item_and_movecost.c */
extern short popup_strlist(); /* item_and_movecost.c */
extern short canuseitem(); /* item_and_movecost.c */
extern short showiteminfo_515(); /* item_and_movecost.c */
extern short clamp_515(); /* pickrace_dialog.c */
extern void equip_start_items_515(); /* pickrace_dialog.c */
extern void pickrace_515(); /* pickrace_dialog.c */
extern short show_scenario_restrictions(); /* scenario_restrictions.c */
extern short install_scenario(); /* scenario_and_race_data.c */
extern short set_caste_exp(); /* scenario_and_race_data.c */
extern short checkreg_game(); /* scenario_and_race_data.c */
extern void DialogSignedNum(); /* scenario_and_race_data.c */
extern short drag_custom_icon(); /* scenario_and_race_data.c */
extern short copy_resource_id(); /* scenario_and_race_data.c */
extern short remove_resource_id(); /* scenario_and_race_data.c */
extern short load_race_caste(); /* scenario_and_race_data.c */
extern short validate_party_chars(); /* scenario_and_race_data.c */
extern short set_char_verify(); /* scenario_and_race_data.c */
extern short check_char_verify(); /* scenario_and_race_data.c */
extern void selectmusic_515(); /* scenario_and_race_data.c */
extern short open_data_races(); /* scenario_and_race_data.c */
extern short open_data_castes(); /* scenario_and_race_data.c */
extern short checklayout_grid(); /* caste_and_age.c */
extern short count_party_item_charges(); /* caste_and_age.c */
extern short view_caste_info(); /* caste_and_age.c */
extern short check_age_group(); /* caste_and_age.c */
extern short show_age_group_dialog(); /* caste_and_age.c */
extern short apply_age_mods(); /* caste_and_age.c */
extern void loaditem_fast(); /* loadland-loadpixmap.c */
extern short loadtileset_515(); /* loadtileset.c */
extern short checkreg_scenario(); /* checkreg_scenario.c */
#define checkreg_515 checkreg_game
#define selectmusic selectmusic_515
#define load_race_caste_515 load_race_caste
#define open_data_races_515 open_data_races
#define loaditem_515 loaditem_fast
#undef getmovecost
#define getmovecost getmovecost_515

/* Realmz 6.1.2 new cross-segment prototypes */
extern short showcondition(); /* showcondition.c */
extern void showque(); /* showque.c */
extern void movie(); /* movie.c */
extern void setfree(); /* setfree.c */
extern void updatescenarioavail(); /* misc.c */
extern short loadcontact(); /* contactinfo.c */
extern void showcontact(); /* contactinfo.c */
extern void showcontactinfo(); /* contactinfo.c */
extern short checkforcharge(); /* checkrange-checkforitem.c */
extern void loaditemnotype(); /* loaditem.c */
extern short checkformismatch(); /* portrait-picklock.c */
extern short usercheck2(); /* misc.c */
extern void editracecaste(); /* editspellnames.c */
extern void viewrestrictions(); /* viewrestrictions */
extern short age(); /* age.c */
extern void showageupdate(); /* age.c */
extern void applyage(); /* age.c */
extern pascal Boolean IsColorGammaAvailable(void); /* gammafade.c */
extern void updatemusic(); /* centerpict.c */
extern void FlushCicnCache(); /* centerpict.c */
extern short load(); /* loadsavedgame.c */
extern short checkforerrors(); /* main.c */
extern long compactheap(); /* main.c */
extern void fadeinout(); /* main.c */
extern short regscen(); /* main.c */
/* Realmz 7.1.2 additions (stack.c, updatecanlist.c, main.c, quitgame.c) */
extern short regscen_pc_custom(); /* main.c */
extern void RedrawAllRealmz(); /* quitgame.c */
extern void DoFreeBeforeQuit(); /* quitgame.c */
extern short DoQuitRealmz(); /* quitgame.c */
extern void pushonstack(); /* stack.c */
extern short pulloffstack(); /* stack.c */
extern void updatecanlist(); /* updatecanlist.c */
extern void aboutrealmz(); /* main.c */
extern void setfree2(); /* setfree.c */
extern OSErr SetIndString();
extern void plus(); /* plus-minus.c */
extern void minus(); /* plus-minus.c */
extern void showrange(); /* showrange.c */
extern short checklayout(); /* checkkeypad.c */
extern short question3(); /* question.c */
extern void fixup_char_read_612(); /* files.c */
extern void fixup_char_write_612(); /* files.c */
/* Realmz 8r1 (8.0.7) new functions (K&R empty-paren declarations for THINK C compatibility) */
extern short quickinfo(); /* quickinfo_and_shop.c */
extern short stringnozero(); /* quickinfo_and_shop.c */
extern short stringnozeronoplus(); /* quickinfo_and_shop.c */
extern short updateshopwings(); /* quickinfo_and_shop.c */
#define Caste chooseclass

extern unsigned char *CtoPstr(void *vp);
extern char *PtoCstr(void *vp);
extern pascal void realmz_GetIndString(StringPtr theString, short strListID, short index);
extern pascal void realmz_NumToString(rmz_s32 theNum, StringPtr theString);
extern pascal void realmz_StringToNum(ConstStr255Param theString, rmz_s32 *theNum);
extern pascal OSErr realmz_GetFInfo(ConstStr255Param fileName, short vRefNum, FInfo *fndrInfo);
extern pascal OSErr realmz_SetFInfo(ConstStr255Param fileName, short vRefNum, const FInfo *fndrInfo);
extern pascal void realmz_SetSoundVol(short level);
extern pascal void realmz_GetSoundVol(short *level);
extern pascal OSErr realmz_HandToHand(Handle *theHndl);
extern pascal OSErr realmz_DIBadMount(Point where, rmz_s32 evtMessage);
extern pascal OSErr realmz_FSOpen(ConstStr255Param fileName, short vRefNum, short *refNum);
extern pascal OSErr realmz_FSClose(short refNum);
extern pascal OSErr realmz_FSRead(short refNum, rmz_s32 *count, void *buffPtr);
extern pascal OSErr realmz_GetVInfo(short drvNum, StringPtr volName, short *vRefNum, rmz_s32 *freeBytes);
extern pascal OSErr realmz_GetVol(StringPtr volName, short *vRefNum);
extern pascal OSErr realmz_SetVol(ConstStr255Param volName, short vRefNum);
extern pascal OSErr realmz_GetEOF(short refNum, rmz_s32 *logEOF);
extern pascal OSErr realmz_SetFPos(short refNum, short posMode, rmz_s32 posOff);
extern pascal OSErr realmz_HGetVol(StringPtr volName, short *vRefNum, rmz_s32 *dirID);
extern pascal rmz_s32 realmz_NGetTrapAddress(short trapNum, short tTyp);
extern pascal Size realmz_GetPtrSize(Ptr p);
extern pascal Size realmz_GetHandleSize(Handle h);
extern pascal OSErr realmz_Gestalt(OSType selector, rmz_s32 *response);
extern short gama_setup(void);
extern void gama_set(GDHandle dev, short pct);
extern short ansi_gama_setup(void);
extern void ansi_gama_dispose(void);
#define GetIndString realmz_GetIndString
#define NumToString realmz_NumToString
#define StringToNum realmz_StringToNum
#define GetFInfo realmz_GetFInfo
#define SetFInfo realmz_SetFInfo
#define SetSoundVol realmz_SetSoundVol
#define GetSoundVol realmz_GetSoundVol
#define HandToHand realmz_HandToHand
#define DIBadMount realmz_DIBadMount
#define FSOpen realmz_FSOpen
#define FSClose realmz_FSClose
#define FSRead realmz_FSRead
#define GetVInfo realmz_GetVInfo
#define GetVol realmz_GetVol
#define SetVol realmz_SetVol
#define GetEOF realmz_GetEOF
#define SetFPos realmz_SetFPos
#define HGetVol realmz_HGetVol
#define NGetTrapAddress realmz_NGetTrapAddress
#define GetPtrSize realmz_GetPtrSize
#define GetHandleSize realmz_GetHandleSize
#define Gestalt realmz_Gestalt
#define FindFolder(v, t, c, fv, fd) FindFolder_glue((short)(v), (OSType)(t), (Boolean)(c), (fv), (fd))

#endif /* REALMZ_PROTOTYPES_H */
