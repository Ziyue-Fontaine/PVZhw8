#ifndef PEA_HPP__
#define PEA_HPP__

#include "pvz/GameObject/GameObject.hpp"

class Pea : public GameObject {
public:
  Pea(int x, int y, int damage);
  bool IsProjectile() const override { return true; }
  void Update() override;
  void OnClick() override {}

  int GetDamage() const { return m_damage; }
  int GetProjectileDamage() const override { return m_damage; }

private:
  int m_damage;
  int m_speed;
};

#endif // !PEA_HPP__
