#include "pvz/GameWorld/GameWorld.hpp"

#include "pvz/GameObjects/Background.hpp"
#include "pvz/GameObjects/Brain.hpp"
#include "pvz/GameObjects/RedLine.hpp"
#include "pvz/GameObjects/ProgressMeter.hpp"
#include "pvz/GameObjects/ZombieDeploymentZone.hpp"
#include "pvz/GameObjects/ZombieCard.hpp"
#include "pvz/GameObjects/CooldownMask.hpp"
#include "pvz/GameObjects/Sun.hpp"
#include "pvz/GameObjects/Sunflower.hpp"
#include "pvz/GameObjects/Peashooter.hpp"
#include "pvz/GameObjects/Wallnut.hpp"
#include "pvz/GameObjects/Repeater.hpp"
#include "pvz/GameObjects/RegularZombie.hpp"
#include "pvz/GameObjects/BucketheadZombie.hpp"
#include "pvz/GameObjects/PoleVaultingZombie.hpp"
#include "pvz/GameObjects/Pea.hpp"

GameWorld::GameWorld()
  : m_sunCount(0), m_currentRound(0), m_deploymentStartCol(0),
    m_brainsEaten(0), m_selectedCard(nullptr),
    m_sunText(nullptr), m_stageText(nullptr), m_brainsText(nullptr),
    m_isWinning(false) {
  for (int r = 0; r < GAME_ROWS; r++) {
    m_brainEaten[r] = false;
    for (int c = 0; c < GAME_COLS; c++) {
      m_plantGrid[r][c].reset();
    }
  }
}

GameWorld::~GameWorld() {
  CleanUp();
}

void GameWorld::Init() {
  CleanUp();

  m_sunCount = 150;
  m_currentRound = 0;
  m_deploymentStartCol = INITIAL_ZOMBIE_DEPLOYMENT_START_COL;
  m_brainsEaten = 0;
  m_selectedCard = nullptr;
  m_isWinning = false;

  for (int r = 0; r < GAME_ROWS; r++) {
    m_brainEaten[r] = false;
  }

  // Background
  m_gameObjects.push_back(std::make_shared<Background>());

  // Sun counter text
  m_sunText = new TextBase(SUN_COUNTER_X, SUN_COUNTER_Y, "", 0, 0, 0, true);

  // Stage/brains text
  m_stageText = new TextBase(WINDOW_WIDTH - 80, WINDOW_HEIGHT - 20, "", 1.0, 1.0, 1.0, true);
  m_brainsText = new TextBase(WINDOW_WIDTH - 80, WINDOW_HEIGHT - 50, "", 1.0, 1.0, 1.0, true);

  // Red line
  int redLineX = FIRST_COL_CENTER + (m_deploymentStartCol + ZOMBIE_DEPLOYMENT_BUFFER_COLS) * LAWN_GRID_WIDTH - LAWN_GRID_WIDTH / 2;
  m_redLine = std::make_shared<RedLine>(redLineX);
  m_gameObjects.push_back(m_redLine);

  // Progress meter
  m_progressMeter = std::make_shared<ProgressMeter>();
  m_gameObjects.push_back(m_progressMeter);
  m_progressMeter->SetStage(1);

  // Brains
  for (int r = 0; r < GAME_ROWS; r++) {
    m_gameObjects.push_back(std::make_shared<Brain>(r));
  }

  // Deployment zones (for all 5 rows × 9 cols)
  auto self = shared_from_this();
  for (int r = 0; r < GAME_ROWS; r++) {
    for (int c = 0; c < GAME_COLS; c++) {
      int cx = FIRST_COL_CENTER + c * LAWN_GRID_WIDTH;
      int cy = FIRST_ROW_CENTER + r * LAWN_GRID_HEIGHT;
      m_gameObjects.push_back(
          std::make_shared<ZombieDeploymentZone>(r, c, cx, cy, self));
    }
  }

  // Zombie cards
  int cardX = ZOMBIE_CARD_FIRST_X;
  auto regularCard = std::make_shared<RegularZombieCard>(cardX, ZOMBIE_CARD_Y, self);
  m_gameObjects.push_back(regularCard);
  m_cards.push_back(regularCard);

  auto poleCard = std::make_shared<PoleVaultingZombieCard>(
      cardX + 1 * ZOMBIE_CARD_SPACING, ZOMBIE_CARD_Y - 1, self);
  m_gameObjects.push_back(poleCard);
  m_cards.push_back(poleCard);

  auto bucketCard = std::make_shared<BucketheadZombieCard>(
      cardX + 2 * ZOMBIE_CARD_SPACING, ZOMBIE_CARD_Y, self);
  m_gameObjects.push_back(bucketCard);
  m_cards.push_back(bucketCard);

  // Generate plant defenses for round 0
  GeneratePlantDefenses();

  UpdateTexts();
}

