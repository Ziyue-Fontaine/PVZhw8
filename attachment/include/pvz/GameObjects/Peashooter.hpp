#ifndef PEASHOOTER_HPP__
#define PEASHOOTER_HPP__

#include <memory>
#include "pvz/GameObjects/Plant.hpp"

class GameWorld;

class Peashooter : public Plant {
public:
  Peashooter(int x, int y, std::shared_ptr<GameWorld> world);
  void Update() override;
  void OnClick() override {}

private:
  std::weak_ptr<GameWorld> m_world;
  int m_attackTimer;
};

#endif // !PEASHOOTER_HPP__
