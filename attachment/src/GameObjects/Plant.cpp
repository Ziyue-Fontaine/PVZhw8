#include "pvz/GameObjects/Plant.hpp"

Plant::Plant(ImageID imageID, int x, int y, int width, int height, AnimID animID, int hp)
  : GameObject(imageID, x, y, LayerID::PLANTS, width, height, animID) {
  m_hp = hp;
}
