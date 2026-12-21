//
// Created by PC on 01-Nov-26.
//

#ifndef FLECSMINIGAMES_GAMESYSTEM_H
#define FLECSMINIGAMES_GAMESYSTEM_H

#include <flecs.h>
#include <fstream>

#include "Components.h"
#include "Helper.h"

using namespace Components;

inline void AddScore(PlayerComp pc, const int s)
{
	pc.score += s; 
}

inline int32_t GetScore(PlayerComp pc)
{
	return pc.score; 
}

inline void GameOverScreen(flecs::iter it, const RendererComp& rd)
{
	// enter the name and record the game over
	flecs::world w = it.stage();

	const PlayerComp& pc = w.get<PlayerComp>();
	uint32_t score = pc.score;
	char* playerName;


	// For the text input
	// Need to activate text input.
	// Limits name text size (10 max.)
	// Restrict non-english input - ASCII input only.
	// Set the text input area.
}

inline void GetPlayerName (const char* name, PlayerComp& pc)
{

}

inline void OnGameOver(flecs::entity e)
{
	// one time event in gameover event.
	const WindowsComp& w = e.world().get<WindowsComp>();
	SDL_StartTextInput(w.window); // one time event in game over.

}

inline void OnPostGameOver(flecs::entity e)
{
	const PlayerComp& pc  = e.world().get<PlayerComp>();
	std::ofstream("HighScore.txt") << pc.score << "," << pc.playerName << "\n";
}

inline void GameSystem(flecs::world &ecs)
{
	ecs.observer()
	.with<GameOver>()
	.event(flecs::OnAdd)
	.each([](flecs::entity e) {
	SDL_Log("[frame %lld] GameOver really added",
		(long long)e.world().get_info()->frame_count_total);   // breakpoint here
		});
}

#endif // FLECSMINIGAMES_GAMESYSTEM_H
