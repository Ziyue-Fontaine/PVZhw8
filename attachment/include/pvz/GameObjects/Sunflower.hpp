#ifndef SUNFLOWER_HPP__
#define SUNFLOWER_HPP__

#include "pvz/GameObjects/Plant.hpp"

class Sunflower : public Plant {
public:
  Sunflower(int x, int y);
  void Update() override {}
  void OnClick() override {}
  bool DropsSunsOnDeath() const override { return true; }
};

#endif // !SUNFLOWER_HPP__
