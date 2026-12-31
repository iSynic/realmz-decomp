/*
 * Realmz 3.3 -- Unified cross-segment function prototypes (prototypes.h)
 */

#ifndef REALMZ_PROTOTYPES_H
#define REALMZ_PROTOTYPES_H

#include <math.h>

/* Inline SoundDispatch / ResourceDispatch traps used by PlayerPRO (CODE 16) */
pascal void MIDISignOut(short refNum) = { 0x203C, 0x004C, 0x0004, 0xA800 };
pascal short MIDIWritePacket(short refNum, Ptr packet) = { 0x203C, 0x006C, 0x0004, 0xA800 };
pascal void Exp1to6Trap(Ptr inBuf, Ptr outBuf, unsigned long cnt, Ptr inState, Ptr outState, unsigned long numChannels, unsigned long whichChannel) = { 0x203C, 0x0008, 0x0010, 0xA800 };
pascal void ReadPartialResourceTrap(Handle theResource, long offset, Ptr buffer, long count) = { 0x7001, 0xA822 };
pascal OSErr SndManagerStatusTrap(short theLength, Ptr theStatus) = { 0x203C, 0x0014, 0x0008, 0xA800 };
pascal OSErr SndPlayDoubleBufferTrap(SndChannelPtr sndChan, SndDoubleBufferHeaderPtr theParams) = { 0x203C, 0x0020, 0x0008, 0xA800 };
pascal OSErr SndOpenOutput(long sig, short id, long *ref, void *params) = { 0x203C, 0x001C, 0x0004, 0xA800 };

