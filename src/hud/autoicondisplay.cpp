#include "autoicondisplay.h"

#include "../profile/dialogue.h"
#include "../text/dialoguepage.h"
#include "../renderer/renderer.h"

namespace Impacto {
namespace AutoIconDisplay {

static std::optional<SpriteAnimation> SpriteAnim;
static std::optional<FixedSpriteAnimation> FixedSpriteAnim;
static Animation SimpleAnimation;

void Init() {
  const auto& dialogue = Profile::Dialogue::Get();
  switch (dialogue.AutoIconCurrentType) {
    case AutoIconType::SpriteAnim:
      SpriteAnim.emplace(dialogue.AutoIconSpriteAnimationDef->Instantiate());
      SpriteAnim->LoopMode = AnimationLoopMode::Stop;
      SpriteAnim->StartIn();
      break;

    case AutoIconType::SpriteAnimFixed:
      FixedSpriteAnim.emplace(
          dialogue.AutoIconFixedSpriteAnimationDef->Instantiate());
      FixedSpriteAnim->LoopMode = AnimationLoopMode::Stop;
      FixedSpriteAnim->StartIn();
      break;

    case AutoIconType::CHLCC:
      SimpleAnimation.SetDuration(dialogue.AutoIconRotationDuration);
      SimpleAnimation.LoopMode = AnimationLoopMode::Loop;
      SimpleAnimation.StartIn();
      break;

    case AutoIconType::None:
    case AutoIconType::Fixed:
      break;
  }
}

void Update(float dt) {
  switch (Profile::Dialogue::Get().AutoIconCurrentType) {
    case AutoIconType::SpriteAnim:
      if (AutoModeEnabled && SpriteAnim->Direction == AnimationDirection::Out)
        SpriteAnim->StartIn();
      if (!AutoModeEnabled && SpriteAnim->Direction == AnimationDirection::In)
        SpriteAnim->StartOut();

      SpriteAnim->Update(dt);
      break;

    case AutoIconType::SpriteAnimFixed:
      if (AutoModeEnabled &&
          FixedSpriteAnim->Direction == AnimationDirection::Out)
        FixedSpriteAnim->StartIn();
      if (!AutoModeEnabled &&
          FixedSpriteAnim->Direction == AnimationDirection::In)
        FixedSpriteAnim->StartOut();

      FixedSpriteAnim->Update(dt);
      break;

    case AutoIconType::CHLCC:
      SimpleAnimation.Update(dt);
      break;

    case AutoIconType::None:
    case AutoIconType::Fixed:
      break;
  }
}

void Render(glm::vec4 opacityTint) {
  const auto& dialogue = Profile::Dialogue::Get();
  switch (dialogue.AutoIconCurrentType) {
    case AutoIconType::SpriteAnim: {
      if (!SpriteAnim->IsOut()) {
        glm::vec4 col = glm::vec4(1.0f, 1.0f, 1.0f, opacityTint.a);
        Renderer->DrawSprite(
            SpriteAnim->CurrentSprite(),
            glm::vec2(dialogue.AutoIconOffset.x, dialogue.AutoIconOffset.y),
            col);
      }
      break;
    }

    case AutoIconType::SpriteAnimFixed:
      if (!FixedSpriteAnim->IsOut() &&
          !(FixedSpriteAnim->Direction == AnimationDirection::Out &&
            FixedSpriteAnim->Progress ==
                FixedSpriteAnim->GetFixedSpriteProgress())) {
        Renderer->DrawSprite(
            FixedSpriteAnim->CurrentSprite(),
            glm::vec2(dialogue.AutoIconOffset.x, dialogue.AutoIconOffset.y),
            opacityTint);
      }
      break;

    case AutoIconType::CHLCC:
      if (AutoModeEnabled) {
        const CornersQuad arrowsDest =
            dialogue.AutoSkipArrowsSprite.ScaledBounds()
                .RotateAroundCenter(SimpleAnimation.Progress * 2.0f *
                                    std::numbers::pi_v<float>)
                .Translate(dialogue.AutoIconOffset);
        Renderer->DrawSprite(dialogue.AutoSkipArrowsSprite, arrowsDest,
                             opacityTint);

        Renderer->DrawSprite(dialogue.AutoIconSprite, dialogue.AutoIconOffset,
                             opacityTint);
      }
      break;

    case AutoIconType::None:
    case AutoIconType::Fixed:
      break;
  }
}

}  // namespace AutoIconDisplay
}  // namespace Impacto