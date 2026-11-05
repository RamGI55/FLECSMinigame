//
// Created by PC on 05-Nov-26.
//

#ifndef FLECSMINIGAMES_TETROMINOSYSTEM_H
#define FLECSMINIGAMES_TETROMINOSYSTEM_H
#include <flecs.h>
#include "Components.h"
#include "Helper.h"
#include "SDL3/SDL_render.h"

using namespace Components;

inline void DrawCell (SDL_Renderer* rd, const GridComponent& g, int col, int row, SDL_Color colour)
{
    SDL_FRect r {float (g.x + col * g.GridWidth + 1),
                float (g.y + row * g.GridHeight + 1),
                float(g.GridWidth - 2),
                float(g.GridHeight - 2)
    };
    SDL_SetRenderDrawColor(rd, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderFillRect(rd, &r);
}

inline void DrawBoard (const RendererComp& rd, const GridComponent&g, const TetrisBoardComponent& bc)
{
    for (int y = 0; y < GridRows; y++)
    {
        for (int x = 0; x < GridCols; x++)
        {
            if (uint8_t v = bc.grid[y][x])
            {
                DrawCell(rd.renderer, g, x, y, TetrominoColours[v-1]);
            }
        }
    }
}

inline void DrawActiveBlock(const RendererComp& rd, const GridComponent& g, const ActivePiece& ap)
{
    const uint16_t m = TetrominoShapes[(int)ap.type][ap.rotation];
    for (int i = 0 ; i < 16 ; ++i )
    {
        if (!(m& (0x8000 >> i) )) // skip the cell if that is empty.
        {
            continue;
        }
        const int x = ap.x + i % 4;
        const int y = ap.y + i / 4;
        if (y >=0)
        {
            DrawCell(rd.renderer, g, x, y, TetrominoColours[(int)ap.type]);
        }
    }
}

inline bool BlockFits (const TetrisBoardComponent& bc, const ActivePiece& ap, uint8_t Rot, int posX, int posY)
{
    const uint16_t m = TetrominoShapes[(int)ap.type][Rot];
    for (int i =0 ; i< 16; i++)
    {
        if (!(m & (0x8000 >> i) )) continue;
        // Get the position from active piece
        const int x = posX + i % 4;
        const int y = posY + i / 4;

        if (x < 0 || x >= GridCols || y >= GridRows ) // does out of boundary?
        {
            return false;
        }
        if (y >= 0 && bc.grid[y][x]) // does have locked block?
        {
            return false;
        }
    }
    return true;
}

inline void TryRotateBlock(const TetrisBoardComponent& bc, ActivePiece& ap)
{
    const uint8_t nextRot = (ap.rotation + 1) & 3; // 0 -> 1 -> 2 -> 3 -> 0
    for (int dx : {0, -1, 1, -2, 2})
    {
        if (BlockFits(bc, ap, nextRot, ap.x + dx, ap.y))
        {
            ap.rotation = nextRot;
            ap.x += dx;
            return;
        }
    }
}

inline void SetReserve(ReservePiece& r)
{
    for (int i = 0; i < 7 ; ++i)
    {
        r.orders[i] = (TetrominoType)i;
    }
    for (int i = 6 ; i >0 ; --i)
    {
        int j = GenerateRandomInt(0, i);
        std::swap(r.orders[i], r.orders[j]);
    }
    r.next = 0; // set the first Reserve order.
}

inline TetrominoType GetNextTetromino(ReservePiece& r)
{
    if (r.next >= 7)  // if the reserve set doesn't initialise.
    {
        SetReserve(r);
    }
    return r.orders[r.next++];
}

inline void LockTheBlock(TetrisBoardComponent& bc, const ActivePiece& ap)
{

}

// Render systems. Register after Grid.h's RegisterSystems so blocks draw on top of grid lines.
inline void RegisterTetrominoSystems(flecs::world& ecs)
{
    ecs.system<const RendererComp, const GridComponent, const TetrisBoardComponent>("DrawBoard")
        .term_at(0).src<RendererComp>()
        .term_at(1).src<GridComponent>()
        .term_at(2).src<TetrisBoardComponent>()
        .kind(flecs::OnStore)
        .each(DrawBoard);

    ecs.system<const RendererComp, const GridComponent, const ActivePiece>("DrawActiveBlock")
        .term_at(0).src<RendererComp>()
        .term_at(1).src<GridComponent>()
        .term_at(2).src<ActivePiece>()
        .kind(flecs::OnStore)
        .each(DrawActiveBlock);
}




#endif //FLECSMINIGAMES_TETROMINOSYSTEM_H