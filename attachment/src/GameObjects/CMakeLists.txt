cmake_minimum_required(VERSION 3.16)

add_library(
  GameObjects
  STATIC
  Background.cpp
  Sun.cpp
  Brain.cpp
  RedLine.cpp
  ProgressMeter.cpp
  ZombieDeploymentZone.cpp
  ZombieCard.cpp
  CooldownMask.cpp
  Plant.cpp
  Sunflower.cpp
  Peashooter.cpp
  Wallnut.cpp
  Zombie.cpp
  RegularZombie.cpp
  BucketheadZombie.cpp
  PoleVaultingZombie.cpp
  Pea.cpp
  Repeater.cpp
)

target_link_libraries(
  GameObjects
  GameObject
)

target_include_directories(
  GameObjects
  PUBLIC
  ${CMAKE_SOURCE_DIR}/include
)
