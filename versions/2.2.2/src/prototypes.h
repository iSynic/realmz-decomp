/*
 * Realmz 2.0.4 -- Unified cross-segment function prototypes (prototypes.h)
 */

#ifndef REALMZ_PROTOTYPES_H
#define REALMZ_PROTOTYPES_H

#include <math.h>

extern void CalcFadeStep(short steps, FadeSteps *fs); /* fade.c */
extern void CleanupFade(); /* fade.c */
extern unsigned char * CtoPstr(); /* mactraps_glue.c */
extern void DialogNum(register short item, register short val); /* share-movecost-dialog_seg09.c */
extern void DialogNumLong(register short item, register long val); /* share-movecost-dialog_seg09.c */
extern void DialogStr(); /* share-movecost-dialog_seg09.c */
extern void Display(short mode); /* Display.c */
extern void FadeBlack(); /* fade.c */
extern void FadeIn(short steps, FadeSteps fs); /* fade.c */
extern void FadeOut(short steps, FadeSteps fs); /* fade.c */
extern void FadeScreen(short steps, short mode); /* fade.c */
extern void GWorldInit(); /* GWorldInit_seg17_2.c */
extern void Gender(); /* getword-gender.c */
extern short GetDialogNum(short number); /* misc.c */
extern pascal OSErr GetFInfo(); /* mactraps_glue.c */
extern pascal void GetIndString(); /* mactraps_glue.c */
extern pascal OSErr HandToHand(); /* mactraps_glue.c */
extern void HandleEvent(); /* ToolBoxInit.c */
extern short HandleMenuChoice(); /* handlemenuchoice.c */
extern void MainLoop(); /* ToolBoxInit.c */
extern void MenuInit(); /* menuinit.c */
extern short Name(short mode); /* name.c */
extern pascal void NumToString(); /* mactraps_glue.c */
extern char * PtoCstr(); /* mactraps_glue.c */
extern short Rand(register short range); /* share-movecost-dialog_seg09.c */
extern void Render(); /* GWorldInit_seg17.c */
extern pascal OSErr SetFInfo(); /* mactraps_glue.c */
extern pascal void SetSoundVol(); /* mactraps_glue.c */
extern void SetViewVariables(); /* MacrocosmMain_seg17.c */
extern void SetupFade(GDHandle dev); /* fade.c */
extern void ShowStats(); /* showstats.c */
extern short Spellselect(); /* spellselect.c */
extern pascal void StringToNum(); /* mactraps_glue.c */
extern void ToolBoxInit(); /* ToolBoxInit.c */
extern void UpdateWindow(short titleonly); /* MacrocosmMain.c */
extern short actionpicker(); /* actionpicker.c */
extern void addcharlist(); /* addcharlist.c */
extern short allocbuffers(); /* GWorldInit.c */
extern void animatespell(); /* centerpict.c */
extern short attack(short chare, short mon); /* attack.c */
extern short attack2(); /* attack.c */
extern void beast(short who, short mode); /* beast.c */
extern void bodyfield(short mon); /* bodyfield.c */
extern void bodyground(); /* bodyground.c */
extern void booty(); /* booty.c */
extern short buttonchoice(short skipin); /* buttonchoice.c */
extern void calcw(short who); /* misc_seg07.c */
extern short cancast(); /* modify-cancast.c */
extern short cansee(); /* cansee.c */
extern short castspell(); /* castspell.c */
extern void centerfield(); /* centerfield.c */
extern void centeronwho(); /* centeronwho.c */
extern void centerpict(); /* centerpict_seg03.c */
extern void change(); /* change.c */
extern short checkdelay(); /* combatinfo-combatchoice_seg04.c */
extern short checkdemo(); /* warn_seg09.c */
extern short checkforenemy(); /* checkforenemy.c */
extern short checkforitem(); /* checkrange-checkforitem.c */
extern short checkforsecret(); /* checkforsecret.c */
extern short checkfortype(); /* checkfortype.c */
extern void checkkeypad(); /* checkkeypad.c */
extern void checkmoney(); /* checkmoneypool.c */
extern Boolean checkrange(); /* checkrange-checkforitem.c */
extern short checksave(); /* files_seg12.c */
extern short checkstat(short stat, short who); /* checkstat.c */
extern short choice2(short id1, short id2); /* question.c */
extern void chooseclass(); /* class.c */
extern void cleartarget(); /* misc.c */
extern void collide(); /* collide.c */
extern void combat(short suprise, short mode); /* combat.c */
extern void combatchoice(); /* combatinfo-combatchoice.c */
extern void combaterror(); /* combaterrors.c */
extern void combatinfo(short tempold); /* combatinfo-combatchoice_seg04.c */
extern void combatmap(); /* combatmap.c */
extern short combatsetup(); /* combatsetup.c */
extern void combatupdate(short body); /* combatupdate-2.c */
extern void combatupdate2(); /* combatupdate-2.c */
extern void compactitems(); /* compactitems.c */
extern void delay(short timedelay); /* delay.c */
extern void deletechar(); /* addcharlist.c */
extern short direction(); /* save-direction-order.c */
extern void dividemoney(); /* save-direction-order_seg09.c */
extern void downbutton(); /* downbutton.c */
extern void drawbody(); /* drawbody.c */
extern void drawline(); /* GWorldInit_seg12.c */
extern void drawparty(); /* main_seg12.c */
extern void drawspellfields(); /* showitems-showspecial.c */
extern void dropitem(); /* dropitem.c */
extern short encounter(short id, short mode); /* encounters.c */
extern short encounter2(); /* encounters.c */
extern void fastplot(); /* fastplot.c */
extern void fastplotmap(short id, Rect destrect); /* mapstuff.c */
extern short fileprep(short mode); /* fileprep.c */
extern void finddxdy(); /* tomissle-weap.c */
extern void flashmessage(); /* flashmessage.c */
extern void flashrange(); /* flashrange-loaddoor.c */
extern void getbattleorder(short suprise); /* getbattleorder.c */
extern void getcharrange(); /* misc.c */
extern short getchoice(short number, short in_items, short candead); /* getchoice.c */
extern void getexp(); /* misc.c */
extern void getnumspells(short caste, short level); /* getnumspells.c */
extern short getrange(); /* getrange.c */
extern short getscroll(); /* getscroll.c */
extern short getselection(short tid); /* getselection.c */
extern void getup(); /* getup.c */
extern void getversion(); /* GetVersStr.c */
extern void getword(); /* getword-gender.c */
extern void heal(); /* heal.c */
extern void iconselect(); /* partyselect.c */
extern void in(); /* globals_1.c -> saveback */
extern void initbuffers(); /* GWorldInit_seg12.c */
extern void initscenario(); /* setupnewgame.c */
extern short inwindow(); /* inwindow.c */
extern void itemcost(short mode); /* items_seg07.c */
extern void iteminfo(short id, short ident, short charge, short flag); /* items_seg06.c */
extern short items(); /* items.c */
extern void killbody(short mon); /* killbody.c */
extern short levelup(); /* levelup.c */
extern void loaddoor(); /* flashrange-loaddoor.c */
extern void loaddoor2(); /* flashrange-loaddoor.c */
extern void loadextracode(short id); /* misc.c */
extern void loaditem(short id); /* loaditem.c */
extern void loadland(); /* loadland-loadpixmap.c */
extern void loadlog(short id); /* loadsavedgame.c */
extern void loadpixmap(); /* loadland-loadpixmap.c */
extern short loadsavedgame(); /* loadsavedgame_seg06.c */
extern void loadspell(); /* loadspell.c */
extern void loadspell2(short id); /* loadspell.c */
extern void mainloop2(); /* openmain.c */
extern void makepath(); /* makepath.c */
extern void makescroll(); /* makescroll.c */
extern void memout(); /* misc_seg12.c */
extern void missileset(); /* tomissle-weap.c */
extern void modify(short mode); /* modify-cancast.c */
extern void movecalc(); /* misc.c */
extern void moveicon(); /* moveicon.c */
extern short movemonster(); /* movemonster.c */
extern void moveparty(); /* moveparty.c */
extern void newcharacter(); /* newcharacter_seg12.c */
extern short newland(long px, long py, short mode, short flag); /* newland.c */
extern void nexttarget(); /* centerpict_seg03.c */
extern void number(); /* number.c */
extern void openmain(short mode); /* openmain.c */
extern short openscenario(); /* openscenario.c */
extern void openshop(); /* saveshop.c */
extern void order(); /* save-direction-order.c */
extern void out(); /* globals_1.c -> restoreback */
extern void partyloss(short mode); /* partyloss.c */
extern void partyselect(); /* partyselect_seg08.c */
extern void pickclass(); /* class_seg08.c */
extern short picklock(short who, short type); /* portrait-picklock.c */
extern void pickportrait(); /* portrait-picklock.c */
extern void pickrace(); /* race.c */
extern void pict(short id, Rect frame); /* misc.c */
extern void placemonster(); /* placemonster.c */
extern void ploticon(); /* ploticon.c */
extern void ploticon3(short id, Rect r); /* ploticon.c */
extern void plotitem(short id, short showcurse); /* ploticon.c */
extern void plotportrait(); /* ploticon.c */
extern void plotwall(short id); /* threed.c */
extern void poolmoney(); /* pool.c */
extern void portrait(); /* globals_1.c -> pickportrait */
extern void preferences(); /* preferences.c */
extern void quiet(short id); /* quiet.c */
extern void quitgame(); /* quitgame.c */
extern short randrange(short low, short high); /* misc.c */
extern void realmz_main(); /* ToolBoxInit.c */
extern void reduce(); /* reduce.c */
extern short removeitem(); /* removeitem.c */
extern short resist(); /* resist.c */
extern short resolvespell(); /* resolvespell.c */
extern void restoreback(); /* saveback.c */
extern void rollstats(); /* newcharacter.c */
extern void save_0b38(short id, short mode); /* save-direction-order.c */
extern void saveback(); /* saveback.c */
extern void savechar(); /* files.c */
extern void savedoor2(short id); /* flashrange-loaddoor.c */
extern void savegame(short mode); /* save-direction-order.c */
extern void saveland(long num); /* save-direction-order.c */
extern void savelog(); /* loadsavedgame.c */
extern void scatter(); /* share-movecost-dialog_seg09.c */
extern void scratch(); /* scratch.c */
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode); /* main_seg07.c */
extern short seg09_15ae(short who); /* share-movecost-dialog_seg09.c */
extern void seg09_2396(short id); /* showresults_seg09.c */
extern short selectportrait(); /* selectportrait.c */
extern void setfilekind(); /* files.c */
extern void setfiletype(); /* files.c */
extern void setfree(long serialnum); /* setfree.c */
extern void setspellsmenu(); /* mapstuff.c */
extern void shareware(); /* share-movecost-dialog.c */
extern short shopchoice(short key); /* main.c */
extern short shoploop(short mode); /* shoploop.c */
extern void showcharge(); /* showcharge.c */
extern void showcharge2(short ch); /* showcharge.c */
extern void showgold(); /* ToolBoxInit.c */
extern void showmap(short mapnumber); /* mapstuff.c */
extern void showmoninfo(); /* showresults_seg09.c */
extern short showpartyinfo(); /* showresults.c */
extern void showresult(register short target, short iconid, short val); /* showresults_seg09.c */
extern void showresults(); /* showresults_seg10.c */
extern void showspecial(); /* showitems-showspecial.c */
extern void showspellinfo(); /* showspellinfo.c */
extern void showspelllist(); /* showspelllist.c */
extern void showtargets(); /* showtargets.c */
extern void showtargets_10(); /* showtargets_seg10.c */
extern void sound(short id); /* quiet.c */
extern void spelleffect(); /* spelleffect.c */
extern void spellinfoupdate(); /* showspellinfo.c */
extern void spelllist(); /* spelllist.c */
extern short spelltargets(); /* spelltargets.c */
extern void strength(short unused, short st); /* misc.c */
extern void string(short number); /* misc.c */
extern void swap(); /* swap.c */
extern short takegold(unsigned short gold, short type); /* takegold.c */
extern void temple(); /* temple.c */
extern void textbox(); /* textbox-time.c */
extern short thiefenc(); /* encounters.c */
extern void threed(); /* threed.c */
extern void tickcheck(); /* tickcheck.c-updatetorch_seg10.c */
extern void timeclick(); /* textbox-time.c */
extern short tomissle(); /* tomissle-weap.c */
extern void toweap(); /* tomissle-weap.c */
extern short tween(short val, short left, short right); /* misc.c */
extern short twixt(short val, short left, short right); /* misc.c */
extern void upbutton(); /* upbutton.c */
extern void updatearrow(short mode); /* updatearrow.c */
extern void updatebooty(short mon); /* updatebooty.c */
extern void updatebootymoney(); /* booty.c */
extern void updatechar(); /* updatechar.c */
extern void updatecharinfo(); /* updatecharinfo.c */
extern void updatecharshort(); /* updatecharshort.c */
extern void updatecompass(); /* MacrocosmMain.c */
extern void updatecontrols(); /* updatecontrols.c */
extern void updatefat(); /* updatefat.c */
extern void updateitems(); /* updateitems.c */
extern void updatelight(); /* updatelight.c */
extern void updatemain(); /* openmain.c */
extern void updatemoney(); /* updatemoney.c */
extern void updatemonstermenu(short currentload); /* menuinit.c */
extern void updatepartyselect(); /* partyselect_seg12.c */
extern void updatepictbox(); /* updatepictbox.c */
extern void updateport(); /* ploticon.c */
extern void updateprep(); /* misc.c */
extern void updatespec(short caste, short mode); /* updatespec.c */
extern void updatespell(); /* updatespell.c */
extern void updatetorch(); /* tickcheck.c-updatetorch_seg10.c */
extern void updatewalls(); /* threed.c */
extern void viewcharacter(); /* viewcharacter.c */
extern void warn(short str); /* warn.c */
extern short wear(); /* wear.c */
extern void xy(short mode); /* misc.c */
extern short yesno(); /* question.c */

