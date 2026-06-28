#include "pvz/GameObjects/RedLine.hpp"
#include "pvz/utils.hpp"

RedLine::RedLine(int x)
  : GameObject(ImageID::RED_LINE, x, LAWN_GRID_CENTER_Y,
               LayerID::UI, 22, 502, AnimID::NO_ANIMATION) {}