extern void ASCSoundClear(); /* ASCSoundClear.c */
extern void ASCSoundEnable(); /* ASCSoundEnable.c */
extern void ASCSoundWait(); /* ASCSoundWait.c */
extern void AWACInterrupt(); /* AWACInterrupt.c */
extern void AWACReset(); /* AWACReset.c */
extern short CharacterGen(); /* newcharacter_seg12.c */
extern void CheckPeriod(); /* CheckPeriod.c */
extern void CleanDriver(); /* CleanDriver.c */
extern void ClearSoundVector(); /* ClearSoundVector.c */
extern void CloseMixBuf(); /* CloseMixBuf.c */
extern short CloseSndChannel(); /* CloseSndChannel.c */
extern Ptr ConvertMADToMOD(); /* ConvertMADToMOD.c */
extern short ConvertMODToMAD(); /* ConvertMODToMAD.c */
extern void CopyASCMono(); /* CopyASCMono.c */
extern void CopyASCStereo(); /* CopyASCStereo.c */
extern void Copy_Part_Of_String(); /* orderform.c */
extern unsigned char * CtoPstr_glue(); /* CtoPstr_glue.c */
extern void DialogNum(); /* share-movecost-dialog_seg09.c */
extern void DialogNumLong(); /* share-movecost-dialog_seg09.c */
extern void DialogStr(); /* share-movecost-dialog_seg09.c */
extern void DirectSaveStereo16(); /* DirectSaveStereo16.c */
extern void DirectSaveStereo8(); /* DirectSaveStereo8.c */
extern void Display(); /* Display.c */
extern void DoEffect(); /* DoEffect.c */
extern void DoVolSlide(); /* DoVolSlide.c */
extern OSErr FSClose_glue(); /* FSClose_glue.c */
extern OSErr FSOpen_glue(); /* FSOpen_glue.c */
extern OSErr FSRead_glue(); /* FSRead_glue.c */
extern OSErr FindFolder_glue(); /* FindFolder_glue.c */
extern short FindNoteFromPeriod(); /* FindNoteFromPeriod.c */
extern void GWorldInit(); /* GWorldInit_seg14_2.c */
extern void Gender(); /* getword-gender.c */
extern OSErr Gestalt_glue(); /* Gestalt_glue.c */
extern short GetDialogNum(); /* misc_seg11.c */
extern OSErr GetEOF_glue(); /* GetEOF_glue.c */
extern OSErr GetFInfo_glue(); /* GetFInfo_glue.c */
extern void GetIndString_glue(); /* GetIndString_glue.c */
extern long * GetMADCommand(); /* GetMADCommand.c */
extern Size GetPtrSize_glue(); /* GetPtrSize_glue.c */
extern short GetSoundHeaderLen(); /* GetSoundHeaderLen.c */
extern void GetSoundVol_glue(); /* GetSoundVol_glue.c */
extern OSErr GetVInfo_glue(); /* GetVInfo_glue.c */
extern OSErr GetVol_glue(); /* GetVol_glue.c */
extern OSErr HandToHand_glue(); /* HandToHand_glue.c */
extern void HandleEvent(); /* centercursor.c */
extern short HandleMenuChoice(); /* handlemenuchoice.c */
extern void HideMenuBar(); /* showlogo.c */
extern short InitFreqTable(); /* InitFreqTable.c */
extern void InitMixBuf(); /* InitMixBuf.c */
extern void InitVBLTask(); /* InitVBLTask.c */
extern short InitVBLTask0(); /* InitVBLTask0.c */
extern short InitVolTable(); /* InitVolTable.c */
extern void InstallVBLTask(); /* InstallVBLTask.c */
extern void Interpolate16Stereo(); /* Interpolate16Stereo.c */
extern void Interpolate8Mono(); /* Interpolate8Mono.c */
extern void Interpolate8Stereo(); /* Interpolate8Stereo.c */
extern void KillFreqTable(); /* KillFreqTable.c */
extern void KillVBLTask(); /* KillVBLTask.c */
extern void KillVolTable(); /* KillVolTable.c */
extern void LoadMODFile(); /* LoadMODFile.c */
extern short LoadPeriodTable(); /* LoadPeriodTable.c */
extern Ptr MACEExpand(); /* MACEExpand.c */
extern short MADAttachDriver(); /* MADAttachDriver.c */
extern void MADChangeTracks(); /* MADChangeTracks.c */
extern Boolean MADDirectSave(); /* MADDirectSave.c */
extern short MADDisposeDriver(); /* playerpro_seg16.c */
extern short MADDisposeMusic(); /* playerpro_seg16.c */
extern long MADIdentity(); /* MADIdentity.c */
extern short MADLoadMusic(); /* MADIdentity.c */
extern short MADLoadMusicFile(); /* playerpro_seg16.c */
extern short MADLoadMusicPtr(); /* playerpro_seg16.c */
extern short MADLoadMusicRsrc(); /* playerpro_seg16.c */
extern short MADPlaySoundData(); /* MADPlaySoundData.c */
extern void MADReadNote(); /* MADPlaySoundData.c */
extern short MADReset(); /* playerpro_seg16.c */
extern short MADStartDriver(); /* playerpro_seg16.c */
extern short MADStopDriver(); /* playerpro_seg16.c */
extern short MADStubZero(); /* MADStubZero.c */
extern void MIDINoteOff(); /* MIDINoteOff.c */
extern void MIDINoteOn(); /* MIDINoteOn.c */
extern void MainLoop(); /* centercursor.c */
extern void MenuInit(); /* menuinit.c */
extern pascal void MyDoubleBackProc(SndChannelPtr ch, SndDoubleBufferPtr buf); /* MyDoubleBackProc.c */
extern long NGetTrapAddress_glue(); /* NGetTrapAddress_glue.c */
extern short Name(); /* name.c */
extern void NoteTickUpdate(); /* NoteTickUpdate.c */
extern void NumToString_glue(); /* NumToString_glue.c */
extern short OpenSndChannel(); /* OpenSndChannel.c */
extern OSErr PBControl_glue(); /* PBControl_glue.c */
extern OSErr PBStatus_glue(); /* PBStatus_glue.c */
extern char * PtoCstr_glue(); /* PtoCstr_glue.c */
extern short RInitMusic(); /* playerpro.c */
extern short Rand(); /* share-movecost-dialog_seg09.c */
extern void RemoveVBLDummy(); /* RemoveVBLDummy.c */
extern void Render(); /* GWorldInit_seg14.c */
extern void RestartDoubleBuffer(); /* RestartDoubleBuffer.c */
extern void SampleInt16(); /* SampleInt16.c */
extern void SampleInt16Multi(); /* SampleInt16Multi.c */
extern void SampleInt16Multi_16(); /* SampleInt16Multi_16.c */
extern void SampleInt16Multi_8(); /* SampleInt16Multi_8.c */
extern void SampleInt16Stereo16(); /* SampleInt16Stereo16.c */
extern void SampleInt16Stereo8(); /* SampleInt16Stereo8.c */
extern void SampleInt16_16(); /* SampleInt16_16.c */
extern void SampleInt16_8(); /* SampleInt16_8.c */
extern void SampleInt8(); /* SampleInt8.c */
extern void SampleInt8Multi(); /* SampleInt8Multi.c */
extern void SampleInt8Multi_16(); /* SampleInt8Multi_16.c */
extern void SampleInt8Multi_8(); /* SampleInt8Multi_8.c */
extern void SampleInt8Stereo16(); /* SampleInt8Stereo16.c */
extern void SampleInt8Stereo8(); /* SampleInt8Stereo8.c */
extern void SampleInt8_16(); /* SampleInt8_16.c */
extern void SampleInt8_8(); /* SampleInt8_8.c */
extern void SampleStereo16(); /* SampleStereo16.c */
extern void SampleStereo8(); /* SampleStereo8.c */
extern void Sampler16Mono(); /* Sampler16Mono.c */
extern void Sampler16Multi(); /* Sampler16Multi.c */
extern void Sampler16Stereo(); /* Sampler16Stereo.c */
extern void Sampler8Mono(); /* Sampler8Mono.c */
extern void Sampler8Multi(); /* Sampler8Multi.c */
extern void Sampler8Stereo(); /* Sampler8Stereo.c */
extern OSErr SetFInfo_glue(); /* SetFInfo_glue.c */
extern OSErr SetFPos_glue(); /* SetFPos_glue.c */
extern void SetSoundVector(); /* SetSoundVector.c */
extern void SetSoundVol_glue(); /* SetSoundVol_glue.c */
extern void SetUpEffect(); /* SetUpEffect.c */
extern void SetViewVariables(); /* MacrocosmMain_seg14.c */
extern OSErr SetVol_glue(); /* SetVol_glue.c */
extern void ShowMenuBar(); /* showlogo.c */
extern void ShowStats(); /* showstats.c */
extern short Spellselect(); /* spellselect.c */
extern short StartDoubleBuffer(); /* StartDoubleBuffer.c */
extern void StopDoubleBuffer(); /* StopDoubleBuffer.c */
extern void StringToNum_glue(); /* StringToNum_glue.c */
extern void TestMODFormat(); /* TestMODFormat.c */
extern void ToolBoxInit(); /* centercursor.c */
extern void UpdateWindow(); /* MacrocosmMain.c */
extern void VBLSoundProc(); /* VBLSoundProc.c */
extern short actionpicker(); /* actionpicker.c */
extern void addcharlist(); /* addcharlist.c */
extern short allocbuffers(); /* GWorldInit_seg12.c */
extern short attack(); /* attack_seg02.c */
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
extern short checkdelay(); /* combatinfo-combatchoice_seg04.c */
extern short checkdemo(); /* warn_seg09.c */
extern short checkforenemy(); /* checkforenemy.c */
extern short checkforitem(); /* checkrange-checkforitem.c */
extern short checkforsecret(); /* checkforsecret.c */
extern short checkfortype(); /* checkfortype.c */
extern char checkkeypad(); /* checkkeypad.c */
extern short checkmoney(); /* checkmoneypool.c */
extern void checkpirate(); /* checkpirate.c */
extern void checkpiratename(); /* checkpiratename.c */
extern Boolean checkrange(); /* checkrange-checkforitem.c */
extern short checksave(); /* files_seg11.c */
extern short checkscenarios(); /* checkscenarios.c */
extern void checkserial(); /* checkserial.c */
extern short checkstat(); /* checkstat.c */
extern short choice2(); /* question.c */
extern void chooseclass(); /* class.c */
extern void cleargoldboxes(); /* cleargoldboxes.c */
extern void clearshoptext(); /* clearshoptext.c */
extern void cleartarget(); /* misc_seg11.c */
extern short collide(); /* collide.c */
extern void combat(); /* combat.c */
extern void combatchoice(); /* combatinfo-combatchoice.c */
extern void combaterror(); /* combaterrors.c */
extern void combatinfo(); /* combatinfo-combatchoice_seg04.c */
extern void combatmap(); /* combatmap.c */
extern short combatsetup(); /* combatsetup.c */
extern void combatupdate(); /* combatupdate-2.c */
extern void combatupdate2(); /* combatupdate-2.c */
extern void compactitems(); /* compactitems.c */
extern short createpref(); /* pref_seg14.c */
extern void delay(); /* delay.c */
extern void delay_seg16(); /* delay_seg16.c */
extern void deletechar(); /* addcharlist.c */
extern void destroymonster(); /* destroymonster.c */
extern short direction(); /* save-direction-order.c */
extern void dividemoney(); /* save-direction-order_seg09.c */
extern void convertchars(); /* charconvert_412.c */
extern short editracenames(); /* charconvert_412.c */
extern short editspellnames(); /* charconvert_412.c */
extern void downbutton(); /* misc_seg10.c */
extern void drawbody(); /* drawbody.c */
extern short drawline(); /* GWorldInit.c */
extern void drawparty(); /* drawparty.c */
extern void drawquickslot(); /* drawquickslot.c */
extern void drawspellfields(); /* showitems-showspecial.c */
#ifdef REALMZ_UNIFIED_BUILD
extern void drawspell(); /* showspellinfo.c */
extern void ploticon2(); /* ploticon.c */
#endif
extern void dropitem(); /* dropitem.c */
extern void emptyque(); /* emptyque.c */
extern short encounter(); /* encounters_seg16.c */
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
extern void getcharrange(); /* misc_seg11.c */
extern short getchoice(); /* getchoice.c */
extern void getexp(); /* misc_seg11.c */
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
extern void itemcost(); /* items_seg07.c */
extern void showiteminfo(); /* items_seg09.c */
extern short items(); /* items.c */
extern void killbody(); /* killbody.c */
extern short levelup(); /* levelup.c */
extern void loaddoor(); /* flashrange-loaddoor.c */
extern void loaddoor2(); /* flashrange-loaddoor.c */
extern void loadextracode(); /* misc_seg11.c */
extern void loaditem(); /* loaditem.c */
extern void loadland(); /* loadland-loadpixmap.c */
extern void loadlog(); /* loadsavedgame.c */
extern short loadpixmap(); /* loadland-loadpixmap.c */
extern short loadsavedgame(); /* loadsavedgame_seg06.c */
extern void loadspell(); /* loadspell.c */
extern void loadspell2(); /* loadspell.c */
extern short lookupicon(); /* lookupicon.c */
extern void mainloop2(); /* openmain.c */
extern void makepath(); /* makepath.c */
extern void makescroll(); /* makescroll.c */
extern void memout(); /* misc_seg12.c */
extern void missileset(); /* tomissle-weap.c */
extern short modify(); /* modify-cancast.c */
extern short monsterupdate(); /* bodycount.c */
extern void movecalc(); /* misc_seg11.c */
extern short moveicon(); /* moveicon.c */
extern short movemonster(); /* movemonster.c */
extern void moveparty(); /* moveparty.c */
extern void music(); /* music.c */
extern void newcharacter(); /* newcharacter.c */
extern short newland(); /* newland.c */
extern short nexttarget(); /* centerpict.c */
extern void number(); /* number.c */
extern void openmain(); /* openmain.c */
extern short openpref(); /* pref_seg14.c */
extern short openscenario(); /* openscenario.c */
extern short openshop(); /* saveshop.c */
extern short order(); /* save-direction-order.c */
extern void orderform(); /* orderform.c */
extern short partyloss(); /* partyloss.c */
extern void partyselect(); /* partyselect_seg08.c */
extern short pickclass(); /* class_seg08.c */
extern short picklock(); /* portrait-picklock.c */
extern void pickportrait(); /* portrait-picklock.c */
extern void pickrace(); /* race.c */
extern void pict(); /* misc_seg11.c */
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
extern short randrange(); /* misc_seg11.c */
extern void realmz_main(); /* centercursor.c */
extern void reduce(); /* reduce.c */
extern short registergame(); /* registergame.c */
extern short removeitem(); /* removeitem.c */
extern short resist(); /* resist.c */
extern short resolvespell(); /* resolvespell.c */
extern short restoreback(); /* GWorldInit_seg11.c */
extern void save_0b38(); /* save-direction-order.c */
extern short saveback(); /* GWorldInit_seg11.c */
extern void savechar(); /* files.c */
extern void savedoor2(); /* flashrange-loaddoor.c */
extern void savegame(); /* save-direction-order.c */
extern short saveland(); /* save-direction-order.c */
extern void savelog(); /* loadsavedgame.c */
extern void savepref(); /* pref.c */
extern void scatter(); /* share-movecost-dialog_seg09.c */
extern void scratch(); /* misc_seg11.c */
extern void scratch2(); /* misc_seg11.c */
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode); /* main_seg11.c */
extern void scrolltext(); /* scrolltext.c */
extern short seg09_15ae(); /* share-movecost-dialog_seg09.c */
extern void seg09_2396(); /* showresults_seg09.c */
extern void selectmusic(); /* selectmusic.c */
extern short selectportrait(); /* partyselect_seg12.c */
extern void setfilekind(); /* files.c */
extern void setfiletype(); /* files.c */
extern void setspellsmenu(); /* mapstuff.c */
extern void shareware(); /* share-movecost-dialog.c */
extern short shopchoice(); /* main.c */
extern short shoploop(); /* shoploop.c */
extern void show_splash(); /* show_splash.c */
extern void showcharge2(); /* showcharge.c */
extern void showgold(); /* showgold.c */
extern void showitemstats(); /* showitems-showspecial_seg12.c */
extern void showmap(); /* mapstuff.c */
extern void showmoninfo(); /* showresults_seg09.c */
extern short showpartyinfo(); /* showresults.c */
extern void showresult(); /* showresults_seg09.c */
extern void showresults(); /* showresults_seg10.c */
extern void showspecial(); /* showitems-showspecial.c */
extern void showspellinfo(); /* showspellinfo.c */
extern short showspelllist(); /* showspelllist.c */
extern void showtargets(); /* showtargets.c */
extern short showtargets_10(); /* showtargets_seg10.c */
extern short sound(); /* sound.c */
extern void spellanim(); /* spellanim.c */
extern short spelleffect(); /* spelleffect.c */
extern void spellinfoupdate(); /* showspellinfo.c */
extern short spelllist(); /* spelllist.c */
extern short spelltargets(); /* spelltargets.c */
extern short strength(); /* misc_seg11.c */
extern void string(); /* misc_seg11.c */
extern short swap(); /* swap.c */
extern short takegold(); /* takegold.c */
extern short temple(); /* temple.c */
#ifdef DEFINING_TEXTBOX
extern void textbox(); /* textbox-time.c */
#else
extern void textbox(short a, short b, ...); /* textbox-time.c */
#endif
extern short thiefenc(); /* encounters_seg16.c */
extern short threed(); /* threed.c */
extern void tickcheck(); /* tickcheck.c-updatetorch_seg10.c */
extern short timeclick(); /* textbox-time.c */
extern short tomissle(); /* tomissle-weap.c */
extern short toweap(); /* tomissle-weap.c */
extern short tween(); /* misc_seg11.c */
extern short twixt(); /* misc_seg11.c */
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
extern void updatemain(); /* main_seg12.c */
extern void updatemoney(); /* updatemoney.c */
extern void updatemonstermenu(); /* menuinit.c */
extern void updatenpcmenu(); /* bodycount.c */
extern void updatepartyselect(); /* partyselect_seg11.c */
extern void updatepictbox(); /* updatepictbox.c */
extern void updateport(); /* ploticon.c */
extern void updateprep(); /* misc_seg11.c */
extern void updatespec(); /* updatespec.c */
extern void updatespell(); /* updatespell.c */
extern void updatetorch(); /* tickcheck.c-updatetorch_seg10.c */
extern void updatewalls(); /* threed.c */
extern void viewcharacter(); /* viewcharacter.c */
extern void warn(); /* warn.c */
extern short wear(); /* wear.c */
extern void xy(); /* misc_seg11.c */
extern short yesno(); /* question.c */

