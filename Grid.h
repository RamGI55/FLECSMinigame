//
// Created by PC on 30-Oct-26.
//

#ifndef FLECSMINIGAMES_GRID_H
#define FLECSMINIGAMES_GRID_H
#include "Components.h"
#include <flecs.h>
#include <iostream>

using namespace Components;

void RegisterSystems (flecs::world& ecs)
{
    /*ecs.system<GridSize>()
        .kind(flecs::OnStore)
        .each('DrawGrid');*/
}


static void DrawGrid(flecs::iter &it, int i, GridSizeComp& gs)
{

}


#endif //FLECSMINIGAMES_GRID_H