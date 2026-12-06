#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>

int init(void);
void end(void);
struct Triangle;
SDL_Vertex create_green_vertex(int posX, int posY);
struct Triangle create_green_triangle(int posX, int posY, int width, int height);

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