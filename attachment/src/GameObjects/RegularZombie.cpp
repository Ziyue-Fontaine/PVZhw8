#include "pvz/GameObjects/RegularZombie.hpp"

RegularZombie::RegularZombie(int x, int y, std::shared_ptr<GameWorld> world)
  : Zombie(ImageID::REGULAR_ZOMBIE, x, y, 20, 80, AnimID::WALK,
           260, 1, 4, world) {}
