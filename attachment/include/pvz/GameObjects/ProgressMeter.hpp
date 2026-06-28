#ifndef PROGRESSMETER_HPP__
#define PROGRESSMETER_HPP__

#include "pvz/GameObject/GameObject.hpp"

class ProgressMeter : public GameObject {
public:
  ProgressMeter();
  void SetStage(int stage);
  void Update() override {}
  void OnClick() override {}
};

#endif // !PROGRESSMETER_HPP__
