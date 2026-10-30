
#include <flecs.h>
#include <SDL3/SDL.h>
#include "Components.h"

using namespace Components;

static flecs::world ecs; 
static SDL_Renderer* renderer = NULL; 
static SDL_Window* window = NULL; 

int main(int argc, char* argv[])
{

	// Initialisation phase 
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_Log("SDL Init failed: %s", SDL_GetError());
		return -1;
	}

	ecs.component<CanvasSize>().add(EcsSingleton);
	ecs.set<CanvasSize>({850, 1000});

	ecs.component<TilemapSize>().add(EcsSingleton);
	ecs.set<TilemapSize>({10, 15});

	const CanvasSize& cs = ecs.get<CanvasSize>();
	

	if(!SDL_CreateWindowAndRenderer("FLECSMINIGAME", cs.x, cs.y, 0, &window, &renderer))
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Cannot Init Window :%s \n", SDL_GetError); 
	}
	SDL_Log("Canvas Size: %.2f x %.2f", cs.x, cs.y);

	bool IsRunning = true;
	const Uint64 now = SDL_GetTicks();
	// Main Game Loop 
	while (IsRunning)
	{
		SDL_Event event; 
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				IsRunning = false; 
			}
			SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
			SDL_RenderClear(renderer);
			SDL_RenderPresent(renderer);
		}
	}
	
	// End the application. 
	SDL_DestroyWindow(window);
	SDL_DestroyRenderer(renderer); 
	SDL_Quit();
	return 0; 
}

void Quit()
{
	
}

void DrawTheGrid()
{
	const auto& tetrisGrid = ecs.get<TilemapSize>();
	//Get window surface
	SDL_Surface* screenSurface = SDL_GetWindowSurface(window);
	
}
