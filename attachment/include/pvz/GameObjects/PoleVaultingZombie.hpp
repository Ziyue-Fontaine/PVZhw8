#ifndef POLEVAULTINGZOMBIE_HPP__
#define POLEVAULTINGZOMBIE_HPP__

#include <memory>
#include "pvz/GameObjects/Zombie.hpp"

class GameWorld;

class PoleVaultingZombie : public Zombie {
public:
  PoleVaultingZombie(int x, int y, std::shared_ptr<GameWorld> world);

  void Update() override;
  void SetEating(bool eating) override;

private:
  enum class State { RUNNING, JUMPING, WALKING };

  State m_state;
  int m_jumpTimer;
};

#endif // !POLEVAULTINGZOMBIE_HPP__
