#include "pvz/GameObjects/BucketheadZombie.hpp"
#include "pvz/utils.hpp"

BucketheadZombie::BucketheadZombie(int x, int y, std::shared_ptr<GameWorld> world)
  : Zombie(ImageID::BUCKET_HEAD_ZOMBIE, x, y, 20, 80, AnimID::WALK,
           1450, 1, 4, world) {}

void BucketheadZombie::Update() {
  Zombie::Update();

  if (!m_isDead && m_hp <= 200) {
    ChangeImage(ImageID::REGULAR_ZOMBIE);
  }
}