LevelStatus GameWorld::Update() {
  // Phase 1: Update all existing game objects
  for (auto& obj : m_gameObjects) {
    obj->Update();
  }

  // Phase 2: Add pending objects
  for (auto& obj : m_pendingObjects) {
    m_gameObjects.push_back(obj);
  }
  m_pendingObjects.clear();

  // Phase 3: Detect collisions
  CheckCollisions();

  // Phase 4: Clean dead objects
  CleanDeadObjects();

  // Phase 5: Check stage completion
  CheckStageCompletion();
  if (m_isWinning) {
    return LevelStatus::WINNING;
  }

  // Phase 6: Check lose condition
  if (CheckLoseCondition()) {
    return LevelStatus::LOSING;
  }

  // Phase 7: Update text displays
  UpdateTexts();

  // Clean up cooldown masks for cards that are no longer on cooldown
  for (auto& card : m_cards) {
    if (card->IsOnCooldown()) continue;
    auto it = m_gameObjects.begin();
    while (it != m_gameObjects.end()) {
      if ((*it)->IsCooldownMask() && (*it)->GetX() == card->GetX() && (*it)->GetY() == card->GetY()) {
        it = m_gameObjects.erase(it);
      } else {
        ++it;
      }
    }
  }

  return LevelStatus::ONGOING;
}

void GameWorld::CleanUp() {
  m_gameObjects.clear();
  m_pendingObjects.clear();
  m_cards.clear();
  m_selectedCard = nullptr;

  delete m_sunText;
  m_sunText = nullptr;
  delete m_stageText;
  m_stageText = nullptr;
  delete m_brainsText;
  m_brainsText = nullptr;

  m_redLine = nullptr;
  m_progressMeter = nullptr;

  for (int r = 0; r < GAME_ROWS; r++) {
    for (int c = 0; c < GAME_COLS; c++) {
      m_plantGrid[r][c].reset();
    }
  }
}

void GameWorld::OnCardClicked(std::shared_ptr<GameObject> card) {
  std::shared_ptr<ZombieCard> zombieCard;
  for (auto& c : m_cards) {
    if (c.get() == card.get()) {
      zombieCard = c;
      break;
    }
  }
  if (!zombieCard) return;
  if (zombieCard->IsOnCooldown()) return;
  if (m_sunCount < zombieCard->GetCost()) return;

  // Toggle selection: if same card clicked again, deselect
  if (m_selectedCard == zombieCard) {
    m_selectedCard = nullptr;
    return;
  }

  m_selectedCard = zombieCard;
}

