#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>

int init(void);
void end(void);
struct Triangle;
SDL_Vertex create_green_vertex(int posX, int posY);
struct Triangle create_green_triangle(int posX, int posY, int width, int height);
void move_triangle(struct Triangle* tr, int x, int y);

int init(void) {
	int success = SDL_Init(SDL_INIT_VIDEO);
	if (!success) {
		SDL_Log("CANNOT INIT SDL3 LIB: %s\n", SDL_GetError());
	}
	return success;
}

void end(void) {
	SDL_Quit();
}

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

int main(int argc, char *argv[])
{
    if (!init()) {
		return 1;
	}
	
	atexit(end);
	
	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_CreateWindowAndRenderer("MyApp", 800, 600, 0, &window, &renderer);
	
	int quit = 0;
	SDL_Event ev;
	
	struct Triangle tr = create_green_triangle(200, 100, 400, 400);
	
	while(!quit) {
		while(SDL_PollEvent(&ev)) {
			if (ev.type == SDL_EVENT_QUIT) quit = 1;
			else if (ev.type == SDL_EVENT_KEY_DOWN) {
				if (ev.key.scancode == SDL_SCANCODE_RIGHT) {
					move_triangle(&tr, 20, 0);
				}
			}
		}
	
		
	
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);
		SDL_RenderGeometry(renderer, NULL, (SDL_Vertex*)&tr, 3, NULL, 0);
		SDL_RenderPresent(renderer);
	}
	
	SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
	
    return 0;
}