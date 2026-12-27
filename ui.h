#ifndef RUZTPI_UI_H
#define RUZTPI_UI_H
#include "edu.h"
#include <cairo.h>
typedef struct { int x,y,w,h,what,value; } Button;
void paint(const State *s,cairo_surface_t *surface);
Button hit(int x,int y);
#endif
