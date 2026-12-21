
#include <flecs.h>
#include <SDL3/SDL.h>
#include "Components.h"
#include "Grid.h"
#include "InputSystem.h"
#include "TetrominoSystem.h"
#include <iostream>

using namespace Components;

static flecs::world ecs;
static SDL_Renderer* renderer;
static SDL_Window* window = NULL;

void ChangeScene(flecs::world& InWorld)
{
	// InWorld.delete_with(flecs::ChildOf, InWorld.entity<ScreenRoot());
}

// UI Systems.

void MenuScene(flecs::iter* it, size_t, MenuScreen& screen )
{
	flecs::world ecsRef = flecs::world().get_world();
	ChangeScene(ecsRef);

	flecs::entity button = ecsRef.entity("MenuScene")
							.add<UIButton>()
							.add<Interactable>()
							.add<ColourComp>()
							.add<Position>();

	// Set the button on the screen. SDL's responsiblity -> System

	flecs::entity buttonText = ecsRef.entity("Menu")
									.add<TextRendering>()
									.add<Position>();

}

void IngameMenu(flecs::iter* it, size_t, MenuScreen& screen)
{
	// Do not clear the scene, only menu should be popped up.
	// duplicate the UI over the in game
}

void DrawTheGrid()
{
	const auto& tetrisGrid = ecs.get<GridComponent>();
	//Get window surface
	SDL_Surface* screenSurface = SDL_GetWindowSurface(window);
}

int Quit()
{
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return EXIT_SUCCESS;
}

int main(int argc, char* argv[])
{

	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_Log("SDL Init failed: %s", SDL_GetError());
		return -1;
	}

	ecs.component<WindowSizeComp>().add(EcsSingleton);
	ecs.set<WindowSizeComp>({850, 1000});

	ecs.component<GridComponent>().add(EcsSingleton);
	ecs.set<GridComponent>({150, 100 , 36, 36, GridCols, GridRows});

	ecs.component<TetrisBoardComponent>().add(flecs::Singleton);
	ecs.set<TetrisBoardComponent>({});

	ecs.component<InputModificationComp>().add(EcsSingleton);
	ecs.set<InputModificationComp>({0,0});

	ecs.component<ReservePieces>().add(EcsSingleton);
	ecs.set<ReservePieces>({});

	ecs.set<ReservePiece>({});

	ecs.component<ActivePiece>()
		.member<TetrominoType>("type")
		.member<uint8_t>("rotation")
		.member<int16_t>("x")
		.member<int16_t>("y")
		.add(EcsSingleton);

	ecs.component<DropTimerComp>().add(EcsSingleton);
	ecs.set<DropTimerComp>({});

	ecs.component<GameOver>();
	ecs.component<Paused>();

	ecs.observer()
		.with<GameOver>()
		.event(flecs::OnAdd)
		.each([](flecs::entity e) {
		SDL_Log("[frame %lld] GameOver really added",
			(long long)e.world().get_info()->frame_count_total);   // breakpoint here
			});

	SpawnTetromino(ecs);
	InputSystem(ecs);

	const WindowSizeComp& cs = ecs.get<WindowSizeComp>();

	if(!SDL_CreateWindowAndRenderer("FLECSMINIGAME", cs.x, cs.y, 0, &window, &renderer))
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Cannot Init Window :%s \n", SDL_GetError());
		SDL_Quit();
		return -1;
	}

	ecs.component<RendererComp>().add(EcsSingleton);
	ecs.set<RendererComp>({ renderer });

	RegisterSystems(ecs);
	RegisterTetrominoSystems(ecs);

#ifndef NDEBUG
	// REST API + explorer (https://www.flecs.dev/explorer). Local machine only.
	ecs.import<flecs::stats>();
	ecs.set<flecs::Rest>({ 0, ecs_os_strdup("127.0.0.1"), nullptr });
#endif

	bool IsRunning = true;

	while (IsRunning) 
	{
		SDL_Event event;

		while (SDL_PollEvent(&event))
		{

			if (event.type == SDL_EVENT_QUIT)
			{
				IsRunning = false;
			}

			if (event.type == SDL_EVENT_TEXT_INPUT)
			{

			}
		}
		SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
		SDL_RenderClear(renderer);

		ecs.progress();

		SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
		SDL_RenderPresent(renderer);
	}

	return Quit();

}





