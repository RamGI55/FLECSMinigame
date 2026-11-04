//
// Created by PC on 30-Oct-26.
//

#ifndef FLECSMINIGAMES_GRID_H
#define FLECSMINIGAMES_GRID_H

#include "Components.h"
#include <flecs.h>

using namespace Components;

// Must be defined before RegisterSystems, which refers to it.
inline void DrawGrid(const RendererComp &r, const GridComponent &gs) {
  SDL_Renderer *rd = r.renderer;
  const float left = gs.x;
  const float top = gs.y;
  const float right = left + gs.ColoumnN * gs.GridWidth;
  const float bottom = top + gs.RowsN * gs.GridHeight;

  SDL_SetRenderDrawColor(rd, 60, 60, 60, SDL_ALPHA_OPAQUE);

  for (int c = 0; c <= gs.ColoumnN; ++c) { // vertical lines
    const float x = left + c * gs.GridWidth;
    SDL_RenderLine(rd, x, top, x, bottom);
  }
  for (int ro = 0; ro <= gs.RowsN; ++ro) { // horizontal lines
    const float y = top + ro * gs.GridHeight;
    SDL_RenderLine(rd, left, y, right, y);
  }
}

// RendererComp and GridComponent are singletons, so src<T>() makes each term
// read from the world singleton instead of matching regular entities.
inline void RegisterSystems(flecs::world &ecs) {
  ecs.system<const RendererComp, const GridComponent>("DrawGrid")
      .term_at(0).src<RendererComp>()
      .term_at(1).src<GridComponent>()
      .kind(flecs::OnStore)
      .each(DrawGrid);
}

#endif // FLECSMINIGAMES_GRID_H
