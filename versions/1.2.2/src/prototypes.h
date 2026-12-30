/*
 * Realmz 1.2.2 -- Unified cross-segment function prototypes (prototypes.h)
 */

#ifndef REALMZ_PROTOTYPES_H
#define REALMZ_PROTOTYPES_H

#include <math.h>

extern void CalcFadeStep(short steps, FadeSteps *fs); /* fade.c */
extern void CleanupFade(); /* fade.c */
extern void DialogNum(register short item, register short val); /* share-movecost-dialog_seg09.c */
extern void DialogNumLong(register short item, register long val); /* share-movecost-dialog_seg09.c */
extern void DialogStr(); /* share-movecost-dialog_seg09.c */
extern void Display(); /* Display.c */
extern void FadeBlack(); /* fade.c */
extern void FadeIn(short steps, FadeSteps fs); /* fade.c */
extern void FadeOut(short steps, FadeSteps fs); /* fade.c */
extern void FadeScreen(short steps, short mode); /* fade.c */
extern void Gender(); /* getword-gender.c */
extern short GetDialogNum(short number); /* misc.c */
extern void HandleEvent(); /* main_seg15.c */
extern void HandleMenuChoice(); /* handlemenuchoice.c */
extern void MainLoop(); /* main_seg15.c */
extern void MenuInit(); /* menuinit.c */
extern short Name(short mode); /* name.c */
extern short Rand(register short range); /* share-movecost-dialog_seg09.c */
extern void SetupFade(GDHandle dev); /* fade.c */
extern void ShowStats(); /* showstats.c */
extern short Spellselect(); /* spellselect.c */
extern void ToolBoxInit(); /* main.c */
extern short actionpicker(); /* actionpicker.c */
extern void addcharlist(); /* addcharlist.c */
extern short allocbuffers(); /* GWorldInit.c */
extern void animatespell(); /* centerpict.c */
extern short attack(short chare, short mon); /* attack.c */
extern short attack2(); /* attack.c */
extern void beast(); /* beast.c */
extern void bodyfield(short mon); /* bodyfield.c */
#ifdef DEFINING_BODYGROUND
extern void bodyground(); /* bodyground.c */
#else
extern void bodyground(short who, ...); /* bodyground.c */
#endif
extern void booty(); /* booty.c */
extern void buttonchoice(); /* buttonchoice.c */
extern short cancast(); /* modify-cancast.c */
extern short cansee(); /* cansee.c */
extern short castspell(); /* castspell.c */
extern void centerfield(); /* centerfield.c */
extern void centeronwho(); /* centeronwho.c */
extern void centerpict(); /* centerpict_seg03.c */
extern void change(); /* change.c */
extern short checkdelay(); /* combatinfo-combatchoice_seg04.c */
extern short checkdemo(); /* warn.c */
extern short checkforenemy(); /* checkforenemy.c */
extern Boolean checkforitem(); /* checkrange-checkforitem.c */
extern short checkforsecret(); /* checkforsecret.c */
extern Boolean checkfortype(); /* checkfortype.c */
extern void checkkeypad(); /* checkkeypad.c */
extern void checkmoney(); /* checkmoneypool.c */
extern Boolean checkrange(); /* checkrange-checkforitem.c */
extern short checksave(); /* files.c */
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
extern short combatupdate(short body); /* combatupdate-2.c */
extern void combatupdate2(); /* combatupdate-2.c */
extern void compactitems(); /* compactitems.c */
extern void delay(short timedelay); /* delay.c */
extern void deletechar(); /* addcharlist.c */
extern short direction(); /* save-direction-order.c */
extern void dividemoney(); /* save-direction-order_seg09.c */
extern void downbutton(); /* downbutton.c */
extern void drawbody(); /* drawbody.c */
extern void drawline(); /* GWorldInit_seg15.c */
extern void drawparty(); /* drawparty.c */
extern void drawspellfields(); /* showitems-showspecial.c */
extern void dropitem(); /* dropitem.c */
extern short encounter(short id, short mode); /* encounters.c */
extern short encounter2(); /* encounters.c */
extern void err_2e(); /* files.c */
extern void err_38(); /* files.c */
extern void fastplot(); /* fastplot.c */
extern void fastplotmap(short id, Rect destrect); /* mapstuff.c */
extern short fileprep(short mode); /* fileprep.c */
extern void finddxdy(); /* tomissle-weap.c */
extern void flashmessage(); /* flashmessage.c */
extern void flashrange(); /* flashrange-loaddoor.c */
extern void getbattleorder(short suprise); /* getbattleorder.c */
extern short getchoice(short number, short in_items, short candead); /* getchoice.c */
extern void getexp(); /* misc.c */
extern void getnumspells(short caste, short level); /* getnumspells.c */
extern short getrange(); /* getrange.c */
extern short getscroll(); /* getscroll.c */
extern short getselection(short tid); /* getselection.c */
extern void getup(short skip); /* getup.c */
extern void getversion(); /* GetVersStr.c */
extern void getword(); /* getword-gender.c */
extern void heal(); /* heal.c */
extern void iconselect(); /* partyselect.c */
extern void initbuffers(); /* initbuffers.c */
extern void initscenario(); /* setupnewgame.c */
extern short inwindow(); /* inwindow.c */
extern void itemcost(); /* items_seg07.c */
extern void iteminfo(short id, short ident, short charge); /* items.c */
extern short items(); /* items.c */
extern short killbody(); /* killbody.c */
extern short levelup(); /* levelup.c */
extern void loaddoor(); /* flashrange-loaddoor.c */
extern void loaddoor2(); /* flashrange-loaddoor.c */
extern void loadextracode(short id); /* misc.c */
extern void loaditem(short id); /* loaditem.c */
extern void loadland(); /* loadland-loadpixmap.c */
extern void loadlog(short id); /* loadsavedgame.c */
extern void loadmonstermenu(short id); /* loadmonstermenu.c */
extern void loadpixmap(); /* loadland-loadpixmap.c */
extern short loadsavedgame(); /* loadsavedgame.c */
extern void loadspell(); /* loadspell.c */
extern void loadspell2(short id); /* loadspell.c */
extern void mainloop2(); /* openmain.c */
extern void makepath(); /* makepath.c */
extern void makescroll(); /* makescroll.c */
extern void missileset(); /* tomissle-weap.c */
extern short modify(); /* modify-cancast.c */
extern void movecalc(); /* misc_seg07.c */
extern void moveicon(); /* moveicon.c */
extern short movemonster(); /* movemonster.c */
extern void moveparty(); /* moveparty.c */
extern void newcharacter(); /* newcharacter_seg15.c */
extern short newland(long px, long py, short mode, short flag); /* newland.c */
extern void nexttarget(); /* centerpict_seg03.c */
extern void number(); /* number.c */
extern void openmain(); /* openmain.c */
extern short openscenario(); /* makepath.c */
extern void openshop(); /* saveshop.c */
extern void order(); /* save-direction-order.c */
extern short partyloss(); /* partyloss.c */
extern void partyselect(); /* partyselect_seg08.c */
extern void pickclass(); /* class_seg08.c */
extern short picklock(short who, short type); /* portrait-picklock.c */
extern void pickportrait(); /* portrait-picklock_seg08.c */
extern void pickrace(); /* race.c */
extern void pict(short id, Rect frame); /* misc.c */
extern void placemonster(); /* placemonster.c */
extern void ploticon(short id); /* ploticon.c */
extern void ploticon3(short id, Rect r); /* ploticon.c */
extern void plotitem(short id); /* ploticon.c */
extern void plotwall(short id); /* threed.c */
extern void poolmoney(); /* pool.c */
extern void quitgame(); /* loadmonstermenu.c */
extern short randrange(short low, short high); /* misc.c */
extern void realmz_main(); /* main_seg15.c */
extern void reduce(); /* reduce.c */
extern short removeitem(); /* removeitem.c */
extern short resist(); /* resist.c */
extern void resolvespell(); /* resolvespell.c */
extern void restoreback(); /* GWorldInit.c */
extern void rollstats(short level); /* newcharacter.c */
extern void save_0b38(short id, short mode); /* save-direction-order.c */
extern void saveback(); /* GWorldInit.c */
#ifdef REALMZ_UNIFIED_BUILD
extern void savechar_1a44(); /* savechar_1a44.c */
#define savechar savechar_1a44
#else
extern void savechar(); /* code15_spec.json */
extern void savechar_1a44(); /* savechar_1a44.c */
#endif
extern void savedoor2(short id); /* flashrange-loaddoor.c */
extern void savegame(); /* save-direction-order.c */
extern void saveland(long num); /* save-direction-order.c */
extern void savelog(); /* loadsavedgame.c */
extern void scatter(); /* share-movecost-dialog_seg09.c */
extern pascal void scrollitems(ControlHandle dummycontrol, short theCode); /* shopchoice-scrollitems.c */
extern short seg09_15ae(short who); /* share-movecost-dialog_seg09.c */
extern void seg09_2396(short id); /* showresults_seg09.c */
extern short selectportrait(); /* partyselect_seg15.c */
extern void setfilekind(); /* files_seg15.c */
extern void setfiletype(); /* files_seg15.c */
extern void setspellsmenu(); /* mapstuff.c */
extern void shareware(); /* share-movecost-dialog.c */
extern void shopchoice(short key); /* main.c */
extern void showcharge(); /* showcharge.c */
extern void showcharge2(short ch); /* showcharge.c */
extern void showgold(); /* main_seg15.c */
extern void showmap(short mapnumber); /* mapstuff.c */
extern void showmoninfo(); /* showresults_seg09.c */
extern short showpartyinfo(); /* showresults_seg09.c */
extern void showresult(register short target, short iconid, short val); /* showresults_seg09.c */
extern void showresults(); /* showresults.c */
extern void showspecial(); /* showitems-showspecial.c */
extern void showspellinfo(); /* showspellinfo.c */
extern void showspelllist(); /* showspelllist.c */
extern void showtargets(); /* showtargets.c */
extern void showtargets_10(); /* showtargets_seg10.c */
extern void sound(short id); /* misc_seg15.c */
extern void spelleffect(short t); /* spelleffect.c */
extern void spellinfoupdate(); /* showspellinfo_seg10.c */
extern short spelllist(); /* spelllist.c */
extern short spelltargets(); /* spelltargets.c */
extern void strength(short unused, short st); /* misc.c */
extern void string(short number); /* misc.c */
extern void swap(); /* swap.c */
extern short takegold(); /* takegold.c */
extern void temple(); /* temple.c */
#ifdef DEFINING_TEXTBOX
extern void textbox(); /* textbox-time.c */
#else
extern void textbox(short a, short b, ...); /* textbox-time.c */
#endif
extern short thiefenc(); /* encounters.c */
extern short threed(); /* threed_seg10.c */
extern void tickcheck(); /* tickcheck.c-updatetorch_seg10.c */
extern void timeclick(); /* textbox-time.c */
extern short tomissle(); /* tomissle-weap.c */
extern short toweap(); /* tomissle-weap.c */
extern short tween(short val, short left, short right); /* misc.c */
extern short twixt(short val, short left, short right); /* misc.c */
extern void upbutton(); /* upbutton.c */
extern void updatearrow(short mode); /* updatearrow.c */
extern void updatebooty(short mon); /* updatebooty.c */
extern void updatebootymoney(); /* booty.c */
extern void updatechar(); /* updatechar.c */
extern void updatecharinfo(); /* updatecharinfo.c */
extern void updatecharshort(); /* updatecharshort.c */
extern void updatecontrols(); /* updatecontrols.c */
extern void updatefat(); /* updatefat.c */
extern void updateitems(); /* updateitems.c */
extern void updatelight(); /* updatelight.c */
extern void updatemain(); /* updatemain.c */
extern void updatemoney(); /* updatemoney.c */
extern void updatepartyselect(); /* updatepartyselect.c */
extern void updatepictbox(); /* updatepictbox.c */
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