void GameWorld::OnDeploymentZoneClicked(int row, int col) {
  if (!m_selectedCard) return;
  if (m_selectedCard->IsOnCooldown()) return;
  if (m_sunCount < m_selectedCard->GetCost()) return;

  // Check if deployment is valid
  if (!CanDeployRegularZombie(row, col)) return;

  // Check plant occupancy at target cell
  if (IsPlantAt(row, col)) return;

  // Check if there's already a zombie near this position
  int spawnX = FIRST_COL_CENTER + col * LAWN_GRID_WIDTH;
  int spawnY = FIRST_ROW_CENTER + row * LAWN_GRID_HEIGHT + 15;
  for (auto& obj : m_gameObjects) {
    if (obj->IsZombie() && !obj->IsDead()) {
      int dx = std::abs(obj->GetX() - spawnX);
      int dy = std::abs(obj->GetY() - spawnY);
      if (dx < 40 && dy < 40) return; // too close to existing zombie
    }
  }

  // Spend sun, start cooldown, clear selection
  m_sunCount -= m_selectedCard->GetCost();
  m_selectedCard->StartCooldown();

  // Create cooldown mask
  auto mask = std::make_shared<CooldownMask>(m_selectedCard->GetX(), m_selectedCard->GetY());
  m_gameObjects.push_back(mask);

  // Deploy zombie using card's factory method
  auto self = shared_from_this();
  auto zombie = m_selectedCard->CreateZombie(spawnX, spawnY, self);
  m_gameObjects.push_back(zombie);

  m_selectedCard = nullptr;
}

bool GameWorld::CanDeployRegularZombie(int row, int col) const {
  (void)row;
  int allowedCol = m_deploymentStartCol + ZOMBIE_DEPLOYMENT_BUFFER_COLS;
  return col >= allowedCol && col < GAME_COLS;
}

bool GameWorld::IsCollidingWithPlant(int x, int y) const {
  for (auto& obj : m_gameObjects) {
    if (!obj->IsPlant() || obj->IsDead()) continue;
    int dx = std::abs(x - obj->GetX());
    int dy = std::abs(y - obj->GetY());
    if (dx < 45 && dy < 50) return true;
  }
  return false;
}

void GameWorld::SpawnPea(int x, int y, GameObject* shooter) {
  (void)shooter;
  // Only spawn if there's a zombie to the right in the same row
  int row = (y - FIRST_ROW_CENTER + LAWN_GRID_HEIGHT / 2) / LAWN_GRID_HEIGHT;
  if (row < 0) row = 0;
  if (row >= GAME_ROWS) row = GAME_ROWS - 1;

  bool hasTarget = false;
  for (auto& obj : m_gameObjects) {
    if (obj->IsZombie() && !obj->IsDead()) {
      int zRow = (obj->GetY() - FIRST_ROW_CENTER + LAWN_GRID_HEIGHT / 2) / LAWN_GRID_HEIGHT;
      if (zRow < 0) zRow = 0;
      if (zRow >= GAME_ROWS) zRow = GAME_ROWS - 1;
      if (zRow == row && obj->GetX() > x) {
        hasTarget = true;
        break;
      }
    }
  }

  if (hasTarget) {
    m_pendingObjects.push_back(std::make_shared<Pea>(x, y, 24));
  }
}

void GameWorld::ZombieDealDamage(std::shared_ptr<GameObject> zombie) {
  if (zombie->IsDead()) return;

  int zx = zombie->GetX();
  int zy = zombie->GetY();

  // Find the plant this zombie is eating
  for (auto& obj : m_gameObjects) {
    if (obj->IsPlant() && !obj->IsDead()) {
      int px = obj->GetX();
      int py = obj->GetY();
      int dx = std::abs(zx - px);
      int dy = std::abs(zy - py);
      if (dx < 50 && dy < 50) {
        obj->TakeDamage(zombie->GetAttackDamage());
        return;
      }
    }
  }

  // No plant found - zombie should stop eating
  zombie->SetEating(false);
}

void GameWorld::AddSun(int amount) {
  m_sunCount += amount;
}

bool GameWorld::IsPlantAt(int row, int col) const {
  if (row < 0 || row >= GAME_ROWS || col < 0 || col >= GAME_COLS) return false;
  auto plant = m_plantGrid[row][col].lock();
  return plant != nullptr && !plant->IsDead();
}

std::shared_ptr<GameObject> GameWorld::GetPlantAt(int row, int col) const {
  if (row < 0 || row >= GAME_ROWS || col < 0 || col >= GAME_COLS) return nullptr;
  return m_plantGrid[row][col].lock();
}

void GameWorld::SetPlantAt(int row, int col, std::shared_ptr<GameObject> plant) {
  if (row < 0 || row >= GAME_ROWS || col < 0 || col >= GAME_COLS) return;
  m_plantGrid[row][col] = plant;
}

