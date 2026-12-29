/*
 * Canary globals compiled into carre.c slot so canary_match.c accesses them as
 * true cross-unit extern globals under THINK C 5.0.1 Far DATA (CREL) mode,
 * matching Realmz 1.2.2's variables.h architecture.
 */

short tempselection;
short delayspeed;

void dummy_carre(void)
{
}
