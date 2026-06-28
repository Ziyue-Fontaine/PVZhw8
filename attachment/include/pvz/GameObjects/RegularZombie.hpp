#ifndef REGULARZOMBIE_HPP__
#define REGULARZOMBIE_HPP__

#include <memory>
#include "pvz/GameObjects/Zombie.hpp"

class GameWorld;

class RegularZombie : public Zombie {
public:
  RegularZombie(int x, int y, std::shared_ptr<GameWorld> world);
};

#endif // !REGULARZOMBIE_HPP__
