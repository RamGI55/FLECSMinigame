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
    // Space (Drop) is handled by TestSpawn for now.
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

inline void SpawnTetromino(flecs::world &ecs)
{
    ReservePiece& reserve = ecs.get_mut<ReservePiece>();
    const TetrisBoardComponent& board = ecs.get<TetrisBoardComponent>();

    ActivePiece p{};
    p.type     = GetNextTetromino(reserve);
    p.rotation = 0;
    p.x        = GridCols / 2 - 2;
    p.y        = 0;

    if (!BlockFits(board, p, p.rotation, p.x, p.y))
    {
        ecs.add<GameOver>();
    }

    ecs.set<ActivePiece>(p);
}

inline void TestSpawn(flecs::iter& it, size_t, const InputModificationComp& imc)
{
    if (imc.pressed & Drop)
    {
        flecs::world w = it.world();
        SpawnTetromino(w);
    }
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

    // in InputSystem(ecs):
    ecs.system<const InputModificationComp>("TestSpawn")
        .term_at(0).src<InputModificationComp>()
        .kind(flecs::OnUpdate)
        .each(TestSpawn);

}


#endif // FLECSMINIGAMES_INPUTSYSTEM_H
