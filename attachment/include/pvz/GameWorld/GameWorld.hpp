#ifndef GAMEWORLD_HPP__
#define GAMEWORLD_HPP__

#include <list>
#include <memory>
#include <vector>

#include "pvz/Framework/WorldBase.hpp"
#include "pvz/Framework/TextBase.hpp"
#include "pvz/GameObject/GameObject.hpp"
#include "pvz/GameObjects/ZombieCard.hpp"
#include "pvz/utils.hpp"

class RedLine;
class ProgressMeter;

class GameWorld : public WorldBase, public std::enable_shared_from_this<GameWorld> {
public:
  GameWorld();
  ~GameWorld();

  void Init() override;
  LevelStatus Update() override;
  void CleanUp() override;

  // Called by ZombieCard when clicked
  void OnCardClicked(std::shared_ptr<GameObject> card);

  // Called by ZombieDeploymentZone when clicked
  void OnDeploymentZoneClicked(int row, int col);

  // Called by Peashooter to spawn a pea
  void SpawnPea(int x, int y, GameObject* shooter);

  // Called by Zombie to deal damage to plant it's eating
  void ZombieDealDamage(std::shared_ptr<GameObject> zombie);

  // Called by Sun when clicked
  void AddSun(int amount);

  int GetSunCount() const { return m_sunCount; }

  // Plant grid management
  bool IsPlantAt(int row, int col) const;
  std::shared_ptr<GameObject> GetPlantAt(int row, int col) const;
  void SetPlantAt(int row, int col, std::shared_ptr<GameObject> plant);
  void ClearPlantAt(int row, int col);

  // Check if a deployment zone is valid for regular zombie placement
  bool CanDeployRegularZombie(int row, int col) const;

  // Check if a position collides with any plant (for pole vaulting zombie)
  bool IsCollidingWithPlant(int x, int y) const;

  // Get the current deployment start column
  int GetDeploymentStartCol() const { return m_deploymentStartCol; }

  // Add a game object (for pending additions)
  void AddPendingObject(std::shared_ptr<GameObject> obj);

  // Mark a brain as eaten
  void MarkBrainEaten(int row);

  // Get number of eaten brains
  int GetBrainsEatenCount() const { return m_brainsEaten; }

private:
  void GeneratePlantDefenses();
  void CheckCollisions();
  void CleanDeadObjects();
  void CheckStageCompletion();
  bool CheckLoseCondition();
  void StartNewStage();
  void UpdateTexts();

  std::list<std::shared_ptr<GameObject>> m_gameObjects;
  std::vector<std::shared_ptr<GameObject>> m_pendingObjects;

  int m_sunCount;
  int m_currentRound; // 0-based, 0 to TOTAL_ROUNDS-1
  int m_deploymentStartCol;
  bool m_brainEaten[GAME_ROWS];
  int m_brainsEaten;

  // Plant grid occupancy (weak_ptr to avoid circular refs)
  std::weak_ptr<GameObject> m_plantGrid[GAME_ROWS][GAME_COLS];

  // Currently selected zombie card
  std::shared_ptr<ZombieCard> m_selectedCard;

  // UI references
  TextBase* m_sunText;
  TextBase* m_stageText;
  TextBase* m_brainsText;
  std::shared_ptr<RedLine> m_redLine;
  std::shared_ptr<ProgressMeter> m_progressMeter;

  // Cards
  std::vector<std::shared_ptr<ZombieCard>> m_cards;

  bool m_isWinning;
};

#endif // !GAMEWORLD_HPP__