/* Cross-segment symbol aliases verified against Realmz 1.2.2 A5 jump table */
#define CharacterGen newcharacter
#define DoMenu HandleMenuChoice
#define GetVersStr(s) getversion((unsigned char *)(s))
#define Showitems openshop
#define _GetIndString GetIndString

#ifdef REALMZ_UNIFIED_BUILD
/* MacTraps glue redirects (implemented in mactraps_glue.c) */
extern pascal void realmz_GetIndString(StringPtr theString, short strListID, short index);
extern pascal void realmz_NumToString(long theNum, StringPtr theString);
extern pascal void realmz_StringToNum(ConstStr255Param theString, long *theNum);
extern pascal OSErr realmz_GetFInfo(ConstStr255Param fileName, short vRefNum, FInfo *fndrInfo);
extern pascal OSErr realmz_SetFInfo(ConstStr255Param fileName, short vRefNum, const FInfo *fndrInfo);
extern pascal void realmz_SetSoundVol(short level);
extern pascal OSErr realmz_HandToHand(Handle *theHndl);
extern pascal OSErr realmz_DIBadMount(Point where, long evtMessage);
#define GetIndString realmz_GetIndString
#define NumToString realmz_NumToString
#define StringToNum realmz_StringToNum
#define GetFInfo realmz_GetFInfo
#define SetFInfo realmz_SetFInfo
#define SetSoundVol realmz_SetSoundVol
#define HandToHand realmz_HandToHand
#define DIBadMount realmz_DIBadMount
#endif
#define aboutrealmz shareware
#define addspells getnumspells
#define calcw movecalc
#define canuse modify
#define cast(a, b) animatespell(a, b)
#define center(a) centeronwho(a)
#define center_who centeronwho
#define centercombat centerfield
#define centermap centerfield
#define centerstage nexttarget
#define check_067_seg03 checkmoney
#define check_43a twixt
#define checkcaps warn
#define checkcombatend inwindow
#define checkcursor updatearrow
#define checkdead checkdemo
#define checkmoneypool checkmoney
#define checkscen openscenario
#define combataction combatchoice
#define combaterrors combaterror
#define compactheap compactitems
#define confirm yesno
#define do_equip swap
#define do_order items
#define do_scroll getscroll
#define doreg checkdemo
#define drawborder pict
#define drawitemicon plotitem
#define drawspell drawline
#define drawtext flashmessage
#define emptyque updatecharshort
#define enc1_dialog encounter
#define enc2_dialog encounter2
#define fadeinout FadeScreen
#define flashmessage5 flashmessage
#define flee_helper combaterror
#define getfilename makepath
#define getitemstr getselection
#define getmovecost seg09_15ae
#define getorder getchoice
#define gettargets getchoice
#define handleshopevent shopchoice
#define iconpicture iconselect
#define in() saveback()
#define in_func saveback
#define inview twixt
#define items_entry items
#define items_func items
#define killchar savechar
#define loaddark seg09_2396
#define mainscreeninit openmain
#define out() restoreback()
#define out_func restoreback
#define pickchar getchoice
#define ploticon2 ploticon
#define plotportrait(id, r, caste, who) ploticon3((id), (r))
#define pool poolmoney
#define portrait() pickportrait()
#define prep_spell cleartarget
#define question yesno
#define question2 choice2
#define redrawshop openshop
#define refreshright Display
#define refreshshop showgold
#define savecharacter savechar
#define saveshop openshop
#define savevs checksave
#define scratch err_2e
#define seeshop openshop
#define selectscenario openscenario
#define setftype setfiletype
#define setupnewgame initscenario
#define share dividemoney
#define shift scatter
#define shortupdate drawparty
#define showcondition showpartyinfo
#define showcondition2 showmoninfo
#define showdialogtext DialogStr
#define showiteminfo iteminfo
#define showque drawspellfields
#ifdef REALMZ_UNIFIED_BUILD
extern void showrange(void); /* showtargets.c */
#else
#define showrange showtargets_10
#endif
#define showresults2(a, b) showresults((a), (b), 0)
#define swap_money dividemoney
#define swapmoney swap
#define takedamage heal
#define textmsg(a, b, c, d) textbox((a), (b), (c), (d), 0)
#define upbutton1 upbutton
#define updatecanlist updateitems
#define updatechar3 updatefat
#define updateshopscroll(code) scrollitems(0L, code)
#define viewchar viewcharacter

#endif /* REALMZ_PROTOTYPES_H */
