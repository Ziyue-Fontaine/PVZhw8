#include "pvz/GameObjects/Repeater.hpp"
#include "pvz/GameWorld/GameWorld.hpp"

Repeater::Repeater(int x, int y, std::shared_ptr<GameWorld> world)
  : Plant(ImageID::REPEATER, x, y, 60, 80, AnimID::IDLE, 340),
    m_world(world), m_attackTimer(0), m_secondPeaTimer(0) {}

void Repeater::Update() {
  if (m_isDead) return;

  if (m_secondPeaTimer > 0) {
    m_secondPeaTimer--;
    if (m_secondPeaTimer == 0) {
      if (auto world = m_world.lock()) {
        world->SpawnPea(GetX() + 30, GetY() + 20, this);
      }
      return;
    }
  }

  if (m_attackTimer > 0) {
    m_attackTimer--;
  }

  if (m_attackTimer <= 0 && m_secondPeaTimer <= 0) {
    if (auto world = m_world.lock()) {
      world->SpawnPea(GetX() + 30, GetY() + 20, this);
    }
    m_attackTimer = 32;
    m_secondPeaTimer = 8;
  }
}
