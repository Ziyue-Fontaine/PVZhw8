#include "pvz/GameObjects/Wallnut.hpp"
#include "pvz/utils.hpp"

Wallnut::Wallnut(int x, int y)
  : Plant(ImageID::WALLNUT, x, y, 60, 80, AnimID::IDLE, 3600) {}

void Wallnut::Update() {
  if (m_hp <= 1200 && GetCurrentAnimation() == AnimID::IDLE) {
    ChangeImage(ImageID::WALLNUT_CRACKED);
  }
}
