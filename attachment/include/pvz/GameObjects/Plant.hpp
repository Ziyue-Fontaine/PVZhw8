#ifndef PLANT_HPP__
#define PLANT_HPP__

#include "pvz/GameObject/GameObject.hpp"

class Plant : public GameObject {
public:
  Plant(ImageID imageID, int x, int y, int width, int height, AnimID animID, int hp);
  bool IsPlant() const override { return true; }
};

#endif // !PLANT_HPP__