void GameWorld::ClearPlantAt(int row, int col) {
  if (row < 0 || row >= GAME_ROWS || col < 0 || col >= GAME_COLS) return;
  m_plantGrid[row][col].reset();
}

void GameWorld::AddPendingObject(std::shared_ptr<GameObject> obj) {
  m_pendingObjects.push_back(obj);
}

void GameWorld::MarkBrainEaten(int row) {
  if (row >= 0 && row < GAME_ROWS && !m_brainEaten[row]) {
    m_brainEaten[row] = true;
    m_brainsEaten++;
  }
}

void GameWorld::GeneratePlantDefenses() {
  // Clear existing plants from grid and game objects
  for (int r = 0; r < GAME_ROWS; r++) {
    for (int c = 0; c < GAME_COLS; c++) {
      m_plantGrid[r][c].reset();
    }
  }

  // Remove existing plants from game objects
  m_gameObjects.remove_if([](std::shared_ptr<GameObject> obj) {
    return obj->IsPlant();
  });

  auto self = shared_from_this();

  // Generate plants only in columns before the red line buffer zone
  int maxPlantCol = m_deploymentStartCol;
  if (maxPlantCol > GAME_COLS - 1) maxPlantCol = GAME_COLS - 1;

  // Simple plant layout strategy based on round
  // More difficult rounds have more plants
  for (int r = 0; r < GAME_ROWS; r++) {
    for (int c = 0; c < maxPlantCol; c++) {
      // Random chance to place a plant, increases with round
      int chance = 30 + m_currentRound * 5; // 30%, 35%, 40%, 45%, 50%
      if (randInt(0, 99) >= chance) continue;

      int px = FIRST_COL_CENTER + c * LAWN_GRID_WIDTH;
      int py = FIRST_ROW_CENTER + r * LAWN_GRID_HEIGHT;

      std::shared_ptr<GameObject> plant;
      int typeRoll = randInt(0, 99);

      if (m_currentRound >= 2 && typeRoll < 15) {
        plant = std::make_shared<Repeater>(px, py, self);
      } else if (typeRoll < 40) {
        plant = std::make_shared<Sunflower>(px, py);
      } else if (typeRoll < 70) {
        plant = std::make_shared<Peashooter>(px, py, self);
      } else {
        plant = std::make_shared<Wallnut>(px, py);
      }

      m_gameObjects.push_back(plant);
      SetPlantAt(r, c, plant);
    }
  }

  // Ensure there's at least some challenge: place at least one plant per row
  for (int r = 0; r < GAME_ROWS; r++) {
    bool hasPlant = false;
    for (int c = 0; c < maxPlantCol; c++) {
      if (IsPlantAt(r, c)) { hasPlant = true; break; }
    }
    if (!hasPlant) {
      int c = randInt(0, maxPlantCol - 1);
      int px = FIRST_COL_CENTER + c * LAWN_GRID_WIDTH;
      int py = FIRST_ROW_CENTER + r * LAWN_GRID_HEIGHT;
      auto plant = std::make_shared<Peashooter>(px, py, self);
      m_gameObjects.push_back(plant);
      SetPlantAt(r, c, plant);
    }
  }
}

