#include "pvz/GameObjects/ZombieDeploymentZone.hpp"
#include "pvz/GameWorld/GameWorld.hpp"
#include "pvz/utils.hpp"

ZombieDeploymentZone::ZombieDeploymentZone(int row, int col, int x, int y,
                                           std::shared_ptr<GameWorld> world)
  : GameObject(ImageID::NONE, x, y, LayerID::UI,
               LAWN_GRID_WIDTH, LAWN_GRID_HEIGHT - 10, AnimID::NO_ANIMATION),
    m_row(row), m_col(col), m_world(world) {}

void ZombieDeploymentZone::OnClick() {
  if (auto world = m_world.lock()) {
    world->OnDeploymentZoneClicked(m_row, m_col);
  }
}
