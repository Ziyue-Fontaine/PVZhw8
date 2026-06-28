#include "pvz/GameObjects/PoleVaultingZombie.hpp"
#include "pvz/GameWorld/GameWorld.hpp"

PoleVaultingZombie::PoleVaultingZombie(int x, int y,
                                       std::shared_ptr<GameWorld> world)
  : Zombie(ImageID::POLE_VAULTING_ZOMBIE, x, y, 20, 80, AnimID::RUN,
           420, 2, 4, world),
    m_state(State::RUNNING), m_jumpTimer(0) {}

void PoleVaultingZombie::SetEating(bool eating) {
  if (m_state == State::WALKING) {
    Zombie::SetEating(eating);
  }
}

void PoleVaultingZombie::Update() {
  if (m_isDead) return;

  if (m_state == State::RUNNING) {
    // Probe 40px ahead for a plant to jump over
    MoveTo(GetX() - 40, GetY());

    bool foundPlant = false;
    if (auto world = m_world.lock()) {
      foundPlant = world->IsCollidingWithPlant(GetX(), GetY());
    }

    MoveTo(GetX() + 40, GetY()); // undo probe

    if (foundPlant) {
      PlayAnimation(AnimID::JUMP);
      m_state = State::JUMPING;
      m_jumpTimer = 42;
      return;
    }

    // No plant ahead, keep running
    MoveTo(GetX() - m_speed, GetY());
    if (GetX() < 0) {
      m_isDead = true;
    }
  } else if (m_state == State::JUMPING) {
    m_jumpTimer--;
    if (m_jumpTimer <= 0) {
      MoveTo(GetX() - 150, GetY());
      PlayAnimation(AnimID::WALK);
      m_speed = 1;
      m_state = State::WALKING;
    }
  } else {
    // WALKING: delegate to base class behavior
    Zombie::Update();
  }
}
