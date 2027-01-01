#pragma once

#include "../../../spritesheet.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace CHLCC {
class CommonMenu : public ProfileBase<CommonMenu, ProfileId::CHLCC> {
 public:
  glm::vec2 CircleStartPosition{};
  float CircleOffset{};

  glm::vec2 ErinPosition{};
  Sprite ErinSprite;

  Sprite BackgroundFilter;

  float TitleFadeInDuration{};
  float TitleFadeOutDuration{};

  Sprite InitialRedBarSprite;

  glm::vec2 InitialRedBarPosition{};

  glm::vec2 RightRedBarPosition{};
  float RedBarDivision{};
  float RedBarBaseX{};
  glm::vec2 RedBarLabelPosition{};
  Sprite RedBarLabel;
  glm::vec2 DiagonalTitlesOffsetStart{};
  glm::vec2 DiagonalTitlesOffsetEnd{};

  float MenuSelectPromptDuration{};
  float MenuSelectPromptInterval{};
  float MenuTransitionDuration{};
  float ShowPageAnimationStartTime{};
  float ShowPageAnimationDuration{};
  float ButtonPromptAnimationStartTime{};
  float ButtonPromptAnimationDuration{};
  glm::vec2 ButtonPromptStartPosition{};

  void ConfigureImpl();
};
}  // namespace CHLCC
}  // namespace Profile
}  // namespace Impacto