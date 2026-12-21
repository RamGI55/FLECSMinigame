//
// Created by PC on 01-Nov-26.
//

#ifndef FLECSMINIGAMES_GAMESYSTEM_H
#define FLECSMINIGAMES_GAMESYSTEM_H

#include <flecs.h>
#include "Components.h"
#include "Helper.h"

using namespace Components;

inline void AddScore(flecs::world& ecs, PlayerComp pc, int s)
{
	pc.score += s; 
}

inline int32_t GetScore(PlayerComp pc)
{
	return pc.score; 
}


#endif // FLECSMINIGAMES_GAMESYSTEM_H
