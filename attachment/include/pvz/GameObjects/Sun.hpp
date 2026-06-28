#ifndef SUN_HPP__
#define SUN_HPP__

#include <memory>
#include "pvz/GameObject/GameObject.hpp"

class GameWorld;

class Sun : public GameObject {
public:
  Sun(int x, int y, std::shared_ptr<GameWorld> world);

  void Update() override;
  void OnClick() override;

  bool IsSun() const override { return true; }
  int GetValue() const { return 25; }

private:
  std::weak_ptr<GameWorld> m_world;
  int m_lifetime;
};

#endif // !SUN_HPP__
