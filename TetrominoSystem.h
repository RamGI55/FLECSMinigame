//
// Created by PC on 05-Nov-26.
//

#ifndef FLECSMINIGAMES_TETROMINOSYSTEM_H
#define FLECSMINIGAMES_TETROMINOSYSTEM_H
#include <flecs.h>
#include <algorithm>

#include "Components.h"
#include "Helper.h"
#include "SDL3/SDL_render.h"

constexpr int NextBoxCol  = GridCols + 1;
constexpr int NextBoxRow  = 0;
constexpr int NextBoxCols = 5;
constexpr int NextBoxRows = 4;

using namespace Components;

inline void DrawCell (SDL_Renderer* rd, const GridComponent& g, int col, int row, SDL_Color colour)
{
    SDL_FRect r {static_cast<float>(g.x + col * g.GridWidth + 1),
                static_cast<float>(g.y + row * g.GridHeight + 1),
                static_cast<float>(g.GridWidth - 2),
                static_cast<float>(g.GridHeight - 2)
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
            if (const uint8_t v = bc.grid[y][x])
            {
                DrawCell(rd.renderer, g, x, y, TetrominoColours[v-1]);
            }
        }
    }
}

inline void DrawActiveBlock(const RendererComp& rd, const GridComponent& g, const ActivePiece& ap)
{
    const uint16_t m = TetrominoShapes[static_cast<int>(ap.type)][ap.rotation];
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


inline bool BlockFits (const TetrisBoardComponent& bc, ActivePiece& ap, uint8_t Rot, int posX, int posY)
{
    const uint16_t m = TetrominoShapes[static_cast<int>(ap.type)][Rot];
    for (int i = 0; i < 16; i++)    // What is 16 stands for? - change it as constraint number. 
    {
        if (!(m & (0x8000 >> i))) continue;
        // Get the position from active piece
        const int x = posX + i % 4;
        const int y = posY + i / 4;

        if (x < 0 || x >= GridCols || y >= GridRows) // does out of boundary? 
        {
            return false;
        }
        if (y >= 0 && bc.grid[y][x])
        {
            return false;
        }
    } 
    return true;
}


inline void LockTheBlock(TetrisBoardComponent& bc, const ActivePiece& ap, flecs::world& w) 
{
    const uint16_t m = TetrominoShapes[static_cast<int>(ap.type)][ap.rotation];
    for (int i = 0; i < 16; ++i)
    {
        if (!(m & (0x8000 >> i))) continue;
        const int x = ap.x + i % 4;
        const int y = ap.y + i / 4;
        if (y < 0) { w.add<GameOver>(); return; }      // "lock out": locked above the board
        bc.grid[y][x] = static_cast<uint8_t>(ap.type) + 1;           // +1 so 0 still means empty (matches DrawBoard)
    }
}


inline void DeleteTheRow(TetrisBoardComponent& bc, flecs::world& w)
{
    int cleared = 0;
    for (int read = GridRows - 1; read >= 0; --read)
    {
        bool full = true;
        for (int x = 0; x < GridCols; ++x)
        {
            if (!bc.grid[read][x])
            {
                full = false;
                break; 
            }
            else
            {
                continue;
            }
        }
        if (full)
        {
            // Clear the row logic.
            for (int i = read - 1; i >= 0; --i)
            {
                bc.grid[i + 1] = bc.grid[i];
            }
            bc.grid[0].fill(0);

            ++cleared;
            ++read;
        }
    }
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

inline void SetReserve(ReservePieces& r)
{
    for (int i = 0; i < 7 ; ++i)
    {
        r.orders[i] = static_cast<TetrominoType>(i);
    }
    for (int i = 6 ; i > 0 ; --i)
    {
        int j = GenerateRandomInt(0, i);
        std::swap(r.orders[i], r.orders[j]);
    }
    r.next = 0; // set the first Reserve order.
}

inline TetrominoType GetNextTetromino(ReservePieces& r)
{
    if (r.next >= 7)  // first call: the bag hasn't been filled yet.
    {
        SetReserve(r);
    }
    const TetrominoType t = r.orders[r.next++];
    if (r.next >= 7)  // refill right away, so orders[next] is always valid for the preview.
    {
        SetReserve(r);
    }
    return t;
}

inline void SpawnTetromino(flecs::world &ecs)
{
    ReservePieces& reserve = ecs.get_mut<ReservePieces>();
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

inline void DrawReserveBlock(const RendererComp& rd, const GridComponent& g, const ReservePieces& r)
{
    if (r.next >= 7) return; // bag not filled yet

    const TetrominoType rt = r.orders[r.next];
    const uint16_t m = TetrominoShapes[static_cast<int>(rt)][0];
    const SDL_Color colour = TetrominoColours[static_cast<int>(rt)];

    const SDL_FRect frame {static_cast<float>(g.x + NextBoxCol * g.GridWidth),
        static_cast<float>(g.y + NextBoxRow * g.GridHeight),
        static_cast<float>(NextBoxCols * g.GridWidth),
        static_cast<float>(NextBoxRows * g.GridHeight)};

    SDL_SetRenderDrawColor(rd.renderer, 200, 200, 200, 255);
    SDL_RenderRect(rd.renderer, &frame);
    SDL_RenderDebugText(rd.renderer, frame.x, frame.y - 12.0f, "NEXT");

    // Bounding box of the filled cells inside the 4x4 mask, used to centre the piece in the box.
    // TODO: Masking Cell logic has been duplicated through 4 functions, any idea to seperate it?
    int minC = 3, maxC = 0, minR = 3, maxR = 0;
    for (int i = 0; i < 16; ++i)
    {
        if (!(m & (0x8000 >> i))) continue;
        minC = std::min(minC, i % 4); maxC = std::max(maxC, i % 4);
        minR = std::min(minR, i / 4); maxR = std::max(maxR, i / 4);
    }
    const int offC = NextBoxCol + (NextBoxCols - (maxC - minC + 1)) / 2 - minC;
    const int offR = NextBoxRow + (NextBoxRows - (maxR - minR + 1)) / 2 - minR;

    for (int i = 0; i < 16; ++i)
    {
        if (!(m & (0x8000 >> i))) continue;
        DrawCell(rd.renderer, g, offC + i % 4, offR + i / 4, colour);
    }
}


inline void ApplyGravity (flecs::iter& it, size_t, DropTimerComp& timer, TetrisBoardComponent& bc, ActivePiece& ap)
{
    flecs::world w = it.stage();

    timer.elapsed += it.delta_time();
    if (timer.elapsed < timer.interval) return;
    timer.elapsed -= timer.interval;

    if (BlockFits(bc, ap, ap.rotation, ap.x, ap.y + 1))
    {
        ++ap.y;
        return;
    }

    LockTheBlock(bc, ap, w);
    DeleteTheRow(bc, w); 
    SpawnTetromino(w);
}

// Need the fast drop logic. 
inline void DropTetromino(flecs::iter& it, size_t, DropTimerComp& timer, ActivePiece& ap)
{
    flecs::world w = it.stage(); // stage() is safer option than it.world() - mutable entity. 


    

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

    ecs.system<const RendererComp, const GridComponent, const ReservePieces>("DrawReserveBlock")
        .term_at(0).src<RendererComp>()
        .term_at(1).src<GridComponent>()
        .term_at(2).src<ReservePieces>()
        .kind(flecs::OnStore)
        .each(DrawReserveBlock);

    ecs.system<DropTimerComp, TetrisBoardComponent, ActivePiece>("DropTetromino")
        .term_at(0).src<DropTimerComp>()
        .term_at(1).src<TetrisBoardComponent>()
        .term_at(2).src<ActivePiece>()
        .without<Paused>().src<Paused>()
        .without<GameOver>().src<GameOver>()
        .kind(flecs::OnUpdate)
        .each(ApplyGravity);
}


#endif //FLECSMINIGAMES_TETROMINOSYSTEM_H