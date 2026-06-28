#include "pvz/GameObjects/Sun.hpp"
#include "pvz/GameWorld/GameWorld.hpp"

Sun::Sun(int x, int y, std::shared_ptr<GameWorld> world)
  : GameObject(ImageID::SUN, x, y, LayerID::SUN, 80, 80, AnimID::IDLE),
    m_world(world), m_lifetime(300) {}

void Sun::Update() {
  m_lifetime--;
  if (m_lifetime <= 0) {
    m_isDead = true;
  }
}

void Sun::OnClick() {
  if (auto world = m_world.lock()) {
    world->AddSun(GetValue());
  }
  m_isDead = true;
}
