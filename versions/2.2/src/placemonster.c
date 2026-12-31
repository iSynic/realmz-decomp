/* Realmz 2.0.4 -- placemonster.c */

/****************************** placemonster (CODE 8 + 0x16E6, 302B) *************************/
/* Stamp monster `mon` (1x1, 1x2, 2x1, or 2x2 by size) onto field[][] and save underlying tiles. */
void placemonster(x, y, mon)
char x;
char y;
char mon;
{
	x += fieldx;
	y += fieldy;
	size = monster[mon].size;
	monster[mon].underneath[1][1] = field[x][y];
	field[x][y] = mon + 10;
	if (size == 3) {
		monster[mon].underneath[0][0] = field[x - 1][y - 1];
		field[x - 1][y - 1] = -(mon + 10);
	} else {
		monster[mon].underneath[0][0] = 0;
	}
	if (size == 1 || size == 3) {
		monster[mon].underneath[1][0] = field[x][y - 1];
		field[x][y - 1] = -(mon + 10);
	} else {
		monster[mon].underneath[1][0] = 0;
	}
	if (size > 1) {
		monster[mon].underneath[0][1] = field[x - 1][y];
		field[x - 1][y] = -(mon + 10);
	} else {
		monster[mon].underneath[0][1] = 0;
	}
}
