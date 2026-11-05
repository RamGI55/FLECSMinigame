//
// Created by PC on 01-Nov-26.
//

#ifndef FLECSMINIGAMES_GAMESYSTEM_H
#define FLECSMINIGAMES_GAMESYSTEM_H

#include "Components.h"
#include "Helper.h"

using namespace Components;
class GameSystem {
public:


  bool IsFits()
  {

  }

  void RotateTetromino(ActivePiece& a)
  {

  }

  void DrawActivePiece(RendererComp& r)
  {
    SDL_Renderer* renderer = r;
    SDL_RenderDrawRect(renderer, &r.active);


  }

};

#endif // FLECSMINIGAMES_GAMESYSTEM_H