void GameWorld::CheckCollisions() {
  // Collect all peas and zombies for collision detection
  std::vector<std::shared_ptr<GameObject>> peas;
  std::vector<std::shared_ptr<GameObject>> zombies;
  std::vector<std::shared_ptr<GameObject>> brains;

  for (auto& obj : m_gameObjects) {
    if (obj->IsDead()) continue;
    if (obj->IsProjectile()) {
      peas.push_back(obj);
    } else if (obj->IsZombie()) {
      zombies.push_back(obj);
    }
  }

  // Find brains
  for (auto& obj : m_gameObjects) {
    if (obj->GetBrainRow() >= 0 && !obj->IsDead()) {
      brains.push_back(obj);
    }
  }

  // Pea vs Zombie collision
  for (auto& pea : peas) {
    if (pea->IsDead()) continue;
    int peaRow = (pea->GetY() - FIRST_ROW_CENTER + LAWN_GRID_HEIGHT / 2) / LAWN_GRID_HEIGHT;
    if (peaRow < 0) peaRow = 0;
    if (peaRow >= GAME_ROWS) peaRow = GAME_ROWS - 1;

    for (auto& zombie : zombies) {
      if (zombie->IsDead()) continue;
      int zRow = (zombie->GetY() - FIRST_ROW_CENTER + LAWN_GRID_HEIGHT / 2) / LAWN_GRID_HEIGHT;
      if (zRow < 0) zRow = 0;
      if (zRow >= GAME_ROWS) zRow = GAME_ROWS - 1;

      if (zRow != peaRow) continue;

      int dx = std::abs(pea->GetX() - zombie->GetX());
      int dy = std::abs(pea->GetY() - zombie->GetY());
      if (dx < 40 && dy < 60) {
        zombie->TakeDamage(pea->GetProjectileDamage());
        pea->SetDead();
        break; // pea hits only one zombie
      }
    }
  }

  // Zombie vs Plant collision / eating
  for (auto& zombie : zombies) {
    if (zombie->IsDead()) continue;

    int zx = zombie->GetX();
    int zy = zombie->GetY();

    bool foundPlant = false;
    for (auto& obj : m_gameObjects) {
      if (!obj->IsPlant() || obj->IsDead()) continue;
      int px = obj->GetX();
      int py = obj->GetY();
      int dx = std::abs(zx - px);
      int dy = std::abs(zy - py);
      if (dx < 45 && dy < 50) {
        zombie->SetEating(true);
        foundPlant = true;
        break;
      }
    }

    if (!foundPlant) {
      zombie->SetEating(false);
    }
  }

  // Zombie vs Brain collision
  for (auto& zombie : zombies) {
    if (zombie->IsDead()) continue;
    int zx = zombie->GetX();

    for (auto& brainObj : brains) {
      if (brainObj->IsDead()) continue;
      int bx = brainObj->GetX();
      int by = brainObj->GetY();
      int dx = std::abs(zx - bx);
      int dy = std::abs(zombie->GetY() - by);

      if (dx < 40 && dy < 40) {
        MarkBrainEaten(brainObj->GetBrainRow());
        brainObj->SetDead();
        zombie->SetDead(); // zombie dies after eating brain
      }
    }
  }

  // Extra check: zombies that are eating but no plant in front should walk again
  for (auto& zombie : zombies) {
    if (zombie->IsDead()) continue;
    if (!zombie->IsEating()) continue;

    bool stillHasPlant = false;
    for (auto& obj : m_gameObjects) {
      if (!obj->IsPlant() || obj->IsDead()) continue;
      int dx = std::abs(zombie->GetX() - obj->GetX());
      int dy = std::abs(zombie->GetY() - obj->GetY());
      if (dx < 45 && dy < 50) {
        stillHasPlant = true;
        break;
      }
    }
    if (!stillHasPlant) {
      zombie->SetEating(false);
    }
  }
}

void GameWorld::CleanDeadObjects() {
  // Remove dead objects and clear plant grid for dead plants
  auto it = m_gameObjects.begin();
  while (it != m_gameObjects.end()) {
    if ((*it)->IsDead()) {
      // If it's a plant, clear it from the plant grid
      if ((*it)->IsPlant()) {
        int px = (*it)->GetX();
        int py = (*it)->GetY();
        int col = (px - FIRST_COL_CENTER + LAWN_GRID_WIDTH / 2) / LAWN_GRID_WIDTH;
        int row = (py - FIRST_ROW_CENTER + LAWN_GRID_HEIGHT / 2) / LAWN_GRID_HEIGHT;
        if (col >= 0 && col < GAME_COLS && row >= 0 && row < GAME_ROWS) {
          auto plant = m_plantGrid[row][col].lock();
          if (plant == *it) {
            m_plantGrid[row][col].reset();
          }
        }

        // If sunflower is eaten, drop suns
        if ((*it)->DropsSunsOnDeath()) {
          auto self = shared_from_this();
          for (int i = 0; i < 6; i++) {
            int sx = px + randInt(-20, 20);
            int sy = py + randInt(-20, 20);
            if (sy < 0) sy = 50;
            if (sy > WINDOW_HEIGHT - 50) sy = WINDOW_HEIGHT - 50;
            m_pendingObjects.push_back(std::make_shared<Sun>(sx, sy, self));
          }
        }
      }

      // Check if a selected card is being removed
      if (m_selectedCard == *it) {
        m_selectedCard = nullptr;
      }

      it = m_gameObjects.erase(it);
    } else {
      ++it;
    }
  }
}

