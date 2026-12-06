#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char *argv[])
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Triangle", 800, 600, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

    SDL_Vertex vert[3];

    // Верхняя вершина (красная)
    vert[0].position.x = 400; vert[0].position.y = 150;
    vert[0].color.r = 1.0f; vert[0].color.g = 0.0f; vert[0].color.b = 0.0f; vert[0].color.a = 1.0f;

    // Левая нижняя (синяя)
    vert[1].position.x = 200; vert[1].position.y = 450;
    vert[1].color.r = 0.0f; vert[1].color.g = 0.0f; vert[1].color.b = 1.0f; vert[1].color.a = 1.0f;

    // Правая нижняя (зелёная)
    vert[2].position.x = 600; vert[2].position.y = 450;
    vert[2].color.r = 0.0f; vert[2].color.g = 1.0f; vert[2].color.b = 0.0f; vert[2].color.a = 1.0f;

    bool quit = false;
    SDL_Event ev;

    while (!quit) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) quit = true;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_RenderGeometry(renderer, NULL, vert, 3, NULL, 0);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}