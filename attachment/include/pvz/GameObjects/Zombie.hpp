#ifndef ZOMBIE_HPP__
#define ZOMBIE_HPP__

#include <memory>
#include "pvz/GameObject/GameObject.hpp"

class GameWorld;

class Zombie : public GameObject {
public:
  Zombie(ImageID imageID, int x, int y, int width, int height, AnimID animID,
         int hp, int speed, int damage, std::shared_ptr<GameWorld> world);

  bool IsZombie() const override { return true; }
  void Update() override;
  void OnClick() override {}

  int GetDamage() const { return m_damage; }
  int GetRow() const;
  int GetAttackDamage() const override { return m_damage; }
  bool IsEating() const override { return m_isEating; }
  void SetEating(bool eating) override;

protected:
  std::weak_ptr<GameWorld> m_world;
  int m_speed;
  int m_damage;
  bool m_isEating;
};

#endif // !ZOMBIE_HPP__
