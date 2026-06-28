#include "pvz/GameObject/GameObject.hpp"

GameObject::GameObject(ImageID imageID, int x, int y, LayerID layer, int width, int height, AnimID animID)
  : ObjectBase(imageID, x, y, layer, width, height, animID), m_hp(0), m_isDead(false) {}

void GameObject::TakeDamage(int damage) {
  m_hp -= damage;
  if (m_hp <= 0) {
    m_hp = 0;
    m_isDead = true;
  }
}