/* Cross-segment symbol aliases verified against Realmz 3.3 A5 jump table & CODE reloc JSRs */
#define CheckSoundManager LoadPeriodTable
#define CreateNoteTable(a, b) InitFreqTable((long)(a), (long)(b))
#define CreateVolumeTable(a, b, c) InitVolTable((long)(a), (long)(b), (Boolean)(c))
#define CtoPstr_s CtoPstr_glue
#define DoMenu HandleMenuChoice
#define GetVersStr getversion
#define InitCase8 InitVBLTask
#define InitDirectSound OpenSndChannel
#define InstallDBRoutine InitVBLTask
#define MADClearChannels CleanDriver
#define MADConvertMOD ConvertMODToMAD
#define MADDoEffect SetUpEffect
#define MADDoTickEffect DoEffect
#define MADInitDriver(a, b) RInitMusic((a), (b), 0)
#define MADLoadMADF MADLoadMusicFile
#define MADLoadSpec MADAttachDriver
#define MADSetPeriod CheckPeriod
#define MADSetTracks MADChangeTracks
#define MADStart MADStartDriver
#define MADStop MADStopDriver
#define PtoCstr_s PtoCstr_glue
#define Sampler16StereoInterp DirectSaveStereo16
#define Sampler8StereoInterp DirectSaveStereo8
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
#ifndef REALMZ_UNIFIED_BUILD
#define drawspell drawspellfields
#endif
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
#define getmovecost seg09_15ae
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
#define loaddark seg09_2396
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
#define pickchar partyselect
#define playmusic music
#ifndef REALMZ_UNIFIED_BUILD
#define ploticon2 ploticon
#endif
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
#define saveshop openshop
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
#define stop_music MADStopDriver
#define stopmusic music
#define stopsound quiet
#define swap_func swap
#define swap_money dividemoney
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
#define strip_done updatechar
#define disarm_update combatupdate2
#define MADDriverInitMode MADStubZero

