#include "pvz/GameObjects/Zombie.hpp"
#include "pvz/GameWorld/GameWorld.hpp"

Zombie::Zombie(ImageID imageID, int x, int y, int width, int height,
               AnimID animID, int hp, int speed, int damage,
               std::shared_ptr<GameWorld> world)
  : GameObject(imageID, x, y, LayerID::ZOMBIES, width, height, animID),
    m_world(world), m_speed(speed), m_damage(damage),
    m_isEating(false) {
  m_hp = hp;
}

int Zombie::GetRow() const {
  int row = (GetY() - FIRST_ROW_CENTER + LAWN_GRID_HEIGHT / 2) / LAWN_GRID_HEIGHT;
  if (row < 0) row = 0;
  if (row >= GAME_ROWS) row = GAME_ROWS - 1;
  return row;
}

void Zombie::SetEating(bool eating) {
  if (eating && !m_isEating) {
    PlayAnimation(AnimID::EAT);
  } else if (!eating && m_isEating) {
    PlayAnimation(AnimID::WALK);
  }
  m_isEating = eating;
}

void Zombie::Update() {
  if (m_isDead) return;

  if (m_isEating) {
    if (auto world = m_world.lock()) {
      world->ZombieDealDamage(shared_from_this());
    }
  } else {
    MoveTo(GetX() - m_speed, GetY());
    if (GetX() < 0) {
      m_isDead = true;
    }
  }
}
