#ifndef FACINGDIRECTIONCOMPONENT_H
#define FACINGDIRECTIONCOMPONENT_H

#include <SDL2/SDL_rect.h>
#include <glm/vec2.hpp>

enum class EFaceDirection { Right, Left, Up, Down };

struct FacingDirectionComponent {
  FacingDirectionComponent(EFaceDirection direction = EFaceDirection::Right) : direction(direction) {}

  EFaceDirection direction{};
};

#endif
