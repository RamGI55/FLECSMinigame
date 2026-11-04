//
// Created by PC on 01-Nov-26.
//
#ifndef FLECSMINIGAMES_INPUTSYSTEM_H
#define FLECSMINIGAMES_INPUTSYSTEM_H

#define FLECSMINIGAMES_INPUTSYSTEM_H
#include "Components.h"
#include <flecs.h>

using namespace Components;
class InputSystem {
public:
  InputSystem(flecs::world &ecs) {
    ecs.system<const InputComponent>("InputPolling").kind(flecs::OnUpdate);
  }

private:
  void MovingPiece(InputComponent &input, SDL_Event &event) {}
};

#endif // FLECSMINIGAMES_INPUTSYSTEM_H
