#include "triangle.h"

struct Triangle {
	SDL_Vertex v0;
	SDL_Vertex v1;
	SDL_Vertex v2;
};

SDL_Vertex create_green_vertex(int posX, int posY) {
	SDL_Vertex vert;
	vert.position.x = posX;
	vert.position.y = posY;
	vert.color.r = 0.0f;
	vert.color.g = 1.0f;
	vert.color.b = 0.0f;
	vert.color.a = 1.0f;
	
	return vert;
}

struct Triangle create_green_triangle(int posX, int posY, int width, int height) {
	struct Triangle tr;
	
	tr.v0 = create_green_vertex(posX, posY);
	tr.v1 = create_green_vertex(posX + width / 2, posY + height);
	tr.v2 = create_green_vertex(posX + width, posY);
	return tr;
}

void move_triangle(struct Triangle* tr, int x, int y) {
	tr->v0.position.x += x;
	tr->v0.position.y += y;
	tr->v1.position.x += x;
	tr->v1.position.y += y;
	tr->v2.position.x += x;
	tr->v2.position.y += y;
}