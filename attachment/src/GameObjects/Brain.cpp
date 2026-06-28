#include "pvz/GameObjects/Brain.hpp"
#include "pvz/utils.hpp"

Brain::Brain(int row)
  : GameObject(ImageID::BRAIN_ICON, 35, FIRST_ROW_CENTER + row * LAWN_GRID_HEIGHT,
               LayerID::UI, 32, 31, AnimID::NO_ANIMATION),
    m_row(row) {}
