#ifndef ENTITY_H
#define ENTITY_H

#include "../Logger/Logger.h"
#include "Component.h"
#include <bitset>
#include <cassert>
#include <cstddef>
#include <functional>
#include <memory>
#include <set>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <vector>

class Entity {
public:
  explicit Entity(int id) : id(id) {}

  int GetId() const { return id; }

  bool operator==(const Entity &other) const { return id == other.id; }
  bool operator!=(const Entity &other) const { return id != other.id; }
  bool operator>(const Entity &other) const { return id > other.id; }
  bool operator<(const Entity &other) const { return id < other.id; }

private:
  int id;
};

template <> struct std::hash<Entity> {
  std::size_t operator()(const Entity &e) const noexcept {
    std::hash<int> intHasher{};
    return intHasher(e.GetId());
  }
};

#endif
