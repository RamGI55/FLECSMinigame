
#include <flecs.h>
#include <SDL3/SDL.h>
#include "Components.h"
#include "Grid.h"

using namespace Components;

static flecs::world ecs; 
static SDL_Renderer* renderer;
static SDL_Window* window = NULL;

// Singleton - should work in the different game set - InputComponent
void MoveBlock (flecs::iter* it)
{
	const bool* keyState = SDL_GetKeyboardState(NULL);

	// input - must de-coupled from game logic.
	if (keyState[SDL_SCANCODE_UP]) {
		SDL_Log("Up");
	}
	if (keyState[SDL_SCANCODE_DOWN]) {
		SDL_Log("Down");
	}
	if (keyState[SDL_SCANCODE_LEFT]) {
		SDL_Log("Left");
	}
	if (keyState[SDL_SCANCODE_RIGHT]) {
		SDL_Log("Right");
	}

	if (keyState[SDL_SCANCODE_SPACE])
	{
		SDL_Log("Space");
	}
}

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

void GameOverScene(flecs::iter* it, size_t, GameOverScreen& screen)
{
	// Save the player's stats - Name and score.

	flecs::world ecsRef = flecs::world().get_world();
	ChangeScene(ecsRef);

}

void TextRenderingSystem(flecs::iter* it, size_t, TextRendering& text)
{

}

void InitialisingGrid()
{

}


bool ClearRow()
{
	return false;
}


void DrawBlock(flecs::iter* it, TetrominoShape shape)
{
}


void SystemCall()
{
	ecs.system()
		.each(MoveBlock);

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


	// Initalising Flecs Web API to monitoring list of the entity.

	ecs.component<WindowSizeComp>().add(EcsSingleton);
	ecs.set<WindowSizeComp>({850, 1000});

	ecs.component<GridComponent>().add(EcsSingleton);
	ecs.set<GridComponent>({150, 100 , 36, 36, 12, 20});

	// Generate Tetromino - use prefabs.
	flecs::entity TetrominoPrefab = ecs.entity()
	.add(flecs::Prefab);

	const WindowSizeComp& cs = ecs.get<WindowSizeComp>();

	if(!SDL_CreateWindowAndRenderer("FLECSMINIGAME", cs.x, cs.y, 0, &window, &renderer))
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Cannot Init Window :%s \n", SDL_GetError());
		SDL_Quit();
		return -1;
	}

	// Renderer is valid only after SDL_CreateWindowAndRenderer succeeds;
	// set() copies the pointer, so this must come after creation.
	ecs.component<RendererComp>().add(EcsSingleton);
	ecs.set<RendererComp>({ renderer });

	RegisterSystems(ecs);

	bool IsRunning = true;
	SystemCall();

	// Get the tick.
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
		}

		// Clear first so systems' drawing (e.g. DrawGrid in OnStore) isn't wiped.
		SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
		SDL_RenderClear(renderer);

		// TODO : MAIN LOGIC LOOP NEED TO RUN IN TICK
		ecs.progress();   // once per frame, outside the event loop, returns bool but not nessersary to be instanited, should be in the tick loop.

		SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
		SDL_RenderPresent(renderer);
	}

	return Quit();

}





