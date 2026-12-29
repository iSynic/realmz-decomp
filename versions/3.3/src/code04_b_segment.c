/* Realmz 3.3 - CODE 4 Unit B (combatchoice, 0xA00428D2, 18,290 B) */
#include "realmz_globals.h"
#define NIL 0L
#define B buttonrect
#define TR targetrect
#define SP spellinfo
#define G gCurCtrl
typedef struct {
long age;
short tohit;
char dodge, missile, pad0c, traiter, normattacks, pad1a, pad1b, target;
char numitems, weaponsound, pad2_10, staminadice, attackbonus, magco;
char position, maglu, pad3_16, magst, pad3[2];
char st, in, wi, de, co, lu, ch, movebonus, ac, magres, damage, race;
char pad3c_b,gender,level,pad3d,movementmax,pad3b_odd,pad3b[7];
char inbattle;
unsigned short load,loadmax;
short stamina,staminamax,portrait,iconid,spellpoints,spellpointsmax;
long exp;
char name[30];
unsigned short money[3];
char caste,pad5c,condition[40],spellbook[7][12],special[12];
char toggle,pad_f7;
short nohands,armor[20],weaponnum,missilenum;
ItemSlot items[30];
ScrollSlot scrollcase[5];
char hasturned,f1ef,bleeding,f1f1,spec[14],save[8];
} CharRec33;
typedef struct {
MonsterRecord m;
char pad_33[40];
} MonRec33;
extern CharRec33 c33[];
extern MonRec33 mon33[];
extern MonRec33 monpick33;
extern char q33[112];
extern char monpos33[100][2];
#define C c33
#define M mon33
#define MP monpick33
#define Q q33
#define MN monpos33
extern ControlHandle gCurCtrl,melee,monsterbut,showitems,turn;
extern ControlHandle condition,attacks,campbut,combatitem,itemsbut;
extern ControlHandle castspellsbut,charmainbut,movelook;
extern short lastshown,infocombat,poss,key,itemused;
extern char rotate,numenemy,target[7][2],range[112],track[112],enemy[10];
extern char deltay,aimindex,oldspellx,oldspelly;
extern Rect showspell,spell,backrect,buttons,bigspellrect;
extern BitMap gmaps_bm;
extern Handle myMenuBar;
extern MenuHandle gSound,gSpeed;
extern unsigned char land_solid_min,land_solid_max;
extern char behind,manualbandage,usescroll,summonid,suspended;
extern char noattackfriend,autoswitchmelee;
extern char quickcast_flag,scenario_md_num;
extern short poisoned,regenerate,incombat33,gQuit33,undead33,inspell33;
extern short nummon33,scribing33,reply33;
extern void pre_combatchoice(void);
extern void pan_before(void);
extern void combatinfo(short tempold);
extern void combatupdate(short body);
extern void combatupdate2(short body);
extern void drawbody(short body,short force,short where);
extern void drawbody1(short body);
extern void dropitem(short who,short id,short num,short snd);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void sound(short id);
extern void loaditem(short id);
extern void loadspell2(short id);
extern void in(void);
extern void out(void);
extern void viewcharacter(short who,short mode);
extern void beast(short who,short mode);
extern void centerstage(short dir);
extern void updatecontrols(void);
extern void showcondition(short a,short b,short mode);
extern void showcondition2(short who,short mode);
extern void ploticon3(short id,Rect r);
extern short inwindow(short who);
extern void centerfield(short x,short y);
extern short getscroll(void);
extern void flashmessage(char *msg,short x,short y,short a,short b);
extern void updatepictbox(short who,short mode);
extern short Rand(short max);
extern void killbody(short who);
extern void showresults(short who,short a,short b);
extern void spelleffect(short who);
extern short tomissle(short who);
extern void toweap(short who);
extern short checkforenemy(short mode);
extern void warn(short code);
extern short getrange(short who,short tr,short mode);
extern short randrange(short lo,short hi);
extern short twixt(short val,short lo,short hi);
extern void showspellinfo(void);
extern void finddxdy(short a,short b);
extern void cast(short n,short who);
extern void items(void);
extern short cancast(short who);
extern void cleartarget(void);
extern void castspell(void);
extern void updatemain(short a,short b);
extern void updatecharshort(short who);
extern void updatecharshort2(short who,short mode);
extern void getfilename(char *name);
extern void drawspell(void);
extern void resolvespell(void);
extern void updatespell(short mode);
extern short direction(double dx,double dy);
extern void showtargets(short mode);
extern void showrange(void);
extern short checkrange(short who,short x,short y);
extern void combaterrors(short code);
extern short cansee(short x1,short y1,short x2,short y2);
extern void missileset(double dx,double dy);
extern void bodyground(short who,short mode);
extern void fastplot(short tile,Rect r,short a,short b);
extern void checkkeypad(short mode);
extern void updatearrow(short mode);
extern short question(short a,short b);
extern void bodyfield(short who);
extern void updatelight(short who,short mode);
extern void flee_helper(short mode);
extern void getup(short mode);
extern void getup0(void);
extern short getmovecost(short tile);
extern void collide(short who,short mode);
extern void attack(short a,short b);
extern void pict(short id,Rect r);
extern void delay(short ticks);
extern pascal void stub_NumToString(long n,Str255 s);
extern char *stub_PtoCstr(unsigned char *s);
#define NumToString stub_NumToString
#define PtoCstr stub_PtoCstr
void combatchoice(void)
{
FILE *fp=NULL,*pickfile;
Boolean arrowused=FALSE,bad,skipload,beenattacked;
short start,stop,loopud,looplr,trypick=0,temp;
short hit,temptarget,hit0,hit1,hit2,hit3,itemnum;
float dx,dy;
char targetx,targety,pass,temptemp,shottry;
long oldtick;
char t,tt,cost,spellindex,sumsize,sumsizelow,rotateindex=0;
Rect TR,goodrect;
char spellxold,spellyold;
CCrsrHandle compassnew;
targetnum=numoftar=spellindex=size=cost=rotate=skipload=regenerate=poisoned=behind=0;
oldtick=TickCount();
SetPort(mainwin);
goodrect.top=goodrect.left=7;
goodrect.right=goodrect.bottom=83;
/* Added in 3.3: pre-choice hook */
pre_combatchoice();
if(G==melee)
{
gomelee:
B=(*melee)->contrlRect;
downbutton(TRUE);
sound(141);
temp=C[charup].toggle;
if(C[charup].toggle)
{
if(!C[charup].armor[2]) C[charup].weaponsound=30+C[charup].gender*8;
else { loaditem(C[charup].armor[2]); C[charup].weaponsound=item.sound; }
C[charup].toggle=0;
}
else if(C[charup].armor[15]) C[charup].toggle=1;
if(temp!=C[charup].toggle) combatupdate2(charup);
else sound(6000);
}
if(G==monsterbut)
{
B=(*monsterbut)->contrlRect;
in(); downbutton(TRUE);
if(lastshown>9) beast(lastshown,2);
else viewcharacter(lastshown,0);
out(); centerstage(0); combatupdate2(lastshown); updatecontrols();
FlushEvents(everyEvent,0);
}
if(G==showitems)
{
B=(*showitems)->contrlRect;
downbutton(TRUE); SetPort(look);
if(lastshown<9) showcondition(lastshown,lastshown,1);
else showcondition2(lastshown,1);
upbutton(TRUE); FlushEvents(everyEvent,0);
}
if(G==turn) goto forceturn;
if(G==condition)
{
B=(*condition)->contrlRect;
downbutton(TRUE);
if(lastshown<9) showcondition(lastshown,lastshown,0);
else showcondition2(lastshown,0);
upbutton(TRUE); FlushEvents(everyEvent,0);
}
if(G==attacks)
{
if(lastshown>9)
{
B=(*attacks)->contrlRect;
downbutton(TRUE); beast(lastshown,0);
if(inwindow(charup)) combatupdate2(lastshown);
}
else sound(6000);
FlushEvents(everyEvent,0);
}
if(G==campbut)
{
ploticon3(129,(*campbut)->contrlRect);
sound(141);
if(!inwindow(charup))
{
if(inspell33) goto centercharupspell;
else centerfield(pos[charup][0],pos[charup][1]);
}
if(!C[charup].condition[25]) C[charup].condition[25]=TRUE;
FlushEvents(everyEvent,0);
}
if(G==viewspellsbut)
{
ploticon3(129,(*viewspellsbut)->contrlRect);
if(incombat33) charselectnew=Q[lightthresh];
if(getscroll())
{
combatupdate2(charup); updatecontrols(); skipload=TRUE; G=NIL;
FlushEvents(everyEvent,0); goto wand;
}
else { G=NIL; combatupdate2(charup); updatecontrols(); FlushEvents(everyEvent,0); }
}
if((C[charup].condition[25])&&(!C[charup].traiter))
{
G=movelook;
if((C[charup].condition[25]>0)&&(!C[charup].condition[0]))
{
if(!manualbandage)
{
for(t=0;t<=charnum;t++)
{
if(C[t].bleeding)
{
flashmessage("Bandaging wounded character.",30,100,120,10105);
C[t].bleeding=FALSE; SetPort(mainwin); updatepictbox(t,TRUE);
C[charup].pad3b_odd=0; return;
}
}
}
forceturn:
if((undead33)&&(!C[charup].traiter)&&(!C[charup].hasturned)&&
((C[charup].caste==7)||((C[charup].caste==3)&&(C[charup].level>3))))
{
B.top=333; B.bottom=B.top+50; B.left=526; B.right=B.left+33;
ploticon3(135,B); C[charup].hasturned=TRUE;
temptemp=C[charup].level;
if(C[charup].caste==3) temptemp-=3;
flashmessage("Attempting to turn any undead.",30,100,120,659);
for(t=0;t<nummon33;t++)
{
if(((M[t].m.type1)||(M[t].m.pad2a_0[0]))&&(M[t].m.traiter)&&(M[t].m.attacks[5][3])&&(M[t].m.stamina>0))
{
tempid=70-temptemp*10+5*(unsigned char)M[t].m.pad0_0;
temp=Rand(100)-tempid;
if(temp>0)
{
if(temp<30)
{
undead33--; C[charup].exp+=75*(unsigned char)M[t].m.pad0_0;
M[t].m.stamina=0; killbody(t+10);
}
else
{
numenemy--; undead33--; sound(630);
C[charup].exp+=150*(unsigned char)M[t].m.pad0_0;
showresults(t+10,-13,0); M[t].m.traiter=C[charup].traiter; spelleffect(t+10);
}
}
}
}
C[charup].pad3b_odd=0; return;
}
}
}
if(C[charup].condition[25])
{
if(!tomissle(charup))
{
temp=C[charup].toggle; toweap(charup);
if(C[charup].toggle!=temp) combatupdate2(charup);
G=movelook;
}
else
{
G=combatitem;
if(Q[lightthresh]!=lastshown) { centerfield(pos[charup][0],pos[charup][1]); combatupdate2(charup); }
C[charup].toggle=1;
}
}
if((G==combatitem)&&(lastshown==Q[lightthresh]))
{
FlushEvents(everyEvent,0);
if(!C[charup].toggle) loaditem(C[charup].armor[2]);
else loaditem(C[charup].armor[15]);
if(item.sp2>1100)
{
usescroll=TRUE; loadspell2(item.sp2);
if(C[charup].toggle) loaditem(C[charup].armor[10]);
if((item.sp2>1100)&&(C[charup].toggle)) { loadspell2(item.sp2); arrowused=TRUE; }
else if(C[charup].toggle) { loaditem(C[charup].armor[15]); loadspell2(item.sp2); arrowused=FALSE; }
if((SP[27]==9)&&(SP[26]==9))
{
if(checkforenemy(1)) { SetPort(look); ForeColor(blackColor); BackColor(whiteColor); warn(39); return; }
}
for(t=0;t<C[charup].numitems;t++) if(C[charup].items[t].id==item.itemid) break;
if((!C[charup].items[t].charge)&&(!C[charup].condition[25]))
{
SetPort(look); ForeColor(blackColor); BackColor(whiteColor); warn(85); inspell33=0; return;
}
if(!C[charup].toggle) itemused=C[charup].armor[2];
else if(arrowused) itemused=C[charup].armor[10];
else itemused=C[charup].armor[15];
skipload=TRUE; G=itemsbut;
powerlevel=abs(item.sp1);
if(powerlevel==8) powerlevel=Rand(7);
if(!arrowused)
{
for(itemnum=0;itemnum<C[charup].numitems;itemnum++)
if((C[charup].items[itemnum].id==C[charup].armor[2+(13*C[charup].toggle)])&&(C[charup].items[itemnum].equip)) break;
}
else
{
for(itemnum=0;itemnum<C[charup].numitems;itemnum++)
if((C[charup].items[itemnum].id==C[charup].armor[10])&&(C[charup].items[itemnum].equip)) break;
}
shottry=0;
if(C[charup].condition[25])
{
spellrange=abs(SP[0]+SP[1]*powerlevel);
if(!getrange(charup,C[charup].traiter,FALSE)) goto notargets;
tryover:
temp=C[charup].target;
if(temp<0) goto getnew;
if(((temp<6)&&(C[temp].traiter!=C[charup].traiter)&&(C[temp].inbattle))||
((temp>9)&&(C[charup].traiter!=M[temp-10].m.traiter)&&(M[temp-10].m.stamina>0)))
{
if(twixt(temp,6,9)) goto getnew;
C[charup].target=temp; target[0][0]=temp;
if(shottry++>5) { notargets: target[0][1]=targetx=targety=shottry=0; goto forcemove; }
if(temp<9) { target[0][1]=1; targetx=pos[temp][0]; targety=pos[temp][1]; }
else { target[0][1]=2; targetx=MN[temp-10][0]; targety=MN[temp-10][1]; }
if(range[temp]>spellrange) goto tryover;
if(C[charup].items[itemnum].charge>0) { C[charup].items[itemnum].charge--; C[charup].load-=item.pad60[0]; }
if((!C[charup].items[itemnum].charge)&&(item.pad60[1])) dropitem(charup,itemused,itemnum,1);
inspell33=TRUE; combatupdate2(charup); showspellinfo(); inspell33=FALSE;
finddxdy(charup,target[0][0]); targetnum=1;
if(SP[27]==9) C[charup].pad3b_odd-=2;
else C[charup].pad3b_odd=0;
cast(targetnum,charup);
if(C[charup].pad3b_odd>1) combatupdate(charup);
return;
}
else { getnew: C[charup].target=randrange(0,109); goto tryover; }
}
else
{
if(C[charup].items[itemnum].charge>0) { C[charup].items[itemnum].charge--; C[charup].load-=item.pad60[0]; }
if((!C[charup].items[itemnum].charge)&&(item.pad60[1])) dropitem(charup,itemused,itemnum,1);
}
}
else { sound(6000); return; }
}
if(G==itemsbut)
{
if(!skipload)
{
sound(141); ploticon3(129,(*itemsbut)->contrlRect);
in(); items(); out();
combatupdate2(charup); centerfield(pos[charup][0],pos[charup][1]); updatecontrols();
SetMenuBar(myMenuBar); InsertMenu(gSound,-1); InsertMenu(gSpeed,-1); DrawMenuBar();
FlushEvents(everyEvent,0);
}
if(itemused)
{
if((twixt(itemused,104,108))&&(!C[charup].armor[10])) { inspell33=0; itemused=0; warn(40); return; }
combatupdate(lastshown);
skipload=inspell33=TRUE; combatupdate2(lastshown); goto wand;
}
}
if(G==castspellsbut)
{
/* Changed in 3.3: refund SP on quickcast failure, skip dialog on quickcast */
if(!cancast(charup))
{
if(quickcast_flag) C[charup].spellpoints+=abs(SP[10]*powerlevel);
quickcast_flag=0; inspell33=0; sound(143); return;
}
ploticon3(129,(*castspellsbut)->contrlRect); sound(141); cleartarget();
if(!quickcast_flag) { scribing33=1; castspell(); FlushEvents(everyEvent,0); }
else { inspell33=1; quickcast_flag=0; in(); }
wand:
spellrange=abs(SP[0]+powerlevel*SP[1]);
if(!skipload) { updatemain(TRUE,-1); updatecharshort(charup); combatupdate2(charup); updatecontrols(); }
if(castnum<0) return;
if(SP[25]==58)
{
/* Changed in 3.3: scenario Data MD fallback and 4x summon size */
sumsize=SP[24]*4; sumsizelow=sumsize/2-1;
for(;;)
{
getfilename("Data MD");
if(scenario_md_num) { NumToString(scenario_md_num,tempstr); PtoCstr(tempstr); strcat(filename,(char *)tempstr); }
if((pickfile=fopen(filename,"rb"))!=NULL) break;
scenario_md_num=0; warn(102);
}
do
{
if(trypick++>100) { sumsize=200; sumsizelow=1; }
if(itemused)
{
loaditem(itemused);
if(item.sp5)
{
summonid=item.sp5;
fseek(pickfile,(long)summonid*sizeof(MP),SEEK_SET);
fread(&MP,sizeof(MP),1,pickfile);
break;
}
summonid=randrange(0,200);
}
else summonid=randrange(0,200);
fseek(pickfile,(long)summonid*sizeof(MP),SEEK_SET);
} while((!fread(&MP,sizeof(MP),1,pickfile))||(!MP.m.attacks[5][3])||
((unsigned char)MP.m.pad0_0<sumsizelow)||((unsigned char)MP.m.pad0_0>sumsize)||((unsigned char)MP.m.pad0_0==0));
fclose(pickfile);
SP[24]=MP.m.size+1;
}
if(SP[23]<1) numoftar=powerlevel;
else numoftar=1;
showspellinfo();
if((spellrange==0)&&(SP[23]<8)) SP[23]=5;
if(SP[23]==5)
{
target[0][0]=pos[charup][0]+fieldx; target[0][1]=pos[charup][1]+fieldy;
targetnum=1; spellx=pos[charup][0]; spelly=pos[charup][1]; inspell33=TRUE; goto launch;
}
if(SP[23]>8)
{
for(t=0;t<110;t++) track[t]=0;
/* Added in 3.3: target type 12 (all combatants) */
if(SP[23]==12)
{
for(t=0;t<=charnum;t++) if(C[t].inbattle) track[t]=TRUE;
for(t=0;t<nummon33;t++) if(M[t].m.stamina>0) track[t+10]=TRUE;
}
else if(SP[23]==9)
{
for(t=0;t<=charnum;t++) if((!C[t].traiter)&&(C[t].inbattle)) track[t]=TRUE;
for(t=0;t<nummon33;t++) if((!M[t].m.traiter)&&(M[t].m.stamina>0)) track[t+10]=TRUE;
}
else
{
for(t=0;t<=charnum;t++) if((C[t].traiter)&&(C[t].inbattle)) track[t]=TRUE;
for(t=0;t<nummon33;t++) if((M[t].m.traiter)&&(M[t].m.stamina>0)) track[t+10]=TRUE;
}
inspell33=TRUE; C[charup].pad3d-=12;
if(C[charup].pad3d<0) C[charup].pad3d=0;
if(SP[27]==9) C[charup].pad3b_odd-=2;
else C[charup].pad3b_odd=0;
resolvespell(); cleartarget();
if(C[charup].pad3b_odd>1) combatupdate2(charup);
return;
}
GetMouse(&point);
oldspellx=spellx=point.h/32; oldspelly=spelly=point.v/32;
showspell.top=spelly*32-98; showspell.left=spellx*32-98;
showspell.right=showspell.left+224; showspell.bottom=showspell.top+224;
drawspell();
gQuit33=FALSE;
while(gQuit33==FALSE)
{
SetPort(mainwin); GetMouse(&point);
spellx=point.h/32; spelly=point.v/32;
if(spellx>9) spellx=9;
if(spelly>9) spelly=9;
getnewtarget:
updatespell(0);
backfromrange:
WaitNextEvent(everyEvent,&gTheEvent,0L,NIL);
if(TickCount()-oldtick>7)
{
SetPort(mainwin);
if(SP[6]) { compassnew=GetCCursor(156+rotateindex++); if(rotateindex>7) rotateindex=0; SetCCursor(compassnew); DisposeCCursor(compassnew); }
ForeColor(blackColor);
if((SP[27]!=9)||(!SP[26])) { iconhand=NIL; iconhand=GetCIcon(11992+SP[19]*8+spellindex++); if(spellindex>7) spellindex=0; }
else { dx=spellx-pos[charup][0]; dy=spelly-pos[charup][1]; iconhand=NIL; iconhand=GetCIcon(11992+SP[19]*8+direction(dx,dy)); }
EraseRect(&spell);
if(iconhand) { PlotCIcon(&spell,iconhand); DisposeCIcon(iconhand); }
oldtick=TickCount();
}
switch(gTheEvent.what)
{
case osEvt:
if((gTheEvent.message>>24)==1)
{
if(suspended)
{
suspended=FALSE; centerfield(pos[charup][0],pos[charup][1]);
if(inspell33) drawspell();
updatemain(FALSE,0); combatupdate2(charup); updatecontrols();
SetRect(&B,0,0,0,0); FlushEvents(everyEvent,0);
}
else suspended=TRUE;
}
break;
case mouseDown:
if(gTheEvent.modifiers==256)
{
B.top=366; B.bottom=B.top+18; B.left=364; B.right=B.left+102;
downbutton(TRUE);
if(inspell33) drawspell();
combatinfo(charup);
compassnew=GetCCursor(147+numoftar-targetnum); SetCCursor(compassnew); DisposeCCursor(compassnew);
showtargets(0);
if(inspell33) drawspell();
upbutton(TRUE); goto pass;
}
if(PtInRect(point,&backrect)) { centerfield(point.h/32,point.v/32); drawspell(); }
else if(PtInRect(point,&buttons))
{
key=0;
B.top=395; B.bottom=B.top+10; B.left=568; B.right=B.left+31;
if(PtInRect(point,&B)) key=0x4e2d;
B.left=603; B.right=B.left+31;
if(PtInRect(point,&B)) key=0x452b;
B.top=327; B.bottom=B.top+18; B.left=417; B.right=B.left+49;
if(PtInRect(point,&B)) key=0x0061;
oldspellx=oldspelly=spellx=spelly=5;
B.top=369; B.bottom=B.top+18; B.left=364; B.right=B.left+49;
if(PtInRect(point,&B)) key=0x2d6e;
oldspellx=oldspelly=spellx=spelly=5;
B.left=417; B.right=B.left+49;
if(PtInRect(point,&B)) key=0x2370;
B.left=471; B.right=B.left+49;
if(PtInRect(point,&B)) key=0x0863;
B.top=327; B.bottom=B.top+39;
if(PtInRect(point,&B)) key=0x3120;
if(key) { centerfield(spellx,spelly); drawspell(); goto gotkey; }
else sound(142);
}
else if(PtInRect(point,&(*charmainbut)->contrlRect))
{
if(SP[25]==57)
{
temptemp=point.v/50;
if((C[temptemp].stamina>-10)&&(C[temptemp].stamina<1))
{
track[temptemp]=TRUE;
itemRect.top=temptemp*50; itemRect.bottom=itemRect.top+50;
itemRect.left=330; itemRect.right=itemRect.left+50;
ploticon3(129,itemRect); sound(-141); ploticon3(130,itemRect);
inspell33=0; resolvespell(); drawspell(); centerstage(0);
start=-1; stop=1;
if(C[temptemp].stamina>0)
{
tryagain2:
for(loopud=start;loopud<stop;loopud++)
{
for(looplr=start;looplr<stop;looplr++)
{
pos[temptemp][0]=temptemp-3*abs(temptemp/3)+abs(temptemp/3)+looplr+5;
pos[temptemp][1]=(temptemp/3)+loopud+5;
point.h=pos[temptemp][0]+fieldx; point.v=pos[temptemp][1]+fieldy;
if(PtInRect(point,&goodrect))
{
temp=field[pos[temptemp][0]+fieldx][pos[temptemp][1]+fieldy];
if(temp>land_solid_max)
{
C[temptemp].pad2_10=temp;
field[pos[temptemp][0]+fieldx][pos[temptemp][1]+fieldy]=temptemp;
goto good2;
}
}
}
}
start--; stop++; goto tryagain2;
good2:
sound(631);
if(C[temptemp].condition[6]>-1) C[temptemp].condition[6]=3;
C[temptemp].traiter=C[temptemp].bleeding=inspell33=0;
C[temptemp].target=-1; C[temptemp].pad1a=C[temptemp].inbattle=TRUE;
if(C[temptemp].condition[5]>-1) C[temptemp].condition[5]=2;
for(t=109;t>0;t--)
{
if(Q[t]==-1)
{
Q[t]=temptemp; C[temptemp].position=t;
updatelight(temptemp,FALSE); drawbody1(temptemp);
getup0(); centerstage(0); return;
}
}
}
else { getup0(); return; }
}
else sound(142);
}
else sound(142);
}
else sound(142);
break;
case keyDown:
key=gTheEvent.message;
gotkey:
switch(key)
{
/* Added in 3.3: arrow/keypad map panning during spell targeting */
case 0x5b38: case 0x7e1e: pan_before(); centerfield(5,4); drawspell(); break;
case 0x5432: case 0x7d1f: pan_before(); centerfield(5,6); drawspell(); break;
case 0x5634: case 0x7b1c: pan_before(); centerfield(4,5); drawspell(); break;
case 0x5836: case 0x7c1d: pan_before(); centerfield(6,5); drawspell(); break;
case 0x5937: pan_before(); centerfield(4,4); drawspell(); break;
case 0x5c39: pan_before(); centerfield(6,4); drawspell(); break;
case 0x5331: pan_before(); centerfield(4,6); drawspell(); break;
case 0x5533: pan_before(); centerfield(6,6); drawspell(); break;
case 0x4e2d: case 0x1b2d:
B.top=395; B.bottom=B.top+10; B.left=568; B.right=B.left+31;
if((!usescroll)&&(powerlevel>1)&&(numoftar>targetnum))
{
downbutton(TRUE); sound(-130); drawspell();
powerlevel--;
if(!SP[23]) numoftar--;
spellrange=abs(SP[0]+SP[1]*powerlevel);
updatespell(TRUE);
compassnew=GetCCursor(147+numoftar-targetnum); SetCCursor(compassnew); DisposeCCursor(compassnew);
C[charup].spellpoints+=SP[10]; updatecharshort(charup); delay(5);
combatupdate2(charup); showspellinfo(); updatespell(TRUE); drawspell();
}
else sound(142);
break;
case 0x452b: case 0x183d:
B.top=395; B.bottom=B.top+10; B.left=603; B.right=B.left+31;
if((!usescroll)&&(powerlevel<7)&&(C[charup].spellpoints>=SP[10]))
{
downbutton(TRUE); sound(-130); drawspell(); delay(5);
powerlevel++;
if(!SP[23]) numoftar++;
spellrange=abs(SP[0]+SP[1]*powerlevel);
compassnew=GetCCursor(147+numoftar-targetnum); SetCCursor(compassnew); DisposeCCursor(compassnew);
C[charup].spellpoints-=SP[10]; updatecharshort(charup);
combatupdate2(charup); showspellinfo(); updatespell(TRUE); drawspell();
}
else sound(142);
break;
case 0x0061:
B.top=327; B.bottom=B.top+18; B.left=417; B.right=B.left+49;
downbutton(TRUE); drawspell();
inspell33=infocombat=FALSE; gQuit33=TRUE; SetCCursor(sword);
C[charup].pad3d-=3; cleartarget();
if(C[charup].pad3d<0) C[charup].pad3d=0;
if(!usescroll) C[charup].spellpoints+=SP[10]*powerlevel;
usescroll=FALSE; combatupdate2(charup); updatecharshort2(charup,FALSE);
updatecontrols(); centerstage(0); return;
case 0x0f72:
B.top=346; B.bottom=B.top+18; B.left=364; B.right=B.left+102;
downbutton(TRUE); drawspell(); showrange(); centerfield(5,5); drawspell();
goto backfromrange;
case 0x2d6e:
B.top=369; B.bottom=B.top+18; B.left=364; B.right=B.left+49;
downbutton(TRUE); TR=B; centerstage(1); drawspell(); B=TR; upbutton(TRUE); return;
case 0x2370:
B.top=369; B.bottom=B.top+18; B.left=417; B.right=B.left+49;
downbutton(TRUE); TR=B; centerstage(-1); drawspell(); B=TR; upbutton(TRUE); return;
case 0x240d:
if(SP[6])
{
if(rotate++>2) rotate=0;
sound(130); drawspell(); temp=9999+SP[24]+rotate;
SetPort(mainwin); BackColor(whiteColor); iconhand=NIL; iconhand=GetCIcon(temp);
if(iconhand)
{
PlotCIcon(&spellrect,iconhand);
CopyBits(&((*iconhand)->iconBMap),&gmaps_bm,&((*iconhand)->iconPMap.bounds),&bigspellrect,0,NIL);
DisposeCIcon(iconhand);
}
RGBBackColor(&greycolor); drawspell();
}
break;
case 0x0863:
B.top=369; B.bottom=B.top+18; B.left=471; B.right=B.left+49;
downbutton(TRUE); infocombat=TRUE; TR=B;
centercharupspell:
sound(147); aimindex=lightthresh; centerfield(pos[charup][0],pos[charup][1]);
drawspell(); combatupdate2(charup); B=TR; upbutton(TRUE); return;
case 0x3120: case 0x4c03:
launch:
B.top=327; B.bottom=B.top+39; B.left=471; B.right=B.left+49;
downbutton(TRUE);
if(!targetnum) { combaterrors(1); goto pass; }
if((SP[23]>1)&&(!checkrange(charup,spellx,spelly))) { combaterrors(2); goto pass; }
gQuit33=TRUE; drawspell(); C[charup].pad3d-=12;
if(C[charup].pad3d<0) C[charup].pad3d=0;
if(SP[27]==9) C[charup].pad3b_odd-=2;
else C[charup].pad3b_odd=0;
cast(targetnum,charup); cleartarget();
if(C[charup].pad3b_odd>1) combatupdate2(charup);
return;
case 0x1174:
B.top=327; B.bottom=B.top+18; B.left=364; B.right=B.left+49;
downbutton(TRUE);
if(checkrange(charup,spellx,spelly))
{
temptarget=abs(field[fieldx+spellx][fieldy+spelly]);
if((SP[0]+SP[1])>0)
{
if(!cansee(pos[charup][0],pos[charup][1],spellx,spelly)) { combaterrors(3); goto pass; }
}
if(SP[23]>1)
{
target[0][0]=fieldx+spellx; target[0][1]=fieldy+spelly;
targetnum++; updatespell(1); upbutton(TRUE); goto launch;
}
else if(((temptarget<111)&&(!SP[24]))||((temptarget>110)&&(SP[24])))
{
for(t=0;t<7;t++)
{
if(((target[t][0]==temptarget)&&(!SP[24]))||((SP[24])&&(target[t][0]==fieldx+spellx)&&(target[t][1]==fieldy+spelly)))
{
sound(144); drawspell();
if(!SP[24]) { bodyground(temptarget,0); drawbody(temptarget,0,0); }
else
{
TR.top=32*spelly; TR.left=32*spellx; TR.bottom=TR.top+32; TR.right=TR.left+32;
fastplot(temptarget,TR,0,0);
if((MP.m.size==1)||(MP.m.size==3)) { TR.top-=32; TR.bottom-=32; fastplot(field[fieldx+spellx][fieldy+spelly-1],TR,0,0); }
if(MP.m.size>1) { TR.left-=32; TR.right-=32; TR.top+=32; TR.bottom+=32; fastplot(field[fieldx+spellx-1][fieldy+spelly],TR,0,0); }
if(MP.m.size==3) { TR.top-=32; TR.bottom-=32; fastplot(field[fieldx+spellx-1][fieldy+spelly-1],TR,0,0); }
}
for(tt=t;tt<6;tt++) { target[tt][0]=target[tt+1][0]; target[tt][1]=target[tt+1][1]; }
target[6][0]=-1; target[6][1]=-1; targetnum--;
updatespell(1); drawspell(); upbutton(TRUE); goto getnewtarget;
}
}
if((((temptarget<9)&&(!SP[24]))||((SP[24])&&(temptarget>109)))&&(targetnum<numoftar))
{
if(SP[27]==9) missileset(dx,dy);
if(!SP[24]) { target[targetnum][0]=temptarget; target[targetnum][1]=1; }
else
{
bad=FALSE;
hit0=abs(field[fieldx+spellx][fieldy+spelly]);
hit1=abs(field[fieldx+spellx-1][fieldy+spelly-1]);
hit2=abs(field[fieldx+spellx][fieldy+spelly-1]);
hit3=abs(field[fieldx+spellx-1][fieldy+spelly]);
size=MP.m.size;
if(twixt(hit0,land_solid_min,land_solid_max)||(hit0<111)) bad=TRUE;
if((size==1)||(size==3)) if(twixt(hit2,land_solid_min,land_solid_max)||(hit2<111)) bad=TRUE;
if(size>1) if(twixt(hit3,land_solid_min,land_solid_max)||(hit3<111)) bad=TRUE;
if(size==3) if(twixt(hit1,land_solid_min,land_solid_max)||(hit1<111)) bad=TRUE;
if(!bad) { target[targetnum][0]=fieldx+spellx; target[targetnum][1]=fieldy+spelly; }
else goto error;
}
sound(145); targetnum++; updatespell(1);
TR.top=32*spelly; TR.left=32*spellx;
if(SP[24]) { if((MP.m.size==1)||(MP.m.size==3)) TR.top-=16; if(MP.m.size>1) TR.left-=16; }
TR.bottom=TR.top+32; TR.right=TR.left+32;
}
else if(targetnum<numoftar)
{
if(SP[27]==9) missileset(dx,dy);
sound(145); target[targetnum][0]=temptarget; target[targetnum][1]=2;
targetnum++; updatespell(1);
size=0;
if(temptarget>9) size=M[temptarget-10].m.size;
TR.top=32*MN[temptarget-10][1]; TR.left=32*MN[temptarget-10][0];
if((size==1)||(size==3)) TR.top-=16;
if(size>1) TR.left-=16;
TR.bottom=TR.top+32; TR.right=TR.left+32;
}
else { combaterrors(5); goto pass; }
}
else { error: combaterrors(4); goto pass; }
drawspell(); iconhand=NIL; iconhand=GetCIcon(12032);
if(iconhand) { PlotCIcon(&TR,iconhand); DisposeCIcon(iconhand); }
drawspell(); upbutton(TRUE);
}
else combaterrors(2);
break;
}
break;
}
pass:
if((spellx!=spellxold)||(spelly!=spellyold))
{
drawspell();
showspell.top=spelly*32-98; showspell.left=spellx*32-98;
showspell.right=showspell.left+224; showspell.bottom=showspell.top+224;
oldspellx=spellx; oldspelly=spelly;
drawspell(); spellxold=spellx; spellyold=spelly;
}
}
if(inspell33) drawspell();
}
if((G==charmainbut)&&(abs(point.v/50)<=charnum))
{
SetPort(mainwin); charselectnew=point.v/50;
B.top=charselectnew*50; B.bottom=B.top+50; B.left=330; B.right=B.left+50;
ploticon3(129,B);
if(charselectnew==charselectold)
{
ploticon3(130,B); in(); viewcharacter(charselectnew,0);
updatemain(FALSE,-1); combatupdate2(charup); updatecontrols(); SetRect(&B,0,0,0,0);
}
else sound(660);
charselectold=charselectnew; FlushEvents(everyEvent,0);
if(C[charselectnew].inbattle)
{
centerfield(pos[charselectnew][0],pos[charselectnew][1]);
for(t=0;t<12;t++) { bodyground(charselectnew,0); drawbody(charselectnew,0,0); }
SetPort(mainwin); ploticon3(130,B);
}
else { SetPort(mainwin); ploticon3(130,B); }
}
if(G==movelook)
{
forcemove:
if(!inwindow(charup))
{
if(inspell33) goto centercharupspell;
if((pos[charup][0]+deltax+fieldx<3)||(pos[charup][1]+deltay+fieldy<3)||
(pos[charup][0]+deltax+fieldx>86)||(pos[charup][1]+deltay+fieldy>86))
goto canflee;
key=0x0863; checkkeypad(0); deltax=deltay=0; return;
}
if(lastshown!=charup) combatupdate2(charup);
if(!PtInRect(point,&backrect)) { SetCCursor(sword); lastdir=20; }
else updatearrow(0);
if((poss)||(C[charup].condition[25]))
{
if(checkforenemy(1)) C[charup].target=enemy[0];
else if(C[charup].target<0)
{
getnewt:
temp=randrange(0,109);
if(((temp<6)&&(C[temp].traiter!=C[charup].traiter)&&(C[temp].inbattle))||
((temp>9)&&(C[charup].traiter!=M[temp-10].m.traiter)&&(M[temp-10].m.stamina>0)))
C[charup].target=temp;
else goto getnewt;
}
temptarget=C[charup].target;
if(temptarget<9) { targetx=pos[temptarget][0]; targety=pos[temptarget][1]; }
else { targetx=MN[temptarget-10][0]; targety=MN[temptarget-10][1]; }
deltax=deltay=0;
if(targetx<pos[charup][0]) deltax=-1;
if(targetx>pos[charup][0]) deltax=1;
if(targety<pos[charup][1]) deltay=-1;
if(targety>pos[charup][1]) deltay=1;
if(C[charup].condition[0]) { deltax*=-1; deltay*=-1; }
goto moveforward;
}
if(!key)
{
deltax=deltay=0;
if(point.v<pos[charup][1]*32) deltay--;
if(point.v>pos[charup][1]*32+32) deltay++;
if(point.h<pos[charup][0]*32) deltax--;
if(point.h>pos[charup][0]*32+32) deltax++;
}
key=0;
if(Q[lightthresh]<9)
{
if((pos[charup][0]+deltax+fieldx<3)||(pos[charup][1]+deltay+fieldy<3)||
(pos[charup][0]+deltax+fieldx>86)||(pos[charup][1]+deltay+fieldy>86))
{
canflee:
deltax=deltay=0;
if((pos[charup][0]+deltax+fieldx<1)||(pos[charup][1]+deltay+fieldy<1)||
(pos[charup][0]+deltax+fieldx>88)||(pos[charup][1]+deltay+fieldy>88))
{
flashmessage("Sorry...This PCs position forces him to flee from battle.",100,100,0,6000);
goto forceflee;
}
if(question(5,6))
{
forceflee:
bodyground(charup,0); bodyfield(charup);
Q[lightthresh]=C[charup].position=pos[charup][0]=pos[charup][1]=-1;
C[charup].inbattle=0; updatelight(charup,FALSE);
reply33=FALSE;
for(t=0;t<=charnum;t++) if((C[t].inbattle)&&(!C[t].traiter)) reply33=TRUE;
if(!reply33)
{
killmon=numenemy;
for(t=0;t<100;t++) { M[t].m.traiter=0; M[t].m.stamina=1; }
flee_helper(2);
}
getup(FALSE); return;
}
}
}
moveforward:
pass=hit=-1; beenattacked=C[charup].pad1a;
checkforenemy(0); checkforenemy(1);
loopposs:
if(((poss)||(C[charup].condition[25]))&&(hit>-1))
{
if((pass++>20)||(C[charup].pad3d<0)) { checkforenemy(0); C[charup].pad1b=TRUE; getup(FALSE); return; }
else { deltax=-2+Rand(3); deltay=-2+Rand(3); }
}
hit=abs(field[pos[charup][0]+deltax+fieldx][pos[charup][1]+deltay+fieldy]);
cost=getmovecost(hit);
if(hit<111)
{
if(((hit<9)&&(C[charup].traiter!=C[hit].traiter))||((hit>9)&&(M[hit-10].m.traiter!=C[charup].traiter)))
{
attackfriendhere:
if(!C[charup].toggle) { if(C[charup].armor[2]) loaditem(C[charup].armor[2]); }
else if(C[charup].armor[15]) loaditem(C[charup].armor[15]);
else goto noweapon;
if(item.sp2>1100)
{
loadspell2(item.sp2);
if((SP[27]==9)&&(SP[26]==9)&&(C[charup].toggle))
{
if(checkforenemy(1))
{
if(poss) { toweap(charup); G=movelook; goto noweapon; }
if(autoswitchmelee) goto gomelee;
SetPort(look); ForeColor(blackColor); BackColor(whiteColor); warn(39); key=1; return;
}
}
}
noweapon:
C[charup].pad3d-=3; C[charup].pad3b_odd-=2;
if(C[charup].pad3d<0) C[charup].pad3d=0;
combatupdate(charup); attack(charup,hit);
/* Changed in 3.3: clear attacks if character died, redraw pict 207 */
if(C[charup].stamina<1) C[charup].pad3b_odd=0;
SetPort(mainwin); pict(207,spellrect); return;
}
if((poss)||(C[charup].condition[25])) goto loopposs;
if(hit==Q[lightthresh]) return;
if(noattackfriend) return;
if(question(2,1))
{
if((hit>10)&&(!M[hit-10].m.traiter)) { M[hit-10].m.traiter++; numenemy++; }
goto attackfriendhere;
}
return;
}
if(twixt(hit,land_solid_min,land_solid_max))
{
if((!poss)&&(!C[charup].condition[25])) sound(-129);
else goto loopposs;
}
else if(C[charup].pad3d-cost>-1)
{
if(checkforenemy(2)) { getup(FALSE); return; }
C[charup].pad3d-=cost;
if(C[charup].pad1a!=beenattacked) updatecontrols();
bodyground(charup,0);
field[pos[charup][0]+fieldx][pos[charup][1]+fieldy]=(unsigned char)C[charup].pad2_10;
C[charup].pad2_10=field[pos[charup][0]+fieldx+deltax][pos[charup][1]+fieldy+deltay];
field[pos[charup][0]+fieldx+deltax][pos[charup][1]+fieldy+deltay]=charup;
pos[charup][0]+=deltax; pos[charup][1]+=deltay;
drawbody(charup,0,0); sound(-90); collide(charup,FALSE);
if(C[charup].stamina<1) { C[charup].pad3d=C[charup].pad3b_odd=0; return; }
}
else { if(checkforenemy(2)) { getup(FALSE); return; } }
combatupdate(charup);
if((pos[charup][0]<2)||(pos[charup][0]>7)||(pos[charup][1]<2)||(pos[charup][1]>7))
centerfield(pos[charup][0],pos[charup][1]);
if((C[charup].pad3d-cost<0)||((deltax==0)&&(deltay==0)))
{
if((poss)||(C[charup].condition[25])) goto loopposs;
sound(-130);
}
if(checkforenemy(0)) getup(FALSE);
}
}
