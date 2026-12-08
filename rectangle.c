#include "rectangle.h"

struct Rectangle {
	SDL_Vertex v0;
	SDL_Vertex v1;
	SDL_Vertex v2;
	SDL_Vertex v3;
};

SDL_Vertex create_red_vertex(int posX, int posY) {
	SDL_Vertex vert;
	
	vert.position.x = posX;
	vert.position.y = posY;
	vert.color.r = 1.0f;
	vert.color.g = 0.0f;
	vert.color.b = 0.0f;
	vert.color.a = 1.0f;
	
	return vert;
}

struct Rectangle create_red_rectangle(int posX, int posY, int width, int height) {
	struct Rectangle rt;

	rt.v0 = create_red_vertex(posX, posY);
	rt.v1 = create_red_vertex(posX, posY + height);
	rt.v2 = create_red_vertex(posX + width, posY + height);
	rt.v3 = create_red_vertex(posX + width, posY);

	return rt;
}

void move_rectangle(struct Rectangle* rt, int x, int y) {
	rt->v0.position.x += x;
	rt->v0.position.y += y;
	rt->v1.position.x += x;
	rt->v1.position.y += y;
	rt->v2.position.x += x;
	rt->v2.position.y += y;
	rt->v3.position.x += x;
	rt->v3.position.y += y;
}