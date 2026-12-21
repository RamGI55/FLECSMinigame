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
    if (k[SDL_SCANCODE_P]) now |= Pause;

    imc.pressed = now & ~imc.held;
    imc.held = now;
}

inline void PauseGame(flecs::iter& it, size_t, const InputModificationComp& imc)
{
    flecs::world ecs = it.stage();
    if (!(imc.pressed & Pause))
        return; 

    if (imc.pressed & Pause)
    {
        if (ecs.has<Paused>())
        {
            ecs.remove<Paused>();
        }
        else
        {
            ecs.add<Paused>();
        }
    }
}

inline void InputSystem(flecs::world &ecs)
{

    ecs.system<InputModificationComp>("InputPolling")
        .term_at(0).src<InputModificationComp>()
        .kind(flecs::OnLoad)
        .each(RecongiseInput);

    ecs.system< const InputModificationComp>("PauseGame")
        .term_at(0).src<InputModificationComp>()
        .without<GameOver>().src<GameOver>()
        .without<KeyboardTyping>().src<KeyboardTyping>()
        .kind(flecs::OnUpdate)
        .each(PauseGame);

    ecs.system<const InputModificationComp, const TetrisBoardComponent, ActivePiece>("MovingPiece")
        .term_at(0).src<InputModificationComp>()
        .term_at(1).src<TetrisBoardComponent>()
        .term_at(2).src<ActivePiece>()
        .without<Paused>().src<Paused>()
        .without<GameOver>().src <GameOver>()
        .kind(flecs::OnUpdate)
        .each(MovingPiece);
}


#endif // FLECSMINIGAMES_INPUTSYSTEM_H
