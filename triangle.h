/*

	Triangle interface that has 3 vertexes

*/

#IFNDEF RECTANGLE_H
#DEFINE RECTANGLE_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>

struct Triangle;

SDL_Vertex create_green_vertex(int posX, int posY);
struct Triangle create_green_triangle(int posX, int posY, int width, int height);
void move_triangle(struct Triangle* tr, int x, int y);

#ENDIF // RECTANGLE_H