void GameWorld::CheckStageCompletion() {
  if (m_brainsEaten >= GAME_ROWS) {
    if (m_currentRound >= TOTAL_ROUNDS - 1) {
      m_isWinning = true;
      return;
    }
    StartNewStage();
  }
}

void GameWorld::StartNewStage() {
  m_currentRound++;
  m_progressMeter->SetStage(m_currentRound + 1);
  m_deploymentStartCol = INITIAL_ZOMBIE_DEPLOYMENT_START_COL + m_currentRound;
  m_brainsEaten = 0;
  m_sunCount = 150;
  m_selectedCard = nullptr;

  for (int r = 0; r < GAME_ROWS; r++) {
    m_brainEaten[r] = false;
  }

  // Move red line
  int redLineX = FIRST_COL_CENTER + (m_deploymentStartCol + ZOMBIE_DEPLOYMENT_BUFFER_COLS) * LAWN_GRID_WIDTH - LAWN_GRID_WIDTH / 2;
  m_redLine->MoveTo(redLineX, LAWN_GRID_CENTER_Y);

  // Clear plant grid and existing plants
  for (int r = 0; r < GAME_ROWS; r++) {
    for (int c = 0; c < GAME_COLS; c++) {
      m_plantGrid[r][c].reset();
    }
  }

  // Remove all plants, projectiles, zombies, and suns (but keep UI and brains)
  m_gameObjects.remove_if([](std::shared_ptr<GameObject> obj) {
    return obj->IsPlant() || obj->IsProjectile() || obj->IsZombie()
        || obj->IsSun();
  });

  m_pendingObjects.clear();

  // Recreate brains
  for (int r = 0; r < GAME_ROWS; r++) {
    m_gameObjects.push_back(std::make_shared<Brain>(r));
  }

  // Recreate deployment zones
  auto self = shared_from_this();
  for (int r = 0; r < GAME_ROWS; r++) {
    for (int c = 0; c < GAME_COLS; c++) {
      int cx = FIRST_COL_CENTER + c * LAWN_GRID_WIDTH;
      int cy = FIRST_ROW_CENTER + r * LAWN_GRID_HEIGHT;
      m_gameObjects.push_back(
          std::make_shared<ZombieDeploymentZone>(r, c, cx, cy, self));
    }
  }

  // Regenerate plants
  GeneratePlantDefenses();
}

bool GameWorld::CheckLoseCondition() {
  if (m_brainsEaten >= GAME_ROWS) return false;

  // Check if any zombie is alive
  for (auto& obj : m_gameObjects) {
    if (obj->IsZombie() && !obj->IsDead()) return false;
  }

  // Check if any collectible sun exists
  for (auto& obj : m_gameObjects) {
    if (obj->IsSun() && !obj->IsDead()) return false;
  }
  for (auto& obj : m_pendingObjects) {
    if (obj->IsSun() && !obj->IsDead()) return false;
  }

  // Lose when sun is insufficient to deploy cheapest zombie
  return m_sunCount < 50;
}

void GameWorld::UpdateTexts() {
  if (m_sunText) {
    m_sunText->SetText(std::to_string(m_sunCount));
  }
  if (m_stageText) {
    m_stageText->SetText("Stage: " + std::to_string(m_currentRound + 1) + "/" + std::to_string(TOTAL_ROUNDS));
  }
  if (m_brainsText) {
    int remaining = GAME_ROWS - m_brainsEaten;
    m_brainsText->SetText("Brains: " + std::to_string(remaining));
  }
}
