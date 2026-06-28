#ifndef ZOMBIEDEPLOYMENTZONE_HPP__
#define ZOMBIEDEPLOYMENTZONE_HPP__

#include <memory>
#include "pvz/GameObject/GameObject.hpp"

class GameWorld;

class ZombieDeploymentZone : public GameObject {
public:
  ZombieDeploymentZone(int row, int col, int x, int y, std::shared_ptr<GameWorld> world);

  void Update() override {}
  void OnClick() override;

  int GetRow() const { return m_row; }
  int GetCol() const { return m_col; }

private:
  int m_row;
  int m_col;
  std::weak_ptr<GameWorld> m_world;
};

#endif // !ZOMBIEDEPLOYMENTZONE_HPP__