/* Realmz 5.1.5 new cross-segment prototypes & canonical aliases */
extern short getmovecost_515(); /* new_515_seg09.c */
extern short popup_strlist(); /* new_515_seg09.c */
extern short canuseitem(); /* new_515_seg09.c */
extern short showiteminfo_515(); /* new_515_seg09.c */
extern short clamp_515(); /* new_515_seg08.c */
extern void equip_start_items_515(); /* new_515_seg08.c */
extern void pickrace_515(); /* new_515_seg08.c */
extern short NEW_515_seg08_36C6(); /* code08_b_segment.c */
extern short NEW_515_seg02_0C4E(); /* new_515_seg02.c */
extern short NEW_515_seg02_1348(); /* new_515_seg02.c */
extern short NEW_515_seg02_3256(); /* new_515_seg02.c */
extern void NEW_515_seg02_329C(); /* new_515_seg02.c */
extern short NEW_515_seg02_3320(); /* new_515_seg02.c */
extern short NEW_515_seg02_3472(); /* new_515_seg02.c */
extern short NEW_515_seg02_3502(); /* new_515_seg02.c */
extern short NEW_515_seg02_355C(); /* new_515_seg02.c */
extern short NEW_515_seg02_35F4(); /* new_515_seg02.c */
extern short NEW_515_seg02_373A(); /* new_515_seg02.c */
extern short NEW_515_seg02_388C(); /* new_515_seg02.c */
extern void NEW_515_seg02_3F00(); /* new_515_seg02.c */
extern short NEW_515_seg02_4D1A(); /* new_515_seg02.c */
extern short NEW_515_seg02_4D58(); /* new_515_seg02.c */
extern short NEW_515_seg03_2748(); /* new_515_seg03.c */
extern short NEW_515_seg03_3472(); /* new_515_seg03.c */
extern short NEW_515_seg03_4598(); /* new_515_seg03.c */
extern short NEW_515_seg03_4FC4(); /* new_515_seg03.c */
extern short NEW_515_seg03_506C(); /* new_515_seg03.c */
extern short NEW_515_seg03_535A(); /* new_515_seg03.c */
extern void NEW_515_seg06_6478(); /* loadland-loadpixmap.c */
extern short loadtileset_515(); /* new_515_seg06.c */
extern short NEW_515_seg14_28A6(); /* new_515_seg14.c */
#define checkreg_515 NEW_515_seg02_3256
#define selectmusic NEW_515_seg02_3F00
#define DialogSignedNum NEW_515_seg02_329C
#define load_race_caste_515 NEW_515_seg02_355C
#define open_data_races_515 NEW_515_seg02_4D1A
#define loaditem_515 NEW_515_seg06_6478
#define NEW_515_seg05_2710 getnumspells
#define NEW_515_seg08_0A96 clamp_515
#define NEW_515_seg08_0ABC equip_start_items_515
#define NEW_515_seg08_3F56 plotportrait
#define NEW_515_seg08_5A9E pickrace_515
#define NEW_515_seg09_566C getmovecost_515
#define NEW_515_seg09_5E56 popup_strlist
#define NEW_515_seg09_6950 canuseitem
#define NEW_515_seg09_6B16 showiteminfo_515
#undef getmovecost
#define getmovecost getmovecost_515
#define NEW_515_seg06_6798 loadtileset_515
#define NEW_515_seg11_3E34 viewcharacter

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
extern short load(); /* loadsavedgame.c */
extern short checkforerrors(); /* main.c */
extern long compactheap(); /* main.c */
extern void fadeinout(); /* main.c */
extern short regscen(); /* main.c */
/* Realmz 7.1.2 additions (MyrRealmz.c, stack.c, updatecanlist.c, main.c, quitgame.c) */
extern void MyrInitCheckMemory(); /* main.c */
extern void MyrCheckMemory(); /* main.c */
extern short regscen_pc_custom(); /* main.c */
extern void RedrawAllRealmz(); /* quitgame.c */
extern void DoFreeBeforeQuit(); /* quitgame.c */
extern short DoQuitRealmz(); /* quitgame.c */
extern void MyrCopyScreen(); /* MyrRealmz.c */
extern void MyrCopyMask(); /* MyrRealmz.c */
extern void MyrCopyIconMask(); /* MyrRealmz.c */
extern void MyrPreserveScreen(); /* MyrRealmz.c */
extern void MyrRestoreScreen(); /* MyrRealmz.c */
extern void MyrScreenToScreen(); /* MyrRealmz.c */
extern void MyrStrPtoC(); /* MyrRealmz.c */
extern void MyrStrCtoP(); /* MyrRealmz.c */
extern void MyrParamText(); /* MyrRealmz.c */
extern void MyrAppendMenu(); /* MyrRealmz.c */
extern FILE *MyrFopen(); /* MyrRealmz.c */
extern short MyrOpenResFile(); /* MyrRealmz.c */
extern short MyrRemove(); /* MyrRealmz.c */
extern void MyrDrawCString(); /* MyrRealmz.c */
extern void MyrPascalDiStr(); /* MyrRealmz.c */
extern void MyrCDiStr(); /* MyrRealmz.c */
extern void MyrNumToString(); /* MyrRealmz.c */
extern void MyrDump(); /* MyrRealmz.c */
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
extern short quickinfo(); /* new_8r1.c */
extern short stringnozero(); /* new_8r1.c */
extern short stringnozeronoplus(); /* new_8r1.c */
extern short updateshopwings(); /* new_8r1.c */
#define Caste chooseclass

