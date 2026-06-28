#include "pvz/GameObjects/CooldownMask.hpp"
#include "pvz/utils.hpp"

CooldownMask::CooldownMask(int x, int y)
  : GameObject(ImageID::COOLDOWN_MASK, x, y, LayerID::COOLDOWN_MASK,
               50, 70, AnimID::NO_ANIMATION) {}

void CooldownMask::Update() {
  // Cooldown mask lives as long as the card is on cooldown.
  // GameWorld manages its lifecycle - removes it when cooldown expires.
}
