/*

	Rectangle interface that has 4 vertexes

*/

#IFNDEF RECTANGLE_H
#DEFINE RECTANGLE_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>

struct Rectangle;

SDL_Vertex create_red_vertex(int posX, int posY);
struct Rectangle create_red_rectangle(int posX, int posY, int width, int height);
void move_rectangle(struct Rectangle* rt, int x, int y);

#ENDIF // RECTANGLE_H