//
// Created by PC on 01-Nov-26.
//

#ifndef FLECSMINIGAMES_GAMESYSTEM_H
#define FLECSMINIGAMES_GAMESYSTEM_H

#include "Components.h"

using namespace Components;
class GameSystem {
public:
private:
  void SetTetrominos(TetrominoShape &Shape) {}

  bool LineCheck() { return true; }

  std::vector<TetrominoShape> ShapeLists;
};

#endif // FLECSMINIGAMES_GAMESYSTEM_H
