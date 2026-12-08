#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>

#include "rectangle.h"
#include "triangle.h"

int init(void);
void end(void);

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
	
	struct Triangle tr = create_green_triangle(100, 100, 100, 100);
	struct Rectangle rt = create_red_rectangle(200, 200, 100, 100);	

	while(!quit) {
		while(SDL_PollEvent(&ev)) {
			if (ev.type == SDL_EVENT_QUIT) quit = 1;
			else if (ev.type == SDL_EVENT_KEY_DOWN) {
				if (ev.key.scancode == SDL_SCANCODE_RIGHT) {
					move_triangle(&tr, 20, 0);
				} else if (ev.key.scancode == SDL_SCANCODE_LEFT) {
					move_triangle(&tr, -20, 0);
				}  else if (ev.key.scancode == SDL_SCANCODE_UP) {
					move_triangle(&tr, 0, -20);
				} else if (ev.key.scancode == SDL_SCANCODE_DOWN) {
					move_triangle(&tr, 0, 20);
				} else if (ev.key.scancode == SDL_SCANCODE_D) {
					move_rectangle(&rt, 20, 0);
				} else if (ev.key.scancode == SDL_SCANCODE_A) {
					move_rectangle(&rt, -20, 0);
				} else if (ev.key.scancode == SDL_SCANCODE_W) {
					move_rectangle(&rt, 0, -20);
				} else if (ev.key.scancode == SDL_SCANCODE_S) {
					move_rectangle(&rt, 0, 20);
				}
			}
		}
	
		
	
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);
		SDL_RenderGeometry(renderer, NULL, (SDL_Vertex*)&tr, 3, NULL, 0);
		
		unsigned int indices[6] = { 0, 1, 2, 0, 2, 3 };
		SDL_RenderGeometry(renderer, NULL, (SDL_Vertex*)&rt, 4, indices, 6);
		SDL_RenderPresent(renderer);
	}
	
	SDL_DestroyRenderer(renderer);    	
	SDL_DestroyWindow(window);
	
    return 0;
}