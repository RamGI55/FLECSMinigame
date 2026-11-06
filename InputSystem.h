//
// Created by PC on 01-Nov-26.
//
#ifndef FLECSMINIGAMES_INPUTSYSTEM_H
#define FLECSMINIGAMES_INPUTSYSTEM_H

#include <flecs.h>
#include "Components.h"
#include "TetrominoSystem.h"

using namespace Components;

inline void MovingPiece(const InputModificationComp& imc, const TetrisBoardComponent& tbc, ActivePiece& p)
{
    if (imc.pressed & Left && BlockFits(tbc, p, p.rotation, p.x -1, p.y))
    {
        --p.x;
    }
    if (imc.pressed & Right && BlockFits(tbc, p, p.rotation, p.x +1, p.y))
    {
        ++p.x;
    }
    if (imc.pressed & Down && BlockFits(tbc, p, p.rotation, p.x, p.y + 1))
    {
        ++p.y;
    }
    if (imc.pressed & Rotate)
    {
        TryRotateBlock(tbc, p);
    }
}

inline void RecongiseInput(InputModificationComp& imc)
{
    const bool* k = SDL_GetKeyboardState(NULL);

    uint8_t now = 0;
    if (k[SDL_SCANCODE_LEFT]) now |= Left;
    if (k[SDL_SCANCODE_RIGHT]) now |= Right;
    if (k[SDL_SCANCODE_DOWN]) now |= Down;
    if (k[SDL_SCANCODE_UP]) now |= Rotate;
    if (k[SDL_SCANCODE_SPACE]) now |= Drop;

    imc.pressed = now & ~imc.held;
    imc.held = now;
}

inline void InputSystem(flecs::world &ecs)
{
    ecs.system<InputModificationComp>("InputPolling")
        .term_at(0).src<InputModificationComp>()
        .kind(flecs::OnLoad)
        .each(RecongiseInput);

    ecs.system<const InputModificationComp, const TetrisBoardComponent, ActivePiece>("MovingPiece")
        .term_at(0).src<InputModificationComp>()
        .term_at(1).src<TetrisBoardComponent>()
        .term_at(2).src<ActivePiece>()
        .kind(flecs::OnUpdate)
        .each(MovingPiece);

}


#endif // FLECSMINIGAMES_INPUTSYSTEM_H
