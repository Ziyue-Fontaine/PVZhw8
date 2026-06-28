#ifndef GAMEOBJECT_HPP__
#define GAMEOBJECT_HPP__

#include <memory>

#include "pvz/Framework/ObjectBase.hpp"

class GameWorld;

class GameObject : public ObjectBase, public std::enable_shared_from_this<GameObject> {
public:
  GameObject(ImageID imageID, int x, int y, LayerID layer, int width, int height, AnimID animID);

  virtual ~GameObject() = default;

  virtual bool IsZombie() const { return false; }
  virtual bool IsPlant() const { return false; }
  virtual bool IsProjectile() const { return false; }
  virtual bool IsSun() const { return false; }
  virtual bool IsCooldownMask() const { return false; }

  virtual int GetBrainRow() const { return -1; }
  virtual bool DropsSunsOnDeath() const { return false; }
  virtual int GetAttackDamage() const { return 0; }
  virtual bool IsEating() const { return false; }
  virtual void SetEating(bool) {}
  virtual int GetProjectileDamage() const { return 0; }

  int GetHP() const { return m_hp; }
  void SetHP(int hp) { m_hp = hp; }

  virtual void TakeDamage(int damage);

  bool IsDead() const { return m_isDead; }
  void SetDead() { m_isDead = true; }

protected:
  int m_hp;
  bool m_isDead;
};

#endif // !GAMEOBJECT_HPP__
