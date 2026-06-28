#ifndef REDLINE_HPP__
#define REDLINE_HPP__

#include "pvz/GameObject/GameObject.hpp"

class RedLine : public GameObject {
public:
  RedLine(int x);
  void Update() override {}
  void OnClick() override {}
};

#endif // !REDLINE_HPP__
