#include "pvz/GameObjects/Pea.hpp"
#include "pvz/utils.hpp"

Pea::Pea(int x, int y, int damage)
  : GameObject(ImageID::PEA, x, y, LayerID::PROJECTILES, 28, 28,
               AnimID::NO_ANIMATION),
    m_damage(damage), m_speed(8) {}

void Pea::Update() {
  MoveTo(GetX() + m_speed, GetY());
  if (GetX() > WINDOW_WIDTH) {
    m_isDead = true;
  }
}
