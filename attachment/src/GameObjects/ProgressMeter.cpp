#include "pvz/GameObjects/ProgressMeter.hpp"
#include "pvz/utils.hpp"

ProgressMeter::ProgressMeter()
  : GameObject(ImageID::PROGRESS_METER_EMPTY, WINDOW_WIDTH / 2, 18,
               LayerID::UI, 158, 24, AnimID::NO_ANIMATION) {}

void ProgressMeter::SetStage(int stage) {
  static const ImageID stageImages[] = {
    ImageID::PROGRESS_METER_STAGE_2,
    ImageID::PROGRESS_METER_STAGE_3,
    ImageID::PROGRESS_METER_STAGE_4,
    ImageID::PROGRESS_METER_STAGE_5,
    ImageID::PROGRESS_METER_STAGE_8,
  };
  if (stage >= 1 && stage <= 5) {
    ChangeImage(stageImages[stage - 1]);
  }
}