/* Forwarding wrappers in globals_1.c for callers expecting non-void return */
extern short checkdead();
extern short seeshop();
extern short do_order();
extern short checkcombatend();
extern short canuse();
extern short toweap_ret();
extern short spelllist_ret();
extern short moveparty_ret();

/* Cross-segment symbol aliases verified against Realmz 2.0.4 A5 jump table */
#define CharacterGen newcharacter
#define DoMenu HandleMenuChoice
#define GetVersStr getversion
#define ScrollProc(code) scrollitems(gCurCtrl, (code))
#define Showitems openshop
#define UpdateWindow3D UpdateWindow
#define _GetIndString GetIndString

#ifdef REALMZ_UNIFIED_BUILD
/* MacTraps & Palette/CQD glue redirects (implemented in mactraps_glue.c) */
extern pascal void realmz_GetIndString(StringPtr theString, short strListID, short index);
extern pascal void realmz_NumToString(long theNum, StringPtr theString);
extern pascal void realmz_StringToNum(ConstStr255Param theString, long *theNum);
extern pascal OSErr realmz_GetFInfo(ConstStr255Param fileName, short vRefNum, FInfo *fndrInfo);
extern pascal OSErr realmz_SetFInfo(ConstStr255Param fileName, short vRefNum, const FInfo *fndrInfo);
extern pascal void realmz_SetSoundVol(short level);
extern pascal OSErr realmz_HandToHand(Handle *theHndl);
extern pascal OSErr realmz_DIBadMount(Point where, long evtMessage);
extern pascal void realmz_PenPixPat(PixPatHandle pp);
extern pascal OSErr realmz_SetDepth(GDHandle gd, short depth, short whichFlags, short flags);
extern pascal long realmz_NGetTrapAddress(short trapNum, short tTyp);
#define GetIndString realmz_GetIndString
#define NumToString realmz_NumToString
#define StringToNum realmz_StringToNum
#define GetFInfo realmz_GetFInfo
#define SetFInfo realmz_SetFInfo
#define SetSoundVol realmz_SetSoundVol
#define HandToHand realmz_HandToHand
#define DIBadMount realmz_DIBadMount
#define PenPixPat realmz_PenPixPat
#define SetDepth realmz_SetDepth
#define NGetTrapAddress realmz_NGetTrapAddress
#endif
#define aboutrealmz shareware
#define addspells getnumspells
#define buttonchoice204 buttonchoice
#define cast animatespell
#define castspell_anim animatespell
#define center centeronwho
#define center_who centeronwho
#define centercombat centerfield
#define centermap centerfield
#define centerpict_2 centerpict
#define centerstage nexttarget
#define check_067_seg03 checkmoney
#define check_43a twixt
#define check_52_4 checksave
#define check_52_5 checkstat
#define check_reg_override setfree
#define check_registered checkdemo
#define checkmoneypool checkmoney
#define combataction combatchoice
#define combaterrors combaterror
#define compactheap compactitems
#define confirm yesno
#define dispose_handle_idx quiet
#define do_equip swap
#define do_scroll getscroll
#define doreg checkdemo
#define draw_dungeon updatewalls
#define drawbody1(w) drawbody((w), 0, 0)
#define drawmap UpdateWindow
#define drawspell drawline
#define enc1_dialog encounter
#define enc2_dialog encounter2
#define flashmessage5 flashmessage
#define flee_helper combaterror
#define getfilename makepath
#define getitemstr getselection
#define getmovecost seg09_15ae
#define getnumber getword
#define getorder getchoice
#define getreginput getword
#define gettargets getchoice
#define getup0() getup(0)
#define iconpicture iconselect
#define in_func saveback
#define inview twixt
#define items_func items
#define killchar savechar
#define loaddark seg09_2396
#define mainscreeninit openmain
#define myexit quitgame
#define out_func restoreback
#define pickchar getchoice
#define ploticon2 ploticon
#define pool poolmoney
#define preference preferences
#define prep_spell cleartarget
#define question yesno
#define question2 choice2
#define quitrealmz quitgame
#define savecharacter savechar
#define saveshop openshop
#define savevs checksave
#define scratch2 scratch
#define seg17_219 updatecompass
#define seg17_220 UpdateWindow
#define seg17_221 SetViewVariables
#define seg17_222 Render
#define selectscenario openscenario
#define setfileinfo setfiletype
#define setftype setfiletype
#define setupnewgame initscenario
#define share dividemoney
#define shift scatter
#define shop_choice shopchoice
#define shortupdate drawparty
#define showcondition showpartyinfo
#define showcondition2 showmoninfo
#define showiteminfo iteminfo
#define showque drawspellfields
#ifdef REALMZ_UNIFIED_BUILD
extern void showrange(void); /* showtargets.c */
#else
#define showrange showtargets_10
#endif
#define showresults2(a, b) showresults((a), (b), 0)
#define stopsound quiet
#define swap_money dividemoney
#define swapmoney swap
#define takedamage heal
#define testscenario openscenario
#define textmsg(a, b, c, d) textbox((a), (b), (c), (d), 0)
#define upbutton1 upbutton
#define upbutton_1 upbutton
#define update_cond1 updatecontrols
#define update_cond2 spelleffect
#define update_light UpdateWindow
#define updatecanlist updateitems
#define updatechar3 updatefat
#define updatecharshort2 updatecharshort
#define updateshop showgold
#define usecombatitem(w) drawbody((w), 0, 0)
#define viewchar viewcharacter

#endif /* REALMZ_PROTOTYPES_H */