#ifdef REALMZ_UNIFIED_BUILD
extern unsigned char *CtoPstr(void *vp);
extern char *PtoCstr(void *vp);
extern pascal void realmz_GetIndString(StringPtr theString, short strListID, short index);
extern pascal void realmz_NumToString(long theNum, StringPtr theString);
extern pascal void realmz_StringToNum(ConstStr255Param theString, long *theNum);
extern pascal OSErr realmz_GetFInfo(ConstStr255Param fileName, short vRefNum, FInfo *fndrInfo);
extern pascal OSErr realmz_SetFInfo(ConstStr255Param fileName, short vRefNum, const FInfo *fndrInfo);
extern pascal void realmz_SetSoundVol(short level);
extern pascal void realmz_GetSoundVol(short *level);
extern pascal OSErr realmz_HandToHand(Handle *theHndl);
extern pascal OSErr realmz_DIBadMount(Point where, long evtMessage);
extern pascal OSErr realmz_FSOpen(ConstStr255Param fileName, short vRefNum, short *refNum);
extern pascal OSErr realmz_FSClose(short refNum);
extern pascal OSErr realmz_FSRead(short refNum, long *count, void *buffPtr);
extern pascal OSErr realmz_GetVInfo(short drvNum, StringPtr volName, short *vRefNum, long *freeBytes);
extern pascal OSErr realmz_GetVol(StringPtr volName, short *vRefNum);
extern pascal OSErr realmz_SetVol(ConstStr255Param volName, short vRefNum);
extern pascal OSErr realmz_GetEOF(short refNum, long *logEOF);
extern pascal OSErr realmz_SetFPos(short refNum, short posMode, long posOff);
extern pascal OSErr realmz_HGetVol(StringPtr volName, short *vRefNum, long *dirID);
extern pascal long realmz_NGetTrapAddress(short trapNum, short tTyp);
extern pascal Size realmz_GetPtrSize(Ptr p);
extern pascal Size realmz_GetHandleSize(Handle h);
extern pascal OSErr realmz_Gestalt(OSType selector, long *response);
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
#endif

#endif /* REALMZ_PROTOTYPES_H */
