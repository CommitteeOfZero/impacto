#include "saveicondisplay.h"

#include "defaultsaveiconanimation.h"
#include "../games/chlcc/animations/saveicon.h"

#include "../profile/hud/saveicon.h"

namespace Impacto {
namespace SaveIconDisplay {

static glm::vec2 Position;

static std::optional<
    std::variant<UI::DefaultSaveIconAnimation, UI::CHLCC::SaveIconAnimation>>
    IconAnimation;
static Animation Timer;

static bool IsTimed = false;

void Init() {
  Profile::SaveIcon::Configure();
  const auto& saveIcon = Profile::SaveIcon::Get();
  switch (saveIcon.SaveIconCurrentType) {
    default:
    case (Profile::SaveIcon::SaveIconType::Default): {
      IconAnimation.emplace(UI::DefaultSaveIconAnimation(
          saveIcon.ForegroundAnimation, saveIcon.BackgroundSprite,
          saveIcon.BackgroundOffset, saveIcon.BackgroundMaxAlpha,
          saveIcon.FadeInDuration, saveIcon.FadeOutDuration));
      break;
    }
    case (Profile::SaveIcon::SaveIconType::CHLCC): {
      IconAnimation.emplace(UI::CHLCC::SaveIconAnimation(
          saveIcon.ActiveAnimationDuration, saveIcon.FadeInDuration,
          saveIcon.FadeOutDuration,
          std::span<const Sprite, Profile::SaveIcon::CHLCC_SAVE_ICON_SPRITES>(
              saveIcon.SaveIconSprites)));
      break;
    }
  }
}

void Hide() {
  std::visit([](auto& anim) { anim.Hide(); }, *IconAnimation);
  IsTimed = false;
}

void Show() { ShowAt(Profile::SaveIcon::Get().DefaultPosition); }
void ShowAt(glm::vec2 pos) {
  Position = pos;
  std::visit([](auto& anim) { anim.Show(); }, *IconAnimation);
}
void ShowFor(float seconds) {
  Timer.LoopMode = AnimationLoopMode::Stop;
  Timer.SetDuration(seconds);
  IsTimed = true;
  Timer.StartIn(true);
  Show();
}

void Update(float dt) {
  Timer.Update(dt);
  if (IsTimed && Timer.IsIn()) Hide();
  std::visit([dt](auto& anim) { anim.Update(dt); }, *IconAnimation);
}

void Render() {
  std::visit([](auto& anim) { anim.Render(Position); }, *IconAnimation);
}

}  // namespace SaveIconDisplay
}  // namespace Impacto