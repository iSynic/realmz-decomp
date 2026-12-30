/* Realmz 3.3 -- emptyque.c */

/************************** emptyque (CODE 15 + 0x3AF0, 86B) *****************************/
void emptyque(void)
{
	short t;

	doingque = 1;
	for (t = 0; t < todoqueindex; t++) {
		if (todoque33[t].doorid) killbody(0, t + 1);
		todoque33[t].doorid = 0;
	}
	doingque = quetodo = todoqueindex = 0;
}
