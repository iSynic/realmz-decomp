/* Realmz 6.1.2+ -- loadsavedgame_seg06.c */

/****************************** loadsavedgame (delegates to load in loadsavedgame.c) *********/
/* Updated in 6.1.2+: delegate to load() so handlemenuchoice.c uses the 6.1.2+ loader        */
/* (currentscenario > 10 unregistered check, checkforerrors, 20 opts, RLMZ - 5, 800x600).    */
short loadsavedgame(void)
{
	return load();
}
