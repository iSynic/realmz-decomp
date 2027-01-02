/* Realmz 6.1.2 -- drawbody.c */

/**************************** drawbody *************************/
void drawbody(short body, short force, short where)
{
	char size = 0;
	Rect bound;
	Boolean helpless = FALSE;

	/* 6.1.2/8.0.7 PICT 302 (640x640): ally/enemy highlight tiles live at y=384..416 (+128 helpless) */
	bound.top = 384;
	bound.left = 480;
	bound.right = 512;
	bound.bottom = 416;

	if ((!incombat) || (body < 0)) return;

	iconhand = NIL;

	if (body > 9)
	{
		if (monster[body - 10].stamina < 1) return;
		if (monster[body - 10].condition[1]) helpless = TRUE;
		size = monster[body - 10].size;
		temp = monster[body - 10].f62;
		if (monster[body - 10].lr == 1) temp += 308;
		iconhand = GetCIcon(temp);
		bodyrect.top = 32 * monpos[body - 10][1];
		bodyrect.left = 32 * monpos[body - 10][0];
		if (monster[body - 10].traiter)
		{
			bound.left += 64;
			bound.right += 64;
		}
	}
	else
	{
		if (c[body].stamina < 1) return;
		if (c[body].condition[1]) helpless = TRUE;
		iconhand = GetCIcon(c[body].iconid + c[body].iconset * 500);
		bodyrect.top = 32 * pos[body][1];
		bodyrect.left = 32 * pos[body][0];
		if (c[body].traiter)
		{
			bound.left += 64;
			bound.right += 64;
		}
	}

	bodyrect.bottom = bodyrect.top + 32;
	bodyrect.right = bodyrect.left + 32;

	if ((size == 1) || (size == 3))
	{
		bodyrect.top -= 32;
		bound.top -= 32;
	}
	if (size > 1)
	{
		bodyrect.left -= 32;
		bound.left -= 32;
	}

	SetPort(look);
	if ((body == q[lightthresh]) || (force) || (helpless))
	{
		if (helpless)
		{
			bound.top += 128;
			bound.bottom += 128;
		}
		if (!where)
			CopyBits(*gthePixels_bm, &look->portBits, &bound, &bodyrect, 0, NIL);
		else
			CopyBits(*gthePixels_bm, *gbuff1, &bound, &bodyrect, 0, NIL);
		if (helpless)
		{
			bound.top -= 128;
			bound.bottom -= 128;
		}
	}

	if ((!where) && (iconhand))
		PlotCIcon(&bodyrect, iconhand);
	else if (iconhand)
	{
		SetPort(mainwin);
		PlotCIcon(&itemRect, iconhand);
		SetPort(look);
		CopyMask((BitMap *)&((*iconhand)->iconPMap), &((*iconhand)->iconMask), *gbuff1,
			&((*iconhand)->iconPMap.bounds), &((*iconhand)->iconPMap.bounds), &bodyrect);
	}
	if (iconhand) DisposeCIcon(iconhand);
}
