#include "pvz/GameObjects/Peashooter.hpp"
#include "pvz/GameWorld/GameWorld.hpp"

Peashooter::Peashooter(int x, int y, std::shared_ptr<GameWorld> world)
  : Plant(ImageID::PEASHOOTER, x, y, 60, 80, AnimID::IDLE, 340),
    m_world(world), m_attackTimer(0) {}

void Peashooter::Update() {
  if (m_isDead) return;
  m_attackTimer--;
  if (m_attackTimer <= 0) {
    if (auto world = m_world.lock()) {
      world->SpawnPea(GetX() + 30, GetY() + 20, this);
    }
    m_attackTimer = 32;
  }
}
