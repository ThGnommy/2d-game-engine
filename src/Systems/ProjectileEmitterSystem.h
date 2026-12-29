#ifndef PROJECTILEEMITTERSYSTEM_H
#define PROJECTILEEMITTERSYSTEM_H

#include "../Components/BoxColliderComponent.h"
#include "../Components/CameraFollowComponent.h"
#include "../Components/FacingDirectionComponent.h"
#include "../Components/ProjectileComponent.h"
#include "../Components/ProjectileEmitterComponent.h"
#include "../Components/RigidbodyComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Components/TransformComponent.h"
#include "../ECS/EntityManager.h"
#include "../ECS/System.h"
#include "../EventBus/EventBus.h"
#include "../Events/KeyPressedEvent.h"
#include "glm/ext/vector_float2.hpp"
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_timer.h>
#include <string>

class ProjectileEmitterSystem : public System {
public:
  ProjectileEmitterSystem() {
    RequireComponent<ProjectileEmitterComponent>();
    RequireComponent<TransformComponent>();
    RequireComponent<RigidbodyComponent>();
  }

  void SubscribeToEvents(std::unique_ptr<EventBus> &eventBus) {
    eventBus->SubscribeToEvent<KeyPressedEvent>(this, &ProjectileEmitterSystem::OnKeyPressed);
  }

  void Update() {
    for (const auto &entity : GetEntities()) {
      auto &projectileEmitter{EntityManager::Get().GetComponent<ProjectileEmitterComponent>(entity)};

      if (EntityManager::Get().HasComponent<CameraFollowComponent>(entity) || projectileEmitter.repeatFrequency == 0) {
        continue;
      }

      bool canEmit{SDL_GetTicks() - projectileEmitter.lastEmissionTime > projectileEmitter.repeatFrequency};

      if (canEmit) {
        _shootProjectile(entity);
      }
    }
  }

  void OnKeyPressed(KeyPressedEvent &event) {
    switch (event.GetKeyPressed()) {
    case SDLK_SPACE: {
      for (auto &entity : GetEntities()) {

        if (!EntityManager::Get().HasComponent<CameraFollowComponent>(entity)) {
          continue;
        }

        _shootProjectile(entity);
        break;
      }
    }
    }
  }

private:
  struct ProjectileData {
    glm::vec2 startPos{};
    glm::vec2 velocity{};
    bool isFriendly{};
    int damage{};
    int lifetime{};
  };

  void _spawnProjectileEntity(const ProjectileData &data) {
    auto entity{EntityManager::Get().CreateEntity()};
    EntityManager::Get().AddComponent<TransformComponent>(entity, data.startPos);
    EntityManager::Get().AddComponent<RigidbodyComponent>(entity, data.velocity);
    EntityManager::Get().AddComponent<SpriteComponent>(entity, "bullet", 4, 4, 4);
    EntityManager::Get().AddComponent<BoxColliderComponent>(entity, 4, 4);
    EntityManager::Get().AddComponent<ProjectileComponent>(entity, data.isFriendly, data.damage, data.lifetime);
  }

  void _offsetProjectile(const Entity entity, glm::vec2 &position, glm::vec2 scale) {
    // if we have a parent sprite, we want to emit them from middle of the sprite
    if (EntityManager::Get().HasComponent<SpriteComponent>(entity)) {
      const auto &sprite{EntityManager::Get().GetComponent<SpriteComponent>(entity)};
      position.x += sprite.width * 0.5f * scale.x;
      position.y += sprite.height * 0.5f * scale.y;
    }
  }

  void _shootProjectile(Entity entity) {
    auto &projectileEmitter{EntityManager::Get().GetComponent<ProjectileEmitterComponent>(entity)};
    const auto &transform{EntityManager::Get().GetComponent<TransformComponent>(entity)};
    const auto &facingDirection{EntityManager::Get().GetComponent<FacingDirectionComponent>(entity)};

    glm::vec2 projectilePosition{transform.position};

    _offsetProjectile(entity, projectilePosition, transform.scale);

    glm::vec2 velocity{projectileEmitter.velocity};

    const auto direction{_computeDirection(facingDirection.direction)};
    const auto speed{glm::length(projectileEmitter.velocity)};
    velocity = direction * speed;

    constexpr float velMultiplier{4.0f};

    const ProjectileData projectileData{.startPos = projectilePosition,
                                        .velocity = velocity * velMultiplier,
                                        .isFriendly = projectileEmitter.isFriendly,
                                        .damage = projectileEmitter.damage,
                                        .lifetime = projectileEmitter.lifetime};

    _spawnProjectileEntity(projectileData);
    projectileEmitter.lastEmissionTime = SDL_GetTicks();
  }

  glm::vec2 _computeDirection(const EFaceDirection direction) {
    glm::vec2 dir{};
    switch (direction) {
    case EFaceDirection::Down:
      dir = {0, 1};
      break;
    case EFaceDirection::Left:
      dir = {-1, 0};
      break;
    case EFaceDirection::Right:
      dir = {1, 0};
      break;
    case EFaceDirection::Up:
      dir = {0, -1};
      break;
    default:
      dir = {1, 0};
      break;
    }

    return dir;
  }
};

#endif
