#ifndef ZOMBIECARD_HPP__
#define ZOMBIECARD_HPP__

#include <memory>
#include "pvz/GameObject/GameObject.hpp"
#include "pvz/utils.hpp"

class GameWorld;

class ZombieCard : public GameObject {
public:
  ZombieCard(ImageID imageID, int x, int y, int cost, int cooldownTicks,
             std::shared_ptr<GameWorld> world);

  void Update() override;
  void OnClick() override;

  bool IsOnCooldown() const { return m_currentCooldown > 0; }
  void StartCooldown();
  int GetCost() const { return m_cost; }

  virtual std::shared_ptr<GameObject> CreateZombie(
      int x, int y, std::shared_ptr<GameWorld> world) const = 0;

private:
  int m_cost;
  int m_cooldownTicks;
  int m_currentCooldown;
  std::weak_ptr<GameWorld> m_world;
};

class RegularZombieCard : public ZombieCard {
public:
  RegularZombieCard(int x, int y, std::shared_ptr<GameWorld> world);
  std::shared_ptr<GameObject> CreateZombie(
      int x, int y, std::shared_ptr<GameWorld> world) const override;
};

class PoleVaultingZombieCard : public ZombieCard {
public:
  PoleVaultingZombieCard(int x, int y, std::shared_ptr<GameWorld> world);
  std::shared_ptr<GameObject> CreateZombie(
      int x, int y, std::shared_ptr<GameWorld> world) const override;
};

class BucketheadZombieCard : public ZombieCard {
public:
  BucketheadZombieCard(int x, int y, std::shared_ptr<GameWorld> world);
  std::shared_ptr<GameObject> CreateZombie(
      int x, int y, std::shared_ptr<GameWorld> world) const override;
};

#endif // !ZOMBIECARD_HPP__
