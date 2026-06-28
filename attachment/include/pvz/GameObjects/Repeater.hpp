#ifndef REPEATER_HPP__
#define REPEATER_HPP__

#include <memory>
#include "pvz/GameObjects/Plant.hpp"

class GameWorld;

class Repeater : public Plant {
public:
  Repeater(int x, int y, std::shared_ptr<GameWorld> world);
  void Update() override;
  void OnClick() override {}

private:
  std::weak_ptr<GameWorld> m_world;
  int m_attackTimer;
  int m_secondPeaTimer;
};

#endif // !REPEATER_HPP__
