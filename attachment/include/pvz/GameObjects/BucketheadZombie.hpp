#ifndef BUCKETHEADZOMBIE_HPP__
#define BUCKETHEADZOMBIE_HPP__

#include <memory>
#include "pvz/GameObjects/Zombie.hpp"

class GameWorld;

class BucketheadZombie : public Zombie {
public:
  BucketheadZombie(int x, int y, std::shared_ptr<GameWorld> world);
  void Update() override;
};

#endif // !BUCKETHEADZOMBIE_HPP__
