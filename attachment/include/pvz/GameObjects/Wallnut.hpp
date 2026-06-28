#ifndef WALLNUT_HPP__
#define WALLNUT_HPP__

#include "pvz/GameObjects/Plant.hpp"

class Wallnut : public Plant {
public:
  Wallnut(int x, int y);
  void Update() override;
  void OnClick() override {}
};

#endif // !WALLNUT_HPP__
