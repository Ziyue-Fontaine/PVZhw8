#include "pvz/GameObjects/ZombieCard.hpp"
#include "pvz/GameObjects/RegularZombie.hpp"
#include "pvz/GameObjects/BucketheadZombie.hpp"
#include "pvz/GameObjects/PoleVaultingZombie.hpp"
#include "pvz/GameWorld/GameWorld.hpp"

ZombieCard::ZombieCard(ImageID imageID, int x, int y, int cost, int cooldownTicks,
                       std::shared_ptr<GameWorld> world)
  : GameObject(imageID, x, y, LayerID::UI, 50, 70, AnimID::NO_ANIMATION),
    m_cost(cost), m_cooldownTicks(cooldownTicks), m_currentCooldown(0),
    m_world(world) {}

void ZombieCard::Update() {
  if (m_currentCooldown > 0) {
    m_currentCooldown--;
  }
}

void ZombieCard::OnClick() {
  if (m_currentCooldown > 0) return;
  if (auto world = m_world.lock()) {
    world->OnCardClicked(shared_from_this());
  }
}

void ZombieCard::StartCooldown() {
  m_currentCooldown = m_cooldownTicks;
}

RegularZombieCard::RegularZombieCard(int x, int y, std::shared_ptr<GameWorld> world)
  : ZombieCard(ImageID::ZOMBIE_CARD_REGULAR, x, y, 50, 120, world) {}

std::shared_ptr<GameObject> RegularZombieCard::CreateZombie(
    int x, int y, std::shared_ptr<GameWorld> world) const {
  return std::make_shared<RegularZombie>(x, y, world);
}

PoleVaultingZombieCard::PoleVaultingZombieCard(int x, int y,
                                             std::shared_ptr<GameWorld> world)
  : ZombieCard(ImageID::ZOMBIE_CARD_POLE, x, y, 75, 120, world) {}

std::shared_ptr<GameObject> PoleVaultingZombieCard::CreateZombie(
    int x, int y, std::shared_ptr<GameWorld> world) const {
  return std::make_shared<PoleVaultingZombie>(x, y - 5, world);
}

BucketheadZombieCard::BucketheadZombieCard(int x, int y, std::shared_ptr<GameWorld> world)
  : ZombieCard(ImageID::ZOMBIE_CARD_BUCKET, x, y, 125, 120, world) {}

std::shared_ptr<GameObject> BucketheadZombieCard::CreateZombie(
    int x, int y, std::shared_ptr<GameWorld> world) const {
  return std::make_shared<BucketheadZombie>(x, y, world);
}
