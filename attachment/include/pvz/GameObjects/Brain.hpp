#ifndef BRAIN_HPP__
#define BRAIN_HPP__

#include "pvz/GameObject/GameObject.hpp"

class Brain : public GameObject {
public:
  Brain(int row);
  void Update() override {}
  void OnClick() override {}

  int GetRow() const { return m_row; }
  int GetBrainRow() const override { return m_row; }

private:
  int m_row;
};

#endif // !BRAIN_HPP__
