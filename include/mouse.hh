#ifndef MOUSE_H
#define MOUSE_H

typedef struct mouse_t
{
	double xpos, ypos;
	double nxpos, nypos; // normalized

	bool clicked_left, clicked_right;
} mouse;

mouse m;

#endif

