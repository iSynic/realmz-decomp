/*
* Realmz 1.2.2 - CODE 4 unit A (combatchoice, 0xA0040184, 14,094 bytes)
*
* Main combat action dispatcher: handles melee/missile toggle, character/monster
* info buttons, turning undead, auto-bandage/AI movement, wand/scroll/item use,
* spell targeting loop, portrait selection, fleeing, swapping, and melee attacks.
*/
#include "realmz_globals.h"
#define NIL 0L
/* Extra CODE 4 unit A globals (defined in code04_a_stubs.c) */
extern ControlHandle gCurCtrl;
extern ControlHandle melee;
extern ControlHandle monsterbut;
extern ControlHandle showitems;
extern ControlHandle turn;
extern ControlHandle condition;
extern ControlHandle attacks;
extern ControlHandle campbut;
extern ControlHandle combatitem;
extern ControlHandle itemsbut;
extern ControlHandle castspellsbut;
extern ControlHandle charmainbut;
extern ControlHandle movelook;
extern char lastshown;
extern char infocombat;
extern char rotate;
extern char numenemy;
extern short itemused;
extern char target[7][2];
extern char range[60];
extern char track[60];
extern char enemy[10];
extern char poss;
extern char deltay;
extern short key;
extern char aimindex;
extern char oldspellx, oldspelly;
extern Rect showspell;
extern Rect spell;
extern Rect backrect;
extern Rect buttons;
extern Rect bigspellrect;
extern BitMap gmaps_bm;
extern MonsterRecord monpick;
extern Handle myMenuBar;
extern MenuHandle gSound;
extern MenuHandle gSpeed;
extern unsigned char land_solid_min, land_solid_max;
/* Prototypes */
extern void combatinfo(short tempold);
extern void combatupdate(short body);
extern void combatupdate2(short body);
extern void drawbody(short body, short force, short where);
extern void dropitem(short who, short id, short num, short snd);
extern void downbutton(short mode);
extern void upbutton(short mode);
extern void sound(short id);
extern void loaditem(short id);
extern void loadspell2(short id);
extern void in(void);
extern void out(void);
extern void viewcharacter(short who, short mode);
extern void beast(short who, short mode);
extern void centerstage(short dir);
extern void updatecontrols(void);
extern void showcondition(short a, short b, short mode);
extern void showcondition2(short who, short mode);
extern void ploticon3(short id, Rect r);
extern short inwindow(short who);
extern void centerfield(short x, short y);
extern short getscroll(void);
extern void flashmessage(char *msg, short x, short y, short a, short b);
extern void updatepictbox(short who, short mode);
extern short Rand(short max);
extern void killbody(short who);
extern void showresults(short who, short a, short b);
extern void spelleffect(short who);
extern short tomissle(short who);
extern void toweap(short who);
extern short checkforenemy(short mode);
extern void warn(short code);
extern short getrange(short who, short tr, short mode);
extern short randrange(short lo, short hi);
extern short twixt(short val, short lo, short hi);
extern void showspellinfo(void);
extern void finddxdy(short a, short b);
extern void cast(short n, short who);
extern void items(void);
extern short cancast(short who);
extern void cleartarget(void);
extern void castspell(void);
extern void updatemain(short a, short b);
extern void updatecharshort(short who);
extern void getfilename(char *name);
extern void drawspell(void);
extern void resolvespell(void);
extern void updatespell(short mode);
extern short direction(double dx, double dy);
extern void showtargets(short mode);
extern void showrange(void);
extern short checkrange(short who, short x, short y);
extern void combaterrors(short code);
extern short cansee(short x1, short y1, short x2, short y2);
extern void missileset(double dx, double dy);
extern void bodyground(short who, short mode);
extern void fastplot(short tile, Rect r, short a, short b);
extern void checkkeypad(void);
extern void updatearrow(short mode);
extern short question(short a, short b);
extern void bodyfield(short who);
extern void updatelight(short who, short mode);
extern void flee_helper(short mode);
extern void getup(short mode);
extern short getmovecost(short tile);
extern void collide(short who, short mode);
extern void attack(short a, short b);
/************************** combatchoice ***************************/
void combatchoice(void)
{
FILE *fp;
short hit, temptarget, hit0, hit1, hit2, hit3, itemnum;
float dx, dy;
char targetx, targety, pass, temptemp, shottry;
long oldtick;
char t, tt, cost, spellindex, sumsize, rotateindex;
Rect targetrect;
char spellxold, spellyold;
char temp;
Boolean bad, skipload, beenattacked;
CCrsrHandle compassnew;
rotateindex = 0;
skipload = 0;
targetnum = numoftar = spellindex = size = cost = rotate = 0;
oldtick = TickCount();
SetPort(mainwin);
/* Melee / missile weapon toggle */
if (gCurCtrl == melee)
{
buttonrect = (*melee)->contrlRect;
downbutton(TRUE);
sound(141);
temp = c[charup].pad6a2;
if (c[charup].pad6a2)
{
if (!c[charup].armor[2]) c[charup].weaponsound = 38;
else
{
loaditem(c[charup].armor[2]);
c[charup].weaponsound = item.sound;
}
c[charup].pad6a2 = 0;
}
else
{
if (c[charup].armor[15]) c[charup].pad6a2 = 1;
}
if (temp != c[charup].pad6a2) combatupdate2(charup);
else sound(6000);
}
/* Monster / character detail view */
if (gCurCtrl == monsterbut)
{
buttonrect = (*monsterbut)->contrlRect;
in();
downbutton(TRUE);
if (lastshown > 9) beast(lastshown, 2);
else viewcharacter(lastshown, 0);
out();
centerstage(0);
combatupdate2(lastshown);
updatecontrols();
}
/* Show items / equipment */
if (gCurCtrl == showitems)
{
buttonrect = (*showitems)->contrlRect;
downbutton(TRUE);
SetPort(look);
if (lastshown < 9) showcondition(lastshown, lastshown, 1);
else showcondition2(lastshown, 1);
upbutton(TRUE);
}
if (gCurCtrl == turn) goto forceturn;
/* Show active conditions */
if (gCurCtrl == condition)
{
buttonrect = (*condition)->contrlRect;
downbutton(TRUE);
if (lastshown < 9) showcondition(lastshown, lastshown, 0);
else showcondition2(lastshown, 0);
upbutton(TRUE);
}
/* Show monster attacks */
if (gCurCtrl == attacks)
{
if (lastshown > 9)
{
buttonrect = (*attacks)->contrlRect;
downbutton(TRUE);
beast(lastshown, 0);
if (inwindow(charup)) combatupdate2(lastshown);
}
else sound(6000);
}
/* Auto-move / camp button */
if (gCurCtrl == campbut)
{
ploticon3(129, (*campbut)->contrlRect);
sound(141);
if (!inwindow(charup))
{
if (inspell) goto centercharupspell;
else centerfield(pos[charup][0], pos[charup][1]);
}
c[charup].condition[25]++;
}
/* Scroll case / view spells */
if (gCurCtrl == viewspellsbut)
{
ploticon3(129, (*viewspellsbut)->contrlRect);
if (getscroll())
{
combatupdate2(charup);
updatecontrols();
skipload = TRUE;
gCurCtrl = NIL;
goto wand;
}
else
{
gCurCtrl = NIL;
combatupdate2(charup);
updatecontrols();
}
}
/* Auto-control: bandage bleeders & turn undead */
if ((c[charup].condition[25]) && (!c[charup].traiter))
{
gCurCtrl = movelook;
if ((c[charup].condition[25] > 0) && (!c[charup].condition[0]))
{
for (t = 0; t <= charnum; t++)
{
if (c[t].bleeding)
{
flashmessage("Bandaging wounded character.", 30, 100, 120, 10105);
c[t].bleeding = FALSE;
SetPort(mainwin);
updatepictbox(t, TRUE);
c[charup].pad3b_odd = 0;
return;
}
}
forceturn:
if ((undead) && (!c[charup].traiter) && (!c[charup].hasturned) &&
((c[charup].caste == 7) || ((c[charup].caste == 3) && (c[charup].level > 3))))
{
buttonrect.top = 333;
buttonrect.left = 526;
buttonrect.bottom = 383;
buttonrect.right = 559;
ploticon3(135, buttonrect);
c[charup].hasturned = TRUE;
temptemp = c[charup].level;
if (c[charup].caste == 3) temptemp -= 3;
flashmessage("Attempting to turn any undead.", 30, 100, 120, 659);
for (t = 0; t < nummon; t++)
{
if (((monster[t].type1) || (monster[t].pad2a_0[0])) &&
(monster[t].traiter) && (monster[t].attacks[5][3]) &&
(monster[t].stamina > 0))
{
tempid = 70 - temptemp * 10 + 5 * (unsigned char)monster[t].pad0_0;
hit = Rand(100) - tempid;
if (hit > 0)
{
if (hit < 30)
{
undead--;
monster[t].stamina = 0;
killbody(t + 10);
}
else
{
numenemy--;
undead--;
sound(630);
showresults(t + 10, -13, 0);
monster[t].traiter = c[charup].traiter;
spelleffect(t + 10);
}
}
}
}
c[charup].pad3b_odd = 0;
return;
}
}
}
/* Auto-control missile vs melee selection */
if (c[charup].condition[25])
{
if (!tomissle(charup))
{
temp = c[charup].pad6a2;
toweap(charup);
if (c[charup].pad6a2 != temp) combatupdate2(charup);
gCurCtrl = movelook;
}
else
{
gCurCtrl = combatitem;
c[charup].pad6a2 = 1;
}
}
/* Use equipped weapon/wand/missile special */
if ((gCurCtrl == combatitem) && (lastshown == q[lightthresh]))
{
if (!c[charup].pad6a2) loaditem(c[charup].armor[2]);
else loaditem(c[charup].armor[15]);
if (item.sp2 > 1100)
{
loadspell2(item.sp2);
if ((spellinfo[27] == 9) && (spellinfo[26] == 9))
{
if (checkforenemy(1))
{
SetPort(look);
ForeColor(blackColor);
BackColor(whiteColor);
warn(39);
return;
}
}
if (!c[charup].pad6a2) itemused = c[charup].armor[2];
else itemused = c[charup].armor[15];
skipload = TRUE;
gCurCtrl = itemsbut;
powerlevel = abs(item.sp1);
if (powerlevel == 8) powerlevel = Rand(7);
for (itemnum = 0; itemnum < c[charup].numitems; itemnum++)
{
if ((c[charup].items[itemnum].id == c[charup].armor[2 + (13 * c[charup].pad6a2)]) &&
(c[charup].items[itemnum].equip)) break;
}
shottry = 0;
if (c[charup].condition[25])
{
spellrange = abs(spellinfo[0] + spellinfo[1] * powerlevel);
if (!getrange(charup, c[charup].traiter, FALSE)) goto notargets;
tryover:
temp = c[charup].target;
if (temp < 0) goto getnew;
if (temp < 6)
{
if ((c[temp].traiter != c[charup].traiter) && (c[temp].inbattle)) goto keepmoving;
else goto getnew;
}
else if ((temp > 9) && (c[charup].traiter != monster[temp - 10].traiter) &&
(monster[temp - 10].stamina > 0))
{
keepmoving:
if (twixt(temp, 6, 9)) goto getnew;
c[charup].target = temp;
target[0][0] = temp;
if (shottry++ > 5)
{
notargets:
shottry = target[0][1] = targetx = targety = 0;
goto forcemove;
}
if (temp < 9)
{
target[0][1] = 1;
targetx = pos[temp][0];
targety = pos[temp][1];
}
else
{
target[0][1] = 2;
targetx = monpos[temp - 10][0];
targety = monpos[temp - 10][1];
}
if (range[temp] > spellrange) goto tryover;
if (c[charup].items[itemnum].charge > 0)
{
c[charup].items[itemnum].charge--;
c[charup].load -= item.pad60[0];
}
if ((!c[charup].items[itemnum].charge) && (item.pad60[1]))
dropitem(charup, itemused, itemnum, 1);
inspell = TRUE;
combatupdate2(charup);
showspellinfo();
inspell = FALSE;
finddxdy(charup, target[0][0]);
targetnum = 1;
c[charup].pad3d -= 12;
if (c[charup].pad3d < 0) c[charup].pad3d = 0;
if (spellinfo[27] == 9) c[charup].pad3b_odd -= 2;
else c[charup].pad3b_odd = 0;
cast(targetnum, charup);
if (c[charup].pad3b_odd > 1) combatupdate(charup);
return;
}
else
{
getnew:
c[charup].target = randrange(0, 59);
goto tryover;
}
}
else
{
if (c[charup].items[itemnum].charge > 0)
{
c[charup].items[itemnum].charge--;
c[charup].load -= item.pad60[0];
}
if ((!c[charup].items[itemnum].charge) && (item.pad60[1]))
dropitem(charup, itemused, itemnum, 1);
}
}
else
{
sound(6000);
return;
}
}
/* Items button */
if (gCurCtrl == itemsbut)
{
if (!skipload)
{
sound(141);
ploticon3(129, (*itemsbut)->contrlRect);
in();
items();
out();
combatupdate2(charup);
centerfield(pos[charup][0], pos[charup][1]);
updatecontrols();
SetMenuBar(myMenuBar);
InsertMenu(gSound, -1);
InsertMenu(gSpeed, -1);
DrawMenuBar();
}
if (itemused)
{
if ((twixt(itemused, 104, 108)) && (!c[charup].armor[10]))
{
inspell = 0;
itemused = 0;
warn(40);
return;
}
c[lastshown].pad3d = 0;
combatupdate(lastshown);
skipload = inspell = TRUE;
combatupdate2(lastshown);
goto wand;
}
}
/* Cast spells button & interactive spell targeting loop */
if (gCurCtrl == castspellsbut)
{
if (!cancast(charup)) return;
ploticon3(129, (*castspellsbut)->contrlRect);
sound(141);
cleartarget();
scribing = 1;
castspell();
wand:
spellrange = abs(spellinfo[0] + powerlevel * spellinfo[1]);
if (!skipload)
{
updatemain(TRUE, -1);
updatecharshort(charup);
combatupdate2(charup);
updatecontrols();
}
if (castnum < 0) return;
if (spellinfo[25] == 58)
{
sumsize = spellinfo[24] * 2 + 1;
getfilename("Data MD");
if ((fp = fopen(filename, "rb")) != NULL)
{
do {
do {
templong = randrange(0, 160);
fseek(fp, templong * sizeof(monpick), SEEK_SET);
fread(&monpick, sizeof(monpick), 1, fp);
} while (!monpick.attacks[5][3]);
} while ((unsigned char)monpick.pad0_0 > sumsize);
fclose(fp);
}
spellinfo[24] = monpick.size + 1;
}
if (spellinfo[23] < 1) numoftar = powerlevel;
else numoftar = 1;
showspellinfo();
if ((spellrange == 0) && (spellinfo[23] < 8)) spellinfo[23] = 5;
if (spellinfo[23] == 5)
{
target[0][0] = pos[charup][0] + fieldx;
target[0][1] = pos[charup][1] + fieldy;
targetnum = 1;
spellx = pos[charup][0];
spelly = pos[charup][1];
inspell = TRUE;
goto launch;
}
if (spellinfo[23] > 8)
{
for (t = 0; t < 60; t++) track[t] = 0;
if (spellinfo[23] == 9)
{
for (t = 0; t <= charnum; t++)
if ((!c[t].traiter) && (c[t].inbattle)) track[t] = TRUE;
for (t = 0; t < nummon; t++)
if ((!monster[t].traiter) && (monster[t].stamina > 0)) track[t + 10] = TRUE;
}
else
{
for (t = 0; t <= charnum; t++)
if ((c[t].traiter) && (c[t].inbattle)) track[t] = TRUE;
for (t = 0; t < nummon; t++)
if ((monster[t].traiter) && (monster[t].stamina > 0)) track[t + 10] = TRUE;
}
inspell = TRUE;
c[charup].pad3d -= 12;
if (c[charup].pad3d < 0) c[charup].pad3d = 0;
if (spellinfo[27] == 9) c[charup].pad3b_odd -= 2;
else c[charup].pad3b_odd = 0;
resolvespell();
cleartarget();
if (c[charup].pad3b_odd > 1) combatupdate2(charup);
return;
}
GetMouse(&point);
oldspellx = spellx = point.h / 32;
oldspelly = spelly = point.v / 32;
showspell.top = spelly * 32 - 98;
showspell.left = spellx * 32 - 98;
showspell.right = showspell.left + 224;
showspell.bottom = showspell.top + 224;
drawspell();
gQuit = FALSE;
while (gQuit == FALSE)
{
SetPort(mainwin);
GetMouse(&point);
spellx = point.h / 32;
spelly = point.v / 32;
if (spellx > 9) spellx = 9;
if (spelly > 9) spelly = 9;
getnewtarget:
updatespell(0);
backfromrange:
WaitNextEvent(everyEvent, &gTheEvent, 0L, NIL);
if (TickCount() - oldtick > 7)
{
SetPort(mainwin);
if (spellinfo[6])
{
compassnew = GetCCursor(156 + rotateindex++);
if (rotateindex > 7) rotateindex = 0;
SetCCursor(compassnew);
DisposeCCursor(compassnew);
}
ForeColor(blackColor);
if ((spellinfo[27] != 9) || (!spellinfo[26]))
{
iconhand = GetCIcon(11992 + spellinfo[19] * 8 + spellindex++);
if (spellindex > 7) spellindex = 0;
}
else
{
dx = spellx - pos[charup][0];
dy = spelly - pos[charup][1];
iconhand = NIL;
iconhand = GetCIcon(11992 + spellinfo[19] * 8 + direction(dx, dy));
}
EraseRect(&spell);
if (iconhand)
{
PlotCIcon(&spell, iconhand);
DisposeCIcon(iconhand);
}
oldtick = TickCount();
}
switch (gTheEvent.what)
{
case mouseDown:
if (gTheEvent.modifiers == 256)
{
buttonrect.top = 366;
buttonrect.left = 364;
buttonrect.bottom = 384;
buttonrect.right = 466;
downbutton(TRUE);
if (inspell) drawspell();
combatinfo(charup);
compassnew = GetCCursor(147 + numoftar - targetnum);
SetCCursor(compassnew);
DisposeCCursor(compassnew);
showtargets(0);
if (inspell) drawspell();
upbutton(TRUE);
goto pass;
}
if (PtInRect(point, &backrect))
{
centerfield(point.h / 32, point.v / 32);
drawspell();
}
else if (PtInRect(point, &buttons))
{
key = 0;
buttonrect.top = 327;
buttonrect.bottom = buttonrect.top + 18;
buttonrect.left = 417;
buttonrect.right = buttonrect.left + 49;
if (PtInRect(point, &buttonrect)) key = 0x0061;
buttonrect.top = 369;
buttonrect.bottom = buttonrect.top + 18;
buttonrect.left = 364;
buttonrect.right = buttonrect.left + 49;
if (PtInRect(point, &buttonrect)) key = 0x2d6e;
oldspellx = oldspelly = spellx = spelly = 5;
buttonrect.left = 417;
buttonrect.right = buttonrect.left + 49;
if (PtInRect(point, &buttonrect)) key = 0x2370;
buttonrect.left = 471;
buttonrect.right = buttonrect.left + 49;
if (PtInRect(point, &buttonrect)) key = 0x0863;
buttonrect.top = 327;
buttonrect.bottom = buttonrect.top + 39;
if (PtInRect(point, &buttonrect)) key = 0x3120;
if (key) goto gotkey;
else sound(-142);
}
else sound(-142);
break;
case keyDown:
key = gTheEvent.message;
gotkey:
switch (key)
{
case 0x0061: /* abort */
buttonrect.top = 327;
buttonrect.left = 417;
buttonrect.bottom = 345;
buttonrect.right = 466;
downbutton(TRUE);
inspell = infocombat = FALSE;
gQuit = TRUE;
SetCCursor(sword);
c[charup].pad3d -= 12;
if (c[charup].pad3d < 0) c[charup].pad3d = 0;
if (spellinfo[27] == 9) c[charup].pad3b_odd -= 2;
else c[charup].pad3b_odd = 0;
combatupdate2(charup);
return;
case 0x0f72: /* reveal range */
buttonrect.top = 346;
buttonrect.left = 364;
buttonrect.bottom = 364;
buttonrect.right = 466;
downbutton(TRUE);
drawspell();
showrange();
centerfield(5, 5);
drawspell();
goto backfromrange;
case 0x2d6e: /* next */
buttonrect.top = 369;
buttonrect.left = 364;
buttonrect.bottom = 387;
buttonrect.right = 413;
downbutton(TRUE);
targetrect = buttonrect;
centerstage(1);
drawspell();
buttonrect = targetrect;
upbutton(TRUE);
break;
case 0x2370: /* previous */
buttonrect.top = 369;
buttonrect.left = 417;
buttonrect.bottom = 387;
buttonrect.right = 466;
downbutton(TRUE);
targetrect = buttonrect;
centerstage(-1);
drawspell();
buttonrect = targetrect;
upbutton(TRUE);
break;
case 0x240d: /* return: rotate spell */
if (spellinfo[6])
{
if (rotate++ > 2) rotate = 0;
sound(130);
drawspell();
SetPort(mainwin);
BackColor(whiteColor);
iconhand = GetCIcon(9999 + spellinfo[24] + rotate);
if (iconhand)
{
PlotCIcon(&spellrect, iconhand);
CopyBits(&((*iconhand)->iconBMap), &gmaps_bm,
&((*iconhand)->iconPMap.bounds), &bigspellrect, 0, NIL);
DisposeCIcon(iconhand);
}
RGBBackColor(&greycolor);
drawspell();
}
break;
case 0x0863: /* center on charup */
buttonrect.top = 369;
buttonrect.left = 471;
buttonrect.bottom = 387;
buttonrect.right = 520;
downbutton(TRUE);
infocombat = TRUE;
targetrect = buttonrect;
centercharupspell:
sound(147);
aimindex = lightthresh;
centerfield(pos[charup][0], pos[charup][1]);
drawspell();
combatupdate2(charup);
buttonrect = targetrect;
upbutton(TRUE);
break;
case 0x3120: /* space: launch */
launch:
buttonrect.top = 327;
buttonrect.left = 471;
buttonrect.bottom = 366;
buttonrect.right = 520;
downbutton(TRUE);
if (!targetnum)
{
combaterrors(1);
goto pass;
}
if ((spellinfo[23] > 1) && (!checkrange(charup, spellx, spelly)))
{
combaterrors(2);
goto pass;
}
gQuit = TRUE;
drawspell();
c[charup].pad3d -= 12;
if (c[charup].pad3d < 0) c[charup].pad3d = 0;
if (spellinfo[27] == 9) c[charup].pad3b_odd -= 2;
else c[charup].pad3b_odd = 0;
cast(targetnum, charup);
cleartarget();
if (c[charup].pad3b_odd > 1) combatupdate2(charup);
return;
case 0x1174: /* target */
buttonrect.top = 327;
buttonrect.left = 364;
buttonrect.bottom = 345;
buttonrect.right = 413;
downbutton(TRUE);
if (checkrange(charup, spellx, spelly))
{
temptarget = abs(field[fieldx + spellx][fieldy + spelly]);
if ((spellinfo[0] + spellinfo[1]) > 0)
{
if (!cansee(pos[charup][0], pos[charup][1], spellx, spelly))
{
combaterrors(3);
goto pass;
}
}
if (spellinfo[23] > 1)
{
target[0][0] = fieldx + spellx;
target[0][1] = fieldy + spelly;
targetnum++;
updatespell(1);
upbutton(TRUE);
goto launch;
}
else if (((temptarget < 61) && (!spellinfo[24])) ||
((temptarget > 60) && (spellinfo[24])))
{
for (t = 0; t < 7; t++)
{
if (((target[t][0] == temptarget) && (!spellinfo[24])) ||
((spellinfo[24]) && (target[t][0] == fieldx + spellx) &&
(target[t][1] == fieldy + spelly)))
{
sound(144);
drawspell();
if (!spellinfo[24])
{
bodyground(temptarget, 0);
drawbody(temptarget, 0, 0);
}
else
{
targetrect.top = 32 * spelly;
targetrect.left = 32 * spellx;
targetrect.bottom = targetrect.top + 32;
targetrect.right = targetrect.left + 32;
fastplot(temptarget, targetrect, 0, 0);
if ((monpick.size == 1) || (monpick.size == 3))
{
targetrect.top -= 32;
targetrect.bottom -= 32;
fastplot(field[fieldx + spellx][fieldy + spelly - 1], targetrect, 0, 0);
}
if (monpick.size > 1)
{
targetrect.top += 32;
targetrect.bottom += 32;
targetrect.left -= 32;
targetrect.right -= 32;
fastplot(field[fieldx + spellx - 1][fieldy + spelly], targetrect, 0, 0);
}
if (monpick.size == 3)
{
targetrect.top -= 32;
targetrect.bottom -= 32;
fastplot(field[fieldx + spellx - 1][fieldy + spelly - 1], targetrect, 0, 0);
}
}
for (tt = t; tt < 6; tt++)
{
target[tt][0] = target[tt + 1][0];
target[tt][1] = target[tt + 1][1];
}
target[6][0] = -1;
target[6][1] = -1;
targetnum--;
updatespell(1);
drawspell();
upbutton(TRUE);
goto getnewtarget;
}
}
if ((((temptarget < 9) && (!spellinfo[24])) ||
((spellinfo[24]) && (temptarget > 59))) && (targetnum < numoftar))
{
if (spellinfo[27] == 9) missileset(dx, dy);
if (!spellinfo[24])
{
target[targetnum][0] = temptarget;
target[targetnum][1] = 1;
}
else
{
bad = FALSE;
hit0 = abs(field[fieldx + spellx][fieldy + spelly]);
hit1 = abs(field[fieldx + spellx - 1][fieldy + spelly - 1]);
hit2 = abs(field[fieldx + spellx][fieldy + spelly - 1]);
hit3 = abs(field[fieldx + spellx - 1][fieldy + spelly]);
size = monpick.size;
if (twixt(hit0, land_solid_min, land_solid_max) || (hit0 < 61)) bad = TRUE;
if ((size == 1) || (size == 3))
if (twixt(hit2, land_solid_min, land_solid_max) || (hit2 < 61)) bad = TRUE;
if (size > 1)
if (twixt(hit3, land_solid_min, land_solid_max) || (hit3 < 61)) bad = TRUE;
if (size == 3)
if (twixt(hit1, land_solid_min, land_solid_max) || (hit1 < 61)) bad = TRUE;
if (!bad)
{
target[targetnum][0] = fieldx + spellx;
target[targetnum][1] = fieldy + spelly;
}
else goto error;
}
sound(145);
targetnum++;
updatespell(1);
targetrect.top = 32 * spelly;
targetrect.left = 32 * spellx;
if (spellinfo[24])
{
if ((monpick.size == 1) || (monpick.size == 3)) targetrect.top -= 16;
if (monpick.size > 1) targetrect.left -= 16;
}
targetrect.bottom = targetrect.top + 32;
targetrect.right = targetrect.left + 32;
}
else if (targetnum < numoftar)
{
if (spellinfo[27] == 9) missileset(dx, dy);
sound(145);
target[targetnum][0] = temptarget;
target[targetnum][1] = 2;
targetnum++;
updatespell(1);
size = 0;
if (temptarget > 9) size = monster[temptarget - 10].size;
targetrect.top = 32 * monpos[temptarget - 10][1];
targetrect.left = 32 * monpos[temptarget - 10][0];
if ((size == 1) || (size == 3)) targetrect.top -= 16;
if (size > 1) targetrect.left -= 16;
targetrect.bottom = targetrect.top + 32;
targetrect.right = targetrect.left + 32;
}
else
{
combaterrors(5);
goto pass;
}
}
else
{
error:
combaterrors(4);
goto pass;
}
drawspell();
iconhand = GetCIcon(12032);
if (iconhand)
{
PlotCIcon(&targetrect, iconhand);
DisposeCIcon(iconhand);
}
drawspell();
upbutton(TRUE);
}
else combaterrors(2);
break;
}
break;
}
pass:
if ((spellx != spellxold) || (spelly != spellyold))
{
drawspell();
showspell.top = spelly * 32 - 98;
showspell.left = spellx * 32 - 98;
showspell.right = showspell.left + 224;
showspell.bottom = showspell.top + 224;
oldspellx = spellx;
oldspelly = spelly;
drawspell();
spellxold = spellx;
spellyold = spelly;
}
}
if (inspell) drawspell();
}
/* Party portrait click */
if ((gCurCtrl == charmainbut) && (abs(point.v / 50) <= charnum))
{
SetPort(mainwin);
charselectnew = point.v / 50;
buttonrect.top = charselectnew * 50;
buttonrect.bottom = buttonrect.top + 50;
buttonrect.left = 330;
buttonrect.right = 380;
ploticon3(129, buttonrect);
if (charselectnew == charselectold)
{
ploticon3(130, buttonrect);
in();
viewcharacter(charselectnew, 0);
updatemain(FALSE, -1);
combatupdate2(charup);
updatecontrols();
SetRect(&buttonrect, 0, 0, 0, 0);
}
else sound(660);
charselectold = charselectnew;
if (c[charselectnew].inbattle)
{
centerfield(pos[charselectnew][0], pos[charselectnew][1]);
for (t = 0; t < 12; t++)
{
bodyground(charselectnew, 0);
drawbody(charselectnew, 0, 0);
}
SetPort(mainwin);
ploticon3(130, buttonrect);
}
else
{
SetPort(mainwin);
ploticon3(130, buttonrect);
}
}
/* Movement / melee / fleeing */
if (gCurCtrl == movelook)
{
forcemove:
if (!inwindow(charup))
{
if (inspell) goto centercharupspell;
if ((pos[charup][0] + deltax + fieldx < 3) || (pos[charup][1] + deltay + fieldy < 3) ||
(pos[charup][0] + deltax + fieldx > 86) || (pos[charup][1] + deltay + fieldy > 86))
goto canflee;
key = 0x0863;
checkkeypad();
deltax = deltay = 0;
return;
}
if (lastshown != charup) combatupdate2(charup);
if (!PtInRect(point, &backrect))
{
SetCCursor(sword);
lastdir = 20;
}
else updatearrow(0);
if ((poss) || (c[charup].condition[25]))
{
if (checkforenemy(1)) c[charup].target = enemy[0];
else if (c[charup].target < 0)
{
getnewt:
hit = randrange(0, 59);
if ((hit < 6) && (c[hit].traiter != c[charup].traiter) && (c[hit].inbattle))
c[charup].target = hit;
else if ((hit > 9) && (monster[hit - 10].traiter != c[charup].traiter) &&
(monster[hit - 10].stamina > 0))
c[charup].target = hit;
else goto getnewt;
}
temptarget = c[charup].target;
if (temptarget < 9)
{
targetx = pos[temptarget][0];
targety = pos[temptarget][1];
}
else
{
targetx = monpos[temptarget - 10][0];
targety = monpos[temptarget - 10][1];
}
deltax = deltay = 0;
if (targetx < pos[charup][0]) deltax = -1;
if (targetx > pos[charup][0]) deltax = 1;
if (targety < pos[charup][1]) deltay = -1;
if (targety > pos[charup][1]) deltay = 1;
if (c[charup].condition[0])
{
deltax = -deltax;
deltay = -deltay;
}
goto moveforward;
}
if (!key)
{
deltax = deltay = 0;
if (point.v < pos[charup][1] * 32) deltay--;
if (point.v > pos[charup][1] * 32 + 32) deltay++;
if (point.h < pos[charup][0] * 32) deltax--;
if (point.h > pos[charup][0] * 32 + 32) deltax++;
}
key = 0;
if (q[lightthresh] < 9)
{
if ((pos[charup][0] + deltax + fieldx < 3) || (pos[charup][1] + deltay + fieldy < 3) ||
(pos[charup][0] + deltax + fieldx > 86) || (pos[charup][1] + deltay + fieldy > 86))
{
canflee:
deltax = deltay = 0;
if ((pos[charup][0] + fieldx < 1) || (pos[charup][1] + fieldy < 1) ||
(pos[charup][0] + fieldx > 88) || (pos[charup][1] + fieldy > 88))
{
flashmessage("Soory...This PCs position forces him to flee from battle.", 100, 100, 0, 6000);
goto forceflee;
}
if (question(5, 6))
{
forceflee:
bodyground(charup, 0);
bodyfield(charup);
q[lightthresh] = c[charup].position = pos[charup][0] = pos[charup][1] = -1;
c[charup].inbattle = 0;
updatelight(charup, FALSE);
reply = FALSE;
for (t = 0; t <= charnum; t++) if (c[t].inbattle) reply = TRUE;
if (!reply)
{
killmon = numenemy;
for (t = 0; t < 50; t++) monster[t].traiter = 0;
for (t = 0; t < 50; t++) monster[t].stamina = 1;
flee_helper(2);
}
getup(FALSE);
return;
}
}
}
moveforward:
pass = hit = -1;
beenattacked = c[charup].pad1a;
checkforenemy(0);
checkforenemy(1);
loopposs:
if (((poss) || (c[charup].condition[25])) && (hit > -1))
{
if ((pass++ > 20) || (c[charup].pad3d < 1))
{
checkforenemy(0);
c[charup].pad1b = TRUE;
getup(FALSE);
return;
}
else
{
deltax = -2 + Rand(3);
deltay = -2 + Rand(3);
}
}
hit = abs(field[pos[charup][0] + deltax + fieldx][pos[charup][1] + deltay + fieldy]);
cost = getmovecost(hit);
if (hit < 61)
{
if (((hit < 9) && (c[hit].traiter != c[charup].traiter)) ||
((hit > 9) && (monster[hit - 10].traiter != c[charup].traiter)))
{
attackfriendhere:
if (!c[charup].pad6a2)
{
if (c[charup].armor[2]) loaditem(c[charup].armor[2]);
}
else if (c[charup].armor[15]) loaditem(c[charup].armor[15]);
else goto noweapon;
if (item.sp2 > 1100)
{
loadspell2(item.sp2);
if ((spellinfo[27] == 9) && (spellinfo[26] == 9) && (c[charup].pad6a2))
{
if (checkforenemy(1))
{
if (poss)
{
toweap(charup);
gCurCtrl = movelook;
goto noweapon;
}
SetPort(look);
ForeColor(blackColor);
BackColor(whiteColor);
warn(39);
return;
}
}
}
noweapon:
c[charup].pad3d -= 12;
c[charup].pad3b_odd -= 2;
if (c[charup].pad3d < 0) c[charup].pad3d = 0;
combatupdate(charup);
attack(charup, hit);
SetPort(mainwin);
EraseRect(&spellrect);
return;
}
if ((poss) || (c[charup].condition[25])) goto loopposs;
if (hit == q[lightthresh]) return;
if (question(2, 1)) goto attackfriendhere;
return;
}
if (twixt(hit, land_solid_min, land_solid_max))
{
if ((!poss) && (!c[charup].condition[25])) sound(-129);
else goto loopposs;
}
else if (c[charup].pad3d - cost >= 0)
{
if (checkforenemy(2))
{
getup(FALSE);
return;
}
c[charup].pad3d -= cost;
if (c[charup].pad1a != beenattacked) updatecontrols();
bodyground(charup, 0);
field[pos[charup][0] + fieldx][pos[charup][1] + fieldy] = (unsigned char)c[charup].pad2_10;
c[charup].pad2_10 = field[pos[charup][0] + fieldx + deltax][pos[charup][1] + fieldy + deltay];
field[pos[charup][0] + fieldx + deltax][pos[charup][1] + fieldy + deltay] = charup;
pos[charup][0] += deltax;
pos[charup][1] += deltay;
drawbody(charup, 0, 0);
sound(-90);
collide(charup, FALSE);
if (c[charup].stamina < 1)
{
c[charup].pad3d = c[charup].pad3b_odd = 0;
return;
}
}
else
{
if (checkforenemy(2))
{
getup(FALSE);
return;
}
}
combatupdate(charup);
if ((pos[charup][0] < 2) || (pos[charup][0] > 7) ||
(pos[charup][1] < 2) || (pos[charup][1] > 7))
{
centerfield(pos[charup][0], pos[charup][1]);
}
if ((c[charup].pad3d - cost < 0) || ((deltax == 0) && (deltay == 0)))
{
if ((poss) || (c[charup].condition[25])) goto loopposs;
sound(-130);
}
if (checkforenemy(0)) getup(FALSE);
}
}
